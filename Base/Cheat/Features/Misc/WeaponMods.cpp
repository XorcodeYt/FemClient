#include "WeaponMods.h"

void WeaponMods::WeaponMods::OnStart()
{
	if (running) return;

	ImGui::InsertNotification({ ImGuiToastType_Success, 3000, "Weapon Mods Enabled!" });

	running = true;
	worker = std::thread(&WeaponMods::Tick, this);
}

void WeaponMods::WeaponMods::OnStop()
{
	running = false;

	if (worker.joinable())
		worker.join();
}

bool WeaponMods::WeaponMods::CanExecute()
{
	auto Player = reinterpret_cast<SDK::AAthenaPlayerCharacter*>(Cache::AcknoledgedPawn);

	if (Player) return true;

	player = Player;

	return false;
}

void WeaponMods::WeaponMods::Tick()
{
	while (running)
	{
		if (!this->CanExecute())
		{
			std::this_thread::sleep_for(std::chrono::milliseconds(5));
			continue;
		}

		SDK::AAthenaPlayerCharacter* Player = reinterpret_cast<SDK::AAthenaPlayerCharacter*>(Cache::AcknoledgedPawn);

		SDK::UWieldedItemComponent* wieldedItemComponent = (SDK::UWieldedItemComponent*)Player->WieldedItemComponent();

		SDK::AActor* currentlyWieldedItem = wieldedItemComponent->CurrentlyWieldedItem();

		int id = currentlyWieldedItem->Index();

		SDK::AProjectileService* weapon = reinterpret_cast<SDK::AProjectileService*>(currentlyWieldedItem);


		auto params = weapon->WeaponParameters();

		uintptr_t weaponBase = reinterpret_cast<uintptr_t>(currentlyWieldedItem);

		float reloadDuration = params.ReloadDuration;

		float projectileDamage = params.ProjectileDamage;

		uintptr_t ProjectileCooldownService = read<uintptr_t>(reinterpret_cast<uintptr_t>(Cache::GameState) + Offsets::AthenaGameState::ProjectileCooldownService);

		uintptr_t ProjectileCooldownServiceSettings = read<uintptr_t>(ProjectileCooldownService + Offsets::ProjectileCooldownService::ProjectileCooldownServiceSettings);

		if (std::fabs(reloadDuration - 2.1f) < 0.05f ||
			std::fabs(reloadDuration - 2.3f) < 0.05f ||
			std::fabs(reloadDuration - 1.7f) < 0.05f)
		{
			write<float>(weaponBase + Offsets::AProjectileWeapon::WeaponParameters + Offsets::WeaponParameters::IntoAimingDuration, config::WeaponMods::FastScope ? 0.0f : 0.2f);
			write<float>(weaponBase + Offsets::AProjectileWeapon::WeaponParameters + Offsets::WeaponParameters::RecoilDuration, config::WeaponMods::FastReload ? 0.0f : 0.6f);
			write<float>(weaponBase + Offsets::AProjectileWeapon::WeaponParameters + Offsets::WeaponParameters::EquipDuration, config::WeaponMods::QuickSwap ? 0.0f : 1.0f);
			write<float>(weaponBase + Offsets::AProjectileWeapon::WeaponParameters + Offsets::WeaponParameters::SecondsUntilZoomStarts, config::WeaponMods::FastZoom ? 0.0f : 0.2f);
			write<float>(ProjectileCooldownServiceSettings + Offsets::ProjectileCooldownServiceSettings::ProjectileCooldownTime, config::WeaponMods::FastShoot ? 0.0001f : 1.0f);

			uintptr_t ammoParams = weaponBase + Offsets::AProjectileWeapon::WeaponParameters + Offsets::WeaponParameters::AmmoParams;

			SDK::LinearColor defaultColor = SDK::LinearColor { 1.5, 1.1, 0.45, 1 };
			SDK::LinearColor customColor = SDK::LinearColor{ };

			customColor.R = config::WeaponMods::BulletColor.x;
			customColor.G = config::WeaponMods::BulletColor.y;
			customColor.B = config::WeaponMods::BulletColor.z;
			customColor.A = config::WeaponMods::BulletColor.w;

			write<SDK::LinearColor>(ammoParams + Offsets::WeaponProjectileParams::Color, config::WeaponMods::BulletColorEnabled ? customColor : defaultColor);

			if (config::WeaponMods::BullerTracer)
			{
				write<float>(ammoParams + 0x0C, 3.0f);
				write<float>(ammoParams + 0x08, 10.0f);
				write<float>(ammoParams + 0x44, 20.0f);
				write<float>(ammoParams + 0x14, 10.0f);
				write<float>(ammoParams + 0x18, 0.0f);
				write<float>(ammoParams + 0x1C, 0.0f);
				write<float>(ammoParams + 0x20, 0.0f);
				write<INT32>(ammoParams + 0xD8, 1);
			}
			else
			{
				// Blunderbuss
				if (fabs(reloadDuration - 2.1f) < 0.15f)
				{
					write<float>(ammoParams + 0x0C, 0.50f);
					write<float>(ammoParams + 0x08, 1.00f);
					write<float>(ammoParams + 0x44, 1.00f);
					write<float>(ammoParams + 0x14, 0.00f);
					write<float>(ammoParams + 0x18, 1.00f);
					write<float>(ammoParams + 0x1C, 0.30f);
					write<float>(ammoParams + 0x20, 0.10f);
					write<INT32>(ammoParams + 0xD8, 0);
				}
				// Snipe
				else if (fabs(reloadDuration - 2.3f) < 0.15f)
				{
					write<float>(ammoParams + 0x0C, 0.50f);
					write<float>(ammoParams + 0x08, 4.00f);
					write<float>(ammoParams + 0x44, 1.00f);
					write<float>(ammoParams + 0x14, 0.85f);
					write<float>(ammoParams + 0x18, 1.00f);
					write<float>(ammoParams + 0x1C, 0.30f);
					write<float>(ammoParams + 0x20, 0.10f);
					write<INT32>(ammoParams + 0xD8, 0);
				}
				// Pistol
				else if (fabs(reloadDuration - 1.7f) < 0.15f)
				{
					write<float>(ammoParams + 0x0C, 0.50f);
					write<float>(ammoParams + 0x08, 4.00f);
					write<float>(ammoParams + 0x44, 1.00f);
					write<float>(ammoParams + 0x14, 0.50f);
					write<float>(ammoParams + 0x18, 1.00f);
					write<float>(ammoParams + 0x1C, 0.30f);
					write<float>(ammoParams + 0x20, 0.10f);
					write<INT32>(ammoParams + 0xD8, 0);
				}
			}

			SDK::USkeletalMeshComponent* mesh1 = read<SDK::USkeletalMeshComponent*>(weaponBase + 0x408);
			SDK::USkeletalMeshComponent* mesh3 = read<SDK::USkeletalMeshComponent*>(weaponBase + 0x410);

			mesh1->Wireframe(config::WeaponMods::Wireframe);
			mesh3->Wireframe(config::WeaponMods::Wireframe);
		}	

		Vector3 lastAppliedOffset = { 0,0,0 };

		std::this_thread::sleep_for(std::chrono::milliseconds(1));
	}
}	