#pragma once

#include "Graphics/MaterialLayout.h"

#include <directx/d3d12.h>
#include <directx/d3d12shader.h>
#include <wrl/client.h>

#include <dxcapi.h>

#include <filesystem>
#include <string>

namespace Shakunage
{
    class ShaderCompiler;

    // HLSL のファイルを読んでコンパイルし、GPU が読める形のシェーダーを持つクラス
    // コンパイルしたときに、cbuffer MaterialConstants の中身の一覧も調べて覚えておく
    class Shader
    {
    public:
        // compiler を借りて、path の HLSL を entryPoint の関数から始まる target の種類のシェーダーとしてコンパイルする
        // 失敗したときは、HLSL の何行目が悪いかを Console に出して例外を投げる
        Shader(
            const ShaderCompiler& compiler,
            const std::filesystem::path& path,
            const std::wstring& entryPoint,
            const std::wstring& target);

        Shader(const Shader&) = delete;
        Shader& operator=(const Shader&) = delete;

        // PSO を作るときに渡す、コンパイル済みのシェーダーの中身を返す
        D3D12_SHADER_BYTECODE GetBytecode() const;

        // cbuffer MaterialConstants の中身の一覧を返す。このシェーダーに無ければ空の一覧を返す
        const MaterialLayout& GetMaterialLayout() const;

    private:
        // reflection に尋ねて、cbuffer MaterialConstants の中の値の名前・型・何バイト目かを m_materialLayout に入れる
        void ReadMaterialLayout(ID3D12ShaderReflection* reflection);

        // コンパイル済みのシェーダーの中身
        Microsoft::WRL::ComPtr<IDxcBlob> m_bytecode;

        // cbuffer MaterialConstants の中身の一覧
        MaterialLayout m_materialLayout;
    };
}
