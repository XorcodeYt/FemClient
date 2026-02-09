#pragma once
#include <sdk.h>
#include "../Cached/cache.h"
#include "../../Features/CheatConfig.h"
#include <Windows.h>
#include <thread>
#include <chrono>
#include <iostream>
#include <unordered_map>
#include <unordered_set>
#include <algorithm>



namespace GameThreads
{
	class GameEngine
	{
	public:
		void OnStart();

	private:
		static void Tick();
		static void WorldLevel();
	};

	inline GameEngine* GEngine;


	class GameSubThreads
	{
	public:
		void OnStart();
	private:
		void Players();
		void WorldEvents();
		void World();
		void Ships();

	};
}
