#pragma once
#include <sdk.h>
#include "../Cached/cache.h"
#include "../../Features/CheatConfig.h"
#include <Windows.h>
#include <thread>
#include <chrono>
#include <iostream>




namespace GameThreads
{
	class GameEngine
	{
	public:
		void OnStart();
		static void Tick();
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
