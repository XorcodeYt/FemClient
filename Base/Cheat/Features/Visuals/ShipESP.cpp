#include "ShipESP.h"
#include "../Helpers/WorldToScreen.h"
#include "../Helpers/Render.h"


void ShipESP::ShipESP::OnStart()
{
    if (running) return;


    running = true;
    worker = std::thread(&ShipESP::Tick, this);
}

void ShipESP::ShipESP::OnStop()
{
    running = false;

    if (worker.joinable())
        worker.join();
}

bool ShipESP::ShipESP::CanExecute()
{
    auto PController = reinterpret_cast<SDK::APlayerController*>(Cache::PlayerController);

    auto player = reinterpret_cast<SDK::AAthenaPlayerCharacter*>(Cache::AcknoledgedPawn);

    std::vector<EntityShips> ships = Ships;

    if (!PController || ships.empty() || !player) return false;

    return true;
}

void ShipESP::ShipESP::Tick()
{
    while (running)
    {

        std::vector<ShipRenderData> temp;
        std::vector<ShipHoleRenderData> tempholes;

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

        for (auto& actor : Ships)
        {
            if (!SDK::UClass->IsFloatValid(camFov)) continue;


            auto ship = reinterpret_cast<SDK::AShip*>(actor.actor);


            if (!ship || !SDK::UClass->IsPointerValid((uintptr_t)ship))
                continue;

            auto root = ship->RootComponent();
            if (!root || !SDK::UClass->IsPointerValid((uintptr_t)root))
                continue;


            ShipRenderData data;
            ShipHoleRenderData holedata;
            //    data.screen = screen;
            //    data.distance = distance;
            data.root = root;

            if (actor.name == "BP_SmallShipTemplate_C" || actor.name == "BP_SmallShipNetProxy_C")
                data.name = "Sloop";
            else if (actor.name == "BP_MediumShipTemplate_C" || actor.name == "BP_MediumShipNetProxy_C")
                data.name = "Brig";
            else if (actor.name == "BP_LargeShipTemplate_C" || actor.name == "BP_LargeShipNetProxy_C")
                data.name = "Galleon";

            Vector3 world = root->WorldLocation();


            if (!SDK::UClass->IsVector3Valid(world))
                continue;

            data.FOV = camFov;
            data.Loc = camLoc;
            data.Rot = camRot;
            float distance = Cache::RootComponent->WorldLocation().Distance(world) / 100;

            SDK::UChildActorComponent* ShipMovementProxyComponent = ship->ShipMovementProxyComponent();
            SDK::AActor* ChildActor = ShipMovementProxyComponent->ChildActor();
            auto* proxy = reinterpret_cast<SDK::AShipMovementProxy*>(ChildActor);

            auto ShipMovement = proxy->ShipMovement();

            Vector3 Velocity = ShipMovement.Movement.LinearVelocity;
            Velocity.z = 0.f;
            float speed_mps = Velocity.Size() * 0.01f;
            data.velocity = speed_mps;
            data.velocityRaw = Velocity;
            data.distance = distance;

            data.pawn = ship;


            if (distance <= 600)
            {
                SDK::AHullDamage* hulldamage = ship->HullDamage();
                TArray<SDK::ADamageZone*> DamageZones = hulldamage->DamageZones();
                TArray<SDK::ADamageZone*> ActiveDamageZones = hulldamage->ActiveHullDamageZones();
                SDK::UOnboardCharacterTrackerComponent* OnboardCharacterTrackerComponent = ship->OnboardCharacterTrackerComponent();

                TArray<SDK::AActor*> OnBoardCharacters = OnboardCharacterTrackerComponent->OnboardCharacters();

                data.currentDamageZones = ActiveDamageZones.Length();
                data.totalDamageZones = DamageZones.Length();

                for (int g = 0; g < ActiveDamageZones.Length(); g++)
                {
                    auto zone = ActiveDamageZones.GetById(g);
                    if (!zone) continue;

                    auto root = zone->SceneRootComponent();
                    if (!root) continue;

                    int damagelevel = zone->DamageLevel();

                    holedata.root = root;
                    holedata.tier = damagelevel;

                    tempholes.push_back(holedata);


                }

                data.CurrentPlayersOnBoard = OnBoardCharacters.Length();
                data.MaxPlayersOnBoard = OnBoardCharacters.Max();

                SDK::AShipInternalWater* InternalWater = hulldamage->InternalWater();
                data.water = InternalWater->WaterAmount();
                SDK::FShipInternalWaterParams* InternalWaterParams = InternalWater->InternalWaterParams();
                data.maxwater = InternalWaterParams->MaxWaterAmount;
            }
            else
            {
                data.currentDamageZones = 0;
                data.totalDamageZones = 0;
                data.water = 0;
                data.maxwater = 0;
            }


            temp.push_back(data);
        }

        {
            std::lock_guard<std::mutex> lock(RenderMutex);
            RenderShips.swap(temp);

            std::lock_guard<std::mutex> lock2(RenderHoleMutex);
            RenderHoles.swap(tempholes);
        }

        std::this_thread::sleep_for(std::chrono::milliseconds(5));
    }
}

