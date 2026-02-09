#include "PlayerList.h"
#include "../../Menu/menu.h"

#include "imgui.h"
void PlayerList::PlayerList::OnStart()
{
    if (running) return;
    ImGui::InsertNotification({ ImGuiToastType_Success, 3000, "Player List Enabled!" });
    running = true;
    worker = std::thread(&PlayerList::Tick, this);
}
void PlayerList::PlayerList::OnStop()
{
    running = false;
    if (worker.joinable())
        worker.join();
    ImGui::InsertNotification({ ImGuiToastType_Info, 3000, "Player List Disabled!" });
}
void PlayerList::PlayerList::Tick()
{
    while (running)
    {
        std::vector<CachedCrew> temp;
        temp.clear();

        uintptr_t gs = reinterpret_cast<uintptr_t>(Cache::GameState);
        uintptr_t crewService = read<uintptr_t>(gs + Offsets::AthenaGameState::CrewService);
        if (!crewService) continue;
        uintptr_t crews = read<uintptr_t>(crewService + Offsets::ACrewService::Crews);
        if (!crews) continue;
        int crewCount = read<int>(crewService + Offsets::ACrewService::Crews + 0x8);
        for (int i = 0; i < crewCount; i++)
        {
            uintptr_t crew = crews + (i * 0xA0);
            int crewMaxSize = read<uint32_t>(crew + Offsets::FCrews::CrewSessionTemplate + 0x14);

            CachedCrew crewEntry;
            switch (crewMaxSize)
            {
            case 2:
                crewEntry.shipName = "Sloop";
                break;
            case 3:
                crewEntry.shipName = "Brig";
                break;
            case 4:
                crewEntry.shipName = "Galleon";
                break;
            default:
                crewEntry.shipName = "UnknownShip";
                break;
            }

            uintptr_t playersData = read<uintptr_t>(crew + Offsets::FCrews::Players);
            int playersCount = read<int>(crew + Offsets::FCrews::Players + 0x8);

            for (int p = 0; p < playersCount; p++)
            {   
                CachedPlayer player;

                SDK::APlayerState* playerState = read<SDK::APlayerState*>(playersData + (p * 0x8));
                if (!playerState) continue;

                player.name = playerState->PlayerName();

                crewEntry.players.push_back(player);
            }

            temp.push_back(crewEntry);
        }

        {
            std::lock_guard<std::mutex> lock(CrewMutex);
            CachedCrews.swap(temp);
        }

        std::this_thread::sleep_for(std::chrono::milliseconds(500));
    }
}

void PlayerList::PlayerList::Render()
{
    std::vector<CachedCrew> local;
    {
        std::lock_guard<std::mutex> lock(CrewMutex);
        local = CachedCrews;
    }
    ImVec2 windowPos(10.f, ImGui::GetIO().DisplaySize.y * 0.5f);

    ImGui::SetNextWindowPos(windowPos, ImGuiCond_Once);
    ImGui::PushStyleVar(ImGuiStyleVar_WindowRounding, 7.0f);
    ImGui::PushStyleVar(ImGuiStyleVar_WindowBorderSize, 0.0f);
    ImGui::PushStyleVar(ImGuiStyleVar_WindowPadding, ImVec2(15, 15));
    ImGui::PushStyleVar(ImGuiStyleVar_FrameRounding, 4.0f);
    ImGui::PushStyleColor(ImGuiCol_WindowBg, ImVec4(245 / 255.0f, 240 / 255.0f, 255 / 255.0f, 1.0f));
    ImGui::SetNextWindowSize(ImVec2(200, 0), ImGuiCond_Always);

    ImGuiWindowFlags windowFlags =
        ImGuiWindowFlags_NoSavedSettings |
        ImGuiWindowFlags_AlwaysAutoResize |
        ImGuiWindowFlags_NoResize |
        ImGuiWindowFlags_NoCollapse |
        ImGuiWindowFlags_NoTitleBar |
        ImGuiWindowFlags_NoFocusOnAppearing;


    if (!menu::menu_open)
        windowFlags |= ImGuiWindowFlags_NoMove;


    ImGui::Begin("PlayersList", nullptr, windowFlags);

    static ImVec4 crewColors[] = {
        ImVec4(0.4f, 0.8f, 1.0f, 1.0f),
        ImVec4(1.0f, 0.6f, 0.8f, 1.0f),
        ImVec4(0.6f, 1.0f, 0.6f, 1.0f),
        ImVec4(1.0f, 0.9f, 0.4f, 1.0f),
        ImVec4(0.9f, 0.6f, 1.0f, 1.0f),
        ImVec4(1.0f, 0.7f, 0.5f, 1.0f),
        ImVec4(0.5f, 1.0f, 1.0f, 1.0f),
        ImVec4(1.0f, 0.8f, 0.8f, 1.0f),
    };

    int numColors = sizeof(crewColors) / sizeof(crewColors[0]);
    size_t crewIndex = 0;

    for (auto& crew : local)
    {
        ImColor nameColor = crewColors[crewIndex % numColors];

      //  ImGui::TextColored(nameColor, "%s", crew.shipName.c_str());
        ImGui::Separator();

        for (auto& player : crew.players)
        {
            std::string playerNameStr = player.name.ToString();
            const char* displayName = playerNameStr.empty() ? "Unknown" : playerNameStr.c_str();
            float contentXMin = ImGui::GetWindowContentRegionMin().x;
            ImGui::SetCursorPosX(contentXMin);
            ImGui::TextColored(nameColor, "%s", displayName);
        }

        ImGui::Spacing();
        ImGui::Spacing();

        crewIndex++;
    }

    ImGui::PopStyleVar(4);
    ImGui::PopStyleColor();
    ImGui::End();
}