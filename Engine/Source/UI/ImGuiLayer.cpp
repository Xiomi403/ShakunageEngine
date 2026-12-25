#include "UI/ImGuiLayer.h"
#include "Core/Log.h"
#include "Graphics/DxHelper.h"
#include "Graphics/GraphicsConstants.h"
#include "Graphics/GraphicsDevice.h"

#include <directx/d3dx12.h>
#include <imgui.h>
#include <imgui_impl_dx12.h>
#include <imgui_impl_win32.h>

#include <filesystem>
#include <format>
#include <stdexcept>
#include <string>

namespace Shakunage
{
    ImGuiLayer::ImGuiLayer(
        GraphicsDevice& device,
        HWND hwnd,
        UINT bufferCount,
        const std::string& fontPath,
        float fontSize)
        : m_graphicsDevice(device)
    {
        // ImGui 本体を作り、キーボードでの操作とパネルのドッキングを使えるようにする
        IMGUI_CHECKVERSION();
        ImGui::CreateContext();
        ImGuiIO& io = ImGui::GetIO();
        io.ConfigFlags |= ImGuiConfigFlags_NavEnableKeyboard;
        io.ConfigFlags |= ImGuiConfigFlags_DockingEnable;
        ImGui::StyleColorsDark();

        LoadFont(fontPath, fontSize);

        // マウス・キーボードの知らせと窓の大きさを、Win32 から ImGui へつなぐ
        if (!ImGui_ImplWin32_Init(hwnd))
        {
            Log::Error("ImGui の Win32 の準備に失敗");
            throw std::runtime_error("ImGui_ImplWin32_Init failed");
        }

        CreateSrvHeap(device.GetDevice());

        // ImGui が描くための DX12 の道具を作ってもらう
        // 文字の画像などの置き場所は、このクラスの関数で渡す
        ImGui_ImplDX12_InitInfo initInfo;
        initInfo.Device = device.GetDevice();
        initInfo.CommandQueue = device.GetCommandQueue();
        initInfo.NumFramesInFlight = static_cast<int>(bufferCount);
        initInfo.RTVFormat = kBackBufferFormat;
        initInfo.DSVFormat = DXGI_FORMAT_UNKNOWN;
        initInfo.UserData = this;
        initInfo.SrvDescriptorHeap = m_srvHeap.Get();
        initInfo.SrvDescriptorAllocFn = AllocateSrvDescriptor;
        initInfo.SrvDescriptorFreeFn = FreeSrvDescriptor;

        if (!ImGui_ImplDX12_Init(&initInfo))
        {
            Log::Error("ImGui の DX12 の準備に失敗");
            throw std::runtime_error("ImGui_ImplDX12_Init failed");
        }

        Log::Info("ImGui を作成（v" + std::string(IMGUI_VERSION) + "）");
    }

    ImGuiLayer::~ImGuiLayer()
    {
        // GPU が ImGui の文字の画像などを使っている途中で片付けないよう、先に GPU の仕事を待つ
        m_graphicsDevice.WaitForGpu();

        // 作った順の逆に片付ける
        ImGui_ImplDX12_Shutdown();
        ImGui_ImplWin32_Shutdown();
        ImGui::DestroyContext();

        Log::Info("ImGui を破棄");
    }

    void ImGuiLayer::BeginFrame()
    {
        ImGui_ImplDX12_NewFrame();
        ImGui_ImplWin32_NewFrame();
        ImGui::NewFrame();

        // 窓全体を、パネルをくっつけられる場所にする
        // 真ん中は透かして、後ろに塗った背景が見えるようにする
        ImGui::DockSpaceOverViewport(0, ImGui::GetMainViewport(), ImGuiDockNodeFlags_PassthruCentralNode);
    }

    void ImGuiLayer::EndFrame()
    {
        ImGui::Render();
    }

    void ImGuiLayer::Draw(ID3D12GraphicsCommandList* commandList) const
    {
        // ImGui の文字の画像などを置いたヒープを、シェーダーから見えるようにしてから描く
        ID3D12DescriptorHeap* const heaps[] = { m_srvHeap.Get() };
        commandList->SetDescriptorHeaps(1, heaps);

        ImGui_ImplDX12_RenderDrawData(ImGui::GetDrawData(), commandList);
    }

    bool ImGuiLayer::IsUsingInput() const
    {
        // キーボードは WantCaptureKeyboard ではなく WantTextInput を見る
        // WantCaptureKeyboard は、パネルを一度触った後もずっと true のままで、カメラを動かせなくなるため
        const ImGuiIO& io = ImGui::GetIO();
        return io.WantCaptureMouse || io.WantTextInput;
    }

