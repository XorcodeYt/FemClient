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

		uintptr_t wieldedItemComponent = read<uintptr_t>(reinterpret_cast<uintptr_t>(Cache::AcknoledgedPawn) + Offsets::AAthenaCharacter::WieldedItemComponent);

		uintptr_t currentlyWieldedItem = read<uintptr_t>(wieldedItemComponent + Offsets::UWieldedItemComponent::CurrentlyWieldedItem);

		uintptr_t weaponParams = read<uintptr_t>(currentlyWieldedItem + Offsets::AProjectileWeapon::WeaponParameters);

		float reloadDuration = read<float>(currentlyWieldedItem + Offsets::AProjectileWeapon::WeaponParameters + Offsets::WeaponParameters::ReloadDuration);

		uintptr_t ProjectileCooldownService = read<uintptr_t>(reinterpret_cast<uintptr_t>(Cache::GameState) + Offsets::AthenaGameState::ProjectileCooldownService);

		uintptr_t ProjectileCooldownServiceSettings = read<uintptr_t>(ProjectileCooldownService + Offsets::ProjectileCooldownService::ProjectileCooldownServiceSettings);

		if (std::fabs(reloadDuration - 2.1f) < 0.05f ||
			std::fabs(reloadDuration - 2.3f) < 0.05f ||
			std::fabs(reloadDuration - 1.7f) < 0.05f)
		{
			write<float>(currentlyWieldedItem + Offsets::AProjectileWeapon::WeaponParameters + Offsets::WeaponParameters::IntoAimingDuration, config::WeaponMods::FastScope ? 0.0f : 0.2f);
			write<float>(currentlyWieldedItem + Offsets::AProjectileWeapon::WeaponParameters + Offsets::WeaponParameters::RecoilDuration, config::WeaponMods::FastReload ? 0.0f : 0.6f);
			write<float>(currentlyWieldedItem + Offsets::AProjectileWeapon::WeaponParameters + Offsets::WeaponParameters::EquipDuration, config::WeaponMods::QuickSwap ? 0.0f : 1.0f);
			write<float>(currentlyWieldedItem + Offsets::AProjectileWeapon::WeaponParameters + Offsets::WeaponParameters::SecondsUntilZoomStarts, config::WeaponMods::FastZoom ? 0.0f : 0.2f);
			write<float>(ProjectileCooldownServiceSettings + Offsets::ProjectileCooldownServiceSettings::ProjectileCooldownTime, config::WeaponMods::FastShoot ? 0.0001f : 1.0f);
		}

		std::this_thread::sleep_for(std::chrono::milliseconds(1));
	}
}