#include "Graphics/Renderer.h"
#include "Core/Camera.h"
#include "Core/DirectionalLight.h"
#include "Core/Log.h"
#include "Core/PathUtil.h"
#include "Core/StringUtil.h"
#include "Graphics/DxHelper.h"
#include "Graphics/GraphicsConstants.h"
#include "Graphics/GraphicsDevice.h"
#include "UI/ImGuiLayer.h"

#include <directx/d3dx12.h>

#include <exception>
#include <format>
#include <stdexcept>
#include <utility>

namespace Shakunage
{
    namespace
    {
        // 頂点の色で塗るシェーダーのファイルと、それぞれのシェーダーが始まる関数・種類
        constexpr const wchar_t* kBasicShaderFileName = L"Basic.hlsl";
        constexpr const wchar_t* kVertexShaderEntryPoint = L"VSMain";
        constexpr const wchar_t* kVertexShaderTarget = L"vs_6_0";
        constexpr const wchar_t* kPixelShaderEntryPoint = L"PSMain";
        constexpr const wchar_t* kPixelShaderTarget = L"ps_6_0";

        // 1回に描ける頂点の数。立方体1つ分で、6面 × 頂点4つ
        constexpr UINT kMaxVertexCount = 24;
        // 1回に描けるインデックスの数。立方体1つ分で、6面 × 三角形2つ × 頂点3つ
        constexpr UINT kMaxIndexCount = 36;

        // マテリアルの値を入れられる大きさ。定数バッファの1区切りの 256 バイトで、float なら 64 個分
        constexpr UINT kMaxMaterialConstantsSize = 256;

        // 縦横比を求められないときに使う値。1 なら横を割っても変わらないので、補正しないのと同じになる
        constexpr float kNoCorrectionAspectRatio = 1.0f;

        // 棚に並べられる札の数。今は貼る画像1枚だけだが、画像が増えたときのために少し多めにとる
        constexpr UINT kSrvDescriptorCount = 16;

        // 立方体に貼る画像。exe の横の Assets の中の、このフォルダとファイル
        constexpr const wchar_t* kTextureFolderName = L"Textures";
        constexpr const wchar_t* kTextureFileName = L"UVChecker.png";
    }

    Renderer::Renderer(GraphicsDevice& device, HWND hwnd, UINT bufferCount)
        : m_graphicsDevice(device)
        , m_swapChain(device, hwnd, bufferCount)
        , m_depthBuffer(device.GetDevice(), m_swapChain.GetBackBuffer(0))
        , m_vertexShader(CompileShader(kVertexShaderEntryPoint, kVertexShaderTarget))
        , m_pixelShader(CompileShader(kPixelShaderEntryPoint, kPixelShaderTarget))
        , m_pipelineState(std::make_unique<PipelineState>(device.GetDevice(), *m_vertexShader, *m_pixelShader))
        , m_vertexBuffer(device.GetDevice(), kMaxVertexCount, bufferCount)
        , m_indexBuffer(device.GetDevice(), kMaxIndexCount, bufferCount)
        , m_objectConstantBuffer(device.GetDevice(), static_cast<UINT>(sizeof(ObjectConstants)), bufferCount)
        , m_frameConstantBuffer(device.GetDevice(), static_cast<UINT>(sizeof(FrameConstants)), bufferCount)
        , m_materialConstantBuffer(device.GetDevice(), kMaxMaterialConstantsSize, bufferCount)
        , m_srvHeap(device.GetDevice(), kSrvDescriptorCount)
        , m_texture(device, m_srvHeap, GetAssetDirectory() / kTextureFolderName / kTextureFileName)
    {
        CreateCommandObjects(bufferCount);

        Log::Info(std::format("シェーダーのフォルダ：{}", ToUtf8(GetShaderDirectory().wstring())));
        Log::Info("Renderer を作成");
    }

    Renderer::~Renderer()
    {
        // GPU が使っている途中の紙や画面を片付けないよう、メンバが片付けられる前に GPU の仕事が終わるのを待つ
        m_graphicsDevice.WaitForGpu();

        Log::Info("Renderer を破棄");
    }

