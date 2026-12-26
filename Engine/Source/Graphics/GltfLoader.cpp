#include "Graphics/GltfLoader.h"
#include "Core/Log.h"
#include "Graphics/ModelFile.h"

#include <DirectXMath.h>

// 外のライブラリのヘッダが出す警告は、エンジンの警告0件の対象にしない
#pragma warning(push, 0)
#include <cgltf.h>
#pragma warning(pop)

#include <cstddef>
#include <cstdint>
#include <memory>
#include <vector>

namespace Shakunage::GltfLoader
{
    namespace
    {
        // 位置と法線は1つにつき数が3つ、画像の位置は2つ
        constexpr cgltf_size kPositionFloatCount = 3;
        constexpr cgltf_size kNormalFloatCount = 3;
        constexpr cgltf_size kUvFloatCount = 2;
        // 三角形1つに使うインデックスの数
        constexpr std::size_t kTriangleIndexCount = 3;

        // cgltf が作ったデータを、片付けるときに cgltf へ返す決まり
        // unique_ptr に持たせると、途中で例外が出ても必ず返される
        struct CgltfDeleter
        {
            void operator()(cgltf_data* data) const
            {
                cgltf_free(data);
            }
        };
        using CgltfData = std::unique_ptr<cgltf_data, CgltfDeleter>;

        // accessor が指す数字の並びを、float の並びにして返す。accessor が無いときは空を返す
        // ファイルの中の数の型や並び方はまちまちだが、cgltf が float に揃えてくれる
        std::vector<float> ReadFloats(const cgltf_accessor* accessor, cgltf_size floatCount)
        {
            if (accessor == nullptr || cgltf_num_components(accessor->type) != floatCount)
            {
                return {};
            }

            std::vector<float> values(accessor->count * floatCount);
            const cgltf_size readCount = cgltf_accessor_unpack_floats(accessor, values.data(), values.size());
            if (readCount != values.size())
            {
                return {};
            }
            return values;
        }

        // 部品1つ分の頂点とインデックスを、meshData の後ろに足す
        // world は、ファイルの中で決められた部品の位置・回転・大きさの行列
        void AppendPrimitive(const cgltf_primitive& primitive, DirectX::FXMMATRIX world, MeshData& meshData)
        {
            const std::vector<float> positions = ReadFloats(
                cgltf_find_accessor(&primitive, cgltf_attribute_type_position, 0),
                kPositionFloatCount);
            const std::vector<float> normals = ReadFloats(
                cgltf_find_accessor(&primitive, cgltf_attribute_type_normal, 0),
                kNormalFloatCount);
            const std::vector<float> uvs = ReadFloats(
                cgltf_find_accessor(&primitive, cgltf_attribute_type_texcoord, 0),
                kUvFloatCount);
            if (primitive.type != cgltf_primitive_type_triangles || positions.empty())
            {
                Log::Warning("三角形でない部品か、位置の無い部品を飛ばした");
                return;
            }
            if (normals.empty())
            {
                Log::Warning("法線の無い部品がある。光の当たり方が正しくならない");
            }

            // glTF は z が手前、エンジンは z が奥なので、部品の行列の後に z の向きを逆にする
            const DirectX::XMMATRIX toEngine = world * DirectX::XMMatrixScaling(1.0f, 1.0f, -1.0f);
            // 法線は、行列の逆の転置を掛けると、軸ごとに大きさが違っても面に垂直なまま保てる
            const DirectX::XMMATRIX normalToEngine = DirectX::XMMatrixTranspose(
                DirectX::XMMatrixInverse(nullptr, toEngine));

            // インデックスは部品ごとに 0 から始まるので、もう入っている頂点の数だけずらす
            const std::uint32_t firstVertex = static_cast<std::uint32_t>(meshData.m_vertices.size());
            const std::size_t vertexCount = positions.size() / kPositionFloatCount;
            for (std::size_t i = 0; i < vertexCount; ++i)
            {
                Vertex vertex;

                const DirectX::XMFLOAT3 position(&positions[i * kPositionFloatCount]);
                DirectX::XMStoreFloat3(
                    &vertex.m_position,
                    DirectX::XMVector3TransformCoord(DirectX::XMLoadFloat3(&position), toEngine));

                if (!normals.empty())
                {
                    const DirectX::XMFLOAT3 normal(&normals[i * kNormalFloatCount]);
                    DirectX::XMStoreFloat3(
                        &vertex.m_normal,
                        DirectX::XMVector3Normalize(
                            DirectX::XMVector3TransformNormal(DirectX::XMLoadFloat3(&normal), normalToEngine)));
                }

                // glTF も DX12 と同じく画像の左上が (0, 0) なので、上下を逆にせずそのまま使える
                if (!uvs.empty())
                {
                    vertex.m_uv = DirectX::XMFLOAT2(&uvs[i * kUvFloatCount]);
                }

                meshData.m_vertices.push_back(vertex);
            }

            // インデックスの無い部品は、頂点を並んでいる順に使う
            const std::size_t indexCount = primitive.indices != nullptr ? primitive.indices->count : vertexCount;
            const auto getIndex = [&primitive, firstVertex](std::size_t i)
            {
                const std::size_t index = primitive.indices != nullptr
                    ? cgltf_accessor_read_index(primitive.indices, i)
                    : i;
                return firstVertex + static_cast<std::uint32_t>(index);
            };

            // z を逆にすると三角形の回り方も逆になるので、2つ目と3つ目を入れ替えて、立方体と同じ時計回りにする
            for (std::size_t i = 0; i + kTriangleIndexCount <= indexCount; i += kTriangleIndexCount)
            {
                meshData.m_indices.push_back(getIndex(i));
                meshData.m_indices.push_back(getIndex(i + 2));
                meshData.m_indices.push_back(getIndex(i + 1));
            }
        }
    }

