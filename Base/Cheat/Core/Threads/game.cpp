#include "game.h"

void GameThreads::GameEngine::OnStart()
{
	if (!CDriver->IsDeviceAlive())
		return;

	auto TempGWorld = read<uintptr_t>(BaseId + Offsets::SteamGWorld);
	auto TempGNames = read<uintptr_t>(BaseId + Offsets::SteamGNames);

	if (!SDK::UClass->IsPointerValid(TempGWorld) || !SDK::UClass->IsPointerValid(TempGNames)) {
		Offsets::useXbx = true;
		std::cout << "Using Xbox" << std::endl;
	}
	else {
		Offsets::useXbx = false;
		std::cout << "Using Steam" << std::endl;
	}

	std::thread CachedEvent(Tick);
	CachedEvent.detach();
}

void GameThreads::GameEngine::Tick()
{
	while (true)
	{
		Cache::GWorld = SDK::AthenaGameViewportClient->GetGWorldLocation();
		Cache::GNames = SDK::AthenaGameViewportClient->GetGNameLocation();
		Cache::GObjects = SDK::AthenaGameViewportClient->GetGObjectsLocation();

		if (!SDK::UClass->IsPointerValid(reinterpret_cast<uintptr_t>(Cache::GWorld)) || 
			!SDK::UClass->IsPointerValid(reinterpret_cast<uintptr_t>(Cache::GNames)))
			continue;

		//std::cout << "GWorld Pointer -> " << Cache::GWorld << std::endl;
		//std::cout << "GNames Pointer -> " << Cache::GNames << std::endl;

		Cache::OwningGameInstance = Cache::GWorld->OwningGameInstance();
		//std::cout << "OwningGameInstance Pointer -> " << Cache::OwningGameInstance << std::endl;

		Cache::GameState = Cache::GWorld->GameState();
		//std::cout << "GameState Pointer -> " << Cache::GameState << std::endl;

		Cache::LocalPlayers = Cache::OwningGameInstance->LocalPlayer();
		//std::cout << "LocalPlayers Pointer -> " << Cache::LocalPlayers << std::endl;

		Cache::PlayerController = Cache::LocalPlayers->PlayerController();
	//	std::cout << "PlayerController Pointer -> " << Cache::PlayerController << std::endl;

		Cache::AcknoledgedPawn = Cache::PlayerController->AcknowledgedPawn();
		//std::cout << "AcknoledgedPawn Pointer -> " << Cache::AcknoledgedPawn << std::endl;

		Cache::RootComponent = Cache::AcknoledgedPawn->RootComponent();
		//std::cout << "RootComponent Pointer -> " << Cache::RootComponent << std::endl;

		Cache::PlayerState = Cache::AcknoledgedPawn->PlayerState();
		//std::cout << "PlayerState Pointer -> " << Cache::PlayerState << std::endl;

		Cache::CameraManager = Cache::PlayerController->PlayerCameraManager();
		//std::cout << "CameraManager Pointer -> " << Cache::CameraManager << std::endl;

		Cache::CameraCache = Cache::CameraManager->CameraCache();
		//std::cout << "CameraCache Pointer -> " << Cache::CameraCache << std::endl;

		//uintptr_t GameState = read<uintptr_t>(reinterpret_cast<uintptr_t>(Cache::GameState));
		//uintptr_t ShipService = GameState + Offsets::AthenaGameState::ShipService;

		//if (!SDK::UClass->IsPointerValid(ShipService)) {
		//	std::cout << "ShipService pointer invalid, skipping iteration" << std::endl;
		//	continue;
		//}

		Cache::RawActors.clear();
		Cache::Players.clear();
		Cache::Ships.clear();


		SDK::ULevel* level = Cache::GWorld->Levels();  // Get reference
		int levelcount = Cache::GWorld->LevelsCount();  // Get reference

	//	std::cout << "[DEBUG] Levels count: " << levelcount << std::endl;


		for (int i = 0; i < levelcount; ++i) { //not Levels.Length() because 2 is more that enought for now (remember if we not find smt that can be the cause)

			SDK::ULevel* Level = level->GetById(i);

			SDK::AActor* Actors = Level->GetActors(); 
			int Count = Level->GetActorsCount(); 

			for (int j = 0; j < Count; ++j) {

				SDK::AActor* ActorPtr = Actors->GetById(j);
				if (!ActorPtr) continue;  

			//	Cache::RawActors.push_back(ActorPtr);
			//	std::cout << "ADDED ACTOR TO CACHE" << std::endl;
				uintptr_t Actor = reinterpret_cast<uintptr_t>(ActorPtr);

		
				int index = read<int>(Actor + 0x24);
			
				std::string name = Cache::GNames->GetNameByIndex(index);

				std::cout << "[ActorName] - " << name << std::endl;

				//if (name.find("BP_PlayerPirate_C") != std::string::npos) {
				//	auto player = reinterpret_cast<SDK::AAthenaPlayerCharacter*>(ActorPtr);
				//	//Cache::Players.push_back(player);
				//	std::cout << "ADDED PLAYER TO CACHE" << std::endl;
				//}

				//if (name.find("BP_SmallShipTemplate_C") != std::string::npos || name.find("BP_MediumShipTemplate_C") != std::string::npos ||
				//	name.find("BP_LargeShipTemplate_C") != std::string::npos || name.find("BP_SmallShipNetProxy_C") != std::string::npos ||
				//	name.find("BP_MediumShipNetProxy_C") != std::string::npos || name.find("BP_LargeShipNetProxy_C") != std::string::npos) {
				//	auto ship = reinterpret_cast<SDK::AShip*>(ActorPtr);
				////	Cache::Ships.push_back(ship);
				//	std::cout << "ADDED SHIP TO CACHE" << std::endl;
				//}
			}
		}

		std::this_thread::sleep_for(std::chrono::milliseconds(2));
	}
}
