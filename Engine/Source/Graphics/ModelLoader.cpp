#include "Graphics/ModelLoader.h"
#include "Core/Log.h"
#include "Core/StringUtil.h"
#include "Graphics/FbxLoader.h"
#include "Graphics/GltfLoader.h"
#include "Graphics/ModelFile.h"

#include <cstddef>
#include <cwctype>
#include <format>
#include <string>

namespace Shakunage::ModelLoader
{
    namespace
    {
        // 読めるファイルの拡張子。小文字に揃えてから比べる
        constexpr const wchar_t* kGlbExtension = L".glb";
        constexpr const wchar_t* kFbxExtension = L".fbx";

        // 三角形1つに使うインデックスの数
        constexpr std::size_t kTriangleIndexCount = 3;

        // path の拡張子を、小文字に揃えて返す。.FBX のような大文字のファイルも読めるようにする
        std::wstring GetLowerExtension(const std::filesystem::path& path)
        {
            std::wstring extension = path.extension().wstring();
            for (wchar_t& character : extension)
            {
                character = static_cast<wchar_t>(std::towlower(character));
            }
            return extension;
        }
    }

    MeshData Load(const std::filesystem::path& path)
    {
        const std::wstring extension = GetLowerExtension(path);

        // 拡張子を見て、担当の Loader に読ませる
        MeshData meshData;
        if (extension == kGlbExtension)
        {
            meshData = GltfLoader::Load(path);
        }
        else if (extension == kFbxExtension)
        {
            meshData = FbxLoader::Load(path);
        }
        else
        {
            ModelFile::ThrowLoadError(path, "読めるのは .glb と .fbx だけ");
        }

        Log::Info(std::format(
            "モデルを読み込み（{}、頂点 {} 個、三角形 {} 個）",
            ToUtf8(path.filename().wstring()),
            meshData.m_vertices.size(),
            meshData.m_indices.size() / kTriangleIndexCount));
        return meshData;
    }
}