    void ImGuiLayer::LoadFont(const std::string& fontPath, float fontSize)
    {
        // ファイルが無いと ImGui の中で止まってしまうので、先に確かめる
        if (!std::filesystem::exists(fontPath))
        {
            Log::Warning("フォントが見つからないので、ImGui の最初の文字を使う（" + fontPath + "）");
            return;
        }

        // 最初に足したフォントが、パネルの文字に使われる
        // この版の ImGui は使う文字をその場で作るので、日本語の文字の範囲を指定しなくてよい
        ImFont* const font = ImGui::GetIO().Fonts->AddFontFromFileTTF(fontPath.c_str(), fontSize);
        if (font == nullptr)
        {
            Log::Warning("フォントを読み込めないので、ImGui の最初の文字を使う（" + fontPath + "）");
            return;
        }

        Log::Info(std::format("フォントを読み込み（{}、{} px）", fontPath, fontSize));
    }

    void ImGuiLayer::CreateSrvHeap(ID3D12Device* device)
    {
        // シェーダーから読めるよう、SHADER_VISIBLE のヒープにする
        D3D12_DESCRIPTOR_HEAP_DESC heapDesc{};
        heapDesc.Type = D3D12_DESCRIPTOR_HEAP_TYPE_CBV_SRV_UAV;
        heapDesc.NumDescriptors = kSrvDescriptorCount;
        heapDesc.Flags = D3D12_DESCRIPTOR_HEAP_FLAG_SHADER_VISIBLE;

        ThrowIfFailed(
            device->CreateDescriptorHeap(&heapDesc, IID_PPV_ARGS(&m_srvHeap)),
            "ImGui 用のディスクリプタヒープの作成");

        m_srvDescriptorSize = device->GetDescriptorHandleIncrementSize(D3D12_DESCRIPTOR_HEAP_TYPE_CBV_SRV_UAV);

        // 空いている場所は後ろから取り出すので、0 番から順に使われるよう大きい番号から入れておく
        m_freeSrvIndices.reserve(kSrvDescriptorCount);
        for (UINT index = kSrvDescriptorCount; index > 0; --index)
        {
            m_freeSrvIndices.push_back(index - 1);
        }
    }

    void ImGuiLayer::AllocateSrvDescriptor(
        ImGui_ImplDX12_InitInfo* info,
        D3D12_CPU_DESCRIPTOR_HANDLE* outCpuHandle,
        D3D12_GPU_DESCRIPTOR_HANDLE* outGpuHandle)
    {
        // 準備のときに UserData に入れておいた自分自身を取り出す
        ImGuiLayer* const layer = static_cast<ImGuiLayer*>(info->UserData);

        if (layer->m_freeSrvIndices.empty())
        {
            Log::Error("ImGui 用のディスクリプタヒープに空きがない");
            throw std::runtime_error("ImGui SRV heap is full");
        }

        const UINT index = layer->m_freeSrvIndices.back();
        layer->m_freeSrvIndices.pop_back();

        // ヒープの先頭から index 個ずらした場所を、CPU 用と GPU 用の両方で返す
        *outCpuHandle = CD3DX12_CPU_DESCRIPTOR_HANDLE(
            layer->m_srvHeap->GetCPUDescriptorHandleForHeapStart(),
            static_cast<INT>(index),
            layer->m_srvDescriptorSize);
        *outGpuHandle = CD3DX12_GPU_DESCRIPTOR_HANDLE(
            layer->m_srvHeap->GetGPUDescriptorHandleForHeapStart(),
            static_cast<INT>(index),
            layer->m_srvDescriptorSize);
    }

    void ImGuiLayer::FreeSrvDescriptor(
        ImGui_ImplDX12_InitInfo* info,
        D3D12_CPU_DESCRIPTOR_HANDLE cpuHandle,
        [[maybe_unused]] D3D12_GPU_DESCRIPTOR_HANDLE gpuHandle)
    {
        ImGuiLayer* const layer = static_cast<ImGuiLayer*>(info->UserData);

        // 先頭からの距離を1つ分の大きさで割ると、何番目の場所かが分かる
        const D3D12_CPU_DESCRIPTOR_HANDLE start = layer->m_srvHeap->GetCPUDescriptorHandleForHeapStart();
        const UINT index = static_cast<UINT>((cpuHandle.ptr - start.ptr) / layer->m_srvDescriptorSize);

        layer->m_freeSrvIndices.push_back(index);
    }
}
