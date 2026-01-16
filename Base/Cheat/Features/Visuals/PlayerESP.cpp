#include "PlayerESP.h"
#include "../Helpers/WorldToScreen.h"
#include "imgui.h"
#include "../Helpers/Render.h"

void PlayerESP::PlayerESP::OnStart()
{
	if (running) return;

	ImGui::InsertNotification({ ImGuiToastType_Success, 3000, "No Idle Disconnect Enabled!" });

	running = true;
	worker = std::thread(&PlayerESP::Tick, this);
}

void PlayerESP::PlayerESP::OnStop()
{
	running = false;

	if (worker.joinable())
		worker.join();
}

bool PlayerESP::PlayerESP::CanExecute()
{
	auto PController = reinterpret_cast<SDK::APlayerController*>(Cache::PlayerController);

	auto player = reinterpret_cast<SDK::AAthenaPlayerCharacter*>(Cache::AcknoledgedPawn);

	std::vector<SDK::AAthenaPlayerCharacter*> players = Cache::Players;

	if (!PController || Players.empty() || !player) return false;

	return true;
}

void PlayerESP::PlayerESP::Tick()
{
    std::vector<PlayerRenderData> temp;
    temp.reserve(32);
    while (running)
    {
        temp.clear();
        if (!this->CanExecute())
        {
            std::this_thread::sleep_for(std::chrono::milliseconds(5));
            continue;
        }
        const auto camCache = Cache::CameraCache;
        const auto camMgr = Cache::CameraManager;
        if (!camCache || !camMgr)
        {
            std::this_thread::sleep_for(std::chrono::milliseconds(5));
            continue;
        }
        const Vector3 camLoc = camCache->POV.Location;
        const Vector3 camRot = camCache->POV.Rotation;
        const float camFov = camMgr->GetDefaultFOV();

        const auto localPawn = Cache::AcknoledgedPawn;
        const auto playerState = Cache::PlayerState;
        const int selfid = playerState->PlayerId();

        std::vector<int> CrewIDS;

        uintptr_t gs = reinterpret_cast<uintptr_t>(Cache::GameState);
        uintptr_t crewService = read<uintptr_t>(gs + Offsets::AthenaGameState::CrewService);
        if (!crewService) continue;

        uintptr_t crews = read<uintptr_t>(crewService + Offsets::ACrewService::Crews);
        if (!crews) continue;

        int crewCount = read<int>(crewService + Offsets::ACrewService::Crews + 0x8);

        for (int i = 0; i < crewCount; i++)
        {
            uintptr_t crew = crews + (i * 0xA0);
            uintptr_t playersData = read<uintptr_t>(crew + Offsets::FCrews::Players);
            int playersCount = read<int>(crew + Offsets::FCrews::Players + 0x8);

            bool isMyCrew = false;
            std::vector<int> tempCrewIDs;

            for (int p = 0; p < playersCount; p++)
            {
                SDK::APlayerState* ps = read<SDK::APlayerState*>(playersData + (p * 0x8));
                if (!ps) continue;

                int playerID = ps->PlayerId();
                tempCrewIDs.push_back(playerID);

                if (playerID == selfid)
                {
                    isMyCrew = true;
                }
            }

            if (isMyCrew)
            {
                CrewIDS = tempCrewIDs;
            }
        }
        if (!SDK::UClass->IsFloatValid(camFov))
        {
            std::this_thread::sleep_for(std::chrono::milliseconds(5));
            continue;
        }

        auto& io = ImGui::GetIO();
        float screenCenterX = io.DisplaySize.x * 0.5f;
        float screenCenterY = io.DisplaySize.y * 0.5f;

        SDK::AActor* closestActor = 0;
        float bestDistance = FLT_MAX;

        for (const auto& p : Players)
        {
            if (p.actor == localPawn) continue;
            auto player = reinterpret_cast<SDK::AAthenaPlayerCharacter*>(p.actor);
            auto root = player->RootComponent();
            if (!root) continue;

            Vector3 worldPos = root->WorldLocation();
            Vector2 screen;

            if (!WorldToScreen(worldPos, &screen, camLoc, camRot, camFov))
                continue;

            float dx = screen._x - screenCenterX;
            float dy = screen._y - screenCenterY;
            float distanceToCrosshair = sqrtf(dx * dx + dy * dy);

            if (distanceToCrosshair < bestDistance)
            {
                bestDistance = distanceToCrosshair;
                closestActor = p.actor;
            }
        }

        for (const auto& p : Players)
        {
            if (p.actor == localPawn) continue;
            auto player = reinterpret_cast<SDK::AAthenaPlayerCharacter*>(p.actor);
            auto root = player->RootComponent();
            if (!root) continue;
            auto mesh = player->Mesh();
            if (!mesh) continue;
            auto playerstate = player->PlayerState();
            if (!playerstate) continue;
            auto healthcomponent = player->HealthComponent();
            if (!healthcomponent) continue;
            auto wieldeditem = player->WieldedItemComponent();
            int playerID = p.actor->PlayerState()->PlayerId();

            

            PlayerRenderData data;
            data.Loc = camLoc;
            data.Rot = camRot;
            data.FOV = camFov;
            data.Mesh = mesh;
            data.root = root;
            data.pawn = player;
            data.health = healthcomponent->CurrentHealthInfo().Health;
            data.maxHealth = healthcomponent->MaxHealth();
            data.name = playerstate->PlayerName().ToString();
            data.tracer = (p.actor == closestActor);
            data.teammate = false;

            if (std::find(CrewIDS.begin(), CrewIDS.end(), playerID) != CrewIDS.end())
            {
                data.teammate = true;
                std::cout << "mate\n";
            }

            if (wieldeditem)
            {
                auto currentlyWieldeditem = wieldeditem->CurrentlyWieldedItem();
                if (currentlyWieldeditem)
                {
                    int weaponindex = currentlyWieldeditem->Index();
                    std::string wieldedItemName = Cache::GNames->GetNameByIndex(weaponindex);
                    data.wieldeditemname = SDK::UClass->ItemBlueprintToName(wieldedItemName);
                }
            }
            temp.push_back(std::move(data));
        }

        {
            std::lock_guard<std::mutex> lock(RenderMutex);
            RenderPlayers.swap(temp);
        }
        std::this_thread::sleep_for(std::chrono::milliseconds(5));
    }
}