    MeshData Load(const std::filesystem::path& path)
    {
        // ファイルを読み、cgltf に中身を調べてもらう
        const std::vector<char> fileBytes = ModelFile::ReadBytes(path);
        const cgltf_options options{};
        cgltf_data* parsedData = nullptr;
        if (cgltf_parse(&options, fileBytes.data(), fileBytes.size(), &parsedData) != cgltf_result_success)
        {
            ModelFile::ThrowLoadError(path, "glTF の形式として読めない");
        }
        const CgltfData data(parsedData);

        // 頂点などの数字の並びを使えるようにし、範囲の外を指していないかも確かめる
        // 数字の並びが別のファイルに分かれている .gltf は扱わず、1つにまとまった .glb だけを読む
        if (cgltf_load_buffers(&options, data.get(), nullptr) != cgltf_result_success)
        {
            ModelFile::ThrowLoadError(path, "頂点のデータを読めない。.glb で書き出したファイルを使うこと");
        }
        if (cgltf_validate(data.get()) != cgltf_result_success)
        {
            ModelFile::ThrowLoadError(path, "ファイルの中身が壊れている");
        }

        // メッシュの付いた部品を順に見て、全部を1つの MeshData にまとめる
        MeshData meshData;
        for (cgltf_size nodeIndex = 0; nodeIndex < data->nodes_count; ++nodeIndex)
        {
            const cgltf_node& node = data->nodes[nodeIndex];
            if (node.mesh == nullptr)
            {
                continue;
            }

            // glTF の行列の並びは、行ごとに読む DirectXMath の並びとそのまま合う
            DirectX::XMFLOAT4X4 world;
            cgltf_node_transform_world(&node, &world.m[0][0]);
            for (cgltf_size i = 0; i < node.mesh->primitives_count; ++i)
            {
                AppendPrimitive(node.mesh->primitives[i], DirectX::XMLoadFloat4x4(&world), meshData);
            }
        }
        if (meshData.m_indices.empty())
        {
            ModelFile::ThrowLoadError(path, "描ける三角形が無い");
        }

        return meshData;
    }
}
