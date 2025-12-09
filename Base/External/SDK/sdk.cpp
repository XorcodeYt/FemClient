#include "sdk.h"

bool SDK::UClass::IsPointerValid(uintptr_t Address)
{
	return false;
}

bool SDK::UClass::IsVector3Valid(Vector3 Vector)
{
	return false;
}

bool SDK::UClass::IsFloatValid(float flt)
{
	return false;
}

uintptr_t SDK::UAthenaGameViewportClient::GetGWorldLocation()
{
	return read<uintptr_t>(BaseId + GWorld);
}

uintptr_t SDK::UAthenaGameViewportClient::GetGNameLocation()
{
	return read<uintptr_t>(BaseId + GNames);
}

uintptr_t SDK::UAthenaGameViewportClient::GetGObjectsLocation()
{
	return read<uintptr_t>(BaseId + GObjects);
}


FString SDK::FNameEntry::GetNameByIndex(uint32_t index)
{
	return FString();
}


FRotator SDK::AController::GetControlRotation()
{
	return read<FRotator>(Cache->PlayerController + APlayerController::ControlRotation);
}

Vector3 SDK::AController::GetControlInputVector()
{
	return read<Vector3>(Cache->AcknoledgedPawn + APawn::ControlInputVector);
}

Vector3 SDK::AController::SetControlInputVector(Vector3 New)
{
	return write<Vector3>(Cache->AcknoledgedPawn + APawn::ControlInputVector, New);
}

FCameraCacheEntry SDK::APlayerCameraManager::CameraCache()
{
	return FCameraCacheEntry();
}

float SDK::APlayerCameraManager::GetDefaultFov()
{
	return 0.0f;
}

float SDK::APlayerCameraManager::SetFOV()
{
	return 0.0f;
}

Vector3 SDK::USkeletalMeshComponent::GetSocketLocation(int32_t BoneIndex)
{
	return Vector3();
}
