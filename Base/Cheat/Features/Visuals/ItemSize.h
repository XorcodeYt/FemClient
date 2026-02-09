#pragma once
#include "../../Core/Threads/game.h"
#include "../CheatConfig.h"
#include <imgui_notify.h>
#include <thread>
#include <atomic>

namespace ItemSize
{
	class ItemSize
	{
	public:
		void Tick();
		void OnStart();
		void OnStop();
		bool CanExecute();
	private:
		std::thread worker;
		std::atomic<bool> running{ false };
	};

	inline ItemSize g_itemsize;
	inline ItemSize* itemsize = &g_itemsize;
}