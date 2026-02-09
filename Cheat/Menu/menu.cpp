#include "menu.h"
#include <vector>

constexpr float TAB_WIDTH = 180.0f;
constexpr float TAB_HEIGHT = 28.0f;
constexpr float TAB_INDENT = 50.0f;
constexpr float TAB_SPACING = 10.0f;
constexpr float CATEGORY_FONT_SCALE = 0.7f;
constexpr float LOGO_SCALE = 0.6f;
constexpr ImVec2 WINDOW_SIZE = ImVec2(900.0f, 550.0f);
constexpr ImVec2 WINDOW_PADDING = ImVec2(15.0f, 15.0f);
constexpr float WINDOW_ROUNDING = 10.0f;

constexpr ImVec4 BACKGROUND_COLOR = ImVec4(245 / 255.0f, 240 / 255.0f, 255 / 255.0f, 1.0f);
constexpr ImVec4 TEXT_COLOR = ImVec4(50 / 255.0f, 50 / 255.0f, 55 / 255.0f, 1.0f);
constexpr ImVec4 CATEGORY_TEXT_COLOR = ImVec4(0.5f, 0.5f, 0.5f, 1.0f);
constexpr ImVec4 HEADER_COLOR = ImVec4(0.2f, 0.2f, 0.22f, 0.0f);
constexpr ImVec4 HEADER_HOVERED_COLOR = ImVec4(0.25f, 0.25f, 0.27f, 0.0f);
constexpr ImVec4 HEADER_ACTIVE_COLOR = ImVec4(0.2f, 0.2f, 0.22f, 0.0f);

struct TabCategory {
    const char* name;
    std::vector<const char*> tabs;
};

static const std::vector<TabCategory> g_tabCategories = {
    {"VISUALS", {"World", "Players", "Ships"}},
    {"Aiming", {"Weapon", "Cannon"}},
    {"MISC", {"Exploits", "Misc"}},
    {"SETTINGS", {"Settings", "Subscription"}}
};

void RenderCategoryHeader(const char* categoryName) {
    ImGui::SetCursorPosX(TAB_INDENT - TAB_SPACING);
    ImGui::PushStyleColor(ImGuiCol_Text, CATEGORY_TEXT_COLOR);
    ImGui::SetWindowFontScale(CATEGORY_FONT_SCALE);
    ImGui::Text("%s", categoryName);
    ImGui::SetWindowFontScale(1.0f);
    ImGui::PopStyleColor();
    ImGui::Spacing();
}

bool RenderTabButton(const char* label, int tabIndex) {
    const bool isSelected = (menu::vars::selected_tab == tabIndex);
    const ImVec2 buttonSize = ImVec2(TAB_WIDTH - 20.0f, TAB_HEIGHT);

    if (isSelected) {
        ImGui::PushStyleColor(ImGuiCol_Text, ImVec4(0.4f, 0.4f, 0.4f, 1.0f));
    }

    if (ImGui::Selectable(label, isSelected, 0, buttonSize)) {
        menu::vars::selected_tab = tabIndex;
        if (isSelected) ImGui::PopStyleColor();
        return true;
    }

    if (isSelected) {
        ImGui::PopStyleColor();
    }

    return false;
}

void RenderLogo() {
    if (!menu::vars::dxLogoTexture) return;

    const ImTextureID logoTexture = (ImTextureID)menu::vars::dxLogoTexture;
    const float logoSize = TAB_WIDTH * LOGO_SCALE;
    const float logoX = (TAB_WIDTH - logoSize) * 0.5f;

    ImGui::SetCursorPosX(logoX - TAB_SPACING);
    ImGui::Image(logoTexture, ImVec2(logoSize, logoSize));
    ImGui::Spacing();
    ImGui::Spacing();
}

void DrawTabs() {
    int tabIndex = 0;

    for (const auto& category : g_tabCategories) {
        RenderCategoryHeader(category.name);

        ImGui::Indent(TAB_INDENT);
        for (const char* tabName : category.tabs) {
            RenderTabButton(tabName, tabIndex++);
        }
        ImGui::Unindent(TAB_INDENT);

        ImGui::Spacing();
        ImGui::Spacing();
    }
}

