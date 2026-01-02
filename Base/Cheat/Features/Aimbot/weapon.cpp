#include "weapon.h"
#include "../Helpers/WorldToScreen.h"

void WeaponAimbot::WeaponAimbot::OnStart()
{
	if (running) return;

	ImGui::InsertNotification({ ImGuiToastType_Success, 3000, "Weapon Aimbot Enabled!" });

	running = true;
	worker = std::thread(&WeaponAimbot::Tick, this);
}

void WeaponAimbot::WeaponAimbot::OnStop()
{
	running = false;

    SDK::APlayerCameraManager* CM = Cache::CameraManager;

    CM->RestoreCameraRotation();

	if (worker.joinable())
		worker.join();
}

bool WeaponAimbot::WeaponAimbot::CanExecute()
{
    SDK::APlayerCameraManager* CM = Cache::CameraManager;

    auto PController = reinterpret_cast<SDK::APlayerController*>(Cache::PlayerController);

    auto player = reinterpret_cast<SDK::AAthenaPlayerCharacter*>(Cache::AcknoledgedPawn);

    std::vector<SDK::AAthenaPlayerCharacter*> players = Cache::Players;

    if (!PController || Players.empty() || !player || !CM) return false;

    return true;
}

void WeaponAimbot::WeaponAimbot::Tick()
{
    while (running)
    {
        if (!this->CanExecute())
        {
            std::this_thread::sleep_for(std::chrono::milliseconds(5));
            continue;
        }

        auto PController = reinterpret_cast<SDK::APlayerController*>(Cache::PlayerController);
        auto self= reinterpret_cast<SDK::AAthenaPlayerCharacter*>(Cache::AcknoledgedPawn);
      
        auto camCache = Cache::CameraCache;
        auto camMgr = Cache::CameraManager;
        auto rootComp = Cache::RootComponent;

        if (!camCache || !camMgr || !rootComp)
            continue;

        Vector3 camLoc = camCache->POV.Location;
        Vector3 camRot = camCache->POV.Rotation;
        float camFov = camMgr->GetDefaultFOV();

        //get closqest to crosshair for now we do that
        if (Players.empty())
            continue;

        auto& io = ImGui::GetIO();
        float screenCenterX = io.DisplaySize.x * 0.5f;
        float screenCenterY = io.DisplaySize.y * 0.5f;

        _EntityPlayers closestActor = {};
        float bestDistance = FLT_MAX;

        for (auto& p : Players)
        {
            auto player = reinterpret_cast<SDK::AAthenaPlayerCharacter*>(p.actor);

            if (player == self) continue;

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

        SDK::AAthenaPlayerCharacter* TargetPlayer = reinterpret_cast<SDK::AAthenaPlayerCharacter*>(closestActor.actor);

        SDK::UWieldedItemComponent* wieldedItemComponent = self->WieldedItemComponent();

        SDK::AActor* currentlyWieldedItem = wieldedItemComponent->CurrentlyWieldedItem();

        int id = currentlyWieldedItem->Index();
        Cache::GNames->GetNameByIndex(id);

        SDK::AProjectileService* weapon =
            reinterpret_cast<SDK::AProjectileService*>(currentlyWieldedItem);

        auto params = weapon->WeaponParameters();

        uintptr_t weaponBase = reinterpret_cast<uintptr_t>(currentlyWieldedItem);

        float reloadDuration = params.ReloadDuration;

        float bulletSpeed = 7000.0f;
        if (reloadDuration > 1.65f && reloadDuration < 1.75f)
            bulletSpeed = 15000.0f;
        else if (reloadDuration > 2.05f && reloadDuration < 2.15f)
            bulletSpeed = 10000.0f;
        else if (reloadDuration > 2.25f && reloadDuration < 2.35f)
            bulletSpeed = 30000.0f;

        if (TargetPlayer || currentlyWieldedItem)
        {
            Vector3 targetPos = TargetPlayer->RootComponent()->WorldLocation();
            Vector3 targetVel = TargetPlayer->CharacterMovement()->Velocity();

            Vector3 toTarget = targetPos - camLoc;
            float distance = sqrtf(
                toTarget.x * toTarget.x +
                toTarget.y * toTarget.y +
                toTarget.z * toTarget.z
            );

            float travelTime = distance / bulletSpeed;
            Vector3 predictedPos = targetPos + (targetVel * travelTime);

            Vector3 delta = predictedPos - camLoc;
            float hyp = sqrtf(delta.x * delta.x + delta.y * delta.y);

            FRotator aimRot;
            aimRot.Pitch = atan2f(delta.z, hyp) * (180.0f / 3.14159265358979323846f);
            aimRot.Yaw = atan2f(delta.y, delta.x) * (180.0f / 3.14159265358979323846f);
            aimRot.Roll = 0.f;

            if ((GetAsyncKeyState(VK_RBUTTON) & 0x8000) && (aimRot.Pitch != 0.f || aimRot.Yaw != 0.f))
            {
                camMgr->WriteCameraRotation(aimRot);
            }
            else
            {
                camMgr->RestoreCameraRotation();
            }

        }
        else {
            camMgr->RestoreCameraRotation();
        }

        std::this_thread::sleep_for(std::chrono::milliseconds(1));
    }
}
