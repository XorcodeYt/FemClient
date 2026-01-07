#pragma once
#include "../../Core/Threads/game.h"
#include "../CheatConfig.h"
#include <imgui_notify.h>
#include <thread>
#include <atomic>
#include <map>


namespace WeaponAimbot
{
	class WeaponAimbot
	{
	public:
		void OnStart();
		void OnStop();
		bool CanExecute();
		void CalculationTick();
		void ApplicationTick();

	private:
		std::thread calculationWorker;
		std::thread applicationWorker;
		std::atomic<bool> running{ false };

		std::mutex aimDataMutex;
		Vector3 calculatedRotation{ 0, 0, 0 };
		bool hasValidTarget = false;
	};

	inline WeaponAimbot g_wpnAimbot;
	inline WeaponAimbot* WPNAimbot = &g_wpnAimbot;

	struct TargetHistory {
		Vector3 lastPos;
		Vector3 velocity;
		std::chrono::high_resolution_clock::time_point lastSeenTime;
		bool initialized = false;
	};
	static std::map<uintptr_t, TargetHistory> targetHistoryMap;
}