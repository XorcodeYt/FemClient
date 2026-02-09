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

	if (!PController || Ships.empty() || !player || !CM || Cache::EPlayerActivity != 2) return false;

	return true;
}


void FindRealRotationOffsets(uintptr_t cannonPtr) {
	// Better method: Look for SENSIBLE rotation values
	uint8_t buffer[0x2000];
	driver::read_physical_memory((PVOID)cannonPtr, buffer, sizeof(buffer));

	printf("Scanning for valid rotation values...\n");
	printf("Looking for values between -180 and 180 or 0 and 360\n\n");

	// Check what's already in memory (current rotation)
	for (int offset = 0x700; offset < 0x1000; offset += 4) {
		float value;
		memcpy(&value, buffer + offset, sizeof(float));

		// Valid rotation ranges:
		// Pitch: Usually -90 to 90 (or 0 to 360)
		// Yaw: 0 to 360 (or -180 to 180)

		if (!isnan(value) && isfinite(value)) {
			if ((value >= -180.0f && value <= 180.0f) ||
				(value >= 0.0f && value <= 360.0f)) {

				printf("Valid rotation candidate at offset 0x%X: %f\n", offset, value);
			}
		}
	}

	printf("\n=== Now rotate and I'll detect CHANGES ===\n");

	// Save current values
	std::map<int, float> initialValues;
	for (int offset = 0x700; offset < 0x1000; offset += 4) {
		float value;
		memcpy(&value, buffer + offset, sizeof(float));
		initialValues[offset] = value;
	}

	// Wait for rotation
	printf("Rotate cannon now (waiting 5 seconds)...\n");
	Sleep(5000);

	// Read again
	uint8_t buffer2[0x2000];
	driver::read_physical_memory((PVOID)cannonPtr, buffer2, sizeof(buffer2));

	// Compare
	printf("\n=== Changes detected ===\n");
	for (int offset = 0x700; offset < 0x1000; offset += 4) {
		float oldVal = initialValues[offset];
		float newVal;
		memcpy(&newVal, buffer2 + offset, sizeof(float));

		// Only check sensible values
		if (!isnan(oldVal) && !isnan(newVal) &&
			isfinite(oldVal) && isfinite(newVal)) {

			float diff = fabs(oldVal - newVal);

			// Valid rotation change detection
			if (diff > 0.01f && diff < 180.0f) {  // Reasonable rotation change
				printf("Changed at 0x%X: %f -> %f (diff: %f)\n",
					offset, oldVal, newVal, diff);

				// Try to identify axis
				if (diff > 45.0f) {
					printf("  ^ Likely YAW (large movement)\n");
				}
				else if (diff > 1.0f && diff < 45.0f) {
					printf("  ^ Likely PITCH (smaller movement)\n");
				}
			}
		}
	}
}



void ForceAimCannon(uintptr_t cannon)
{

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

		auto& io = ImGui::GetIO();
		float screenCenterX = io.DisplaySize.x * 0.5f;
		float screenCenterY = io.DisplaySize.y * 0.5f;
		_EntityShips closestActor = {};
		float bestDistance = FLT_MAX;
		std::vector<_EntityShips> localShips;
		std::vector<_EntityCannon> localCannon;
		{
			// Use mutex if available, otherwise this is unsafe!
			 localShips = Ships; // Copy
			 localCannon = Cannon; // Copy
		}

		for (auto& p : localShips)
		{
			auto player = reinterpret_cast<SDK::AShip*>(p.actor);
			//if (player == self) continue; // ADD LOGIC TO NOT AIM AT OUR SHIP

		//	if (!SDK::UClass->IsFloatValid(camFov)) continue;
			SDK::USceneComponent* root = player->RootComponent();
			Vector3 Worldpos = root->WorldLocation();
			Vector2 screen;
			WorldToScreen(Worldpos, &screen, camLoc, camRot, camFov);
			
			float dx = screen._x - screenCenterX;
			float dy = screen._y - screenCenterY;
			float distanceToCrosshair = sqrtf(dx * dx + dy * dy);
			if (distanceToCrosshair < bestDistance)
			{
				bestDistance = distanceToCrosshair;
				closestActor = p;
			}
		}

		//if (bestDistance == FLT_MAX)
		//{
		//	continue;
		//}



		for (auto& actor : localCannon)
		{


			auto* cannon = reinterpret_cast<SDK::ACannon*>(actor.actor);
		//	FindRealRotationOffsets(reinterpret_cast<uintptr_t>(actor.actor));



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

			CannonAimbotLogicCache::TargetPosition = predicted;

			auto* cam = reinterpret_cast<SDK::APawn*>(actor.actor)->Controller()->PlayerCameraManager();

			if ((GetAsyncKeyState(VK_RBUTTON) & 0x8000))
			{
				FRotator& aimRot = low;
				uintptr_t c = reinterpret_cast<uintptr_t>(cannon);

				float currentPitch = read<float>(c + 0x7B8);  // ServerPitch
				float currentYaw = read<float>(c + 0x7BC);    // ServerYaw
				FRotator currentCannonAim = { currentPitch, currentYaw, 0 };


				SDK::USceneComponent* root = actor.root;
				FRotator rotation = root->WorldRotation();

				low.Clamp();
				low -= currentCannonAim;
				low.Clamp();


		//		std::cout << "Writing Input/Angles!" << std::endl;



		//		std::cout << "low Pitch: " << low.Pitch << std::endl;
		//		std::cout << "low Yaw: " << low.Yaw << std::endl;

//
		//		write<float>((uintptr_t)actor.actor + 0x5a0, low.Pitch);  /
			//	write<float>((uintptr_t)actor.actor + 0x5a4, low.Yaw);  

				cam->SetCameraLocationAndRotation(Vector3(predicted));

			//	write<float>(c + 0x5F0, deltaPitch / 45.0f);  
			//	write<float>(c + 0x5F4, deltaYaw / 90.0f);
			}
			else
			{
				cam->RestoreCameraRotation();

			}
		}




		std::this_thread::sleep_for(std::chrono::milliseconds(1));

	}
}
