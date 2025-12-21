#include "PlayerESP.h"
#include "../Helpers/WorldToScreen.h"
#include "imgui.h"

void PlayerESP::PlayerESP::OnStart()
{
	if (running) return;

	ImGui::InsertNotification({ ImGuiToastType_Success, 3000, "No Idle Disconnect Enabled!" });

	running = true;
	worker = std::thread(&PlayerESP::Tick, this);
}

void PlayerESP::PlayerESP::OnStop()
{
	running = false;

	if (worker.joinable())
		worker.join();
}

bool PlayerESP::PlayerESP::CanExecute()
{
	auto PController = reinterpret_cast<SDK::APlayerController*>(Cache::PlayerController);

	auto player = reinterpret_cast<SDK::AAthenaPlayerCharacter*>(Cache::AcknoledgedPawn);

	std::vector<SDK::AAthenaPlayerCharacter*> players = Cache::Players;

	if (!PController || !players.empty() || !player) return false;

	return true;
}

void PlayerESP::PlayerESP::Tick()
{
	while (running)
	{
		if (!this->CanExecute())
		{
			std::this_thread::sleep_for(std::chrono::milliseconds(5));
			continue;
		}

		auto PController = reinterpret_cast<SDK::APlayerController*>(Cache::PlayerController);

		std::vector<SDK::AAthenaPlayerCharacter*> players = Cache::Players;

		for (SDK::AAthenaPlayerCharacter*& player : players)
		{
			if (!player || !SDK::UClass->IsPointerValid(reinterpret_cast<uintptr_t>(player)) || player == Cache::AcknoledgedPawn) continue;

			SDK::USceneComponent* root = player->RootComponent();

			Vector3 worldPos = root->WorldLocation();

			Vector3 camLoc = Cache::CameraCache->POV.Location;
			Vector3 camRot = Cache::CameraCache->POV.Rotation;
			float camFov = Cache::CameraManager->GetDefaultFOV();

			Vector2 screenPos;
			if (!WorldToScreen(worldPos, &screenPos, camLoc, camRot, camFov))
				continue;

			Vector3 localPlayerPos = Cache::AcknoledgedPawn->RootComponent()->WorldLocation();
			float distance = sqrtf(
				powf(worldPos.x - localPlayerPos.x, 2) +
				powf(worldPos.y - localPlayerPos.y, 2) +
				powf(worldPos.z - localPlayerPos.z, 2)
			) / 100.0f;

			float scaleFactor = 1.0f;
			if (distance > 10.0f) {
				scaleFactor = 10.0f / distance;
				if (scaleFactor < 0.3f) scaleFactor = 0.3f;
				if (scaleFactor > 2.0f) scaleFactor = 2.0f;
			}


			SDK::USkeletalMeshComponent* mesh = reinterpret_cast<SDK::USkeletalMeshComponent*>(read<uintptr_t>(reinterpret_cast<uintptr_t>(player) + Offsets::ACharacter::Mesh));
			if (!mesh) continue;

			float minX = FLT_MAX, maxX = -FLT_MAX;
			float minY = FLT_MAX, maxY = -FLT_MAX;
			bool hasValidBones = false;

			for (int boneIndex = 0; boneIndex < 114; boneIndex++)
			{
				Vector3 boneWorld = mesh->GetSocketLocation(reinterpret_cast<uintptr_t>(mesh), boneIndex);
				if (boneWorld.Size() == 0) continue;

				Vector2 screen;
				if (!WorldToScreen(boneWorld, &screen, camLoc, camRot, camFov))
					continue;

				if (screen._x < minX) minX = screen._x;
				if (screen._x > maxX) maxX = screen._x;
				if (screen._y < minY) minY = screen._y;
				if (screen._y > maxY) maxY = screen._y;

				hasValidBones = true;
			}

			if (!hasValidBones) continue;

			ImDrawList* draw = ImGui::GetBackgroundDrawList();

			float basePadding = 15.0f;
			float baseCornerLength = 20.0f;
			float padding = basePadding * scaleFactor;
			float cornerLength = baseCornerLength * scaleFactor;

			minX -= padding;
			maxX += padding;
			minY -= padding;
			maxY += padding;

			float thickness = 2.0f;
			ImU32 color = IM_COL32(255, 0, 0, 255);

			if (config::Visuals::Box) {
				draw->AddLine(ImVec2(minX, minY), ImVec2(minX + cornerLength, minY), color, thickness);
				draw->AddLine(ImVec2(minX, minY), ImVec2(minX, minY + cornerLength), color, thickness);

				draw->AddLine(ImVec2(maxX, minY), ImVec2(maxX - cornerLength, minY), color, thickness);
				draw->AddLine(ImVec2(maxX, minY), ImVec2(maxX, minY + cornerLength), color, thickness);

				draw->AddLine(ImVec2(minX, maxY), ImVec2(minX + cornerLength, maxY), color, thickness);
				draw->AddLine(ImVec2(minX, maxY), ImVec2(minX, maxY - cornerLength), color, thickness);

				draw->AddLine(ImVec2(maxX, maxY), ImVec2(maxX - cornerLength, maxY), color, thickness);
				draw->AddLine(ImVec2(maxX, maxY), ImVec2(maxX, maxY - cornerLength), color, thickness);
			}
		}

		std::this_thread::sleep_for(std::chrono::milliseconds(1));
	}
}