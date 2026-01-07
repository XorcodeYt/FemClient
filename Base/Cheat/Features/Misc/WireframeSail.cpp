#include "WireframeSail.h"

void WireframeSail::WireframeSail::OnStart()
{
	if (running) return;

	ImGui::InsertNotification({ ImGuiToastType_Success, 3000, "Wireframe Sails Enabled!" });

	running = true;
	worker = std::thread(&WireframeSail::Tick, this);
}

void WireframeSail::WireframeSail::OnStop()
{
	running = false;

    for (auto& Sail : Sails)
    {
        SDK::USkeletalMeshComponent* mesh = read<SDK::USkeletalMeshComponent*>(reinterpret_cast<uintptr_t>(Sail.actor) + 0x3b0);
        mesh->Wireframe(false);
    }

	if (worker.joinable())
		worker.join();
}

bool WireframeSail::WireframeSail::CanExecute()
{	
    return true;
}

void WireframeSail::WireframeSail::Tick()
{
    while (running)
    {
        if (!this->CanExecute())
        {
            std::this_thread::sleep_for(std::chrono::milliseconds(5));
            continue;
        }


        for (auto& Sail : Sails)
        {
            SDK::USkeletalMeshComponent* mesh = read<SDK::USkeletalMeshComponent*>(reinterpret_cast<uintptr_t>(Sail.actor) + 0x3b0);
            mesh->Wireframe(true);
        }

        std::this_thread::sleep_for(std::chrono::milliseconds(1));
    }

}
