#include "menu.h"
#include <vector>

constexpr float TAB_WIDTH = 180.0f;
constexpr float TAB_HEIGHT = 28.0f;
constexpr float TAB_INDENT = 50.0f;
constexpr float TAB_SPACING = 10.0f;
constexpr float CATEGORY_FONT_SCALE = 0.7f;
constexpr float LOGO_SCALE = 0.6f;
constexpr ImVec2 WINDOW_SIZE = ImVec2(900.0f, 500.0f);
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
    {"VISUALS", {"World", "Players", "Entities"}},
    {"WEAPONS", {"Mods"}},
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

    switch (menu::vars::selected_tab) {
    case 0: 
        ImGui::Columns(2, "TabColumns", false); 
        ImGui::SetColumnWidth(0, 325.0f);
        ImGui::BeginChild("LeftColumn", ImVec2(0, 0), false);
        ImGui::SliderFloat("Example Slider", &exampleSliderValue, 0.0f, 100.0f);
        ImGui::Checkbox("Example Checkbox", &exampleCheckboxValue);
        ImGui::ColorEdit4("Example Color", (float*) &exampleColorValue);
        ImGui::EndChild();

        ImGui::NextColumn();
        ImGui::BeginChild("RightColumn", ImVec2(0, 0), false);
        ImGui::SliderFloat("Example Slider", &exampleSliderValue, 0.0f, 100.0f);
        ImGui::Checkbox("Example Checkbox", &exampleCheckboxValue);
        ImGui::ColorEdit4("Example Color", (float*)&exampleColorValue);
        ImGui::EndChild();

        ImGui::Columns(1); 

        break;
    case 1:
        break;
    case 2:
        break;
    case 3:
        break;
    case 4:
        break;
    case 5:
        break;
    case 6:
        break;
    case 7:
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
