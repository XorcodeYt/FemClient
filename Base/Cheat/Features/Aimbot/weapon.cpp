#include "weapon.h"
#include "../Helpers/WorldToScreen.h"

void WeaponAimbot::WeaponAimbot::OnStart()
{
	if (running) return;

	ImGui::InsertNotification({ ImGuiToastType_Success, 3000, "Weapon Aimbot Enabled!" });

	running = true;
	calculationWorker = std::thread(&WeaponAimbot::CalculationTick, this);
	applicationWorker = std::thread(&WeaponAimbot::ApplicationTick, this);
}

void WeaponAimbot::WeaponAimbot::OnStop()
{
	running = false;

	if (calculationWorker.joinable())
		calculationWorker.join();

	if (applicationWorker.joinable())
		applicationWorker.join();

	SDK::APlayerCameraManager* CM = Cache::CameraManager;
	if (CM)
		CM->RestoreCameraRotation();
}

bool WeaponAimbot::WeaponAimbot::CanExecute()
{
	SDK::APlayerCameraManager* CM = Cache::CameraManager;
	auto PController = reinterpret_cast<SDK::APlayerController*>(Cache::PlayerController);
	auto player = reinterpret_cast<SDK::AAthenaPlayerCharacter*>(Cache::AcknoledgedPawn);
	std::vector<SDK::AAthenaPlayerCharacter*> players = Cache::Players;

	if (!PController || Players.empty() || !player || !CM || Cache::EPlayerActivity == Enums::EPlayerActivityType::Cannon) return false;

	return true;
}

