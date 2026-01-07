#pragma once
#include "../../Core/Threads/game.h"
#include "../CheatConfig.h"
#include <imgui_notify.h>
#include <thread>
#include <atomic>


namespace WireframeMesh
{
	class WireframeMesh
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


	inline WireframeMesh g_wireframemesh;
	inline WireframeMesh* wireframemesh = &g_wireframemesh;
}