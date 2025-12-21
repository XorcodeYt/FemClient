#pragma once
#include "../../Core/Threads/game.h"
#include "../CheatConfig.h"
#include <imgui_notify.h>
#include <thread>
#include <atomic>


namespace PlayerESP
{
	class PlayerESP
	{
	public:
		void OnStart();
		void OnStop();
		bool CanExecute();
		void Tick();
		void UpdateCachedVars();

	private:

		std::thread worker;
		std::atomic<bool> running{ false };
	};

	inline PlayerESP g_PlayerESP;
	inline PlayerESP* playeresp = &g_PlayerESP;
}