void menu::InitMenu(LPDIRECT3DDEVICE9 g_pd3dDevice) {
    ImGui::PushStyleVar(ImGuiStyleVar_WindowRounding, WINDOW_ROUNDING);
    ImGui::PushStyleVar(ImGuiStyleVar_WindowPadding, WINDOW_PADDING);
    ImGui::PushStyleVar(ImGuiStyleVar_ChildBorderSize, 0.0F);
    ImGui::PushStyleColor(ImGuiCol_WindowBg, BACKGROUND_COLOR);
    ImGui::PushStyleColor(ImGuiCol_Text, TEXT_COLOR);
    ImGui::PushStyleColor(ImGuiCol_Header, HEADER_COLOR);
    ImGui::PushStyleColor(ImGuiCol_HeaderHovered, HEADER_HOVERED_COLOR);
    ImGui::PushStyleColor(ImGuiCol_HeaderActive, HEADER_ACTIVE_COLOR);

    ImGuiIO& io = ImGui::GetIO();
    vars::font = io.Fonts->AddFontFromMemoryTTF((void*)gilroyfont, sizeof(gilroyfont), 16.0f);
    io.Fonts->Build();

    D3DXCreateTextureFromFileInMemory(g_pd3dDevice, logo, sizeof(logo), &vars::dxLogoTexture);
}

