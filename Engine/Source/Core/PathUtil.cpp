#include "Core/PathUtil.h"
#include "Core/Log.h"

// Windows.h から使わない部分を省き、min と max が標準ライブラリとぶつかるのを防ぐ
#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <Windows.h>

#include <stdexcept>
#include <string>

namespace Shakunage
{
    namespace
    {
        // Windows が扱えるパスの長さの上限
        constexpr DWORD kMaxPathLength = 32768;

        // exe の横に置く、シェーダーのフォルダの名前
        constexpr const wchar_t* kShaderFolderName = L"Shaders";

        // exe の横に置く、アセットのフォルダの名前
        constexpr const wchar_t* kAssetFolderName = L"Assets";

#ifdef _DEBUG
        // シェーダーの元のファイルがある、リポジトリの中のエンジンのフォルダの名前
        constexpr const wchar_t* kEngineFolderName = L"Engine";
#endif
    }

    std::filesystem::path GetExecutableDirectory()
    {
        // exe 自身の場所を聞く
        std::wstring buffer(kMaxPathLength, L'\0');
        const DWORD length = GetModuleFileNameW(nullptr, buffer.data(), kMaxPathLength);
        if (length == 0)
        {
            Log::Error("exe の場所の取得に失敗");
            throw std::runtime_error("GetModuleFileNameW failed");
        }

        // 余った分を切り、ファイル名を除いたフォルダの部分を返す
        buffer.resize(length);
        return std::filesystem::path(buffer).parent_path();
    }

    std::filesystem::path GetShaderDirectory()
    {
#ifdef _DEBUG
        // Debug ビルドでは、保存した瞬間に読み込み直せるよう、写しではなく元の Engine/Shaders を使う
        // exe はリポジトリの bin/Debug に置かれるので、2つ上がリポジトリの一番上になる
        const std::filesystem::path repositoryDirectory = GetExecutableDirectory().parent_path().parent_path();
        const std::filesystem::path sourceDirectory = repositoryDirectory / kEngineFolderName / kShaderFolderName;
        if (std::filesystem::is_directory(sourceDirectory))
        {
            return sourceDirectory;
        }
#endif

        // Release ビルドや、元のフォルダが見つからないときは、exe の横の写しを使う
        return GetExecutableDirectory() / kShaderFolderName;
    }

    std::filesystem::path GetAssetDirectory()
    {
        return GetExecutableDirectory() / kAssetFolderName;
    }
}
