#pragma once
#define NOMINMAX
#include "../../Core/Threads/game.h"
#include "../CheatConfig.h"
#include <imgui_notify.h>
#include <thread>
#include <vector>
#include <mutex>
#include <cfloat>
#include <algorithm>
#include <cstdint>


namespace PlayerESP
{
	struct PlayerRenderData
    {
        SDK::AAthenaPlayerCharacter* pawn;
        Vector2 screen;
        float distance;
		bool tracer;
		bool teammate;
        std::string name;
        std::string wieldeditemname;
        SDK::USceneComponent* root;
		float FOV;
		float health;
		float maxHealth;
		Vector3 Loc;
		Vector3 Rot;
		SDK::USkeletalMeshComponent* Mesh;
    };

	class PlayerESP
	{
	public:
		void OnStart();
		void OnStop();
		bool CanExecute();
		void Tick();
		void UpdateCachedVars();
		void Render();

	private:

		std::thread worker;
		std::atomic<bool> running{ false };

		std::vector<PlayerRenderData> RenderPlayers;
		std::mutex RenderMutex;
	};

	inline PlayerESP g_PlayerESP;
	inline PlayerESP* playeresp = &g_PlayerESP;
}