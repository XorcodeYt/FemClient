#include "game.h"

void GameThreads::GameEngine::OnStart()
{
    if (!CDriver->IsDeviceAlive())
        return;

    /*auto TempGWorld = read<uintptr_t>(BaseId + Offsets::SteamGWorld);
    auto TempGNames = read<uintptr_t>(BaseId + Offsets::SteamGNames);

    if (!SDK::UClass->IsPointerValid(TempGWorld) || !SDK::UClass->IsPointerValid(TempGNames)) {
        Offsets::useXbx = true;
        std::cout << "Using Xbox" << std::endl;
    }
    else {
        Offsets::useXbx = false;
        std::cout << "Using Steam" << std::endl;
    }*/

    std::thread CachedEvent(Tick);
    CachedEvent.detach();

    std::thread Levels(WorldLevel);
    Levels.detach();
}

void GameThreads::GameEngine::Tick()
{

    extern std::mutex ships_mutex;


    while (true)
    {
        Cache::GWorld = SDK::AthenaGameViewportClient->GetGWorldLocation();
        Cache::GNames = SDK::AthenaGameViewportClient->GetGNameLocation();
        Cache::GObjects = SDK::AthenaGameViewportClient->GetGObjectsLocation();



        if (!SDK::UClass->IsPointerValid(reinterpret_cast<uintptr_t>(Cache::GWorld)) ||
            !SDK::UClass->IsPointerValid(reinterpret_cast<uintptr_t>(Cache::GNames))) {
            continue;
        }

        //std::cout << "GWorld Pointer -> " << Cache::GWorld << std::endl;
        //std::cout << "GNames Pointer -> " << Cache::GNames << std::endl;

        Cache::OwningGameInstance = Cache::GWorld->OwningGameInstance();
        //std::cout << "OwningGameInstance Pointer -> " << Cache::OwningGameInstance << std::endl;

        Cache::GameState = Cache::GWorld->GameState();
        //std::cout << "GameState Pointer -> " << Cache::GameState << std::endl;

        Cache::LocalPlayers = Cache::OwningGameInstance->LocalPlayer();
        //std::cout << "LocalPlayers Pointer -> " << Cache::LocalPlayers << std::endl;

        Cache::PlayerController = Cache::LocalPlayers->PlayerController();
        //	std::cout << "PlayerController Pointer -> " << Cache::PlayerController << std::endl;

        Cache::AcknoledgedPawn = Cache::PlayerController->AcknowledgedPawn();
        //std::cout << "AcknoledgedPawn Pointer -> " << Cache::AcknoledgedPawn << std::endl;

        Cache::RootComponent = Cache::AcknoledgedPawn->RootComponent();
        //std::cout << "RootComponent Pointer -> " << Cache::RootComponent << std::endl;

        Cache::PlayerState = Cache::AcknoledgedPawn->PlayerState();
        //std::cout << "PlayerState Pointer -> " << Cache::PlayerState << std::endl;

        Cache::CameraManager = Cache::PlayerController->PlayerCameraManager();
        //std::cout << "CameraManager Pointer -> " << Cache::CameraManager << std::endl;

        Cache::CameraCache = Cache::CameraManager->CameraCache();

        SDK::APlayerState* PlayerState = Cache::PlayerState;
        SDK::UPlayerActivityComponent* PlayerActivity = PlayerState->PlayerActivityComponent();
        Cache::EPlayerActivity = PlayerActivity->TopPriorityActivity();


        //auto UMaterial = mesh->CustomDepthMaterial();
        //std::cout << UMaterial->MaterialDomain() << std::endl;
        //UMaterial->SetMaterialDomain(1);

        //uintptr_t HealthRegenerationPoolComponent = read<uintptr_t>(reinterpret_cast<uintptr_t>(Cache::AcknoledgedPawn) + 0xef0);
        //write<float>(HealthRegenerationPoolComponent + 0xc4, 5.f);
        //write<float>(HealthRegenerationPoolComponent + 0xc8, 0.f);
        //std::cout << "CameraCache Pointer -> " << Cache::CameraCache << std::endl;
        Cache::LastFrameCameraCache = Cache::CameraManager->LastFrameCameraCache();
        //std::cout << "CameraCache Pointer -> " << Cache::CameraCache << std::endl

        std::this_thread::sleep_for(std::chrono::milliseconds(5));
    }
}


