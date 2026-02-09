#pragma once
#include "imgui.h"
#include "sdk.h"

namespace config {
	namespace view {
		inline bool FOVEnabled = false;
		inline float FOVValue = 110.f;
	}

	namespace WeaponMods {
		inline bool Enabled = false;
		inline bool QuickSwap = false;
		inline bool FastScope = false;
		inline bool FastShoot = false;
		inline bool FastZoom = false;
		inline bool FastReload = false;

		inline bool BulletColorEnabled = false;
		inline ImVec4 BulletColor = { 1.5, 1.1, 0.45, 1 };
		inline bool BullerTracer = false;

		inline bool Wireframe = false;

		inline bool Aimbot = false;
		inline bool CannonAimbot = false;
	}

	namespace Misc {
		inline bool WireframeSailsEnabled = false;
		inline bool AntiDrunk = false;
		inline bool WorldSettingChanger = false;
		inline bool TimeChanger = false;
		inline bool RemoveFog = false;
		inline bool RemoveClouds = false;
		inline bool RemoveSky = false;
		inline bool RemoveUnderwaterFog = false;
		inline float timevalue = 0.f;

	}

	namespace Exploit {
		inline bool AirControl = false;
		inline bool AntiAFK = false;
		inline bool bhop = false;
		inline bool OceanGlide = false;
		inline bool UnderwaterWalk = false;
		inline bool ItemSizeChanger = false;
		inline bool ExtendedInteract = false;
		inline float thirdpersondist = 75.f;
	}

	namespace Visuals {
		inline bool PlayerESP = false;
		inline bool PL = false;
		inline bool StormESP = false;
		inline bool WorldEventESP = false;
		inline bool ShipESP = false;
		inline bool mate = false;
		inline bool HandWireframe = false;
		inline bool ThirdPersonWireframe = false;
		inline bool OxygenESP = true;
		inline Vector3 ItemSize = { 1,1,1 };
	}

	namespace Ships
	{
		inline bool WaterLevel = false;
		inline bool ActiveHoles = false;
		inline bool NearestShipInfo = false;
		inline bool Distance = false;
		inline bool OnBoardPlayers = false;
		inline bool DamageZones = false;

	}

	namespace Players
	{
		inline bool Box2D = false;
		inline bool Box3D = false;
		inline bool Skeleton = false;
		inline bool Distance = false;
		inline bool Name = false;
		inline bool Health = false;
		inline bool Lines = false;
		inline bool CrewCheck = false;
	}

	namespace AimbotCannon
	{
		inline bool SpreadMode = false;
		inline bool ChainShotAdjust = false;
		inline bool DeckShotAdjust = false;
		inline bool DrawPredictionCast = false;
	}

	namespace AimbotWeapon
	{
		inline bool Memory = false;
		inline bool Silent = false;
		inline bool Wallbangs = false;
		inline bool TeamCheck = false;
		inline bool Triggerbot = false;
		inline bool AntiFreeze = false;
		inline bool VisibleCheck = false;
	}

	namespace Settings {
		inline bool KeyboardMode = false; //true = AZERTY, false = QWERTY
	}
}