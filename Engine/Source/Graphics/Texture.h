#pragma once

#include <directx/d3d12.h>
#include <wrl/client.h>

#include <filesystem>

namespace Shakunage
{
    class DescriptorHeap;
    class GraphicsDevice;

    // 画像ファイルを読み込んで GPU 専用のメモリに置き、シェーダーが読めるようにするクラス
    // 画像は変わらないので、作るときに1回だけ GPU へ運ぶ
    class Texture
    {
    public:
        // path の画像を読み込んで GPU へ運び、heap の空いたマスに SRV を書く
        // 運び終わるまで GPU を待つので、起動時など止まってもよい所で作る
        Texture(GraphicsDevice& device, DescriptorHeap& heap, const std::filesystem::path& path);

        Texture(const Texture&) = delete;
        Texture& operator=(const Texture&) = delete;

        // シェーダーに渡すときに使う、SRV の GPU での住所を返す
        D3D12_GPU_DESCRIPTOR_HANDLE GetGpuHandle() const;

    private:
        // width × height の画像を入れる、GPU 専用のメモリを作る
        void CreateResource(ID3D12Device* device, UINT width, UINT height);
        // 画素を、アップロードヒープを通して GPU 専用のメモリへ写し、写し終わるまで GPU を待つ
        void Upload(GraphicsDevice& device, const unsigned char* pixels, UINT width, UINT height);
        // heap の空いたマスに、このテクスチャの SRV を書く
        void CreateShaderResourceView(ID3D12Device* device, DescriptorHeap& heap);

        // 画像を置いた GPU 専用のメモリと、その SRV の GPU での住所
        Microsoft::WRL::ComPtr<ID3D12Resource> m_resource;
        D3D12_GPU_DESCRIPTOR_HANDLE m_gpuHandle{};
    };
}