//void GameThreads::GameEngine::WorldLevel()
//{
//	static std::unordered_map<int, std::string> NameCache;
//	static std::unordered_set<uintptr_t> SeenActors;
//	int tickCounter = 0;                
//	const int resetEvery = 1000;   
//
//	while (true)
//	{
//		TArray<SDK::ULevel*> levels = Cache::GWorld->Levels();
//
//		for (int i = 0; i < 2; ++i)
//		{
//			SDK::ULevel* level = levels.GetById(i);
//			if (!level) continue;
//
//			TArray<SDK::AActor*> actors = level->GetActors();
//
//			for (int j = 0; j < actors.Length(); ++j)
//			{
//				SDK::AActor* actorPtr = actors.GetById(j);
//				if (!actorPtr) continue;
//
//				uintptr_t actorAddr = reinterpret_cast<uintptr_t>(actorPtr);
//
//				if (SeenActors.contains(actorAddr))
//					continue;
//
//				SeenActors.insert(actorAddr);
//
//				int index = actorPtr->Index();
//
//				auto it = NameCache.find(index);
//				if (it == NameCache.end())
//					it = NameCache.emplace(index, Cache::GNames->GetNameByIndex(index)).first;
//
//
//				const std::string& name = it->second;
//
//
//			//	std::cout << name << std::endl;
//
//				if (name.find("BP_PlayerPirate_C") != std::string::npos)
//					Players.push_back({ reinterpret_cast<SDK::AAthenaPlayerCharacter*>(actorPtr), name });
//				else if (
//					name.find("BP_SmallShipTemplate_C") != std::string::npos ||
//					name.find("BP_MediumShipTemplate_C") != std::string::npos ||
//					name.find("BP_LargeShipTemplate_C") != std::string::npos ||
//					name.find("BP_SmallShipNetProxy_C") != std::string::npos ||
//					name.find("BP_MediumShipNetProxy_C") != std::string::npos ||
//					name.find("BP_LargeShipNetProxy_C") != std::string::npos)
//					Ships.push_back({ reinterpret_cast<SDK::AShip*>(actorPtr), name });
//				else if (name.find("BP_Storm") != std::string::npos)
//					Storm.push_back({ reinterpret_cast<SDK::AStorm*>(actorPtr), name });
//				else if (
//					name.find("BP_SkellyFort_RitualSkullCloud_C") != std::string::npos ||
//					name.find("BP_LegendSkellyFort_SkullCloud_C") != std::string::npos ||
//					name.find("BP_GhostShips_Signal_Flameheart_NetProxy_C") != std::string::npos ||
//					name.find("BP_GhostShip_TornadoCloud_C") != std::string::npos ||
//					name.find("BP_SkellyFort_SkullCloud_C") != std::string::npos ||
//					name.find("BP_SkellyShip_ShipCloud_C") != std::string::npos ||
//					name.find("BP_AshenLord_SkullCloud_C") != std::string::npos ||
//					name.find("BP_ReaperTributeShipNetProxy_C") != std::string::npos ||
//					name.find("BP_ReapersTributeShipTemplate_C") != std::string::npos)
//					WorldEvents.push_back({ actorPtr, name });
//			}
//		}
//
//		tickCounter++;
//		if (tickCounter >= resetEvery)
//		{
//			SeenActors.clear();
//			tickCounter = 0;
//		}
//
//		std::this_thread::sleep_for(std::chrono::milliseconds(5));
//	}
//}


