#pragma once
#include "../../Core/Threads/game.h"
#include "../CheatConfig.h"
#include <imgui_notify.h>
#include <thread>
#include <atomic>


namespace WireframeSail
{
	class WireframeSail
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

	inline WireframeSail g_wireframeSail;
	inline WireframeSail* wireframeSail = &g_wireframeSail;
}