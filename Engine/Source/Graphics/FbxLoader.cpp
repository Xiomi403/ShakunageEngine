#include "Graphics/FbxLoader.h"
#include "Graphics/ModelFile.h"

#include <DirectXMath.h>

// 外のライブラリのヘッダが出す警告は、エンジンの警告0件の対象にしない
#pragma warning(push, 0)
#include <ufbx.h>
#pragma warning(pop)

#include <cstddef>
#include <cstdint>
#include <memory>
#include <vector>

namespace Shakunage::FbxLoader
{
    namespace
    {
        // 三角形1つに使うインデックスの数
        constexpr std::size_t kTriangleIndexCount = 3;
        // エンジンの中の長さの単位。1 を 1 メートルとして扱う
        constexpr ufbx_real kUnitMeters = 1.0;

        // ufbx が作ったデータを、片付けるときに ufbx へ返す決まり
        // unique_ptr に持たせると、途中で例外が出ても必ず返される
        struct UfbxDeleter
        {
            void operator()(ufbx_scene* scene) const
            {
                ufbx_free_scene(scene);
            }
        };
        using UfbxScene = std::unique_ptr<ufbx_scene, UfbxDeleter>;

        // ufbx の3つ組の数を、エンジンの型に直す
        DirectX::XMFLOAT3 ToFloat3(const ufbx_vec3& value)
        {
            return {
                static_cast<float>(value.x),
                static_cast<float>(value.y),
                static_cast<float>(value.z)
            };
        }

        // メッシュの index 番の角から、頂点を1つ作る
        // FBX は位置・法線・画像の位置を別々の表に持つので、角の番号で1つずつ引いてまとめる
        Vertex CreateVertex(
            const ufbx_mesh& mesh,
            const ufbx_matrix& geometryToWorld,
            const ufbx_matrix& normalToWorld,
            std::size_t index)
        {
            Vertex vertex;
            vertex.m_position = ToFloat3(ufbx_transform_position(
                &geometryToWorld,
                ufbx_get_vertex_vec3(&mesh.vertex_position, index)));

            if (mesh.vertex_normal.exists)
            {
                vertex.m_normal = ToFloat3(ufbx_vec3_normalize(ufbx_transform_direction(
                    &normalToWorld,
                    ufbx_get_vertex_vec3(&mesh.vertex_normal, index))));
            }

            // FBX は画像の左下が (0, 0) なので、上下を逆にして左上を (0, 0) に合わせる
            if (mesh.vertex_uv.exists)
            {
                const ufbx_vec2 uv = ufbx_get_vertex_vec2(&mesh.vertex_uv, index);
                vertex.m_uv = { static_cast<float>(uv.x), 1.0f - static_cast<float>(uv.y) };
            }
            return vertex;
        }

        // 部品1つ分の頂点とインデックスを、meshData の後ろに足す
        void AppendNode(const std::filesystem::path& path, const ufbx_node& node, MeshData& meshData)
        {
            const ufbx_mesh& mesh = *node.mesh;
            const ufbx_matrix normalToWorld = ufbx_matrix_for_normals(&node.geometry_to_world);

            // FBX の面は四角形や五角形のこともあるので、三角形に分けながら頂点を並べる
            std::vector<Vertex> vertices;
            std::vector<std::uint32_t> triangleIndices(mesh.max_face_triangles * kTriangleIndexCount);
            for (const ufbx_face& face : mesh.faces)
            {
                const std::uint32_t triangleCount = ufbx_triangulate_face(
                    triangleIndices.data(),
                    triangleIndices.size(),
                    &mesh,
                    face);
                for (std::size_t i = 0; i < triangleCount * kTriangleIndexCount; ++i)
                {
                    vertices.push_back(CreateVertex(mesh, node.geometry_to_world, normalToWorld, triangleIndices[i]));
                }
            }
            if (vertices.empty())
            {
                return;
            }

            // 位置も法線も画像の位置も同じ頂点を1つにまとめ、使う順番をインデックスにする
            std::vector<std::uint32_t> indices(vertices.size());
            const ufbx_vertex_stream stream = { vertices.data(), vertices.size(), sizeof(Vertex) };
            ufbx_error error{};
            const std::size_t vertexCount = ufbx_generate_indices(
                &stream,
                1,
                indices.data(),
                indices.size(),
                nullptr,
                &error);
            if (error.type != UFBX_ERROR_NONE)
            {
                ModelFile::ThrowLoadError(path, "同じ頂点をまとめられない");
            }
            vertices.resize(vertexCount);

            // インデックスは部品ごとに 0 から始まるので、もう入っている頂点の数だけずらす
            const std::uint32_t firstVertex = static_cast<std::uint32_t>(meshData.m_vertices.size());
            meshData.m_vertices.insert(meshData.m_vertices.end(), vertices.begin(), vertices.end());
            for (const std::uint32_t index : indices)
            {
                meshData.m_indices.push_back(firstVertex + index);
            }
        }
    }

    MeshData Load(const std::filesystem::path& path)
    {
        const std::vector<char> fileBytes = ModelFile::ReadBytes(path);

        // FBX は、書き出したソフトによって上の向きや長さの単位が違う
        // ufbx に、x が右・y が上・z が奥で、1 が 1 メートルの形へ揃えてもらう
        ufbx_load_opts options{};
        options.target_axes = ufbx_axes_left_handed_y_up;
        options.target_unit_meters = kUnitMeters;
        options.handedness_conversion_axis = UFBX_MIRROR_AXIS_Z;
        // 法線の無いファイルでは、面の向きから作ってもらう
        options.generate_missing_normals = true;

        ufbx_error error{};
        const UfbxScene scene(ufbx_load_memory(fileBytes.data(), fileBytes.size(), &options, &error));
        if (!scene)
        {
            ModelFile::ThrowLoadError(path, error.description.data);
        }

        // メッシュの付いた部品を順に見て、全部を1つの MeshData にまとめる
        MeshData meshData;
        for (const ufbx_node* node : scene->nodes)
        {
            if (node->mesh != nullptr)
            {
                AppendNode(path, *node, meshData);
            }
        }
        if (meshData.m_indices.empty())
        {
            ModelFile::ThrowLoadError(path, "描ける三角形が無い");
        }
        return meshData;
    }
}
