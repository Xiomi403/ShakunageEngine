#include "Graphics/DepthBuffer.h"
#include "Core/Log.h"
#include "Graphics/DxHelper.h"
#include "Graphics/GraphicsConstants.h"

#include <directx/d3dx12.h>

#include <format>

namespace Shakunage
{
    namespace
    {
        // 控えの最初の値。奥行きは 0 が一番手前、1 が一番奥
        constexpr float kFarthestDepth = 1.0f;
        // ステンシルは使わないので 0 のまま
        constexpr UINT8 kUnusedStencil = 0;
    }

    DepthBuffer::DepthBuffer(ID3D12Device* device, ID3D12Resource* renderTarget)
    {
        // DSV を置く棚を作る。シェーダーからは読まないので、既定の見えない棚でよい
        D3D12_DESCRIPTOR_HEAP_DESC heapDesc{};
        heapDesc.Type = D3D12_DESCRIPTOR_HEAP_TYPE_DSV;
        heapDesc.NumDescriptors = 1;
        ThrowIfFailed(
            device->CreateDescriptorHeap(&heapDesc, IID_PPV_ARGS(&m_dsvHeap)),
            "DSV のディスクリプタヒープの作成");

        CreateDepthBuffer(device, renderTarget);
    }

    void DepthBuffer::Resize(ID3D12Device* device, ID3D12Resource* renderTarget)
    {
        // 古い深度バッファを手放してから、新しい大きさで作る
        m_depthBuffer.Reset();
        CreateDepthBuffer(device, renderTarget);
    }

    void DepthBuffer::Clear(ID3D12GraphicsCommandList* commandList) const
    {
        commandList->ClearDepthStencilView(
            GetDsvHandle(),
            D3D12_CLEAR_FLAG_DEPTH,
            kFarthestDepth,
            kUnusedStencil,
            0,
            nullptr);
    }

    D3D12_CPU_DESCRIPTOR_HANDLE DepthBuffer::GetDsvHandle() const
    {
        return m_dsvHeap->GetCPUDescriptorHandleForHeapStart();
    }

    void DepthBuffer::CreateDepthBuffer(ID3D12Device* device, ID3D12Resource* renderTarget)
    {
        // 描き込み先と大きさが違うと一緒に使えないので、描き込み先から大きさを聞く
        const D3D12_RESOURCE_DESC targetDesc = renderTarget->GetDesc();
        const UINT height = targetDesc.Height;

        // 奥行きを書き込める画像として、GPU だけが触れる速いメモリに作る
        const CD3DX12_HEAP_PROPERTIES heapProperties(D3D12_HEAP_TYPE_DEFAULT);
        const CD3DX12_RESOURCE_DESC desc = CD3DX12_RESOURCE_DESC::Tex2D(
            kDepthBufferFormat,
            targetDesc.Width,
            height,
            1,
            1,
            1,
            0,
            D3D12_RESOURCE_FLAG_ALLOW_DEPTH_STENCIL);

        // 毎フレームこの値で塗りつぶすと先に伝えておくと、GPU が速く消せる
        const CD3DX12_CLEAR_VALUE clearValue(kDepthBufferFormat, kFarthestDepth, kUnusedStencil);

        // ずっと奥行きの書き込みにだけ使うので、使い道は最初から DEPTH_WRITE にして切り替えない
        ThrowIfFailed(
            device->CreateCommittedResource(
                &heapProperties,
                D3D12_HEAP_FLAG_NONE,
                &desc,
                D3D12_RESOURCE_STATE_DEPTH_WRITE,
                &clearValue,
                IID_PPV_ARGS(&m_depthBuffer)),
            "深度バッファの作成");

        // 棚に、この深度バッファを指す札を書く
        device->CreateDepthStencilView(m_depthBuffer.Get(), nullptr, GetDsvHandle());

        Log::Info(std::format("深度バッファを作成（{}x{}）", targetDesc.Width, height));
    }
}
