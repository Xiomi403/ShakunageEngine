#include "Graphics/Shader.h"
#include "Core/Log.h"
#include "Graphics/ShaderCompiler.h"

#include <format>
#include <string>

namespace Shakunage
{
    namespace
    {
        // マテリアルの値を入れる cbuffer の名前。HLSL ではこの名前で書く
        constexpr const char* kMaterialConstantsName = "MaterialConstants";

        // float を何個並べた物かから、マテリアルの値の型を決める
        // 並べられるのは 1〜4 個なので、それ以外は扱えない型として false を返す
        bool ToMaterialPropertyType(UINT floatCount, MaterialPropertyType& type)
        {
            switch (floatCount)
            {
            case 1:
                type = MaterialPropertyType::Float;
                return true;
            case 2:
                type = MaterialPropertyType::Float2;
                return true;
            case 3:
                type = MaterialPropertyType::Float3;
                return true;
            case 4:
                type = MaterialPropertyType::Float4;
                return true;
            default:
                return false;
            }
        }
    }

    Shader::Shader(
        const ShaderCompiler& compiler,
        const std::filesystem::path& path,
        const std::wstring& entryPoint,
        const std::wstring& target)
    {
        CompiledShader compiled = compiler.Compile(path, entryPoint, target);
        m_bytecode = compiled.m_bytecode;

        ReadMaterialLayout(compiled.m_reflection.Get());
    }

    D3D12_SHADER_BYTECODE Shader::GetBytecode() const
    {
        return { m_bytecode->GetBufferPointer(), m_bytecode->GetBufferSize() };
    }

    const MaterialLayout& Shader::GetMaterialLayout() const
    {
        return m_materialLayout;
    }

    void Shader::ReadMaterialLayout(ID3D12ShaderReflection* reflection)
    {
        // 名前で cbuffer を探す。見つからないときは、尋ねても失敗が返ってくる
        ID3D12ShaderReflectionConstantBuffer* buffer = reflection->GetConstantBufferByName(kMaterialConstantsName);
        D3D12_SHADER_BUFFER_DESC bufferDesc{};
        if (FAILED(buffer->GetDesc(&bufferDesc)))
        {
            return;
        }

        m_materialLayout.m_size = bufferDesc.Size;

        // cbuffer の中の値を1つずつ尋ねる
        for (UINT i = 0; i < bufferDesc.Variables; ++i)
        {
            ID3D12ShaderReflectionVariable* variable = buffer->GetVariableByIndex(i);
            D3D12_SHADER_VARIABLE_DESC variableDesc{};
            D3D12_SHADER_TYPE_DESC typeDesc{};
            if (FAILED(variable->GetDesc(&variableDesc)) || FAILED(variable->GetType()->GetDesc(&typeDesc)))
            {
                continue;
            }

            // 今扱えるのは、float を1〜4個並べた物だけ。行列・int・配列などは知らせて飛ばす
            const bool isFloat = typeDesc.Type == D3D_SVT_FLOAT;
            const bool isScalarOrVector = typeDesc.Class == D3D_SVC_SCALAR || typeDesc.Class == D3D_SVC_VECTOR;
            const bool isArray = typeDesc.Elements > 0;
            MaterialPropertyType type = MaterialPropertyType::Float;
            if (!isFloat || !isScalarOrVector || isArray || !ToMaterialPropertyType(typeDesc.Columns, type))
            {
                Log::Warning(std::format("マテリアルの値 {} は扱えない型なので、パネルに並べない", variableDesc.Name));
                continue;
            }

            m_materialLayout.m_properties.push_back({
                .m_name = variableDesc.Name,
                .m_type = type,
                .m_offset = variableDesc.StartOffset,
            });
        }
    }
}
