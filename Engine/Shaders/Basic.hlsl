// 頂点の色で塗り、物ごとの角度だけ回してから、移動量だけずらして描くシェーダー

// 物ごとの値。C++ の ObjectConstants と同じ並びにする
cbuffer ObjectConstants : register(b0)
{
    float2 offset;
    float angle;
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

    // 四角形の真ん中を中心に、angle だけ回す
    // 右向きの矢印 (1, 0) は (cos, sin) に、上向きの矢印 (0, 1) は (-sin, cos) に移るので、
    // 点 (x, y) は、回した右向きを x 個と、回した上向きを y 個足した位置に移る
    float s = sin(angle);
    float c = cos(angle);
    float2 rotated = float2(
        input.position.x * c - input.position.y * s,
        input.position.x * s + input.position.y * c);

    // 回してから移動量を足す。先に足すと、画面の真ん中を中心に回ってしまう
    output.position = float4(rotated + offset, input.position.z, 1.0f);

    // 色はそのまま渡す。三角形の中の点の色は、3つの頂点の色を GPU が混ぜて作る
    output.color = input.color;
    return output;
}

// 頂点シェーダーが渡し、GPU が混ぜた色でそのまま塗る
float4 PSMain(VSOutput input) : SV_TARGET
{
    return input.color;
}
