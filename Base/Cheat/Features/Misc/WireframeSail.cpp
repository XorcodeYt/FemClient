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
            auto mesh = read<uintptr_t>(reinterpret_cast<uintptr_t>(Sail.actor) + 0x508);
            auto wireframe = read<bool>(mesh + 0x660);
            write<bool>(mesh + 0x660, true);

            
        }

        std::this_thread::sleep_for(std::chrono::milliseconds(1));
    }

}
