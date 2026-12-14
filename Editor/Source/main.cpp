#include "EditorApplication.h"
#include "Core/Log.h"

int main()
{
    // ログを日本語で表示できるようにしてから、起動を知らせる
    Shakunage::Log::Initialize();
    Shakunage::Log::Info("ShakunageEngine 起動");

    // エディタを作ってゲームループを回す
    // ブロックを抜けた時点で片付けが終わるので、終了のログより先に破棄のログが出る
    {
        Shakunage::EditorApplication app;
        app.Run();
    }

    Shakunage::Log::Info("ShakunageEngine 終了");
    return 0;
}
