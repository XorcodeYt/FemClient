#pragma once
#include <cstdint> // uintptr_t
#include <vector> // vector


namespace SDK {
	class UWorld;
	class FNameEntry;
	class TUObjectArray;
	class UGameInstance;
	class ULevel;
	class UPlayer;
	class APlayerController;
	class APawn;
	class USceneComponent;
	class APlayerState;
	class APlayerCameraManager;
	class AGameState;
	class AActor;
	class AAthenaPlayerCharacter;
	class AShip;
	struct FCameraCacheEntry;
}

namespace Cache
{
	inline SDK::UWorld* GWorld;
	inline SDK::FNameEntry* GNames;
	inline SDK::TUObjectArray* GObjects;

	inline SDK::UGameInstance* OwningGameInstance;
	inline SDK::AGameState* GameState;
	inline SDK::ULevel* Levels;

	inline SDK::UPlayer* LocalPlayers;
	inline SDK::APlayerController* PlayerController;
	inline SDK::APawn* AcknoledgedPawn;
	inline SDK::USceneComponent* RootComponent;
	inline SDK::APlayerState* PlayerState;

	inline SDK::APlayerCameraManager* CameraManager;
	inline SDK::FCameraCacheEntry* CameraCache;
	inline SDK::FCameraCacheEntry* LastFrameCameraCache;

	inline std::vector<SDK::AActor*> RawActors;
	inline std::vector<SDK::AAthenaPlayerCharacter*> Players;
	inline std::vector<SDK::AShip*> Ships;
	inline std::mutex ships_mutex;  // definition here

	inline uint32_t EPlayerActivity;
};