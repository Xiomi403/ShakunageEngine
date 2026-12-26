#include "Graphics/StaticBuffer.h"
#include "Graphics/DxHelper.h"
#include "Graphics/GraphicsDevice.h"

#include <directx/d3dx12.h>

#include <cstring>

namespace Shakunage
{
    namespace
    {
        // size バイトのバッファを、heapType の種類のメモリに作る
        Microsoft::WRL::ComPtr<ID3D12Resource> CreateBuffer(
            ID3D12Device* device,
            D3D12_HEAP_TYPE heapType,
            D3D12_RESOURCE_STATES state,
            UINT64 size)
        {
            const CD3DX12_HEAP_PROPERTIES heapProperties(heapType);
            const CD3DX12_RESOURCE_DESC desc = CD3DX12_RESOURCE_DESC::Buffer(size);
            Microsoft::WRL::ComPtr<ID3D12Resource> buffer;
            ThrowIfFailed(
                device->CreateCommittedResource(
                    &heapProperties,
                    D3D12_HEAP_FLAG_NONE,
                    &desc,
                    state,
                    nullptr,
                    IID_PPV_ARGS(&buffer)),
                "変えないバッファの作成");
            return buffer;
        }
    }

    Microsoft::WRL::ComPtr<ID3D12Resource> CreateStaticBuffer(
        GraphicsDevice& device,
        std::span<const std::byte> data)
    {
        ID3D12Device* d3dDevice = device.GetDevice();

        // GPU 専用のメモリには CPU から直接書けないので、CPU から書けるアップロードヒープを途中に置く
        Microsoft::WRL::ComPtr<ID3D12Resource> buffer = CreateBuffer(
            d3dDevice,
            D3D12_HEAP_TYPE_DEFAULT,
            D3D12_RESOURCE_STATE_COMMON,
            data.size_bytes());
        const Microsoft::WRL::ComPtr<ID3D12Resource> uploadBuffer = CreateBuffer(
            d3dDevice,
            D3D12_HEAP_TYPE_UPLOAD,
            D3D12_RESOURCE_STATE_GENERIC_READ,
            data.size_bytes());

        // アップロードヒープを開いて中身を写し、閉じる。CPU からは読まないので、読み取る範囲は 0〜0 にする
        const CD3DX12_RANGE readRange(0, 0);
        void* mappedData = nullptr;
        ThrowIfFailed(
            uploadBuffer->Map(0, &readRange, &mappedData),
            "アップロード用バッファを開く");
        std::memcpy(mappedData, data.data(), data.size_bytes());
        uploadBuffer->Unmap(0, nullptr);

        // この1回だけ使う、命令を書く紙とペンを作る
        Microsoft::WRL::ComPtr<ID3D12CommandAllocator> allocator;
        ThrowIfFailed(
            d3dDevice->CreateCommandAllocator(D3D12_COMMAND_LIST_TYPE_DIRECT, IID_PPV_ARGS(&allocator)),
            "バッファ用のコマンドアロケータの作成");
        Microsoft::WRL::ComPtr<ID3D12GraphicsCommandList> commandList;
        ThrowIfFailed(
            d3dDevice->CreateCommandList(
                0,
                D3D12_COMMAND_LIST_TYPE_DIRECT,
                allocator.Get(),
                nullptr,
                IID_PPV_ARGS(&commandList)),
            "バッファ用のコマンドリストの作成");

        // GPU 専用のメモリへ写す命令を書く
        // バッファの使い道は、COMMON からなら GPU が自動で切り替えるので、切り替えの命令は書かなくてよい
        commandList->CopyBufferRegion(buffer.Get(), 0, uploadBuffer.Get(), 0, data.size_bytes());
        ThrowIfFailed(
            commandList->Close(),
            "バッファ用のコマンドリストを閉じる");

        // GPU に渡し、写し終わるまで待つ
        // 待たないと、GPU が写している途中で、この関数の終わりにアップロードヒープが片付けられてしまう
        ID3D12CommandList* const commandLists = commandList.Get();
        device.GetCommandQueue()->ExecuteCommandLists(1, &commandLists);
        device.WaitForGpu();

        return buffer;
    }
}
