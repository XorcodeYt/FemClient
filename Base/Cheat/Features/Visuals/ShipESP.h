#pragma once

#include "../../Core/Threads/game.h"
#include "../CheatConfig.h"
#include <imgui_notify.h>
#include <thread>
#include <atomic>
#include <algorithm>


namespace ShipESP
{
    struct ShipRenderData
    {
        SDK::AShip* pawn;
        Vector2 screen;
        float distance;
        std::string name;
        SDK::USceneComponent* root;
        SDK::USceneComponent* holeroot;
        float FOV;
        Vector3 Loc;
        Vector3 Rot;
        float water;
        float maxwater;

        float currentDamageZones;
        float totalDamageZones;

        float velocity;
        Vector3 velocityRaw;

        float CurrentPlayersOnBoard;
        float MaxPlayersOnBoard;
    };


    struct ShipHoleRenderData
    {
        SDK::USceneComponent* root;
        int tier;
    };


    class ShipESP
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

        std::vector<ShipRenderData> RenderShips;
        std::mutex RenderMutex;
        std::vector<ShipHoleRenderData> RenderHoles;
        std::mutex RenderHoleMutex;

    };

    inline ShipESP g_shipesp;
	inline ShipESP* shipesp = &g_shipesp;

}