#include "PlayerESP.h"
#include "../Helpers/WorldToScreen.h"
#include "imgui.h"
#include "../Helpers/Render.h"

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

	if (!PController || Players.empty() || !player) return false;

	return true;
}

void PlayerESP::PlayerESP::Tick()
{
	while (running)
	{
		std::vector<PlayerRenderData> temp;

		if (!this->CanExecute())
		{
			temp.clear();
			std::this_thread::sleep_for(std::chrono::milliseconds(5));
			continue;
		}



		auto PController = reinterpret_cast<SDK::APlayerController*>(Cache::PlayerController);


		auto camCache = Cache::CameraCache;
		auto camMgr = Cache::CameraManager;
		auto rootComp = Cache::RootComponent;

		if (!camCache || !camMgr || !rootComp)
			continue;

		Vector3 camLoc = camCache->POV.Location;
		Vector3 camRot = camCache->POV.Rotation;
		float camFov = camMgr->GetDefaultFOV();

		for (auto& p : Players)
		{
			//if (!player || !SDK::UClass->IsPointerValid(reinterpret_cast<uintptr_t>(player)) || player == Cache::AcknoledgedPawn) continue;

			auto player = reinterpret_cast<SDK::AAthenaPlayerCharacter*>(p.actor);


			if (!SDK::UClass->IsFloatValid(camFov)) continue;


			PlayerRenderData data;


			SDK::USceneComponent* root = player->RootComponent();

			SDK::APlayerState* playerstate = player->PlayerState();
			FString name = playerstate->PlayerName();

			Vector3 worldPos = root->WorldLocation();

			SDK::USkeletalMeshComponent* mesh = player->Mesh();


			SDK::UHealthComponent* healthcomponent = player->HealthComponent();
			float MaxHealth = healthcomponent->MaxHealth();
			SDK::FCurrentHealthInfo healthinfo = healthcomponent->CurrentHealthInfo();


			SDK::UWieldedItemComponent* wieldeditem = player->WieldedItemComponent();
			SDK::AActor* currentlyWieldeditem = wieldeditem->CurrentlyWieldedItem();
			int weaponindex = currentlyWieldeditem->Index();
			std::string WieldedItemName = Cache::GNames->GetNameByIndex(weaponindex);
			std::string BlueprintName = SDK::UClass->ItemBlueprintToName(WieldedItemName);

		//	SDK::USkeletalMeshComponent* mesh = reinterpret_cast<SDK::USkeletalMeshComponent*>(read<uintptr_t>(reinterpret_cast<uintptr_t>(player) + Offsets::ACharacter::Mesh));
			if (!mesh) continue;


			data.Loc = camLoc;
			data.Rot = camRot;
			data.FOV = camFov;
			data.Mesh = mesh;
			data.root = root;
			data.pawn = player;
			data.health = healthinfo.Health;
			data.maxHealth = MaxHealth;
			data.name = name.ToString();
			data.wieldeditemname = BlueprintName;


			temp.push_back(data);

		}

		{

			std::lock_guard<std::mutex> lock(RenderMutex);
			RenderPlayers.swap(temp);
		}

		std::this_thread::sleep_for(std::chrono::milliseconds(5));
	}
}

void PlayerESP::PlayerESP::Render()
{
	std::vector<PlayerRenderData> local;

	{
		std::lock_guard<std::mutex> lock(RenderMutex);
		local = RenderPlayers;
	}
	auto draw = ImGui::GetBackgroundDrawList();

	for (auto& player : local)
	{

		float minX = FLT_MAX, maxX = -FLT_MAX;
		float minY = FLT_MAX, maxY = -FLT_MAX;
		bool hasValidBones = false;

		Vector2 screenPos;
		Vector3 world = player.root->WorldLocation();

		if (!WorldToScreen(world, &screenPos, player.Loc, player.Rot, player.FOV))
			continue;


		float distance = Cache::RootComponent->WorldLocation().Distance(world) / 100;

		float scaleFactor = 1.0f;
		if (distance > 10.0f) {
			scaleFactor = 10.0f / distance;
			if (scaleFactor < 0.3f) scaleFactor = 0.3f;
			if (scaleFactor > 2.0f) scaleFactor = 2.0f;
		}


		for (int boneIndex = 0; boneIndex < 114; boneIndex++)
		{
			Vector3 boneWorld = player.Mesh->GetSocketLocation(reinterpret_cast<uintptr_t>(player.Mesh), boneIndex);
			if (boneWorld.Size() == 0) continue;


			Vector2 screen;
			if (!WorldToScreen(boneWorld, &screen, player.Loc, player.Rot, player.FOV))
				continue;

			if (screen._x < minX) minX = screen._x;
			if (screen._x > maxX) maxX = screen._x;
			if (screen._y < minY) minY = screen._y;
			if (screen._y > maxY) maxY = screen._y;

			hasValidBones = true;
		}

		if (!hasValidBones) continue;


		Vector3 rootbone = player.Mesh->GetSocketLocation(reinterpret_cast<uintptr_t>(player.Mesh), 0);
		Vector2 rootscreen;
		if (!WorldToScreen(rootbone, &rootscreen, player.Loc, player.Rot, player.FOV))
			continue;

		Vector3 headbone = player.Mesh->GetSocketLocation(reinterpret_cast<uintptr_t>(player.Mesh), 10);
		Vector2 headscreen;
		if (!WorldToScreen(headbone, &headscreen, player.Loc, player.Rot, player.FOV))
			continue;


		float BoxHeight = abs(headscreen._y - rootscreen._y);
		float BoxWidth = BoxHeight * 0.75f;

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


		FLinearColor TextColor = FLinearColor(0, 255, 0, 255);


		auto clean = [](const std::string& s)
			{
				return std::string(s.c_str());
			};

		std::string textBuilt =
			clean(player.name) + " [" +
			std::to_string((int)distance) + "m] | " +
			clean(player.wieldeditemname);

		Render::kh->Text(rootscreen._x - 25, rootscreen._y, TextColor, textBuilt);

		float procentage = FMath::Clamp((player.health / player.maxHealth) * 100.0f, 0.0f, 100.0f);
		float animatedHealth = 0.05f;
		Render::kh->DrawHealthBar(rootscreen._x - BoxWidth / 2, rootscreen._y + 15, BoxWidth, 4, procentage);

	}



}
