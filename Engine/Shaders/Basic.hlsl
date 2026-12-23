// 画像に頂点の色とマテリアルの色味を掛けて塗り、物ごとの行列で動かしてから、画面の縦横比に合わせて描くシェーダー

// 物ごとの値。C++ の ObjectConstants と同じ並びにする
// 行列は、C++ と同じ行ごとの並びで読む。コンパイラへの指示の -Zpr で決めている
cbuffer ObjectConstants : register(b0)
{
    // 物を動かす行列。拡縮・回転・移動が1つにまとまっている
    float4x4 world;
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

    // 行列を掛けて、拡縮・回転・移動を一度に行う
    // 4つ目の数を 1 にすると、行列の中の移動も効く
    float4 moved = mul(float4(input.position, 1.0f), world);
    
    // 横の 1 は縦の 1 より縦横比の分だけ長く見えるので、横だけ縦横比で割って長さをそろえる
    float2 corrected = float2(moved.x / aspectRatio, moved.y);
    output.position = float4(corrected, moved.z, 1.0f);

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
