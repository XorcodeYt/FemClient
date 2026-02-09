#pragma once
#include "../../Core/Threads/game.h"
#include "../CheatConfig.h"
#include <imgui_notify.h>
#include <thread>
#include <atomic>


namespace WeaponMods
{
	class WeaponMods
	{
	public:
		void OnStart();
		void OnStop();
		bool CanExecute();
		void Tick();
		void UpdateCachedVars();

	private:
		SDK::AAthenaPlayerCharacter* player;
		std::thread worker;
		std::atomic<bool> running{ false };
	};

	inline WeaponMods g_WeaponMods;
	inline WeaponMods* weaponmods = &g_WeaponMods;
}