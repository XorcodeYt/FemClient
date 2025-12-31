#include "StormESP.h"
#include "../Helpers/WorldToScreen.h"
#include "../Helpers/Render.h"

void StormESP::StormESP::OnStart()
{
	if (running) return;


	running = true;
	worker = std::thread(&StormESP::Tick, this);
}

void StormESP::StormESP::OnStop()
{
	running = false;

	if (worker.joinable())
		worker.join();
}

bool StormESP::StormESP::CanExecute()
{
	auto PController = reinterpret_cast<SDK::APlayerController*>(Cache::PlayerController);

	auto player = reinterpret_cast<SDK::AAthenaPlayerCharacter*>(Cache::AcknoledgedPawn);

	if (!PController || Storm.empty() || !player) return false;

	return true;
}

void StormESP::StormESP::Tick()
{
	while (running)
	{
		std::vector<StormRenderData> temp;

		if (!CanExecute())
		{
			temp.clear();
			std::this_thread::sleep_for(std::chrono::milliseconds(5));
			continue;
		}


		auto camCache = Cache::CameraCache;
		auto camMgr = Cache::CameraManager;
		auto rootComp = Cache::RootComponent;

		if (!camCache || !camMgr || !rootComp)
			continue;

		Vector3 camLoc = camCache->POV.Location;
		Vector3 camRot = camCache->POV.Rotation;
		float camFov = camMgr->GetDefaultFOV();

		for (auto& actor : Storm)
		{
			if (!SDK::UClass->IsFloatValid(camFov)) continue;


			auto storm = reinterpret_cast<SDK::AStorm*>(actor.actor);


			if (!reinterpret_cast<uintptr_t>(storm))
				continue;

			SDK::USceneComponent* root = storm->RootComponent();
			if (!reinterpret_cast<uintptr_t>(root))
				continue;


			StormRenderData data;

			data.pawn = storm;
			data.root = root;
			data.FOV = camFov;
			data.Loc = camLoc;
			data.Rot = camRot;

			temp.push_back(data);
		}


		{
			std::lock_guard<std::mutex> lock(RenderMutex);
			RenderStorm.swap(temp);
		}

		std::this_thread::sleep_for(std::chrono::milliseconds(5));

	}
}

void StormESP::StormESP::Render()
{
	std::vector<StormRenderData> local;

	{
		std::lock_guard<std::mutex> lock(RenderMutex);
		local = RenderStorm;
	}
	auto draw = ImGui::GetBackgroundDrawList();


	for (auto& storm : local)
	{
		Vector3 world = storm.root->WorldLocation();


		if (!SDK::UClass->IsVector3Valid(world))
			continue;

		Vector2 screen;
		if (!WorldToScreen(world, &screen, storm.Loc, storm.Rot, storm.FOV))
			continue;

		float distance = Cache::RootComponent->WorldLocation().Distance(world) / 100;


		FLinearColor col = FLinearColor(255, 255, 255, 255);

		std::string builtText = "Storm [" + std::to_string((int)distance) + "m]";

		Render::kh->Text(screen._x, screen._y, col, builtText);
	}
}
