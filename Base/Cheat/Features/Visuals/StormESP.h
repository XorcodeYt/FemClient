#pragma once

#include "../../Core/Threads/game.h"
#include "../CheatConfig.h"
#include <imgui_notify.h>
#include <thread>
#include <atomic>
#include <algorithm>


namespace StormESP
{
    struct StormRenderData
    {
        SDK::AStorm* pawn;
        SDK::USceneComponent* root;
        float FOV;
        Vector3 Loc;
        Vector3 Rot;
    };

    class StormESP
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

        std::vector<StormRenderData> RenderStorm;
        std::mutex RenderMutex;
    };

    inline StormESP g_stormesp;
    inline StormESP* stormesp = &g_stormesp;
}