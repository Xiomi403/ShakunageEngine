// 画像に頂点の色とマテリアルの色味を掛けて塗り、物ごとの行列で動かしてから、光を当て、カメラから見た形で描くシェーダー

// 物ごとの値。C++ の ObjectConstants と同じ並びにする
// 行列は、C++ と同じ行ごとの並びで読む。コンパイラへの指示の -Zpr で決めている
cbuffer ObjectConstants : register(b0)
{
    // 物を動かす行列。拡縮・回転・移動が1つにまとまっている
    float4x4 world;
    // 法線の向きを直す行列
    float4x4 normalMatrix;
};

// 画面ごとの値。C++ の FrameConstants と同じ並びにする
cbuffer FrameConstants : register(b1)
{
    // シーンの中の位置を、画面の位置に直す行列。ビューとプロジェクションが1つにまとまっている
    float4x4 viewProjection;
    // 物から見て、光が来る方向。長さ 1
    float3 directionToLight;
    // 環境光の明るさ
    float ambient;
    // 光の色に強さを掛けた値
    float3 lightColor;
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
    float3 normal : NORMAL;
};

// 頂点シェーダーからピクセルシェーダーへ渡すデータ
struct VSOutput
{
    float4 position : SV_POSITION;
    float4 color : COLOR;
    float2 uv : TEXCOORD;
    float3 normal : NORMAL;
};

VSOutput VSMain(VSInput input)
{
    VSOutput output;

    // 物の行列を掛けて、シーンの中の位置に動かす
    // 4つ目の数を 1 にすると、行列の中の移動も効く
    float4 worldPosition = mul(float4(input.position, 1.0f), world);
    // カメラの行列を掛けて、画面の位置に直す
    output.position = mul(worldPosition, viewProjection);

    // 色はそのまま渡す。三角形の中の点の色は、3つの頂点の色を GPU が混ぜて作る
    output.color = input.color;
    // 画像のどこを読むかも、そのまま渡す。三角形の中の点の uv も、GPU が混ぜて作る
    output.uv = input.uv;

    // 法線の向きを直す。4つ目の数を 0 にすると、行列の中の移動は効かない
    output.normal = mul(float4(input.normal, 0.0f), normalMatrix).xyz;
    return output;
}

// uv の位置の画像の色を読み、頂点の色とマテリアルの色味と明るさを掛け、光の当たり方で濃淡を付けて塗る
float4 PSMain(VSOutput input) : SV_TARGET
{
    float4 color = mainTexture.Sample(mainSampler, input.uv) * input.color * tint;
    color.rgb *= brightness;

    // 拡縮や GPU が混ぜた影響で長さが変わるので、1 に戻す
    float3 normal = normalize(input.normal);
    // 面の向きと光の来る方向が近いほど 1 に近づく。裏向きのマイナスは 0 にする
    float diffuse = saturate(dot(normal, directionToLight));
    // 環境光に光の当たった分を足して、色に掛ける
    color.rgb *= ambient + lightColor * diffuse;
    return color;
}
