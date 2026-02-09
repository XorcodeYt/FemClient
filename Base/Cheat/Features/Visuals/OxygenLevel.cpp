#include "OxygenLevel.h"

void OxygenLevel::OxygenLevel::OnStart()
{
	if (running) return;

	ImGui::InsertNotification({ ImGuiToastType_Success, 3000, "Oxygen Level Enabled!" });

	running = true;
	worker = std::thread(&OxygenLevel::Tick, this);
}

void OxygenLevel::OxygenLevel::OnStop()
{
	running = false;

	if (worker.joinable())
		worker.join();
}

bool OxygenLevel::OxygenLevel::CanExecute()
{
	auto Player = reinterpret_cast<SDK::AAthenaPlayerCharacter*>(Cache::AcknoledgedPawn);

	if (Player) return true;

	return false;
}

void OxygenLevel::OxygenLevel::Tick()
{
	while (running)
	{
		std::vector<OxygenLevelRenderData> temp;

		if (!this->CanExecute())
		{
			std::this_thread::sleep_for(std::chrono::milliseconds(5));
			continue;
		}

		auto Player = reinterpret_cast<SDK::AAthenaPlayerCharacter*>(Cache::AcknoledgedPawn);

		if ((Player->CharacterMovement()->MovementMode() == Enums::EMovementMode::MOVE_Swimming) || (Player->CharacterMovement()->MovementMode() == Enums::EMovementMode::MOVE_Custom))
		{

			OxygenLevelRenderData data;

			data.Level = Player->DrowningComponent()->OxygenLevel();
			data.pawn = Player;


			temp.push_back(data);

		}

		std::this_thread::sleep_for(std::chrono::milliseconds(5));

		{
			std::lock_guard<std::mutex> lock(RenderMutex);
			RenderOxygen.swap(temp);
		}
	}



}

void OxygenLevel::OxygenLevel::Render()
{
	std::vector<OxygenLevelRenderData> local;

	{
		std::lock_guard<std::mutex> lock(RenderMutex);
		local = RenderOxygen;
	}

	for (auto& oxygenlevel : local)
	{


		if ((oxygenlevel.pawn->CharacterMovement()->MovementMode() == Enums::EMovementMode::MOVE_Swimming) || (oxygenlevel.pawn->CharacterMovement()->MovementMode() == Enums::EMovementMode::MOVE_Custom))

		{

			float OxygenLevelMultiplied = oxygenlevel.Level * 100.0f;

			ImDrawList* draw = ImGui::GetBackgroundDrawList();
			ImVec2 screen = ImGui::GetIO().DisplaySize;

			// Bar dimensions (bigger)
			float barWidth = 300.0f;
			float barHeight = 25.0f;
			float x = (screen.x - barWidth) * 0.5f;   // center horizontally
			float y = screen.y - barHeight - 40.0f;   // bottom with padding

			float filled = (OxygenLevelMultiplied / 100.0f) * barWidth;

			draw->AddRectFilled(ImVec2(x, y), ImVec2(x + barWidth, y + barHeight),
				IM_COL32(40, 40, 40, 200), 8.0f);

			ImColor fullColor(0, 255, 255, 255);   // green
			ImColor midColor(0, 140, 140, 255);  // yellow
			ImColor lowColor(0, 0, 255, 255);    // red

			ImColor barColor;
			if (OxygenLevelMultiplied > 50.0f)
			{
				// 50–100% (green → yellow)
				float t = (100.0f - OxygenLevelMultiplied) / 50.0f;
				barColor = LerpColor(fullColor, midColor, t);
			}
			else
			{
				float t = (50.0f - OxygenLevelMultiplied) / 50.0f;
				barColor = LerpColor(midColor, lowColor, t);
			}

			draw->AddRectFilled(ImVec2(x, y), ImVec2(x + filled, y + barHeight),
				barColor, 8.0f);

			draw->AddRect(ImVec2(x, y), ImVec2(x + barWidth, y + barHeight),
				IM_COL32(255, 255, 255, 255), 8.0f);

			char buffer[16];
			snprintf(buffer, sizeof(buffer), "%d/100", (int)OxygenLevelMultiplied);

			ImVec2 textSize = ImGui::CalcTextSize(buffer);
			ImVec2 textPos(x + (barWidth - textSize.x) * 0.5f,
				y + (barHeight - textSize.y) * 0.5f);

			draw->AddText(textPos, IM_COL32(255, 255, 255, 255), buffer);
		}

	}
}
