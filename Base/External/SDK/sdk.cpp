#include "sdk.h"

// Cache
#include "../../Cheat/Core/Cached/cache.h"

bool SDK::UClass::IsPointerValid(uintptr_t Address)
{
	if (Address <= 0x400000 || Address == 0xCCCCCCCCCCCCCCCC || reinterpret_cast<void*>(Address) == nullptr || Address >
		0x7FFFFFFFFFFFFFFF) {
		return false;
	}
	return true;
}

bool SDK::UClass::IsVector3Valid(Vector3 Vector)
{
	return !(Vector.x == 0.f && Vector.y == 0.f && Vector.z == 0.f);
}

bool SDK::UClass::IsFloatValid(float flt)
{
	return std::isfinite(flt);
}

uintptr_t SDK::UAthenaGameViewportClient::GetGWorldLocation()
{
	return read<uintptr_t>(BaseId + Offsets::GWorld);
}

uintptr_t SDK::UAthenaGameViewportClient::GetGNameLocation()
{
	return read<uintptr_t>(BaseId + Offsets::GNames);
}

uintptr_t SDK::UAthenaGameViewportClient::GetGObjectsLocation()
{
	return read<uintptr_t>(BaseId + Offsets::GObjects);
}


std::string SDK::FNameEntry::GetNameByIndex(uint32_t index)
{
	try
	{
		const auto chunk_offset = (index / ChunkSize) * 8;
		const auto chunk_index_offset = (index % ChunkSize) * 8;

		const auto name_chunk = read<uintptr_t>(Cache->GNames + chunk_offset);
		const auto name_ptr = read<uintptr_t>(name_chunk + chunk_index_offset);

		if (!name_ptr) return std::string{};  

		char name_text[256] = { 0 };
		driver::read_physical_memory((PVOID)(name_ptr + Offset), name_text, sizeof(name_text));
		
		return  std::string { name_text };
	}
	catch (...)
	{
		return std::string{};
	}


	return std::string();
}


FRotator SDK::AController::GetControlRotation()
{
	return read<FRotator>(Cache->PlayerController + Offsets::APlayerController::ControlRotation);
}

Vector3 SDK::AController::GetControlInputVector()
{
	return read<Vector3>(Cache->AcknoledgedPawn + Offsets::APawn::ControlInputVector);
}

Vector3 SDK::AController::SetControlInputVector(Vector3 New)
{
	return write<Vector3>(Cache->AcknoledgedPawn + Offsets::APawn::ControlInputVector, New);
}

FCameraCacheEntry SDK::APlayerCameraManager::CameraCache()
{
	return read<FCameraCacheEntry>(Cache->CameraManager + Offsets::APlayerCameraManager::CameraCache);
}

float SDK::APlayerCameraManager::GetDefaultFov()
{
	return read<float>(Cache->CameraManager + Offsets::APlayerCameraManager::DefaultFOV);
}

float SDK::APlayerCameraManager::SetFOV(float New)
{
	return write<float>(Cache->CameraManager + Offsets::APlayerCameraManager::DefaultFOV, New);
}

Vector3 SDK::USkeletalMeshComponent::GetSocketLocation(uint64_t UMeshComponent, int32_t BoneIndex)
{
	uintptr_t boneArray = read<uintptr_t>(UMeshComponent + Offsets::BoneArray);
	if (!boneArray)
		boneArray = read<uintptr_t>(UMeshComponent + Offsets::BoneArrayCache);

	FTransform boneTransform = read<FTransform>(boneArray + BoneIndex * sizeof(FTransform));

	FTransform compToWorld = read<FTransform>(UMeshComponent + Offsets::ComponentToWorld);

	D3DMATRIX worldMatrix = MatrixMultiplication(
		boneTransform.ToMatrixWithScale(),
		compToWorld.ToMatrixWithScale()
	);

	Vector3 result(worldMatrix._41, worldMatrix._42, worldMatrix._43);

	//std::cout << "[DebugSocket] boneIndex=" << boneIndex
	//	<< " socketWorld=(" << result.x << "," << result.y << "," << result.z << ")\n";

	return result;
}
