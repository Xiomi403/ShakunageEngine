#include "Core/Log.h"
#include "Core/Application.h"


int main()
{
    Shakunage::Log::Initialize();
    Shakunage::Log::Info("ShakunageEngine 起動");

    {
        Shakunage::Application app;

        app.Run();
    }

    Shakunage::Log::Info("ShakunageEngine 終了");
    return 0;
}
