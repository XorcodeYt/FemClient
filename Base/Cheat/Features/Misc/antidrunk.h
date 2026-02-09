#pragma once
#include "../../Core/Threads/game.h"
#include "../CheatConfig.h"
#include <imgui_notify.h>
#include <thread>
#include <atomic>


namespace AntiDrunk
{
	class AntiDrunk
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

	inline AntiDrunk g_antidrunk;
	inline AntiDrunk* antidrunk = &g_antidrunk;
}