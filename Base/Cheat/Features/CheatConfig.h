#pragma once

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

		inline bool Aimbot = false;
	}

	namespace Exploit {
		inline bool AirControl = false;
		inline bool AntiAFK = false;
	}

	namespace Visuals {
		inline bool PlayerESP = false;
		inline bool StormESP = false;
		inline bool WorldEventESP = false;
		inline bool ShipESP = false;
		inline bool Box = false;
	}

	namespace Settings {
		inline bool KeyboardMode = true; //true = AZERTY, false = QWERTY
	}
}