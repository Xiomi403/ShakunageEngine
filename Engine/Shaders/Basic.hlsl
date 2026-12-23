// 画像に頂点の色とマテリアルの色味を掛けて塗り、物ごとの大きさ・角度・移動量で動かしてから、画面の縦横比に合わせて描くシェーダー

// 物ごとの値。C++ の ObjectConstants と同じ並びにする
// float2 は 16 バイトの区切りをまたげないので、float2 を2つ並べてから float を置く
cbuffer ObjectConstants : register(b0)
{
    float2 offset;
    float2 scale;
    float angle;
};

// 画面ごとの値。C++ の FrameConstants と同じ並びにする
cbuffer FrameConstants : register(b1)
{
    float aspectRatio;
};

// マテリアルの値。C++ はこの cbuffer を DXC に調べてもらい、Material パネルに自動で並べる
// 値を足して保存すると、エディタを動かしたままスライダーが増える。float を1〜4個並べた物だけ扱える
cbuffer MaterialConstants : register(b2)
{
    // 色味。画像と頂点の色に掛ける
    float4 tint;
    // 明るさ。1 で元の明るさ
    float brightness;
};

// 貼る画像と、その読み方。C++ のルートシグネチャの t0 と s0 に合わせる
Texture2D mainTexture : register(t0);
SamplerState mainSampler : register(s0);

// C++ の Vertex から届く頂点1つ分のデータ
struct VSInput
{
    float3 position : POSITION;
    float4 color : COLOR;
    float2 uv : TEXCOORD;
};

// 頂点シェーダーからピクセルシェーダーへ渡すデータ
struct VSOutput
{
    float4 position : SV_POSITION;
    float4 color : COLOR;
    float2 uv : TEXCOORD;
};

VSOutput VSMain(VSInput input)
{
    VSOutput output;

    // 四角形の真ん中を中心に、縦と横をそれぞれ scale 倍にする
    float2 scaled = input.position.xy * scale;
    
    // 四角形の真ん中を中心に、angle だけ回す
    // 右向きの矢印 (1, 0) は (cos, sin) に、上向きの矢印 (0, 1) は (-sin, cos) に移るので、
    // 点 (x, y) は、回した右向きを x 個と、回した上向きを y 個足した位置に移る
    float s = sin(angle);
    float c = cos(angle);
    float2 rotated = float2(
        scaled.x * c - scaled.y * s,
        scaled.x * s + scaled.y * c);

    // 回してから移動量を足す。先に足すと、画面の真ん中を中心に回ってしまう
    float2 moved = rotated + offset;

    // 横の 1 は縦の 1 より縦横比の分だけ長く見えるので、横だけ縦横比で割って長さをそろえる
    float2 corrected = float2(moved.x / aspectRatio, moved.y);
    output.position = float4(corrected, input.position.z, 1.0f);

    // 色はそのまま渡す。三角形の中の点の色は、3つの頂点の色を GPU が混ぜて作る
    output.color = input.color;
    // 画像のどこを読むかも、そのまま渡す。三角形の中の点の uv も、GPU が混ぜて作る
    output.uv = input.uv;
    return output;
}

// uv の位置の画像の色を読み、頂点の色とマテリアルの色味を掛け、明るさを掛けて塗る
float4 PSMain(VSOutput input) : SV_TARGET
{
    float4 color = mainTexture.Sample(mainSampler, input.uv) * input.color * tint;
    color.rgb *= brightness;
    return color;
}
