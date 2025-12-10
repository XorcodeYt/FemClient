#pragma once
#include "sdk.h"

typedef struct _Cache
{
	uintptr_t GWorld;
	uintptr_t GNames;
	uintptr_t GObjects;


	uintptr_t OwningGameInstance;
	uintptr_t Levels;


	uintptr_t LocalPlayers;
	uintptr_t PlayerController;
	uintptr_t AcknoledgedPawn;
	uintptr_t RootComponent;
	uintptr_t PlayerState;

	uintptr_t CameraManager;
	FCameraCacheEntry CameraCache;
}_Cache;

inline _Cache* Cache;