    void Renderer::Render(
        const std::array<float, 4>& clearColor,
        bool vsync,
        const Camera& camera,
        const DirectionalLight& light,
        std::span<const Vertex> vertices,
        std::span<const std::uint16_t> indices,
        const ObjectConstants& objectConstants,
        const Material& material,
        const ImGuiLayer& imGuiLayer)
    {
        // 今のフレームで描く裏の画面の番号を聞く
        const UINT index = m_swapChain.GetCurrentBackBufferIndex();

        // この番号の紙を GPU がまだ読んでいるかもしれないので、前にこの紙で頼んだ仕事が終わるまで待つ
        m_graphicsDevice.WaitForFenceValue(m_frameFenceValues[index]);

        // 紙を白紙に戻し、ペンをその紙に当てる
        ID3D12CommandAllocator* allocator = m_commandAllocators[index].Get();
        ThrowIfFailed(
            allocator->Reset(),
            "コマンドアロケータのリセット");
        ThrowIfFailed(
            m_commandList->Reset(allocator, nullptr),
            "コマンドリストのリセット");

        // 表示用から描き込み用に切り替える
        TransitionBackBuffer(index, D3D12_RESOURCE_STATE_PRESENT, D3D12_RESOURCE_STATE_RENDER_TARGET);

        // 描き込み先をこのバックバッファと深度バッファに決める
        const D3D12_CPU_DESCRIPTOR_HANDLE rtvHandle = m_swapChain.GetRtvHandle(index);
        const D3D12_CPU_DESCRIPTOR_HANDLE dsvHandle = m_depthBuffer.GetDsvHandle();
        m_commandList->OMSetRenderTargets(1, &rtvHandle, FALSE, &dsvHandle);

        // 背景を塗り、奥行きの控えを一番奥に戻す
        m_commandList->ClearRenderTargetView(rtvHandle, clearColor.data(), 0, nullptr);
        m_depthBuffer.Clear(m_commandList.Get());

        // 立方体を描く設定と、描く範囲を決める
        m_pipelineState->Apply(m_commandList.Get());
        SetViewportToBackBuffer(index);

        // シーンの中の位置を、カメラから見た位置に直してから、画面の位置に直す行列を作る
        // 縦横比は、描き込む先のバックバッファの大きさから求める
        const DirectX::XMMATRIX view = camera.CalculateViewMatrix();
        const DirectX::XMMATRIX projection = camera.CalculateProjectionMatrix(CalculateAspectRatio(index));
        FrameConstants frameConstants;
        DirectX::XMStoreFloat4x4(&frameConstants.m_viewProjection, view * projection);

        // シェーダーは光が来る方向を使うので、光が進む向きを逆にして渡す
        DirectX::XMStoreFloat3(
            &frameConstants.m_directionToLight,
            DirectX::XMVectorNegate(light.CalculateDirection()));
        frameConstants.m_ambient = light.m_ambient;
        // 光の色と強さは、先に掛けて1つにしておく
        DirectX::XMStoreFloat3(
            &frameConstants.m_lightColor,
            DirectX::XMVectorScale(DirectX::XMLoadFloat3(&light.m_color), light.m_intensity));

        // 今のフレームの場所に、頂点・インデックス・物ごとの値・画面ごとの値を写す
        m_vertexBuffer.Upload(index, vertices);
        m_indexBuffer.Upload(index, indices);
        m_objectConstantBuffer.Upload(index, objectConstants);
        m_frameConstantBuffer.Upload(index, frameConstants);

        // 写した場所を、これから描くときに使う物として渡す
        m_vertexBuffer.Bind(index, m_commandList.Get());
        m_indexBuffer.Bind(index, m_commandList.Get());
        m_objectConstantBuffer.Bind(index, m_commandList.Get(), kObjectConstantsRootParameterIndex);
        m_frameConstantBuffer.Bind(index, m_commandList.Get(), kFrameConstantsRootParameterIndex);

        // マテリアルの値を写して、ピクセルシェーダーに渡す
        m_materialConstantBuffer.UploadBytes(index, material.GetData());
        m_materialConstantBuffer.Bind(index, m_commandList.Get(), kMaterialConstantsRootParameterIndex);

        // 画像の札が並ぶ棚を GPU に知らせてから、貼る画像の札をテーブルに渡す
        // 一度に知らせられる棚は1つなので、UI を描くときは ImGui が自分の棚に替える
        ID3D12DescriptorHeap* const srvHeap = m_srvHeap.GetHeap();
        m_commandList->SetDescriptorHeaps(1, &srvHeap);
        m_commandList->SetGraphicsRootDescriptorTable(kTextureRootParameterIndex, m_texture.GetGpuHandle());

        // インデックスを3つずつ読み、その番号の頂点を結んだ三角形として描く
        m_commandList->IASetPrimitiveTopology(D3D_PRIMITIVE_TOPOLOGY_TRIANGLELIST);
        m_commandList->DrawIndexedInstanced(static_cast<UINT>(indices.size()), 1, 0, 0, 0);

        // UI は奥行きを使わないので、描き込み先から深度バッファを外す
        m_commandList->OMSetRenderTargets(1, &rtvHandle, FALSE, nullptr);

        // 後から描いた物が上に重なるので、UI は最後に描く
        imGuiLayer.Draw(m_commandList.Get());

        // 表示用に戻す
        TransitionBackBuffer(index, D3D12_RESOURCE_STATE_RENDER_TARGET, D3D12_RESOURCE_STATE_PRESENT);

        ExecuteCommandList();
        m_swapChain.Present(vsync);

        // この紙で頼んだ仕事がいつ終わったか分かるよう、番号を覚えておく
        m_frameFenceValues[index] = m_graphicsDevice.Signal();
    }

