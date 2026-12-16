#pragma once

#include <directx/d3d12.h>
#include <wrl/client.h>

#include <filesystem>
#include <string>

namespace Shakunage
{
    // HLSL のファイルを読んでコンパイルし、GPU が読める形のシェーダーを持つクラス
    // コンパイルに失敗したときは、HLSL の何行目が悪いかを Console に出す
    class Shader
    {
    public:
        // path の HLSL を、entryPoint の関数から始まる target の種類のシェーダーとしてコンパイルする
        // target は頂点シェーダーなら "vs_5_1"、ピクセルシェーダーなら "ps_5_1"
        Shader(const std::filesystem::path& path, const std::string& entryPoint, const std::string& target);

        Shader(const Shader&) = delete;
        Shader& operator=(const Shader&) = delete;

        // PSO を作るときに渡す、コンパイル済みのシェーダーの中身を返す
        D3D12_SHADER_BYTECODE GetBytecode() const;

    private:
        // コンパイル済みのシェーダーの中身
        Microsoft::WRL::ComPtr<ID3DBlob> m_bytecode;
    };
}
