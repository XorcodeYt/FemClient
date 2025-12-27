#include <Windows.h>
#include "External/SDK/sdk.h"
#include "Cheat/Overlay/overlay.h"
#include "Cheat/Core/Threads/game.h"


int main()
{

	_tslog->log("WARN", "Attempting To Init Driver!");

	if (!CDriver->IsDeviceAlive())
		_tslog->log("FAILED", "Device Not Found!");
	
	if (!CDriver->CDriver())
	{
		_tslog->log("FAILED", "Driver Failed To Load!");
		exit(0);
	}


	_tslog->log("SUCCESS", "Driver Loaded Successfully!");
	Sleep(1500);

	GameThreads::GEngine->OnStart();


	_tslog->log("WARN", "Attempting To Init Overlay!");

	if (!overlay->Init())
		_tslog->log("FAILED", "Overlay Failed To Load!");
		exit(0);

	_tslog->log("SUCCESS", "Overlay Inited!");
}