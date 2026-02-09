#include "ItemSize.h"

void ItemSize::ItemSize::OnStart()
{
	if (running) return;

	ImGui::InsertNotification({ ImGuiToastType_Success, 3000, "Item size changer Enabled!" });

	running = true;
	worker = std::thread(&ItemSize::Tick, this);
}

void ItemSize::ItemSize::OnStop()
{
	running = false;

	if (worker.joinable())
		worker.join();
}

void ItemSize::ItemSize::Tick()
{
	while (running)
	{
		SDK::AAthenaPlayerCharacter* Player = reinterpret_cast<SDK::AAthenaPlayerCharacter*>(Cache::AcknoledgedPawn);

		SDK::UWieldedItemComponent* wieldedItemComponent = (SDK::UWieldedItemComponent*)Player->WieldedItemComponent();

		SDK::AActor* currentlyWieldedItem = wieldedItemComponent->CurrentlyWieldedItem();

		uintptr_t item = reinterpret_cast<uintptr_t>(currentlyWieldedItem);

		SDK::USkeletalMeshComponent* mesh = read<SDK::USkeletalMeshComponent*>(item + 0x408);

		mesh->ResizeMesh(config::Visuals::ItemSize);

		std::this_thread::sleep_for(std::chrono::milliseconds(50));
	}
}