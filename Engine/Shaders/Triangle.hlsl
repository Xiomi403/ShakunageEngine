// 三角形を1色で塗るシェーダー

// 頂点シェーダーからピクセルシェーダーへ渡すデータ
struct VSOutput
{
    float4 position : SV_POSITION;
};

// 頂点の位置を、そのまま画面の座標として使う
// w を 1 にするのは、位置を表す4つ目の数の決まり
VSOutput VSMain(float3 position : POSITION)
{
    VSOutput output;
    output.position = float4(position, 1.0f);
    return output;
}

// 三角形の中の点を、すべて同じ橙色で塗る
float4 PSMain(VSOutput input) : SV_TARGET
{
    return float4(1.0f, 0.6f, 0.2f, 1.0f);
}
