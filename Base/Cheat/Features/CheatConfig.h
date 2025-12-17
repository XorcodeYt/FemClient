#pragma once

namespace config {
	namespace view {
		inline bool FovEnabled = false;
		inline float FovValue = 110.f;
	}

	namespace WeaponMods {
		inline bool QuickSwap = false;
		inline bool FastScope = false;
		inline bool FastShoot = false;
		inline bool FastZoom = false;
		inline bool FastReload = false;
	}

	namespace Exploit {
		inline bool AirControl = false;
	}

	namespace Settings {
		inline bool KeyboardMode = true; //true = AZERTY, false = QWERTY
	}
}

static bool prevAirControl = false;
