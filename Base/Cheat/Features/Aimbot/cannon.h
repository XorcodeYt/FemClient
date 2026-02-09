#pragma once
#include "../../Core/Threads/game.h"
#include "../CheatConfig.h"
#include <imgui_notify.h>
#include <thread>
#include <atomic>
#include <map>


#define CannonBall_Speed 5700.f
#define CannonBall_Gravity 0.712f

namespace CannonAimbot
{
	class CannonAimbot
	{
	public:
		void OnStart();
		void OnStop();
		bool CanExecute();
		void Tick();

	private:
		std::thread worker;
		std::atomic<bool> running{ false };
	};

	inline CannonAimbot g_canAimbot;
	inline CannonAimbot* CANAimbot = &g_canAimbot;

	inline float NormalizeAngle(float a)
	{
		while (a > 180.f) a -= 360.f;
		while (a < -180.f) a += 360.f;
		return a;
	}

	inline float DeltaAngle(float current, float target)
	{
		return NormalizeAngle(target - current);
	}

	inline void MoveTo(float x, float y) {
		auto& io = ImGui::GetIO();

		// Screen center
		float center_x = io.DisplaySize.x * 0.5;
		float center_y = io.DisplaySize.y * 0.5f;

		// Smooth factor
		float smooth = 3;

		// Calculate deltas
		float delta_x = (x - center_x) / smooth;
		float delta_y = (y - center_y) / smooth;

		// Threshold to avoid jittering for small movements
		const float threshold = 0.5f;

		// Clamp small values to 0 to reduce jitter
		if (fabs(delta_x) < threshold) delta_x = 0.0f;
		if (fabs(delta_y) < threshold) delta_y = 0.0f;

		// Apply movement only if significant
		if (delta_x != 0.0f || delta_y != 0.0f) {
			mouse_event(MOUSEEVENTF_MOVE, static_cast<int>(delta_x), static_cast<int>(delta_y), 0, 0);
		}
	}


}