void PlayerESP::PlayerESP::Render()
{
    std::vector<PlayerRenderData> local;
    {
        std::lock_guard<std::mutex> lock(RenderMutex);
        local = RenderPlayers;
    }
    if (local.empty())
        return;

    auto draw = ImGui::GetBackgroundDrawList();

    for (auto& player : local)
    {
        if (!player.Mesh || !player.health || !player.pawn)
            continue;

        auto mesh = player.Mesh;
        uint64_t meshPtr = reinterpret_cast<uint64_t>(mesh);

        Vector2 boneScreen[114];
        bool boneVisible[114] = {};

        for (int i = 0; i < SDK::PlayerBones::numRequiredBones; i++)
        {
            int boneIndex = SDK::PlayerBones::requiredBones[i];
            Vector3 boneWorld = mesh->GetSocketLocation(meshPtr, boneIndex);

            if (boneWorld.Size() == 0.f)
                continue;

            if (WorldToScreen(
                boneWorld,
                &boneScreen[boneIndex],
                player.Loc,
                player.Rot,
                player.FOV))
            {
                boneVisible[boneIndex] = true;
            }
        }

        for (const auto& chain : SDK::PlayerBones::skeleton)
        {
            const BYTE* chainBones = chain.first;
            int chainLength = chain.second;

            for (int j = 0; j < chainLength - 1; j++)
            {
                int a = chainBones[j];
                int b = chainBones[j + 1];

                if (boneVisible[a] && boneVisible[b])
                {
                    draw->AddLine(
                        { boneScreen[a]._x, boneScreen[a]._y },
                        { boneScreen[b]._x, boneScreen[b]._y },
                        IM_COL32(255, 0, 0, 255),
                        2.0f
                    );
                }
            }
        }

        float minX = FLT_MAX, minY = FLT_MAX;
        float maxX = -FLT_MAX, maxY = -FLT_MAX;

        bool hasBox = false;

        for (int i = 0; i < SDK::PlayerBones::numRequiredBones; i++)
        {
            int boneIndex = SDK::PlayerBones::requiredBones[i];
            if (!boneVisible[boneIndex])
                continue;
            const auto& p = boneScreen[boneIndex];
            minX = std::min(minX, p._x);
            minY = std::min(minY, p._y);
            maxX = std::max(maxX, p._x);
            maxY = std::max(maxY, p._y);
            hasBox = true;
        }

        if (!hasBox)
            continue;

        float distance = (player.Loc - player.Loc).Size();
        distance = std::clamp(distance, 50.f, 2500.f);

        float thickness = std::clamp(300.f / distance, 0.8f, 2.5f);
        float padding = std::clamp(200.f / distance, 6.f, 15.f);

        minX -= padding;
        minY -= padding;
        maxX += padding;
        maxY += padding;

        float w = maxX - minX;
        float h = maxY - minY;

        float corner = w * 0.25f;
        ImU32 color = IM_COL32(255, 0, 0, 255);

        // Top-left
        draw->AddLine({ minX, minY }, { minX + corner, minY }, color, thickness);
        draw->AddLine({ minX, minY }, { minX, minY + corner }, color, thickness);

        // Top-right
        draw->AddLine({ maxX, minY }, { maxX - corner, minY }, color, thickness);
        draw->AddLine({ maxX, minY }, { maxX, minY + corner }, color, thickness);

        // Bottom-left
        draw->AddLine({ minX, maxY }, { minX + corner, maxY }, color, thickness);
        draw->AddLine({ minX, maxY }, { minX, maxY - corner }, color, thickness);

        // Bottom-right
        draw->AddLine({ maxX, maxY }, { maxX - corner, maxY }, color, thickness);
        draw->AddLine({ maxX, maxY }, { maxX, maxY - corner }, color, thickness);

        float nameOffsetY = std::clamp(100.f / distance, 8.f, 20.f);
        std::string playerName = player.name;
        ImVec2 textSize = ImGui::CalcTextSize(playerName.c_str());
        float textX = minX + (w / 2.0f) - (textSize.x / 2.0f);
        float textY = minY - nameOffsetY - textSize.y;

        draw->AddText(ImVec2(textX + 1, textY + 1), IM_COL32(0, 0, 0, 255), playerName.c_str());
        draw->AddText(ImVec2(textX, textY), IM_COL32(255, 255, 255, 255), playerName.c_str());

        float scaleFactor = 10.0f / distance;
        float healthBarWidth = (maxX - minX) * 0.8f;
        float healthBarHeight = 25.0f * scaleFactor;
        float healthBarX = minX + healthBarWidth * 0.1f;

        float healthBarPadding = std::clamp(150.f / distance, 3.f, 10.f);
        float healthBarY = maxY + healthBarPadding;
        float healthPercent = player.health / 100;

        if (healthPercent > 1.0f) healthPercent = 1.0f;
        if (healthPercent < 0.0f) healthPercent = 0.0f;
        ImU32 healthColor;

        if (healthPercent > 0.6f)
            healthColor = IM_COL32(0, 255, 0, 255);
        else if (healthPercent > 0.3f)
            healthColor = IM_COL32(255, 165, 0, 255);
        else
            healthColor = IM_COL32(255, 0, 0, 255);

        draw->AddRectFilled(
            ImVec2(healthBarX, healthBarY),
            ImVec2(healthBarX + healthBarWidth, healthBarY + healthBarHeight),
            IM_COL32(0, 0, 0, 180)
        );

        draw->AddRectFilled(
            ImVec2(healthBarX, healthBarY),
            ImVec2(healthBarX + (healthBarWidth * healthPercent), healthBarY + healthBarHeight),
            healthColor
        );

        draw->AddRect(
            ImVec2(healthBarX, healthBarY),
            ImVec2(healthBarX + healthBarWidth, healthBarY + healthBarHeight),
            IM_COL32(255, 0, 0, 0),
            0.0f,
            0,
            1.0f
        );

        if (player.tracer) {
            auto& io = ImGui::GetIO();
            float startX = io.DisplaySize.x * 0.5f;
            float startY = io.DisplaySize.y;

            float targetX = minX + (w / 2.0f);
            float targetY = minY + (h / 2.0f);

            float pointRadius = std::clamp(150.f / distance, 3.f, 8.f);

            ImU32 tracerColor = IM_COL32(255, 0, 0, 255);

            draw->AddLine(
                ImVec2(startX, startY),
                ImVec2(targetX, targetY),
                tracerColor,
                thickness
            );

            draw->AddCircleFilled(
                ImVec2(targetX, targetY),
                pointRadius,
                tracerColor
            );
        }
    }
}