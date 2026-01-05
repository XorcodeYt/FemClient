#include "cannon.h"
#include "../Helpers/WorldToScreen.h"

void CannonAimbot::CannonAimbot::OnStart()
{
	if (running) return;

	ImGui::InsertNotification({ ImGuiToastType_Success, 3000, "Cannon Aimbot Enabled!" });

	running = true;
	worker = std::thread(&CannonAimbot::Tick, this);
}

void CannonAimbot::CannonAimbot::OnStop()
{
	running = false;

	SDK::APlayerCameraManager* CM = Cache::CameraManager;

	CM->RestoreCameraRotation();

	if (worker.joinable())
		worker.join();
}

bool CannonAimbot::CannonAimbot::CanExecute()
{
	SDK::APlayerCameraManager* CM = Cache::CameraManager;

	auto PController = reinterpret_cast<SDK::APlayerController*>(Cache::PlayerController);

	auto player = reinterpret_cast<SDK::AAthenaPlayerCharacter*>(Cache::AcknoledgedPawn);

	std::vector<SDK::AAthenaPlayerCharacter*> players = Cache::Players;


	auto AttachedParent = Cache::RootComponent->AttachParent();
	int attachParentIndex = AttachedParent->Index();
	std::string attachParentName = Cache::GNames->GetNameByIndex(attachParentIndex);


	if (!PController || Ships.empty() || !player || !CM || attachParentName != "BaseMesh") return false;

	return true;
}

void CannonAimbot::CannonAimbot::Tick()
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
			continue;
		Vector3 camLoc = camCache->POV.Location;
		Vector3 camRot = camCache->POV.Rotation;
		float camFov = camMgr->GetDefaultFOV();
		if (Players.empty())
			continue;
		auto& io = ImGui::GetIO();
		float screenCenterX = io.DisplaySize.x * 0.5f;
		float screenCenterY = io.DisplaySize.y * 0.5f;
		_EntityShips closestActor = {};
		float bestDistance = FLT_MAX;


		for (auto& p : Ships)
		{
			auto player = reinterpret_cast<SDK::AShip*>(p.actor);
			//if (player == self) continue; // ADD LOGIC TO NOT AIM AT OUR SHIP

			if (!SDK::UClass->IsFloatValid(camFov)) continue;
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
			continue;
		}



		SDK::AShip* TargetShip = reinterpret_cast<SDK::AShip*>(closestActor.actor);
		uintptr_t bestTarget = reinterpret_cast<uintptr_t>(TargetShip);
		FRotator low, high;
		Vector3 predicted{};


		SDK::UChildActorComponent* ShipMovementProxyComponent = TargetShip->ShipMovementProxyComponent();
		SDK::AActor* ChildActor = ShipMovementProxyComponent->ChildActor();
		auto* proxy = reinterpret_cast<SDK::AShipMovementProxy*>(ChildActor);

		auto ShipMovement = proxy->ShipMovement();


		Vector3 TargetPosition = TargetShip->RootComponent()->WorldLocation();
		Vector3 PlayerPosition = Cache::RootComponent->WorldLocation();
		Vector3 ClosestTargetShipVelocityLinear = ShipMovement.Movement.LinearVelocity;
		Vector3 ClosestTargetShipVelocityAngular = ShipMovement.Movement.AngularVelocity;
		Vector3 halfA(0.f, 0.f, 0.5f * 981.f * CannonBall_Gravity);


		int PredictedTargetLocation = OutSDK::CannonLogic->AimAtMovingTarget(TargetPosition, ClosestTargetShipVelocityLinear, CannonBall_Speed, CannonBall_Gravity, PlayerPosition, CannonAimbotLogicCache::ClosestShipSpeed, low, high, halfA, predicted);


		if (PredictedTargetLocation > 0 && TargetShip)
		{
			CannonAimbotLogicCache::TargetPosition = predicted;

			if ((GetAsyncKeyState(VK_RBUTTON) & 0x8000))
			{
				MoveTo(predicted.x, predicted.y);
			}
		}
	}
}
