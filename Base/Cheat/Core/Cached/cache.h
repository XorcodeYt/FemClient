#pragma once
#include <cstdint> // uintptr_t


namespace SDK {
	class UWorld;
	class FNameEntry;
	class UGameInstance;
	class ULevel;
	class UPlayer;
	class APlayerController;
	class APawn;
	class USceneComponent;
	class APlayerState;
	class APlayerCameraManager;
	class AGameState;  // <-- add this
}
struct FCameraCacheEntry;

namespace Cache
{
	inline SDK::UWorld* GWorld;
	inline SDK::FNameEntry* GNames;
	inline uintptr_t GObjects;


	inline SDK::UGameInstance* OwningGameInstance;
	inline SDK::AGameState* GameState;
	inline SDK::ULevel* Levels;


	inline SDK::UPlayer* LocalPlayers;
	inline SDK::APlayerController* PlayerController;
	inline SDK::APawn* AcknoledgedPawn;
	inline SDK::USceneComponent* RootComponent;
	inline SDK::APlayerState* PlayerState;

	inline SDK::APlayerCameraManager* CameraManager;
	inline FCameraCacheEntry* CameraCache;
};