void RenderTabContent() {
    static float exampleSliderValue = 50.0f;
    static bool exampleCheckboxValue = false;
    static ImVec4 exampleColorValue = ImVec4(1.0f, 0.0f, 0.0f, 1.0f);


    // Aiming
    static bool prevWPNAimbot = false;
    static bool prevCANAimbot = false;


    // World
    static bool prevWorldEventEsp = false;
    static bool prevStormEsp = false;;
    static bool prevLootEsp = false;

    // Players
    static bool prevPlayerEsp = false;
    static bool prevPlayerList = false;
    static bool prevOxygenEsp = false;

    //Ships
    static bool prevShipEsp = false;

    // View
    static bool prevFOV = false;
    static bool FreeCam = false;

    // Weapon Mods
    static bool prevWeaponMods = false;

    // World Edit
    static bool WorldEditor = false;


    // Exploits
    static bool movements = false;
    static bool prevAirControl = false;
    static bool ExtendedInteract = false;
    static bool ThirdPerson = false;
    static bool WireFramePlayer = false;
    static bool WireFrameSails = false;
    static bool ItemSizeChanger = false;
    static bool antiDrunk = false;
    static bool AntiAfk = false;




    switch (menu::vars::selected_tab) {
    case 0:
        ImGui::Columns(2, "TabColumns", false);
        ImGui::SetColumnWidth(0, 325.0f);
        ImGui::BeginChild("LeftColumn", ImVec2(0, 0), false);
        //ImGui::SliderFloat("Example Slider", &exampleSliderValue, 0.0f, 100.0f);
        //ImGui::Checkbox("Example Checkbox", &exampleCheckboxValue);
        //ImGui::ColorEdit4("Example Color", (float*) &exampleColorValue);

        if (ImGui::Checkbox("Enable World Events", &config::Visuals::WorldEventESP))
        {
            if (config::Visuals::WorldEventESP && !prevWorldEventEsp)
                WorldEventESP::worldeventesp->OnStart();
            else if (!config::Visuals::WorldEventESP && prevWorldEventEsp)
                WorldEventESP::worldeventesp->OnStop();

            prevWorldEventEsp = config::Visuals::WorldEventESP;
        }

        if (ImGui::Checkbox("Enable Storm", &config::Visuals::StormESP))
        {
            if (config::Visuals::StormESP && !prevStormEsp)
                StormESP::stormesp->OnStart();
            else if (!config::Visuals::StormESP && prevStormEsp)
                StormESP::stormesp->OnStop();

            prevStormEsp = config::Visuals::StormESP;
        }




        ImGui::EndChild();

        ImGui::NextColumn();
        //ImGui::BeginChild("RightColumn", ImVec2(0, 0), false);
        //ImGui::SliderFloat("Example Slider", &exampleSliderValue, 0.0f, 100.0f);
        //ImGui::Checkbox("Example Checkbox", &exampleCheckboxValue);
        //ImGui::ColorEdit4("Example Color", (float*)&exampleColorValue);
        //ImGui::EndChild();

        ImGui::Columns(1);

        break;
    case 1:

        ImGui::Columns(2, "TabColumns", false);
        ImGui::SetColumnWidth(0, 325.0f);
        ImGui::BeginChild("LeftColumn", ImVec2(0, 0), false);
        //ImGui::SliderFloat("Example Slider", &exampleSliderValue, 0.0f, 100.0f);
        //ImGui::Checkbox("Example Checkbox", &exampleCheckboxValue);
        //ImGui::ColorEdit4("Example Color", (float*) &exampleColorValue);
        if (ImGui::Checkbox("Enable Player ESP", &config::Visuals::PlayerESP))
        {
            if (config::Visuals::PlayerESP && !prevPlayerEsp)
                PlayerESP::playeresp->OnStart();
            else if (!config::Visuals::PlayerESP && prevPlayerEsp)
                PlayerESP::playeresp->OnStop();

            prevPlayerEsp = config::Visuals::PlayerESP;
        }



        if (ImGui::Checkbox("Enable Player List", &config::Visuals::PL))
        {
            if (config::Visuals::PL && !prevPlayerList)
                PlayerList::playerlist->OnStart();
            else if (!config::Visuals::PL && prevPlayerList)
                PlayerList::playerlist->OnStop();

            prevPlayerList = config::Visuals::PL;
        }

        if (ImGui::Checkbox("Enable Oxygen", &config::Visuals::OxygenESP))
        {
            if (config::Visuals::OxygenESP && !prevOxygenEsp)
                OxygenLevel::oxygenesp->OnStart();
            else if (!config::Visuals::OxygenESP && prevOxygenEsp)
                OxygenLevel::oxygenesp->OnStop();

            prevOxygenEsp = config::Visuals::OxygenESP;
        }



        ImGui::EndChild();

        ImGui::NextColumn();
        //ImGui::BeginChild("RightColumn", ImVec2(0, 0), false);
        //ImGui::SliderFloat("Example Slider", &exampleSliderValue, 0.0f, 100.0f);
        //ImGui::Checkbox("Example Checkbox", &exampleCheckboxValue);
        //ImGui::ColorEdit4("Example Color", (float*)&exampleColorValue);
        //ImGui::EndChild();

        ImGui::Columns(1);

        break;
    case 2:
        ImGui::Columns(2, "TabColumns", false);
        ImGui::SetColumnWidth(0, 325.0f);
        ImGui::BeginChild("LeftColumn", ImVec2(0, 0), false);
        if (ImGui::Checkbox("Enable Ship", &config::Visuals::ShipESP))
        {
            if (config::Visuals::ShipESP && !prevShipEsp)
                ShipESP::shipesp->OnStart();
            else if (!config::Visuals::ShipESP && prevShipEsp)
                ShipESP::shipesp->OnStop();

            prevShipEsp = config::Visuals::ShipESP;
        }

        ImGui::EndChild();

        ImGui::NextColumn();
        //ImGui::BeginChild("RightColumn", ImVec2(0, 0), false);
        //ImGui::SliderFloat("Example Slider", &exampleSliderValue, 0.0f, 100.0f);
        //ImGui::Checkbox("Example Checkbox", &exampleCheckboxValue);
        //ImGui::ColorEdit4("Example Color", (float*)&exampleColorValue);
        //ImGui::EndChild();

        ImGui::Columns(1);
        break;
    case 3:
        ImGui::Columns(2, "TabColumns", false);
        ImGui::SetColumnWidth(0, 325.0f);
        ImGui::BeginChild("LeftColumn", ImVec2(0, 0), false);
        if (ImGui::Checkbox("Enable Weapon Aimbot", &config::WeaponMods::Aimbot))
        {
            if (config::WeaponMods::Aimbot && !prevWPNAimbot)
                WeaponAimbot::WPNAimbot->OnStart();
            else if (!config::WeaponMods::Aimbot && prevWPNAimbot)
                WeaponAimbot::WPNAimbot->OnStop();

            prevWPNAimbot = config::WeaponMods::Aimbot;
        }

        ImGui::Spacing();

        ImGui::BeginDisabled(!config::WeaponMods::Aimbot);
        ImGui::Checkbox("Enable Silent Aimbot", &config::AimbotWeapon::Silent);
        ImGui::Spacing();
        ImGui::Checkbox("Enable Memory Aimbot", &config::AimbotWeapon::Memory);
        ImGui::Spacing();
        ImGui::Checkbox("Enable Wallbangs", &config::AimbotWeapon::Wallbangs);
        ImGui::Spacing();
        ImGui::Checkbox("Enable Crew Check", &config::AimbotWeapon::TeamCheck);
        ImGui::Spacing();
        ImGui::Checkbox("Enable Trigger Bot", &config::AimbotWeapon::Triggerbot);
        ImGui::Spacing();
        ImGui::Checkbox("Enable Anti-Freeze", &config::AimbotWeapon::AntiFreeze);
        ImGui::Spacing();
        ImGui::Checkbox("Enable Visible Check", &config::AimbotWeapon::VisibleCheck);


        ImGui::EndDisabled();

        ImGui::EndChild();

        ImGui::NextColumn();



        if (ImGui::Checkbox("Enable Weapon Mods", &config::WeaponMods::Enabled))
        {
            if (config::WeaponMods::Enabled && !prevWeaponMods)
                WeaponMods::weaponmods->OnStart();
            else if (!config::WeaponMods::Enabled && prevWeaponMods)
                WeaponMods::weaponmods->OnStop();

            prevWeaponMods = config::WeaponMods::Enabled;
        }

        ImGui::BeginDisabled(!config::WeaponMods::Enabled);

        ImGui::Checkbox("Enable Quick Swap", &config::WeaponMods::QuickSwap);
        ImGui::Checkbox("Enable Fast Scope", &config::WeaponMods::FastScope);
        ImGui::Checkbox("Enable Fast Shoot", &config::WeaponMods::FastShoot);
        ImGui::Checkbox("Enable Fast Zoom", &config::WeaponMods::FastZoom);
        ImGui::Checkbox("Enable Fast Reload", &config::WeaponMods::FastReload);
        ImGui::Checkbox("Enable Custom Bullet Color", &config::WeaponMods::BulletColorEnabled);
        ImGui::Checkbox("Enable Bullet Tracer", &config::WeaponMods::BullerTracer);
        ImGui::ColorEdit4("Bullet Color", (float*)&config::WeaponMods::BulletColor);

        ImGui::EndDisabled();


        //ImGui::BeginChild("RightColumn", ImVec2(0, 0), false);
        //ImGui::SliderFloat("Example Slider", &exampleSliderValue, 0.0f, 100.0f);
        //ImGui::Checkbox("Example Checkbox", &exampleCheckboxValue);
        //ImGui::ColorEdit4("Example Color", (float*)&exampleColorValue);
        //ImGui::EndChild();

        ImGui::Columns(1);
        break;
    case 4:
        ImGui::Columns(2, "TabColumns", false);
        ImGui::SetColumnWidth(0, 325.0f);
        ImGui::BeginChild("LeftColumn", ImVec2(0, 0), false);


        if (ImGui::Checkbox("Enable Cannon Aimbot", &config::WeaponMods::CannonAimbot))
        {
            if (config::WeaponMods::CannonAimbot && !prevCANAimbot)
                CannonAimbot::CANAimbot->OnStart();
            else if (!config::WeaponMods::CannonAimbot && prevCANAimbot)
                CannonAimbot::CANAimbot->OnStop();

            prevCANAimbot = config::WeaponMods::CannonAimbot;
        }
        ImGui::EndChild();

        ImGui::NextColumn();
        //ImGui::BeginChild("RightColumn", ImVec2(0, 0), false);
        //ImGui::SliderFloat("Example Slider", &exampleSliderValue, 0.0f, 100.0f);
        //ImGui::Checkbox("Example Checkbox", &exampleCheckboxValue);
        //ImGui::ColorEdit4("Example Color", (float*)&exampleColorValue);
        //ImGui::EndChild();

        ImGui::Columns(1);
        break;
    case 5:
        ImGui::Columns(2, "TabColumns", false);
        ImGui::SetColumnWidth(0, 325.0f);
        ImGui::BeginChild("LeftColumn", ImVec2(0, 0), false);
        if (ImGui::Checkbox("Enable Air Control", &config::Exploit::AirControl))
        {
            if (config::Exploit::AirControl && !prevAirControl)
            {
                AirControl::aircontrol->OnStart();
            }
            else if (!config::Exploit::AirControl && prevAirControl)
            {
                AirControl::aircontrol->OnStop();
            }

            prevAirControl = config::Exploit::AirControl;
        }

        if (ImGui::Checkbox("Enable Extended Interact", &config::Exploit::ExtendedInteract))
        {
            if (config::Exploit::ExtendedInteract && !ExtendedInteract)
            {
                ExtendInterract::extendinterract->OnStart();
            }
            else if (!config::Exploit::ExtendedInteract && ExtendedInteract)
            {
                ExtendInterract::extendinterract->OnStop();
            }

            ExtendedInteract = config::Exploit::ExtendedInteract;
        }

        if (ImGui::Checkbox("Enable Item Size Changer", &config::Exploit::ItemSizeChanger))
        {
            if (config::Exploit::ItemSizeChanger && !ItemSizeChanger)
            {
                ItemSize::itemsize->OnStart();
            }
            else if (!config::Exploit::ItemSizeChanger && ItemSizeChanger)
            {
                ItemSize::itemsize->OnStop();
            }

            ItemSizeChanger = config::Exploit::ItemSizeChanger;
        }



        if (ImGui::Checkbox("Enable Movement Tweaks", &movements))
        {
            if (movements)
            {
                Movement::mouvement->OnStart();
            }
            else
            {
                Movement::mouvement->OnStop();
            }
        }
        ImGui::BeginDisabled(!movements);
        ImGui::Checkbox("Enable Ocean Glide [key : C (toggle)]", &config::Exploit::OceanGlide);
        ImGui::Checkbox("Enable Underwater Walk [key : V]", &config::Exploit::UnderwaterWalk);
        ImGui::Checkbox("Enable Bunny Hop [key : Space]", &config::Exploit::bhop);
        ImGui::EndDisabled();

        ImGui::EndChild();

        ImGui::NextColumn();
        //ImGui::BeginChild("RightColumn", ImVec2(0, 0), false);
        ImGui::SliderFloat("Item Size (X)", &config::Visuals::ItemSize.x, 0.0f, 100.f);
        ImGui::SliderFloat("Item Size (Y)", &config::Visuals::ItemSize.y, 0.0f, 100.f);
        ImGui::SliderFloat("Item Size (Z)", &config::Visuals::ItemSize.z, 0.0f, 100.f);
        //ImGui::Checkbox("Example Checkbox", &exampleCheckboxValue);
        //ImGui::ColorEdit4("Example Color", (float*)&exampleColorValue);
        //ImGui::EndChild();

        ImGui::Columns(1);
        break;
    case 6:
        ImGui::Columns(2, "TabColumns", false);
        ImGui::SetColumnWidth(0, 325.0f);
        ImGui::BeginChild("LeftColumn", ImVec2(0, 0), false);

        if (ImGui::Checkbox("Enable Custom Fov", &config::view::FOVEnabled))
        {
            if (config::view::FOVEnabled && !prevFOV)
                FOV::fov->OnStart();
            else if (!config::view::FOVEnabled && prevFOV)
                FOV::fov->OnStop();

            prevFOV = config::view::FOVEnabled;
        }

        ImGui::BeginDisabled(!config::view::FOVEnabled);
        ImGui::SliderFloat("FOV Value", &config::view::FOVValue, 90.0f, 180.0f);
        ImGui::EndDisabled();


        ImGui::Spacing();
        ImGui::Spacing();


        ImGui::Spacing();
        ImGui::Spacing();


        if (ImGui::Checkbox("Enable World Editor", &config::Misc::WorldSettingChanger))
        {
            if (config::Misc::WorldSettingChanger && !WorldEditor)
            {
                WorldEditor::worldeditor->OnStart();
            }
            else if (!config::Misc::WorldSettingChanger && WorldEditor)
            {
                WorldEditor::worldeditor->OnStop();
            }

            WorldEditor = config::Misc::WorldSettingChanger;
        }

        ImGui::BeginDisabled(!config::Misc::WorldSettingChanger);

        ImGui::Checkbox("Enable Time Changer", &config::Misc::TimeChanger);
        ImGui::Checkbox("Enable No Fog", &config::Misc::RemoveFog);
        ImGui::Checkbox("Enable No Sky", &config::Misc::RemoveSky);
        ImGui::Checkbox("Enable No Clouds", &config::Misc::RemoveClouds);
        ImGui::Checkbox("Enable No Underwater Fog", &config::Misc::RemoveUnderwaterFog);
        ImGui::EndDisabled();


        ImGui::EndChild();

        ImGui::NextColumn();
        ImGui::BeginChild("RightColumn", ImVec2(0, 0), false);
        //ImGui::SliderFloat("Example Slider", &exampleSliderValue, 0.0f, 100.0f);
        //ImGui::Checkbox("Example Checkbox", &exampleCheckboxValue);
        //ImGui::ColorEdit4("Example Color", (float*)&exampleColorValue);

        ImGui::SliderFloat("Time Value", &config::Misc::timevalue, 0.f, 24.f);


        ImGui::EndChild();

        ImGui::Columns(1);
        break;
    case 7:
        ImGui::Columns(2, "TabColumns", false);
        ImGui::SetColumnWidth(0, 325.0f);
        ImGui::BeginChild("LeftColumn", ImVec2(0, 0), false);


        ImGui::EndChild();

        ImGui::NextColumn();
        //ImGui::BeginChild("RightColumn", ImVec2(0, 0), false);
        //ImGui::SliderFloat("Example Slider", &exampleSliderValue, 0.0f, 100.0f);
        //ImGui::Checkbox("Example Checkbox", &exampleCheckboxValue);
        //ImGui::ColorEdit4("Example Color", (float*)&exampleColorValue);
        //ImGui::EndChild();

        ImGui::Columns(1);
        break;
    default:
        break;
    }
}

