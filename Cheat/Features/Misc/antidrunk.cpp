#include "antidrunk.h"

void AntiDrunk::AntiDrunk::OnStart()
{
	if (running) return;

	ImGui::InsertNotification({ ImGuiToastType_Success, 3000, "Anti Drunk Enabled!" });

	running = true;
	worker = std::thread(&AntiDrunk::Tick, this);
}

void AntiDrunk::AntiDrunk::OnStop()
{
	running = false;

	if (worker.joinable())
		worker.join();
}

bool AntiDrunk::AntiDrunk::CanExecute()
{
	auto Player = reinterpret_cast<SDK::AAthenaPlayerCharacter*>(Cache::AcknoledgedPawn);

	if (Player) return true;

	return false;
}

void AntiDrunk::AntiDrunk::Tick()
{
	while (running)
	{

		if (!this->CanExecute())
		{
			std::this_thread::sleep_for(std::chrono::milliseconds(5));
			continue;
		}

		auto player = reinterpret_cast<SDK::AAthenaPlayerCharacter*>(Cache::AcknoledgedPawn);

		auto drunknesscomp = player->DrunkennessComponent();
		if (!drunknesscomp) continue;

		drunknesscomp->SetTargetDrunkenness(0);
		drunknesscomp->SetCurrentDrunkenness(0);
		


		std::this_thread::sleep_for(std::chrono::milliseconds(5));

	}
}
