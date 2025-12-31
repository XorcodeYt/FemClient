#include "WorldEventsESP.h"
#include "../Helpers/WorldToScreen.h"
#include "../Helpers/Render.h"

void WorldEventESP::WorldEventESP::OnStart()
{
	if (running) return;


	running = true;
	worker = std::thread(&WorldEventESP::Tick, this);
}

void WorldEventESP::WorldEventESP::OnStop()
{
	running = false;

	if (worker.joinable())
		worker.join();
}

bool WorldEventESP::WorldEventESP::CanExecute()
{
	auto PController = reinterpret_cast<SDK::APlayerController*>(Cache::PlayerController);

	auto player = reinterpret_cast<SDK::AAthenaPlayerCharacter*>(Cache::AcknoledgedPawn);

	if (!PController || WorldEvents.empty() || !player) return false;

	return true;
}

void WorldEventESP::WorldEventESP::Tick()
{
	while (running)
	{
		std::vector<WorldEventRenderData> temp;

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

		for (auto& actor : WorldEvents)
		{
			if (!SDK::UClass->IsFloatValid(camFov)) continue;


			auto event = reinterpret_cast<SDK::AActor*>(actor.actor);


			if (!reinterpret_cast<uintptr_t>(event))
				continue;

			SDK::USceneComponent* root = event->RootComponent();
			if (!reinterpret_cast<uintptr_t>(root))
				continue;


			WorldEventRenderData data;

			data.pawn = event;
			data.root = root;
			data.FOV = camFov;
			data.Loc = camLoc;
			data.Rot = camRot;
			data.CorrectName = SDK::UClass->EventNameFromBluePrint(actor.name);

			temp.push_back(data);
		}


		{
			std::lock_guard<std::mutex> lock(RenderMutex);
			RenderEvents.swap(temp);
		}

		std::this_thread::sleep_for(std::chrono::milliseconds(5));

	}
}

void WorldEventESP::WorldEventESP::Render()
{
	std::vector<WorldEventRenderData> local;

	{
		std::lock_guard<std::mutex> lock(RenderMutex);
		local = RenderEvents;
	}


	for (auto& Event : local)
	{
		Vector3 world = Event.root->WorldLocation();


		if (!SDK::UClass->IsVector3Valid(world))
			continue;

		Vector2 screen;
		if (!WorldToScreen(world, &screen, Event.Loc, Event.Rot, Event.FOV))
			continue;

		float distance = Cache::RootComponent->WorldLocation().Distance(world) / 100;


		FLinearColor col = FLinearColor(255, 255, 255, 255);

		std::string builtText = Event.CorrectName + " [" + std::to_string((int)distance) + "m]";

		Render::kh->DrawTextWithRoundedBackground(builtText.c_str(), ImVec2(screen._x, screen._y), col, 5);
	}
}

