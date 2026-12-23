#pragma once

#include <directx/d3d12.h>
#include <directx/d3d12shader.h>
#include <wrl/client.h>

#include <dxcapi.h>

#include <filesystem>
#include <string>

namespace Shakunage
{
    // コンパイルした結果。GPU が読めるシェーダーの中身と、中身を調べるための窓口
    struct CompiledShader
    {
        // PSO を作るときに渡す、コンパイル済みのシェーダーの中身
        Microsoft::WRL::ComPtr<IDxcBlob> m_bytecode;

        // cbuffer の中にどんな値があるかなどを、コンパイラに尋ねる窓口
        Microsoft::WRL::ComPtr<ID3D12ShaderReflection> m_reflection;
    };

    // DXC を使って HLSL をコンパイルするクラス
    // DXC の準備は一度だけでよいので、Renderer が1つ持ち、シェーダーを作るたびに貸す
    class ShaderCompiler
    {
    public:
        ShaderCompiler();

        ShaderCompiler(const ShaderCompiler&) = delete;
        ShaderCompiler& operator=(const ShaderCompiler&) = delete;

        // path の HLSL を、entryPoint の関数から始まる target の種類のシェーダーとしてコンパイルする
        // target は頂点シェーダーなら L"vs_6_0"、ピクセルシェーダーなら L"ps_6_0"
        // 失敗したときは、HLSL の何行目が悪いかを Console に出して例外を投げる
        CompiledShader Compile(
            const std::filesystem::path& path,
            const std::wstring& entryPoint,
            const std::wstring& target) const;

    private:
        // ファイルの読み込みと、調べる窓口づくりを受け持つ道具
        Microsoft::WRL::ComPtr<IDxcUtils> m_utils;
        // コンパイラ本体
        Microsoft::WRL::ComPtr<IDxcCompiler3> m_compiler;
        // HLSL の #include を、ファイルから読んで解決する係
        Microsoft::WRL::ComPtr<IDxcIncludeHandler> m_includeHandler;
    };
}