    void Renderer::Resize(UINT width, UINT height)
    {
        // GPU が古いバックバッファを使い終わるまで、全部の仕事を待つ
        m_graphicsDevice.WaitForGpu();

        m_swapChain.Resize(m_graphicsDevice, width, height);

        // 深度バッファも、新しいバックバッファと同じ大きさに作り直す
        m_depthBuffer.Resize(m_graphicsDevice.GetDevice(), m_swapChain.GetBackBuffer(0));
    }

    bool Renderer::ReloadShaders()
    {
        // 新しいシェーダーと PSO を、今の物とは別に作ってみる
        std::unique_ptr<Shader> vertexShader;
        std::unique_ptr<Shader> pixelShader;
        std::unique_ptr<PipelineState> pipelineState;
        try
        {
            vertexShader = CompileShader(kVertexShaderEntryPoint, kVertexShaderTarget);
            pixelShader = CompileShader(kPixelShaderEntryPoint, kPixelShaderTarget);
            pipelineState = std::make_unique<PipelineState>(m_graphicsDevice.GetDevice(), *vertexShader, *pixelShader);
        }
        catch (const std::exception&)
        {
            // 何行目が悪いかは、コンパイラがもう Console に出している
            Log::Warning("シェーダーの読み込み直しに失敗。前のシェーダーのまま描く");
            return false;
        }

        // GPU が古い PSO を使い終わるまで待ってから、新しい物に差し替える
        m_graphicsDevice.WaitForGpu();
        m_vertexShader = std::move(vertexShader);
        m_pixelShader = std::move(pixelShader);
        m_pipelineState = std::move(pipelineState);

        Log::Info("シェーダーを読み込み直した");
        return true;
    }

    const MaterialLayout& Renderer::GetMaterialLayout() const
    {
        return m_pixelShader->GetMaterialLayout();
    }

