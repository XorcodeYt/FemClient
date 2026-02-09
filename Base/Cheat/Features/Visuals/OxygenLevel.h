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


namespace OxygenLevel
{
	struct OxygenLevelRenderData
	{
		SDK::AAthenaPlayerCharacter* pawn;
		Vector2 screen;
		float Level;

	};

	class OxygenLevel
	{
	public:
		inline ImColor LerpColor(const ImColor& a, const ImColor& b, float t)
		{
			return ImColor(
				(int)(a.Value.x * 255 + (b.Value.x * 255 - a.Value.x * 255) * t),
				(int)(a.Value.y * 255 + (b.Value.y * 255 - a.Value.y * 255) * t),
				(int)(a.Value.z * 255 + (b.Value.z * 255 - a.Value.z * 255) * t),
				255
			);
		}

		void OnStart();
		void OnStop();
		bool CanExecute();
		void Tick();
		void Render();

	private:

		std::thread worker;
		std::atomic<bool> running{ false };

		std::vector<OxygenLevelRenderData> RenderOxygen;
		std::mutex RenderMutex;
	};

	inline OxygenLevel g_OxygenESP;
	inline OxygenLevel* oxygenesp = &g_OxygenESP;
}