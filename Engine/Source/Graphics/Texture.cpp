#include "Graphics/Texture.h"
#include "Core/Log.h"
#include "Core/StringUtil.h"
#include "Graphics/DescriptorHeap.h"
#include "Graphics/DxHelper.h"
#include "Graphics/GraphicsDevice.h"

#include <directx/d3dx12.h>

// 外のライブラリのヘッダが出す警告は、エンジンの警告0件の対象にしない
#pragma warning(push, 0)
#include <stb_image.h>
#pragma warning(pop)

#include <format>
#include <fstream>
#include <iterator>
#include <memory>
#include <stdexcept>
#include <string>
#include <vector>

// d3dx12 の UpdateSubresources が使う IID_ID3D12Device などの、DX12 の部品の名前の中身が入ったライブラリ
#pragma comment(lib, "dxguid.lib")

namespace Shakunage
{
    namespace
    {
        // 1画素を赤・緑・青・透明度の4つに揃えて読む。元の画像に透明度が無くても 4 つにする
        constexpr int kChannelCount = 4;
        // GPU に置くときの色の形式。上の4つを 8 ビットずつ、0〜1 の値として持つ
        constexpr DXGI_FORMAT kTextureFormat = DXGI_FORMAT_R8G8B8A8_UNORM;
        // ミップマップ（縮小版）は作らず、元の大きさの1段だけにする。5 章で必要になったら足す
        constexpr UINT16 kMipLevels = 1;

        // stb_image が渡してきた画素を、片付けるときに stb_image へ返す決まり
        // unique_ptr に持たせると、途中で例外が出ても必ず返される
        struct StbImageDeleter
        {
            void operator()(stbi_uc* pixels) const
            {
                stbi_image_free(pixels);
            }
        };
        using StbImagePixels = std::unique_ptr<stbi_uc, StbImageDeleter>;

        // path のファイルの中身を、そのままバイトの並びとして読む
        // 日本語の入ったパスでも開けるよう、stb_image にファイルを開かせず、ここで開く
        std::vector<stbi_uc> ReadFileBytes(const std::filesystem::path& path)
        {
            std::ifstream file(path, std::ios::binary);
            if (!file)
            {
                const std::string message = std::format("画像ファイルを開けない（{}）", ToUtf8(path.wstring()));
                Log::Error(message);
                throw std::runtime_error(message);
            }

            return std::vector<stbi_uc>(
                std::istreambuf_iterator<char>(file),
                std::istreambuf_iterator<char>());
        }
    }

    Texture::Texture(GraphicsDevice& device, DescriptorHeap& heap, const std::filesystem::path& path)
    {
        // ファイルを読み、stb_image で PNG などの圧縮を解いて、RGBA の画素の並びにする
        const std::vector<stbi_uc> fileBytes = ReadFileBytes(path);
        int width = 0;
        int height = 0;
        int channelsInFile = 0;
        const StbImagePixels pixels(stbi_load_from_memory(
            fileBytes.data(),
            static_cast<int>(fileBytes.size()),
            &width,
            &height,
            &channelsInFile,
            kChannelCount));
        if (!pixels)
        {
            const std::string message = std::format(
                "画像の読み込みに失敗（{}）: {}",
                ToUtf8(path.wstring()),
                stbi_failure_reason());
            Log::Error(message);
            throw std::runtime_error(message);
        }

        CreateResource(device.GetDevice(), static_cast<UINT>(width), static_cast<UINT>(height));
        Upload(device, pixels.get(), static_cast<UINT>(width), static_cast<UINT>(height));
        CreateShaderResourceView(device.GetDevice(), heap);

        Log::Info(std::format("テクスチャを読み込み（{}、{}x{}）", ToUtf8(path.filename().wstring()), width, height));
    }

    D3D12_GPU_DESCRIPTOR_HANDLE Texture::GetGpuHandle() const
    {
        return m_gpuHandle;
    }

    void Texture::CreateResource(ID3D12Device* device, UINT width, UINT height)
    {
        // GPU だけが読み書きできる速いメモリに、2D の画像として作る
        // 作った直後は、写し込まれる側の使い道にしておく
        const CD3DX12_HEAP_PROPERTIES heapProperties(D3D12_HEAP_TYPE_DEFAULT);
        const CD3DX12_RESOURCE_DESC desc = CD3DX12_RESOURCE_DESC::Tex2D(
            kTextureFormat,
            width,
            height,
            1,
            kMipLevels);
        ThrowIfFailed(
            device->CreateCommittedResource(
                &heapProperties,
                D3D12_HEAP_FLAG_NONE,
                &desc,
                D3D12_RESOURCE_STATE_COPY_DEST,
                nullptr,
                IID_PPV_ARGS(&m_resource)),
            "テクスチャの作成");
    }

