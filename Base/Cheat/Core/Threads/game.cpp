#include "game.h"

void GameThreads::GameEngine::OnStart()
{
	if (!CDriver->IsDeviceAlive())
		return;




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

	//	std::cout << "GWorld Pointer -> " << Cache::GWorld << std::endl;
	//	std::cout << "GNames Pointer -> " << Cache::GNames << std::endl;

		if (!SDK::UClass->IsPointerValid(reinterpret_cast<uintptr_t>(Cache::GWorld)) || !SDK::UClass->IsPointerValid(reinterpret_cast<uintptr_t>(Cache::GNames)))
			continue;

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




		std::this_thread::sleep_for(std::chrono::milliseconds(2));
	}
}
