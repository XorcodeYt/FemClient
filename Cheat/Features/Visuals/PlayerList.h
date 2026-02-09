#pragma once
#define NOMINMAX
#include "../../Core/Threads/game.h"
#include "../CheatConfig.h"
#include <imgui_notify.h>
#include <thread>
#include <vector>
#include <mutex>
#include <string>

namespace PlayerList
{
    struct CachedPlayer
    {
        FString name;
        int ping;
    };

    struct CachedCrew
    {
        std::string shipName;
        std::vector<CachedPlayer> players;
    };

    class PlayerList
    {
    public:
        void OnStart();
        void OnStop();
        void Tick();
        void Render();

    private:
        std::thread worker;
        std::atomic<bool> running{ false };
        std::vector<CachedCrew> CachedCrews;
        std::mutex CrewMutex;
    };

    inline PlayerList g_PlayerList;
    inline PlayerList* playerlist = &g_PlayerList;
}