    void Renderer::CreateCommandObjects(UINT bufferCount)
    {
        ID3D12Device* device = m_graphicsDevice.GetDevice();

        // GPU が前のフレームの紙を読んでいる間も次のフレームを書けるよう、バックバッファの枚数分の紙を作る
        m_commandAllocators.resize(bufferCount);
        for (Microsoft::WRL::ComPtr<ID3D12CommandAllocator>& allocator : m_commandAllocators)
        {
            ThrowIfFailed(
                device->CreateCommandAllocator(D3D12_COMMAND_LIST_TYPE_DIRECT, IID_PPV_ARGS(&allocator)),
                "コマンドアロケータの作成");
        }

        // ペンは1本あれば足りる
        // 作った直後は書き込み中の状態なので一度締めておき、毎フレームの最初に Reset で開き直す
        ThrowIfFailed(
            device->CreateCommandList(
                0,
                D3D12_COMMAND_LIST_TYPE_DIRECT,
                m_commandAllocators[0].Get(),
                nullptr,
                IID_PPV_ARGS(&m_commandList)),
            "コマンドリストの作成");
        ThrowIfFailed(
            m_commandList->Close(),
            "コマンドリストを閉じる");

        // まだ何も頼んでいないので、どの紙も番号 0 のまま待たずに使える
        m_frameFenceValues.resize(bufferCount, 0);

        Log::Info("コマンドリストを作成");
    }

    void Renderer::TransitionBackBuffer(UINT index, D3D12_RESOURCE_STATES before, D3D12_RESOURCE_STATES after)
    {
        // GPU に「この画面の使い道を切り替える」と伝える命令を書き込む
        // 切り替えを伝えないと、GPU が表示している途中の画面に描いてしまうことがある
        const CD3DX12_RESOURCE_BARRIER barrier = CD3DX12_RESOURCE_BARRIER::Transition(
            m_swapChain.GetBackBuffer(index),
            before,
            after);
        m_commandList->ResourceBarrier(1, &barrier);
    }

    void Renderer::SetViewportToBackBuffer(UINT index)
    {
        // 描く範囲を、バックバッファ全体にする
        // バックバッファの大きさから求めるので、窓の大きさが変わっても合わせられる
        const D3D12_RESOURCE_DESC desc = m_swapChain.GetBackBuffer(index)->GetDesc();
        const CD3DX12_VIEWPORT viewport(
            0.0f,
            0.0f,
            static_cast<float>(desc.Width),
            static_cast<float>(desc.Height));
        const CD3DX12_RECT scissorRect(
            0,
            0,
            static_cast<LONG>(desc.Width),
            static_cast<LONG>(desc.Height));
        m_commandList->RSSetViewports(1, &viewport);
        m_commandList->RSSetScissorRects(1, &scissorRect);
    }

    float Renderer::CalculateAspectRatio(UINT index) const
    {
        // 描き込む先の大きさは、ビューポートと同じくバックバッファから聞く
        const D3D12_RESOURCE_DESC desc = m_swapChain.GetBackBuffer(index)->GetDesc();

        // 高さが 0 だと 0 で割ってしまうので、そのときは補正しない
        if (desc.Height == 0)
        {
            return kNoCorrectionAspectRatio;
        }

        return static_cast<float>(desc.Width) / static_cast<float>(desc.Height);
    }

    void Renderer::ExecuteCommandList()
    {
        // 書き終えた紙を締め、コマンドキューに渡して GPU に実行してもらう
        ThrowIfFailed(
            m_commandList->Close(),
            "コマンドリストを閉じる");

        ID3D12CommandList* const commandList = m_commandList.Get();
        m_graphicsDevice.GetCommandQueue()->ExecuteCommandLists(1, &commandList);
    }

    std::unique_ptr<Shader> Renderer::CompileShader(const wchar_t* entryPoint, const wchar_t* target) const
    {
        std::unique_ptr<Shader> shader = std::make_unique<Shader>(
            m_shaderCompiler,
            GetShaderDirectory() / kBasicShaderFileName,
            entryPoint,
            target);

        // マテリアルの値を足しすぎて定数バッファに入りきらないときは、使えないシェーダーとして止める
        const UINT materialSize = shader->GetMaterialLayout().m_size;
        if (materialSize > kMaxMaterialConstantsSize)
        {
            Log::Error(std::format(
                "マテリアルの値が多すぎる（{} バイト。入るのは {} バイトまで）",
                materialSize,
                kMaxMaterialConstantsSize));
            throw std::runtime_error("material constants too large");
        }

        return shader;
    }
}
