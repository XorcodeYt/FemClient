#include "WorldEditor.h"

void WorldEditor::WorldEditor::OnStart()
{
	if (running) return;

	ImGui::InsertNotification({ ImGuiToastType_Success, 3000, "World Editor Enabled!" });

	running = true;
	worker = std::thread(&WorldEditor::Tick, this);
}

void WorldEditor::WorldEditor::OnStop()
{
	running = false;

	if (worker.joinable())
		worker.join();
}

bool WorldEditor::WorldEditor::CanExecute()
{
	auto Player = reinterpret_cast<SDK::AAthenaPlayerCharacter*>(Cache::AcknoledgedPawn);

	if (Player) return true;

	return false;

}

void WorldEditor::WorldEditor::Tick()
{
	while (running)
	{
		if (!this->CanExecute())
		{
			std::this_thread::sleep_for(std::chrono::milliseconds(5));
			continue;
		}

		for (auto& LC : LightingController)
		{
			auto controller = reinterpret_cast<SDK::ALightingController*>(LC.actor);

			if (config::Misc::TimeChanger)
			{
				controller->SetFixedTimeOfDay(true);
				controller->SetTime(config::Misc::timevalue);
			}

			//std::cout << SkyComponent << std::endl;
			//auto SkyComponent = controller->SkyLight();
			//controller->SetSkyLight(0);
			/*write<FColor>(reinterpret_cast<uintptr_t>(SkyComponent) + 0x2e8, FColor(255, 0, 0, 255));
			write<float>(reinterpret_cast<uintptr_t>(SkyComponent) + 0x2e4, 999);
			printf("Read back: %d %d %d %d\n", LightColor.R, LightColor.G, LightColor.B, LightColor.A);
			write<FColor>(reinterpret_cast<uintptr_t>(controller) + 0x7a0 + 0x324, FColor(255, 0, 255, 255));*/


			//uintptr_t StaticMesh = read<uintptr_t>(SkyDome + 0x5b8);
			//write<bool>(StaticMesh + 0x660, true);
			//TArray<SDK::UMaterialInterface*> Materials;
			//Materials.Base = StaticMesh + 0x48;

			//for (int i = 0; i < Materials.Length(); i++)
			//{
			//	uintptr_t Material = reinterpret_cast<uintptr_t>(Materials.GetById(i));

			//	std::cout << "Num Of Materials: " << Materials.Length() << std::endl;
			//	std::cout << "Material Addr: " << Material << std::endl;


			//	write<
			//}

			TArray<SDK::ULightingControllerSettings*> Settings = controller->LightingSettings();
			for (int j = 0; j < Settings.Length(); j++)
			{
				auto ptr = Settings.GetById(j);

				if (config::Misc::RemoveFog)
					ptr->SetFogMaxOpacityCurve(0);

				if (config::Misc::RemoveClouds)
				{
					ptr->SetCloudSunlightScaleCurve(0);
					ptr->SetCloudGlobalPressureCurve(0);
					ptr->SetCloudRimlightScaleCurve(0);
					ptr->SetCloudSkylightScaleCurve(0);
				}

				if (config::Misc::RemoveSky)
				{

					ptr->SetSkyLightIntensityCurve(0);
					ptr->SetSkyDomeAuraBrightnessCurve(0);
				}



				if (config::Misc::RemoveUnderwaterFog)
					ptr->SetFogUnderwaterMaxOpacityStatic(0.f);

				
				//write<uintptr_t>(reinterpret_cast<uintptr_t>(ptr) + 0x208, IM_COL32(1.f, 1.f, 1.f, 1.f));

				//write<FLinearColor>(reinterpret_cast<uintptr_t>(ptr) + 0x208, FLinearColor(255, 0, 0, 255));
			}

		}

		std::this_thread::sleep_for(std::chrono::milliseconds(5));

	}
}
