#pragma once

#include <directx/d3d12.h>

namespace Shakunage
{
    // エンジンが求める DX12 の機能レベルの下限
    // GPU 選びとデバイス作成の両方で使うので、ここ1か所で決める
    inline constexpr D3D_FEATURE_LEVEL kMinFeatureLevel = D3D_FEATURE_LEVEL_11_0;

    // 画面の色の形式。赤・緑・青・透明度を 8 ビットずつ、0〜1 の値として持つ
    // スワップチェーンと ImGui の描画の両方で使うので、ここ1か所で決める
    inline constexpr DXGI_FORMAT kBackBufferFormat = DXGI_FORMAT_R8G8B8A8_UNORM;

    // 奥行きの形式。1画素につき 32 ビットの小数を1つ持つ
    // 深度バッファと PSO の両方で使うので、ここ1か所で決める
    inline constexpr DXGI_FORMAT kDepthBufferFormat = DXGI_FORMAT_D32_FLOAT;

    // 行列などの物ごとの値を入れた定数バッファが、ルートシグネチャの何番目にあるか
    // ルートシグネチャを作る PipelineState と、値を渡す Renderer の両方で使うので、ここ1か所で決める
    inline constexpr UINT kObjectConstantsRootParameterIndex = 0;
    // 縦横比などの画面ごとの値を入れた定数バッファが、ルートシグネチャの何番目にあるか
    inline constexpr UINT kFrameConstantsRootParameterIndex = 1;
    // 貼る画像の SRV を指すテーブルが、ルートシグネチャの何番目にあるか
    inline constexpr UINT kTextureRootParameterIndex = 2;
    // 色味などのマテリアルの値を入れた定数バッファが、ルートシグネチャの何番目にあるか
    inline constexpr UINT kMaterialConstantsRootParameterIndex = 3;
}
