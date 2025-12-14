#include <Windows.h>
#include "External/SDK/sdk.h"
#include "Cheat/Overlay/overlay.h"
#include "Cheat/Core/Threads/game.h"


int main()
{

	_tslog->log("WARN", "Attempting To Init Driver!");
	
	if (!CDriver->CDriver())
	{
		_tslog->log("FAIL", "Driver Failed To Load!");
		exit(0);
	}


	_tslog->log("SUCCESS", "Driver Loaded Successfully!");
	Sleep(1500);

	GameThreads::GEngine->OnStart();


	_tslog->log("WARN", "Attempting To Init Overlay!");

	if (!overlay->Init())
		_tslog->log("FAIL", "Overlay Failed To Load!");
		exit(0);

	_tslog->log("SUCCESS", "Overlay Inited!");
}