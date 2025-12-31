#pragma once

#include "../../Core/Threads/game.h"
#include "../CheatConfig.h"
#include <imgui_notify.h>
#include <thread>
#include <atomic>
#include <algorithm>


namespace WorldEventESP
{
    struct WorldEventRenderData
    {
        SDK::AActor* pawn;
        SDK::USceneComponent* root;
        float FOV;
        Vector3 Loc;
        Vector3 Rot;
        std::string CorrectName;
    };

    class WorldEventESP
    {
    public:
        void OnStart();
        void OnStop();
        bool CanExecute();
        void Tick();
        void Render();
    private:
        std::thread worker;
        std::atomic<bool> running{ false };

        std::vector<WorldEventRenderData> RenderEvents;
        std::mutex RenderMutex;
    };

    inline WorldEventESP g_worldeventesp;
    inline WorldEventESP* worldeventesp = &g_worldeventesp;
}