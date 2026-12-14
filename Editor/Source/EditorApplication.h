#pragma once

#include "Core/Application.h"

namespace Shakunage
{
    // エディタの本体。エンジンの Application を継承し、エディタのパネルを組む
    class EditorApplication : public Application
    {
    public:
        EditorApplication();
        ~EditorApplication() override;

        EditorApplication(const EditorApplication&) = delete;
        EditorApplication& operator=(const EditorApplication&) = delete;

    protected:
        // エディタのパネルを組む
        void OnImGui() override;

    private:
        // ImGui の見本の窓を出しているか
        bool m_isDemoWindowVisible = false;
    };
}
