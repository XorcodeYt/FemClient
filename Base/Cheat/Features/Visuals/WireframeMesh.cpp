#include "WireframeMesh.h"

void WireframeMesh::WireframeMesh::OnStart()
{
	if (running) return;

	ImGui::InsertNotification({ ImGuiToastType_Success, 3000, "Wireframe Meshes Enabled!" });

	running = true;
	worker = std::thread(&WireframeMesh::Tick, this);
}

void WireframeMesh::WireframeMesh::OnStop()
{
	running = false;

	SDK::AAthenaPlayerCharacter* Player = reinterpret_cast<SDK::AAthenaPlayerCharacter*>(Cache::AcknoledgedPawn);

	Player->FirstPersonMesh()->Wireframe(false);
	Player->Mesh()->Wireframe(false);

	if (worker.joinable())
		worker.join();
}

bool WireframeMesh::WireframeMesh::CanExecute()
{
	SDK::AAthenaPlayerCharacter* Player = reinterpret_cast<SDK::AAthenaPlayerCharacter*>(Cache::AcknoledgedPawn);

	if (Player) return true;

	return false;
}

void WireframeMesh::WireframeMesh::Tick()
{
	while (running)
	{
		if (!this->CanExecute())
		{
			std::this_thread::sleep_for(std::chrono::milliseconds(5));
			continue;
		}

		SDK::AAthenaPlayerCharacter* Player = reinterpret_cast<SDK::AAthenaPlayerCharacter*>(Cache::AcknoledgedPawn);

		Player->FirstPersonMesh()->Wireframe(config::Visuals::HandWireframe);
		Player->Mesh()->Wireframe(config::Visuals::ThirdPersonWireframe);

		std::this_thread::sleep_for(std::chrono::milliseconds(1));
	}
}