void GameThreads::GameEngine::WorldLevel()
{
    while (true)
    {
        // Vecteurs temporaires du même type que tes vecteurs globaux
        std::vector<EntityPlayers> tmpPlayers;
        std::vector<EntityShips> tmpShips;
        std::vector<EntityStorm> tmpStorm;
        std::vector<gWorldEvents> tmpWorldEvents;
        std::vector<EntitySail> tmpSails;
        std::vector<EntityLightingController> tmpLC; 
        std::vector<EntityInteractable> tmpInteract;
        std::vector<EntityCannon> tmpCannons;

        float closestDistance = FLT_MAX;
        uintptr_t closestCannon = 0;

        TArray<SDK::ULevel*> levels = Cache::GWorld->Levels(); 

        for (int i = 0; i < 6; ++i) 
        {
            SDK::ULevel* level = levels.GetById(i);
            if (!level) continue;

            TArray<SDK::AActor*> actors = level->GetActors();

            for (int j = 0; j < actors.Length(); ++j) 
            {
                SDK::AActor* actorPtr = actors.GetById(j);
                if (!actorPtr) continue;

                int index = actorPtr->Index();
                std::string name = Cache::GNames->GetNameByIndex(index);
             //   std::cout << name << std::endl;

                SDK::_UClass* actorClass = actorPtr->GetClass(); 
                std::string className = actorClass->GetName();  

                // Players
                if (name.find("BP_PlayerPirate_C") != std::string::npos)
                {
                    tmpPlayers.push_back({ reinterpret_cast<SDK::AAthenaPlayerCharacter*>(actorPtr) , name });
                }
                // Ships
                else if (
                    name.find("BP_SmallShipTemplate_C") != std::string::npos ||
                    name.find("BP_MediumShipTemplate_C") != std::string::npos ||
                    name.find("BP_LargeShipTemplate_C") != std::string::npos ||
                    name.find("BP_SmallShipNetProxy_C") != std::string::npos ||
                    name.find("BP_MediumShipNetProxy_C") != std::string::npos ||
                    name.find("BP_LargeShipNetProxy_C") != std::string::npos)
                {
                    tmpShips.push_back({ actorPtr, name });
                }
                // Storm
                else if (name.find("BP_Storm") != std::string::npos)
                {
                    tmpStorm.push_back({ actorPtr, name });
                }
                //Lighting Controller
                else if (name.find("BP_LightingController_C") != std::string::npos)
                {
                    tmpLC.push_back({ actorPtr, name });
                }
                // WorldEvents
                else if (
                    name.find("BP_SkellyFort_RitualSkullCloud_C") != std::string::npos ||
                    name.find("BP_LegendSkellyFort_SkullCloud_C") != std::string::npos ||
                    name.find("BP_GhostShips_Signal_Flameheart_NetProxy_C") != std::string::npos ||
                    name.find("BP_GhostShip_TornadoCloud_C") != std::string::npos ||
                    name.find("BP_SkellyFort_SkullCloud_C") != std::string::npos ||
                    name.find("BP_SkellyShip_ShipCloud_C") != std::string::npos ||
                    name.find("BP_AshenLord_SkullCloud_C") != std::string::npos ||
                    name.find("BP_ReaperTributeShipNetProxy_C") != std::string::npos ||
                    name.find("BP_ReapersTributeShipTemplate_C") != std::string::npos)
                {
                    tmpWorldEvents.push_back({ actorPtr, name });
                }

                else if (name.find("Sail_C") != std::string::npos)
                {
                    tmpSails.push_back({ actorPtr, name });
                }

                else if (className.find("InteractableBase") != std::string::npos)
                {
                    tmpInteract.push_back({ actorPtr, name });
                }
                else if (name.find("BP_Cannon") != std::string::npos || name.find("Cannon") != std::string::npos)
                {
                    SDK::APlayerState* PlayerState = Cache::PlayerState;
                    SDK::UPlayerActivityComponent* PlayerActivity = PlayerState->PlayerActivityComponent();
                    uint32_t CurrentPlayerActivity = PlayerActivity->TopPriorityActivity();

                    if (CurrentPlayerActivity != Enums::EPlayerActivityType::Cannon)
                    {
                        continue;

                    }

                    SDK::USceneComponent* root = actorPtr->RootComponent();
                    Vector3 WorldLocation = root->WorldLocation();
                    float dist = Cache::RootComponent->WorldLocation().Distance(WorldLocation) / 100;




                    if (dist < closestDistance)
                    {
                        actorPtr->BruteClass<float>();
                        //static float minPitch = FLT_MAX, maxPitch = -FLT_MAX;
                        //static float minYaw = FLT_MAX, maxYaw = -FLT_MAX;

                        //float pitch = Cache::CameraCache->POV.Rotation.x;
                        //float yaw = Cache::CameraCache->POV.Rotation.y;

                        //if (pitch < minPitch) minPitch = pitch;
                        //if (pitch > maxPitch) maxPitch = pitch;
                        //if (yaw < minYaw)     minYaw = yaw;
                        //if (yaw > maxYaw)     maxYaw = yaw;

                        //std::cout << "Pitch Range: " << minPitch << " -> " << maxPitch << std::endl;
                        //std::cout << "Yaw Range: " << minYaw << " -> " << maxYaw << std::endl;




                       // std::cout << "closestDistance: " << dist << std::endl;
                        closestDistance = dist;
                        tmpCannons.push_back({ actorPtr, root, WorldLocation, dist });
                    }


                   // SDK::USceneComponent* root = actorPtr->RootComponent();
                   // uintptr_t rootr = reinterpret_cast<uintptr_t>(root);
                   // uintptr_t children = read<uintptr_t>(rootr + 0xb8);
                   // int childrenc = read<int>(rootr + 0xb8 + 0x8);
                   // for (int c = 0; c < childrenc; c++)
                   // {
                   //     uintptr_t data = read<uintptr_t>(children + c * 0x8);
                   //     int indx = read<int>(data + 0x24);
                   //     std::string namesx = Cache::GNames->GetNameByIndex(indx);
                   //     if (namesx.empty() || namesx == "None") continue;
                   ////     std::cout << namesx << std::endl;
                   // }
                }
            }
        }

        {
            static std::mutex RenderMutex;
            std::lock_guard<std::mutex> lock(RenderMutex);

            Players.swap(tmpPlayers);
            Ships.swap(tmpShips);
            Storm.swap(tmpStorm);
            WorldEvents.swap(tmpWorldEvents);
            Sails.swap(tmpSails);
            LightingController.swap(tmpLC);
            Interactable.swap(tmpInteract);
            Cannon.swap(tmpCannons);
        }

        std::this_thread::sleep_for(std::chrono::milliseconds(5));
    }
}