void ShipESP::ShipESP::Render()
{
    std::vector<ShipRenderData> local;

    {
        std::lock_guard<std::mutex> lock(RenderMutex);
        local = RenderShips;
    }

    auto draw = ImGui::GetBackgroundDrawList();
    float closestDistance = FLT_MAX;
    uintptr_t closestShipPawn = 0;
    std::string closestShipText, TotalHoles, Speed, TotalWater, CurrentOnBoard, MaxOnBoard;



    for (auto& ship : local)
    {
        Vector3 world = ship.root->WorldLocation();


        if (!SDK::UClass->IsVector3Valid(world))
            continue;

        Vector2 screen;
        if (!WorldToScreen(world, &screen, ship.Loc, ship.Rot, ship.FOV))
            continue;

        float distance = Cache::RootComponent->WorldLocation().Distance(world) / 100;


        FLinearColor col = FLinearColor(255, 255, 255, 255);
        float CurrentPrecentOfWater = 0;

        if (distance <= 600)
        {
            CurrentPrecentOfWater = (ship.water / ship.maxwater) * 100;
        }

        if (distance < closestDistance)
        {
            closestDistance = distance;
            closestShipPawn = reinterpret_cast<uintptr_t>(ship.pawn);
            closestShipText = ship.name + " (" + std::to_string((int)std::round(distance)) + "m): ";
            TotalHoles = std::to_string((int)ship.currentDamageZones) + "/" + std::to_string((int)ship.totalDamageZones);
            Speed = std::to_string((int)ship.velocity) + " m/s";
            TotalWater = std::to_string((int)CurrentPrecentOfWater) + " %";
            CurrentOnBoard = std::to_string((int)ship.CurrentPlayersOnBoard);

            CannonAimbotLogicCache::ClosestShipSpeed = ship.velocityRaw;

        }



        Vector2 predLoc;
        if (WorldToScreen(CannonAimbotLogicCache::TargetPosition, &predLoc, ship.Loc, ship.Rot, ship.FOV))
            draw->AddCircleFilled(ImVec2(predLoc._x, predLoc._y), 5.f, ImColor(255, 0, 0, 255), 100);

        std::string NameBuilt;

        NameBuilt +=  ship.name + " [" + std::to_string((int)distance) + "m]" + " | " + std::to_string((int)ship.currentDamageZones) + " | " + std::to_string((int)ship.velocity) + "m/s | ";
       

        float baseScale = 1.0f;
        float minScale = 0.5f; 
        float maxDistance = 1000.0f;
        float scale = FMath::Clamp(baseScale * (1.0f - (distance / maxDistance)), minScale, baseScale);



        ImVec2 TextSize = ImGui::CalcTextSize(NameBuilt.c_str());
        TextSize.x *= scale;
        TextSize.y *= scale;

        float textX = screen._x - TextSize.x * 0.5f;
        float textY = screen._y - 20.0f;

        //Render::kh->Text(textX, textY, col, NameBuilt);
        Render::kh->DrawTextWithRoundedBackground(NameBuilt.c_str(), ImVec2(textX, textY), col, 5);

        if (distance <= 600) {
            float waterPercent = ship.water / ship.maxwater;
            waterPercent = std::clamp(waterPercent, 0.0f, 1.0f);
            float invertedPercent = 1.0f - waterPercent;

            float barWidth = 120.0f;
            float barHeight = 10.0f;

            float barX = screen._x - barWidth * 0.5f;
            float barY = screen._y;

            draw->AddRectFilled(ImVec2(barX, barY), ImVec2(barX + barWidth, barY + barHeight),
                IM_COL32(40, 40, 40, 200), 3.0f);

            float filledWidth = invertedPercent * barWidth;
            draw->AddRectFilled(ImVec2(barX + (barWidth - filledWidth), barY),
                ImVec2(barX + barWidth, barY + barHeight),
                IM_COL32(0, 120, 255, 220), 3.0f);

            draw->AddRect(ImVec2(barX, barY), ImVec2(barX + barWidth, barY + barHeight),
                IM_COL32(255, 255, 255, 255), 3.0f);


        }




        //draw->AddText(
        //    ImVec2(ship.screen._x, ship.screen._y),
        //    IM_COL32(255, 255, 255, 255),
        //    ship.name.c_str()
        //);
    }

    auto camCache = Cache::CameraCache;
    auto camMgr = Cache::CameraManager;
    auto rootComp = Cache::RootComponent;


    Vector3 camLoc = camCache->POV.Location;
    Vector3 camRot = camCache->POV.Rotation;
    float camFov = camMgr->GetDefaultFOV();

    std::vector<ShipHoleRenderData> localholes;

    {
        std::lock_guard<std::mutex> lock(RenderHoleMutex);
        localholes = RenderHoles;
    }


    for (auto& hole : localholes)
    {
        auto holeroot = hole.root;

        Vector3 worldhole = holeroot->WorldLocation();
        if (!SDK::UClass->IsVector3Valid(worldhole)) continue;
        Vector2 screen;

        if (!WorldToScreen(worldhole, &screen, camLoc, camRot, camFov))
            continue;

        Render::kh->Text(screen._x, screen._y, FLinearColor(255, 0, 0, 255), "Damage Zone!");
    }


    if (closestShipPawn)
    {
        auto dl = ImGui::GetBackgroundDrawList();

        float baseX = 30, baseY = 380.f, stepY = 40.f;
        std::vector<std::string> lines = {
            closestShipText,
            TotalHoles,
            Speed,
            TotalWater,
            CurrentOnBoard
        };

        float maxWidth = 0;
        for (auto& s : lines) {
            ImVec2 sz = ImGui::CalcTextSize(s.c_str());
            if (sz.x > maxWidth) maxWidth = sz.x;
        }

        float lineHeight = ImGui::GetFontSize();
        float totalHeight = (lines.size() - 1) * stepY + lineHeight;

        float padding = 5.f;
        dl->AddRectFilled(ImVec2(baseX - padding, baseY - padding),
            ImVec2(baseX + maxWidth + padding, baseY + totalHeight + padding),
            IM_COL32(0, 0, 0, 150), 5.0f);

        float y = baseY;
        for (auto& s : lines) {
            dl->AddText(ImVec2(baseX, y),
                IM_COL32(255, 255, 255, 255),
                s.c_str());
            y += stepY;
        }
    }
}


