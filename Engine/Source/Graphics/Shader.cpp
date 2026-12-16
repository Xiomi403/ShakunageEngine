#include "Graphics/Shader.h"
#include "Core/Log.h"
#include "Core/StringUtil.h"
#include "Graphics/DxHelper.h"

#include <d3dcompiler.h>

#include <format>
#include <string>

#pragma comment(lib, "d3dcompiler.lib")

namespace Shakunage
{
    namespace
    {
        // 書き方の古い HLSL を許さず、間違いに気付きやすくする
        // Debug ビルドでは、GPU のデバッグツールで HLSL の行を追えるように最適化を切る
#ifdef _DEBUG
        constexpr UINT kCompileFlags = D3DCOMPILE_ENABLE_STRICTNESS
            | D3DCOMPILE_DEBUG
            | D3DCOMPILE_SKIP_OPTIMIZATION;
#else
        constexpr UINT kCompileFlags = D3DCOMPILE_ENABLE_STRICTNESS;
#endif
    }

    Shader::Shader(const std::filesystem::path& path, const std::string& entryPoint, const std::string& target)
    {
        const std::string fileName = ToUtf8(path.filename().wstring());

        // HLSL を読んでコンパイルする。書き間違いがあれば、errors に何行目が悪いかが入る
        Microsoft::WRL::ComPtr<ID3DBlob> errors;
        const HRESULT hr = D3DCompileFromFile(
            path.c_str(),
            nullptr,
            D3D_COMPILE_STANDARD_FILE_INCLUDE,
            entryPoint.c_str(),
            target.c_str(),
            kCompileFlags,
            0,
            &m_bytecode,
            &errors);

        // コンパイラからの知らせは、失敗したときはエラー、成功して警告だけのときは警告として Console に出す
        if (errors)
        {
            const std::string message = static_cast<const char*>(errors->GetBufferPointer());
            if (FAILED(hr))
            {
                Log::Error(message);
            }
            else
            {
                Log::Warning(message);
            }
        }

        ThrowIfFailed(hr, std::format("シェーダーのコンパイル（{}・{}）", fileName, entryPoint));

        Log::Info(std::format("シェーダーをコンパイル（{}・{}）", fileName, entryPoint));
    }

    D3D12_SHADER_BYTECODE Shader::GetBytecode() const
    {
        return { m_bytecode->GetBufferPointer(), m_bytecode->GetBufferSize() };
    }
}
