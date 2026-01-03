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

        std::cout << "[WireframeSail] Sails size: " << Sails.size() << std::endl;

        for (const auto& Sail : Sails)
        {
            uintptr_t mesh = read<uintptr_t>(reinterpret_cast<uintptr_t>(Sail.actor) + 0x3b0);
            if (mesh > 0x1000000) {
                uintptr_t materialArray = read<uintptr_t>(mesh + 0x598);
                if (materialArray > 0x1000000) {
                    uintptr_t materialInterface = read<uintptr_t>(materialArray);
                    if (materialInterface > 0x1000000) {
                        uintptr_t baseMaterial = read<uintptr_t>(materialInterface + 0x20);
                        if (baseMaterial > 0x1000000) {
                            if (true) {
                                write<bool>(baseMaterial + 0x908, true);
                            }
                            else {
                                write<bool>(baseMaterial + 0x908, false);
                            }
                        }
                    }
                }
            }
            
        }

        std::this_thread::sleep_for(std::chrono::milliseconds(1));
    }

}