void WeaponAimbot::WeaponAimbot::CalculationTick()
{
	while (running)
	{
		if (!this->CanExecute())
		{
			std::this_thread::sleep_for(std::chrono::milliseconds(5));
			continue;
		}

		auto PController = reinterpret_cast<SDK::APlayerController*>(Cache::PlayerController);
		auto self = reinterpret_cast<SDK::AAthenaPlayerCharacter*>(Cache::AcknoledgedPawn);

		auto camCache = Cache::CameraCache;
		auto camMgr = Cache::CameraManager;
		auto rootComp = Cache::RootComponent;

		if (!camCache || !camMgr || !rootComp)
		{
			std::this_thread::sleep_for(std::chrono::milliseconds(5));
			continue;
		}

		Vector3 camLoc = camCache->POV.Location;
		Vector3 camRot = camCache->POV.Rotation;
		float camFov = camMgr->GetDefaultFOV();

		if (Players.empty())
		{
			std::this_thread::sleep_for(std::chrono::milliseconds(5));
			continue;
		}

		auto& io = ImGui::GetIO();
		float screenCenterX = io.DisplaySize.x * 0.5f;
		float screenCenterY = io.DisplaySize.y * 0.5f;

		_EntityPlayers closestActor = {};
		float bestDistance = FLT_MAX;
		const auto playerState = Cache::PlayerState;
		const int selfid = playerState->PlayerId();

		std::vector<int> CrewIDS;



		uintptr_t gs = reinterpret_cast<uintptr_t>(Cache::GameState);
		uintptr_t crewService = read<uintptr_t>(gs + Offsets::AthenaGameState::CrewService);
		if (!crewService) continue;

		uintptr_t crews = read<uintptr_t>(crewService + Offsets::ACrewService::Crews);
		if (!crews) continue;

		int crewCount = read<int>(crewService + Offsets::ACrewService::Crews + 0x8);

		for (int i = 0; i < crewCount; i++)
		{
			uintptr_t crew = crews + (i * 0xA0);
			uintptr_t playersData = read<uintptr_t>(crew + Offsets::FCrews::Players);
			int playersCount = read<int>(crew + Offsets::FCrews::Players + 0x8);

			bool isMyCrew = false;
			std::vector<int> tempCrewIDs;

			for (int p = 0; p < playersCount; p++)
			{
				SDK::APlayerState* ps = read<SDK::APlayerState*>(playersData + (p * 0x8));
				if (!ps) continue;

				int playerID = ps->PlayerId();
				tempCrewIDs.push_back(playerID);

				if (playerID == selfid)
				{
					isMyCrew = true;
				}
			}

			if (isMyCrew)
			{
				CrewIDS = tempCrewIDs;
			}
		}

		for (auto& p : Players)
		{
			int playerID = p.actor->PlayerState()->PlayerId();

			auto player = reinterpret_cast<SDK::AAthenaPlayerCharacter*>(p.actor);
			if (player == self) continue;
			if (!SDK::UClass->IsFloatValid(camFov)) continue;

			if (std::find(CrewIDS.begin(), CrewIDS.end(), playerID) != CrewIDS.end())
			{
				continue;
			}


			SDK::USceneComponent* root = player->RootComponent();
			Vector3 Worldpos = root->WorldLocation();
			Vector2 screen;

			if (!WorldToScreen(Worldpos, &screen, camLoc, camRot, camFov))
				continue;

			float dx = screen._x - screenCenterX;
			float dy = screen._y - screenCenterY;
			float distanceToCrosshair = sqrtf(dx * dx + dy * dy);

			if (distanceToCrosshair < bestDistance)
			{
				bestDistance = distanceToCrosshair;
				closestActor = p;
			}
		}

		if (bestDistance == FLT_MAX)
		{
			std::lock_guard<std::mutex> lock(aimDataMutex);
			hasValidTarget = false;
			std::this_thread::sleep_for(std::chrono::milliseconds(5));
			continue;
		}

		SDK::AAthenaPlayerCharacter* TargetPlayer = reinterpret_cast<SDK::AAthenaPlayerCharacter*>(closestActor.actor);
		uintptr_t bestTarget = reinterpret_cast<uintptr_t>(TargetPlayer);

		SDK::UWieldedItemComponent* wieldedItemComponent = self->WieldedItemComponent();
		SDK::AActor* currentlyWieldedItem = wieldedItemComponent->CurrentlyWieldedItem();

		if (!currentlyWieldedItem || !TargetPlayer)
		{
			std::lock_guard<std::mutex> lock(aimDataMutex);
			hasValidTarget = false;
			std::this_thread::sleep_for(std::chrono::milliseconds(5));
			continue;
		}

		SDK::AProjectileService* weapon = reinterpret_cast<SDK::AProjectileService*>(currentlyWieldedItem);
		auto params = weapon->WeaponParameters();
		float reloadDuration = params.ReloadDuration;

		bool isValidWeapon = false;
		float bulletSpeed = 7000.0f;

		if (reloadDuration > 1.65f && reloadDuration < 1.75f)
		{
			bulletSpeed = 15000.0f;
			isValidWeapon = true;
		}
		else if (reloadDuration > 2.05f && reloadDuration < 2.15f)
		{
			bulletSpeed = 10000.0f;
			isValidWeapon = true;
		}
		else if (reloadDuration > 2.25f && reloadDuration < 2.35f)
		{
			bulletSpeed = 30000.0f;
			isValidWeapon = true;
		}

		if (!isValidWeapon)
		{
			std::lock_guard<std::mutex> lock(aimDataMutex);
			hasValidTarget = false;
			std::this_thread::sleep_for(std::chrono::milliseconds(5));
			continue;
		}

		Vector3 targetPos = TargetPlayer->RootComponent()->WorldLocation();

		Vector3 targetVel = { 0, 0, 0 };
		auto now = std::chrono::high_resolution_clock::now();
		auto& history = targetHistoryMap[bestTarget];

		if (history.initialized)
		{
			float dt = std::chrono::duration<float>(now - history.lastSeenTime).count();
			if (dt > 0.001f && dt < 1.0f)
			{
				Vector3 rawVel;
				rawVel.x = (targetPos.x - history.lastPos.x) / dt;
				rawVel.y = (targetPos.y - history.lastPos.y) / dt;
				rawVel.z = (targetPos.z - history.lastPos.z) / dt;

				history.velocity.x = (history.velocity.x * 0.85f) + (rawVel.x * 0.15f);
				history.velocity.y = (history.velocity.y * 0.85f) + (rawVel.y * 0.15f);
				history.velocity.z = (history.velocity.z * 0.85f) + (rawVel.z * 0.15f);
				targetVel = history.velocity;
			}
		}

		history.lastPos = targetPos;
		history.lastSeenTime = now;
		history.initialized = true;

		Vector3 delta = targetPos - camLoc;
		float distance = sqrtf(delta.x * delta.x + delta.y * delta.y + delta.z * delta.z);
		float timeToTarget = distance / bulletSpeed;

		Vector3 predictedPos;
		predictedPos.x = targetPos.x + (targetVel.x * timeToTarget);
		predictedPos.y = targetPos.y + (targetVel.y * timeToTarget);
		predictedPos.z = targetPos.z + (targetVel.z * timeToTarget);

		Vector3 deltaPredicted = predictedPos - camLoc;
		float hyp = sqrtf(deltaPredicted.x * deltaPredicted.x + deltaPredicted.y * deltaPredicted.y);

		FRotator aimRot;
		aimRot.Pitch = atan2f(deltaPredicted.z, hyp) * (180.0f / 3.14159265358979323846f);
		aimRot.Yaw = atan2f(deltaPredicted.y, deltaPredicted.x) * (180.0f / 3.14159265358979323846f);
		aimRot.Roll = 0.f;

		{
			std::lock_guard<std::mutex> lock(aimDataMutex);
			calculatedRotation.x = aimRot.Pitch;
			calculatedRotation.y = aimRot.Yaw;
			calculatedRotation.z = aimRot.Roll;
			hasValidTarget = true;
		}

		for (auto it = targetHistoryMap.begin(); it != targetHistoryMap.end();)
		{
			float timeSinceLastSeen = std::chrono::duration<float>(now - it->second.lastSeenTime).count();
			if (timeSinceLastSeen > 5.0f)
			{
				it = targetHistoryMap.erase(it);
			}
			else
			{
				++it;
			}
		}

		std::this_thread::sleep_for(std::chrono::milliseconds(1));
	}
}

void WeaponAimbot::WeaponAimbot::ApplicationTick()
{
	while (running)
	{
		auto startTime = std::chrono::high_resolution_clock::now();

		SDK::APlayerCameraManager* camMgr = Cache::CameraManager;
		if (!camMgr)
		{
			std::this_thread::sleep_for(std::chrono::milliseconds(1));
			continue;
		}

		Vector3 aimRotation;
		bool shouldAim = false;
		{
			std::lock_guard<std::mutex> lock(aimDataMutex);
			if (hasValidTarget)
			{
				aimRotation = calculatedRotation;
				shouldAim = true;
			}
		}

		float pitch = aimRotation.x * (3.14159265358979323846f / 180.0f);
		float yaw = aimRotation.y * (3.14159265358979323846f / 180.0f);

		if ((GetAsyncKeyState(VK_LBUTTON) & 0x8000) && shouldAim)
		{


			camMgr->SetCameraLocationAndRotation(aimRotation);

			Vector3 loc = { 0,0,0 };

			Cache::AcknoledgedPawn->RootComponent()->SetWorldLocation(loc);
		}

		std::this_thread::sleep_for(std::chrono::milliseconds(1));
	}
}



