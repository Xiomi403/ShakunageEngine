// 頂点の色で塗り、物ごとの移動量だけずらして描くシェーダー

// 物ごとの値。C++ の ObjectConstants と同じ並びにする
cbuffer ObjectConstants : register(b0)
{
    float2 offset;
};

// C++ の Vertex から届く頂点1つ分のデータ
struct VSInput
{
    float3 position : POSITION;
    float4 color : COLOR;
};

// 頂点シェーダーからピクセルシェーダーへ渡すデータ
struct VSOutput
{
    float4 position : SV_POSITION;
    float4 color : COLOR;
};

VSOutput VSMain(VSInput input)
{
    VSOutput output;

    output.position = float4(input.position.xy + offset, input.position.z, 1.0f);
    
    // 色はそのまま渡す。三角形の中の点の色は、3つの頂点の色を GPU が混ぜて作る
    output.color = input.color;
    return output;
}

// 頂点シェーダーが渡し、GPU が混ぜた色でそのまま塗る
float4 PSMain(VSOutput input) : SV_TARGET
{
    return input.color;
}
