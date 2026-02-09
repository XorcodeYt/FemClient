#include "render.h"
#include "WorldToScreen.h"

void Render::KH::Text(float x, float y, FLinearColor color, std::string text)
{
	ImGui::GetBackgroundDrawList()->AddText(ImVec2(x, y), IM_COL32(color.R, color.G, color.B, color.A), text.c_str());
}

void Render::KH::CorneredBox()
{
}
ImVec2 Project(const Vector3& v, const ImVec2& screenCenter) {
    return ImVec2(screenCenter.x + v.x, screenCenter.y + v.y);
}


void Render::KH::Box3D(const Vector2& screenCenter, const Vector3& size, ImColor color, float thickness, Vector3 camloc, Vector3 camrot, float fov)
{
    ImDrawList* draw = ImGui::GetBackgroundDrawList();

    // Define corners relative to origin (0,0,0)
    std::array<Vector3, 8> corners = {
        Vector3{-size.x / 2, -size.y / 2, -size.z / 2},
        Vector3{ size.x / 2, -size.y / 2, -size.z / 2},
        Vector3{ size.x / 2,  size.y / 2, -size.z / 2},
        Vector3{-size.x / 2,  size.y / 2, -size.z / 2},
        Vector3{-size.x / 2, -size.y / 2,  size.z / 2},
        Vector3{ size.x / 2, -size.y / 2,  size.z / 2},
        Vector3{ size.x / 2,  size.y / 2,  size.z / 2},
        Vector3{-size.x / 2,  size.y / 2,  size.z / 2}
    };

    // Project each corner to screen
    std::array<ImVec2, 8> proj;
    for (int i = 0; i < 8; i++)
    {
        Vector2 s;
        Vector3 worldPos = { screenCenter._x + corners[i].x, screenCenter._y + corners[i].y, corners[i].z }; // offset in world
        if (!WorldToScreen(worldPos, &s, camloc, camrot, fov))
            return; // skip if offscreen
        proj[i] = ImVec2(s._x, s._y);
    }

    // Box edges
    int edges[12][2] = {
        {0,1},{1,2},{2,3},{3,0},
        {4,5},{5,6},{6,7},{7,4},
        {0,4},{1,5},{2,6},{3,7}
    };

    for (auto& e : edges)
        draw->AddLine(proj[e[0]], proj[e[1]], color, thickness);
}


void Render::KH::Box()
{
}

void Render::KH::Line()
{
}

void Render::KH::HorizontalBar()
{
}

void Render::KH::VerticleBar()
{
}

void Render::KH::DrawTextWithRoundedBackground(const char* text, const ImVec2& position, FLinearColor textColor, float padding)
{
	if (!text || !*text) return;

	ImVec2 textSize = ImGui::CalcTextSize(text);
	if (textSize.x <= 0.0f || textSize.y <= 0.0f) return;

	ImVec2 rectMin(position.x - padding, position.y - padding);
	ImVec2 rectMax(position.x + textSize.x + padding, position.y + textSize.y + padding);

	float radius = 10.0f;
	float width = rectMax.x - rectMin.x;
	float height = rectMax.y - rectMin.y;

	float safeRadius = radius;
	if (safeRadius > width * 0.5f)  safeRadius = width * 0.5f;
	if (safeRadius > height * 0.5f) safeRadius = height * 0.5f;
	if (safeRadius < 0.0f) safeRadius = 0.0f; // prevent negative/overflow

	ImDrawList* drawList = ImGui::GetBackgroundDrawList();
	if (!drawList) return;

	drawList->AddRectFilled(rectMin, rectMax, ImColor(0, 0, 0, 100), safeRadius);
	drawList->AddText(position, IM_COL32(textColor.R, textColor.G, textColor.B, textColor.A), text);
}

void Render::KH::DrawHealthBar(float x, float y, float w, float h, int health)
{
    if (health < 0) health = 0;
    if (health > 100) health = 100;

    float barWidth = (w * health) / 100.0f;
    float offsetX = (w - barWidth) / 2.0f;

    ImColor barColor(
        static_cast<int>(255 - (health * 2.55f)),
        static_cast<int>(health * 2.55f),
        0, 255);

    ImDrawList* drawList = ImGui::GetBackgroundDrawList();

    drawList->AddRect(ImVec2(x, y), ImVec2(x + w, y + h), IM_COL32(0, 0, 0, 255), 5.f);

    drawList->AddRectFilled(ImVec2(x + offsetX, y), ImVec2(x + w - offsetX, y + h), barColor, 5.f);
}
