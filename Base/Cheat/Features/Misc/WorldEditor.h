#pragma once
#include "../../Core/Threads/game.h"
#include "../CheatConfig.h"
#include <imgui_notify.h>
#include <thread>
#include <atomic>


namespace WorldEditor
{
	class WorldEditor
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

	inline WorldEditor g_worldeditor;
	inline WorldEditor* worldeditor = &g_worldeditor;
}