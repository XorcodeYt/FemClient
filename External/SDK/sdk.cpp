#include "sdk.h"

// Cache
#include "../../Cheat/Core/Cached/cache.h"

bool SDK::_UClass::IsPointerValid(uintptr_t Address)
{
	if (Address <= 0x400000 || Address == 0xCCCCCCCCCCCCCCCC || reinterpret_cast<void*>(Address) == nullptr || Address >
		0x7FFFFFFFFFFFFFFF) {
		return false;
	}
	return true;
}

bool SDK::_UClass::IsVector3Valid(Vector3 Vector)
{
	return !(Vector.x == 0.f && Vector.y == 0.f && Vector.z == 0.f);
}

bool SDK::_UClass::IsFRotatorValid(FRotator Rotator)
{
	return !(Rotator.Pitch == 0.f && Rotator.Yaw == 0.f && Rotator.Roll == 0.f);
}

bool SDK::_UClass::IsFloatValid(float flt)
{
	return std::isfinite(flt);
}
//
//uintptr_t SDK::UAthenaGameViewportClient::GetGWorldLocation()
//{
//	return read<uintptr_t>(BaseId + Offsets::GWorld);
//}
//
//uintptr_t SDK::UAthenaGameViewportClient::GetGNameLocation()
//{
//	return read<uintptr_t>(BaseId + Offsets::GNames);
//}
//
//uintptr_t SDK::UAthenaGameViewportClient::GetGObjectsLocation()
//{
//	return read<uintptr_t>(BaseId + Offsets::GObjects);
//}


std::string SDK::FNameEntry::GetNameByIndex(uint32_t index)
{
	try
	{
		const auto chunk_offset = (index / 0x4000) * 8;
		const auto chunk_index_offset = (index % 0x4000) * 8;

		auto base = reinterpret_cast<uintptr_t>(Cache::GNames);
		const auto name_chunk = read<uintptr_t>(base + chunk_offset);
		const auto name_ptr = read<uintptr_t>(name_chunk + chunk_index_offset);

		if (!name_ptr) return std::string{};  

		char name_text[256] = { 0 };
		driver::read_physical_memory((PVOID)(name_ptr + 0xC), name_text, sizeof(name_text));
		
		return  std::string { name_text };
	}
	catch (...)
	{
		return std::string{};
	}


	return std::string();
}
//
//
//FRotator SDK::AController::GetControlRotation()
//{
//	return read<FRotator>(Cache::PlayerController + Offsets::APlayerController::ControlRotation);
//}
//
//Vector3 SDK::AController::GetControlInputVector()
//{
//	return read<Vector3>(Cache::AcknoledgedPawn + Offsets::APawn::ControlInputVector);
//}
//
//Vector3 SDK::AController::SetControlInputVector(Vector3 New)
//{
//	return write<Vector3>(Cache::AcknoledgedPawn + Offsets::APawn::ControlInputVector, New);
//}
//
//FCameraCacheEntry SDK::APlayerCameraManager::CameraCache()
//{
//	return read<FCameraCacheEntry>(Cache::CameraManager + Offsets::APlayerCameraManager::CameraCache);
//}
//
//float SDK::APlayerCameraManager::GetDefaultFOV()
//{
//	return read<float>(Cache::CameraManager + Offsets::APlayerCameraManager::DefaultFOV);
//}
//
//float SDK::APlayerCameraManager::SetFOV(float New)
//{
//	return write<float>(Cache::CameraManager + Offsets::APlayerCameraManager::DefaultFOV, New);
//}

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



uintptr_t OutSDK::UPatternScan::FindPattern(HANDLE hProcess,uintptr_t base, uintptr_t size, BYTE* sign, char* mask)
{
	MEMORY_BASIC_INFORMATION mbi{};
	uintptr_t offset = 0;

	while (offset < size)
	{
		VirtualQueryEx(hProcess, (LPCVOID)(base + offset), &mbi, sizeof(mbi));

		if (mbi.State != MEM_FREE)
		{
			BYTE* buffer = new BYTE[mbi.RegionSize];

			driver::read_physical_memory(mbi.BaseAddress, buffer, mbi.RegionSize);

			for (size_t i = 0; i < mbi.RegionSize; i++)
			{
				if (DataCompare(buffer + i, sign, mask))
				{
					delete[] buffer;
					return (uintptr_t)mbi.BaseAddress + i;
				}
			}

			delete[] buffer;
		}

		offset += mbi.RegionSize;
	}

	return 0;
}

bool OutSDK::UPatternScan::DataCompare(BYTE* data, BYTE* sign, char* mask)
{
	for (; *mask; mask++, sign++, data++)
	{
		if (*mask == 'x' && *data != *sign)
		{
			return false;
		}
	}
	return true;
}

bool _CDriver::CDriver()
{
	while (!driver::find_driver())
	{
		Sleep(1000);
	}

	while (!ProcId)
	{
		ProcId = driver::find_process("SoTGame.exe");
		Sleep(1500);
	}

	while (!BaseId)
	{
		BaseId = driver::find_image();
		Sleep(1500);
	}


	if (!librarys::init())
	{
		printf("The librarys was not initialized");
		Sleep(3000);
		exit(0);
	}
	if (!input::init())
	{
		printf("The input was not initialized");
		Sleep(3000);
		exit(0);
	}


	if (ProcId != 0 && BaseId != 0)
		return true;


	return false;
}

bool _CDriver::IsDeviceAlive()
{
	if (!driver::find_driver())
		return false;

	return true;
}
