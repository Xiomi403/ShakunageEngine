#pragma once

#include "Core/Application.h"
#include "Panels/ConsolePanel.h"
#include "Panels/CubePanel.h"
#include "Panels/LightPanel.h"
#include "Panels/MaterialPanel.h"
#include "Panels/SettingsPanel.h"
#include "Panels/StatsPanel.h"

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

        // エディタのカメラを動かす
        void OnUpdate(float deltaTime) override;

    private:
        // エディタのパネル。寿命がエディタと同じなので、直接持つ
        SettingsPanel m_settingsPanel;
        StatsPanel m_statsPanel;
        ConsolePanel m_consolePanel;
        CubePanel m_cubePanel;
        MaterialPanel m_materialPanel;
        LightPanel m_lightPanel;
    };
}
