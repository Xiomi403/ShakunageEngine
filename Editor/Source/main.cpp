#include "Core/Log.h"
#include "Core/Window.h"


int main()
{
    Shakunage::Log::Initialize();
    Shakunage::Log::Info("ShakunageEngine 起動");

    {
        Shakunage::Window window(L"ShakunageEngine", 1280, 720);

        MSG msg{};
        while (GetMessageW(&msg, nullptr, 0, 0) > 0)
        {
            TranslateMessage(&msg);
            DispatchMessageW(&msg);
        }
    }

    Shakunage::Log::Info("ShakunageEngine 終了");
    return 0;
}