//void ShipESP::ShipESP::Render()
//{
//    // Take a safe snapshot of ships
//    std::vector<EntityShips> localCopy = Ships;
//
//    // Loop through ships
//    for (auto& actor : localCopy)
//    {
//        SDK::AShip* ship = reinterpret_cast<SDK::AShip*>(actor.ActorPawn);
//
//        if (!ship || !SDK::UClass->IsPointerValid(reinterpret_cast<uintptr_t>(ship)))
//            continue;
//
//        auto controller = Cache::PlayerController;
//        auto pawn = Cache::AcknoledgedPawn;
//        if (!controller || !pawn)
//            continue;
//
//        auto camCache = Cache::CameraCache;
//        if (!camCache)
//            continue;
//
//        Vector3 camLoc = camCache->POV.Location;
//        Vector3 camRot = camCache->POV.Rotation;
//        float camFov = Cache::CameraManager->GetDefaultFOV(); // optional
//
//        auto root = ship->RootComponent();
//        if (!root || !SDK::UClass->IsPointerValid(reinterpret_cast<uintptr_t>(root)))
//            continue;
//
//        Vector3 world = root->WorldLocation();
//        if (!SDK::UClass->IsVector3Valid(world) ||
//            !SDK::UClass->IsVector3Valid(camLoc) ||
//            !SDK::UClass->IsVector3Valid(camRot))
//            continue;
//
//        // At this point world location is safe
//     //   std::cout << "World Location Is Valid!" << std::endl;
//
//        // WorldToScreen (pass screen size instead of ImGui inside W2S)
//
//
//        Vector2 screenPos;
//        ImVec2 displaySize = ImGui::GetIO().DisplaySize;
//        if (!WorldToScreen(world, &screenPos, camLoc, camRot, camFov))
//            continue;
//
//
//        float distance = Cache::RootComponent->WorldLocation().Distance(world);
//
//
//        std::string shipname;
//
//        if ((actor.ActorClass == "BP_SmallShipTemplate_C") || (actor.ActorClass == "BP_SmallShipNetProxy_C"))
//            shipname = "Sloop";
//        else if ((actor.ActorClass == "BP_MediumShipTemplate_C") || (actor.ActorClass == "BP_MediumShipNetProxy_C"))
//            shipname = "Brig";
//        else if ((actor.ActorClass == "BP_LargeShipTemplate_C") || (actor.ActorClass == "BP_LargeShipNetProxy_C"))
//            shipname = "Galleon";
//
//
//
//        shipname += " " + std::to_string(std::roundf(distance));
//
//        ImDrawList* draw = ImGui::GetBackgroundDrawList(); 
//        draw->AddText(ImVec2(screenPos._x, screenPos._y), IM_COL32(255, 255, 255, 255), shipname.c_str());
//         
//    }
//}