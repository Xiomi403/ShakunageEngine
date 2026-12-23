#include "Graphics/ShaderCompiler.h"
#include "Core/Log.h"
#include "Core/StringUtil.h"
#include "Graphics/DxHelper.h"

#include <format>
#include <string>
#include <vector>

#pragma comment(lib, "dxcompiler.lib")

namespace Shakunage
{
    namespace
    {
        // 書き方の古い HLSL を許さず、間違いに気付きやすくする
        constexpr const wchar_t* kStrictArgument = L"-Ges";

        // 行列を、DirectXMath と同じ行ごとの並びで読ませる
        // これがないと HLSL は列ごとに読むので、C++ で毎回 XMMatrixTranspose で入れ替えることになる
        constexpr const wchar_t* kRowMajorArgument = L"-Zpr";

        // #include で探すフォルダを指定する
        constexpr const wchar_t* kIncludeDirectoryArgument = L"-I";
        // 始まる関数と、シェーダーの種類を指定する
        constexpr const wchar_t* kEntryPointArgument = L"-E";
        constexpr const wchar_t* kTargetArgument = L"-T";

#ifdef _DEBUG
        // Debug ビルドでは、GPU のデバッグツールで HLSL の行を追えるよう、
        // デバッグ用の情報をシェーダーの中に入れ、最適化を切る
        constexpr const wchar_t* kDebugInfoArgument = L"-Zi";
        constexpr const wchar_t* kEmbedDebugArgument = L"-Qembed_debug";
        constexpr const wchar_t* kSkipOptimizationArgument = L"-Od";
#endif
    }

    ShaderCompiler::ShaderCompiler()
    {
        ThrowIfFailed(
            DxcCreateInstance(CLSID_DxcUtils, IID_PPV_ARGS(&m_utils)),
            "DXC の道具の作成");
        ThrowIfFailed(
            DxcCreateInstance(CLSID_DxcCompiler, IID_PPV_ARGS(&m_compiler)),
            "DXC のコンパイラの作成");
        ThrowIfFailed(
            m_utils->CreateDefaultIncludeHandler(&m_includeHandler),
            "DXC の #include の係の作成");

        Log::Info("シェーダーコンパイラ（DXC）を作成");
    }

    CompiledShader ShaderCompiler::Compile(
        const std::filesystem::path& path,
        const std::wstring& entryPoint,
        const std::wstring& target) const
    {
        const std::string fileName = ToUtf8(path.filename().wstring());

        // HLSL のファイルを読む。HLSL は UTF-8 で書いているので、そう伝える
        Microsoft::WRL::ComPtr<IDxcBlobEncoding> source;
        ThrowIfFailed(
            m_utils->LoadFile(path.c_str(), nullptr, &source),
            std::format("シェーダーのファイルを読む（{}）", fileName));
        const DxcBuffer sourceBuffer{
            .Ptr = source->GetBufferPointer(),
            .Size = source->GetBufferSize(),
            .Encoding = DXC_CP_UTF8,
        };

        // コンパイラへの指示を並べる
        // 先頭のファイル名は、エラーの知らせに「どのファイルの何行目か」を出すために使われる
        const std::wstring pathText = path.wstring();
        const std::wstring includeDirectory = path.parent_path().wstring();
        std::vector<LPCWSTR> arguments = {
            pathText.c_str(),
            kEntryPointArgument, entryPoint.c_str(),
            kTargetArgument, target.c_str(),
            kIncludeDirectoryArgument, includeDirectory.c_str(),
            kStrictArgument,
            kRowMajorArgument,
        };
#ifdef _DEBUG
        arguments.push_back(kDebugInfoArgument);
        arguments.push_back(kEmbedDebugArgument);
        arguments.push_back(kSkipOptimizationArgument);
#endif

        // コンパイルする。HLSL の書き間違いがあっても、ここは成功して結果の中に失敗が入る
        Microsoft::WRL::ComPtr<IDxcResult> result;
        ThrowIfFailed(
            m_compiler->Compile(
                &sourceBuffer,
                arguments.data(),
                static_cast<UINT32>(arguments.size()),
                m_includeHandler.Get(),
                IID_PPV_ARGS(&result)),
            std::format("シェーダーのコンパイルの呼び出し（{}）", fileName));

        HRESULT status = S_OK;
        ThrowIfFailed(
            result->GetStatus(&status),
            "シェーダーのコンパイル結果の取得");

        // コンパイラからの知らせは、失敗したときはエラー、成功して警告だけのときは警告として Console に出す
        Microsoft::WRL::ComPtr<IDxcBlobUtf8> errors;
        result->GetOutput(DXC_OUT_ERRORS, IID_PPV_ARGS(&errors), nullptr);
        if (errors && errors->GetStringLength() > 0)
        {
            const std::string message = errors->GetStringPointer();
            if (FAILED(status))
            {
                Log::Error(message);
            }
            else
            {
                Log::Warning(message);
            }
        }

        const std::string entryPointText = ToUtf8(entryPoint);
        ThrowIfFailed(status, std::format("シェーダーのコンパイル（{}・{}）", fileName, entryPointText));

        // GPU が読める中身を取り出す
        CompiledShader compiled;
        ThrowIfFailed(
            result->GetOutput(DXC_OUT_OBJECT, IID_PPV_ARGS(&compiled.m_bytecode), nullptr),
            "コンパイル済みのシェーダーの取得");

        // 中身を調べるためのデータを取り出し、尋ねる窓口を作る
        Microsoft::WRL::ComPtr<IDxcBlob> reflectionData;
        ThrowIfFailed(
            result->GetOutput(DXC_OUT_REFLECTION, IID_PPV_ARGS(&reflectionData), nullptr),
            "シェーダーを調べるデータの取得");
        const DxcBuffer reflectionBuffer{
            .Ptr = reflectionData->GetBufferPointer(),
            .Size = reflectionData->GetBufferSize(),
            .Encoding = 0,
        };
        ThrowIfFailed(
            m_utils->CreateReflection(&reflectionBuffer, IID_PPV_ARGS(&compiled.m_reflection)),
            "シェーダーを調べる窓口の作成");

        Log::Info(std::format("シェーダーをコンパイル（{}・{}）", fileName, entryPointText));

        return compiled;
    }
}