    void Texture::Upload(GraphicsDevice& device, const unsigned char* pixels, UINT width, UINT height)
    {
        ID3D12Device* d3dDevice = device.GetDevice();

        // GPU 専用のメモリには CPU から直接書けないので、CPU から書けるアップロードヒープを途中に置く
        // 大きさは、GPU の並べ方の決まりに合わせてデバイスに求めてもらう
        const UINT64 uploadSize = GetRequiredIntermediateSize(m_resource.Get(), 0, 1);
        const CD3DX12_HEAP_PROPERTIES uploadHeapProperties(D3D12_HEAP_TYPE_UPLOAD);
        const CD3DX12_RESOURCE_DESC uploadDesc = CD3DX12_RESOURCE_DESC::Buffer(uploadSize);
        Microsoft::WRL::ComPtr<ID3D12Resource> uploadBuffer;
        ThrowIfFailed(
            d3dDevice->CreateCommittedResource(
                &uploadHeapProperties,
                D3D12_HEAP_FLAG_NONE,
                &uploadDesc,
                D3D12_RESOURCE_STATE_GENERIC_READ,
                nullptr,
                IID_PPV_ARGS(&uploadBuffer)),
            "テクスチャのアップロード用バッファの作成");

        // この1回だけ使う、命令を書く紙とペンを作る
        Microsoft::WRL::ComPtr<ID3D12CommandAllocator> allocator;
        ThrowIfFailed(
            d3dDevice->CreateCommandAllocator(D3D12_COMMAND_LIST_TYPE_DIRECT, IID_PPV_ARGS(&allocator)),
            "テクスチャ用のコマンドアロケータの作成");
        Microsoft::WRL::ComPtr<ID3D12GraphicsCommandList> commandList;
        ThrowIfFailed(
            d3dDevice->CreateCommandList(
                0,
                D3D12_COMMAND_LIST_TYPE_DIRECT,
                allocator.Get(),
                nullptr,
                IID_PPV_ARGS(&commandList)),
            "テクスチャ用のコマンドリストの作成");

        // 画素の並び方を伝え、アップロードヒープを通して GPU 専用のメモリへ写す命令を書く
        // 1行は 幅 × 4 バイト、画像全体は 1行 × 高さ
        D3D12_SUBRESOURCE_DATA subresource{};
        subresource.pData = pixels;
        subresource.RowPitch = static_cast<LONG_PTR>(width) * kChannelCount;
        subresource.SlicePitch = subresource.RowPitch * height;
        const UINT64 copiedSize = UpdateSubresources(
            commandList.Get(),
            m_resource.Get(),
            uploadBuffer.Get(),
            0,
            0,
            1,
            &subresource);
        if (copiedSize == 0)
        {
            Log::Error("テクスチャを写す命令の作成に失敗");
            throw std::runtime_error("UpdateSubresources failed");
        }

        // 写し終えたら、ピクセルシェーダーが読む使い道に切り替える
        const CD3DX12_RESOURCE_BARRIER barrier = CD3DX12_RESOURCE_BARRIER::Transition(
            m_resource.Get(),
            D3D12_RESOURCE_STATE_COPY_DEST,
            D3D12_RESOURCE_STATE_PIXEL_SHADER_RESOURCE);
        commandList->ResourceBarrier(1, &barrier);

        // 命令を締めて GPU に渡し、写し終わるまで待つ
        // 待たないと、GPU が写している途中で、この関数の終わりにアップロードヒープが片付けられてしまう
        ThrowIfFailed(
            commandList->Close(),
            "テクスチャ用のコマンドリストを閉じる");
        ID3D12CommandList* const commandLists = commandList.Get();
        device.GetCommandQueue()->ExecuteCommandLists(1, &commandLists);
        device.WaitForGpu();
    }

    void Texture::CreateShaderResourceView(ID3D12Device* device, DescriptorHeap& heap)
    {
        // 棚のマスを1つ借りて、「この画像を 2D の画像として読む」という札を書く
        const UINT index = heap.Allocate();

        D3D12_SHADER_RESOURCE_VIEW_DESC desc{};
        desc.Format = kTextureFormat;
        desc.ViewDimension = D3D12_SRV_DIMENSION_TEXTURE2D;
        desc.Shader4ComponentMapping = D3D12_DEFAULT_SHADER_4_COMPONENT_MAPPING;
        desc.Texture2D.MipLevels = kMipLevels;
        device->CreateShaderResourceView(m_resource.Get(), &desc, heap.GetCpuHandle(index));

        // 描くときは、GPU での住所でこの札を指す
        m_gpuHandle = heap.GetGpuHandle(index);
    }
}