void menu::RenderMenu()
{
    ImGuiIO& io = ImGui::GetIO();
    ImGuiStyle& style = ImGui::GetStyle();

    float target = menu_open ? 1.0f : 0.0f;
    float animSpeed = 1.0f / menu::animDuration;

    if (menu::openAnim < target) {
        menu::openAnim += animSpeed * io.DeltaTime;
        if (menu::openAnim > target) menu::openAnim = target;
    }
    else if (menu::openAnim > target) {
        menu::openAnim -= animSpeed * io.DeltaTime;
        if (menu::openAnim < target) menu::openAnim = target;
    }

    if (menu::openAnim <= 0.0f)
        return;

    ImVec2 menuSize = WINDOW_SIZE;
    ImVec2 display = io.DisplaySize;

    static ImVec2 menuPos(
        (display.x - menuSize.x) * 0.5f,
        (display.y - menuSize.y) * 0.5f
    );

    static bool firstFrame = true;

    if (menu::openAnim < 1.0f)
    {
        float easeT = 1.0f - powf(1.0f - menu::openAnim, 3.0f);

        ImVec2 hiddenPos = ImVec2(menuPos.x, display.y + 50);

        ImVec2 currentPos = ImVec2(
            menuPos.x,
            hiddenPos.y + (menuPos.y - hiddenPos.y) * easeT
        );

        ImGui::SetNextWindowPos(currentPos, ImGuiCond_Always);

    }
    else
    {
        if (firstFrame)
        {
            ImGui::SetNextWindowPos(menuPos, ImGuiCond_Once);
            firstFrame = false;
        }
    }

    ImGui::SetNextWindowSize(menuSize, ImGuiCond_Always);

    ImGui::Begin(
        "Kitten Hook", nullptr,
        ImGuiWindowFlags_NoResize |
        ImGuiWindowFlags_NoCollapse |
        ImGuiWindowFlags_NoScrollbar |
        ImGuiWindowFlags_NoScrollWithMouse |
        ImGuiWindowFlags_NoTitleBar
    );
    if (menu::openAnim >= 1.0f)
    {
        menuPos = ImGui::GetWindowPos();
    }

    ImGui::BeginChild("Tabs", ImVec2(TAB_WIDTH, 0), false, ImGuiWindowFlags_NoScrollbar);
    RenderLogo();
    ImGui::Spacing(); ImGui::Spacing();
    DrawTabs();
    ImGui::EndChild();

    ImGui::SameLine();

    ImGui::BeginChild("Content", ImVec2(0, 0), false);
    ImGui::Spacing(); ImGui::Spacing();
    RenderTabContent();
    ImGui::EndChild();

    ImGui::End();
}
