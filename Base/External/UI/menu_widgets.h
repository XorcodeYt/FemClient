#pragma once
#include <Windows.h>
#include <imgui.h>

inline static void DrawGradientRect(ImVec2 pos, ImVec2 size, ImU32 colTL, ImU32 colTR, ImU32 colBL, ImU32 colBR)
{
	ImDrawList* dl = ImGui::GetWindowDrawList();
	dl->AddRectFilledMultiColor(
		pos,
		ImVec2(pos.x + size.x, pos.y + size.y),
		colTL, colTR, colBR, colBL
	);
}
inline bool GradientButton(const char* label, ImVec2 size = ImVec2(0, 0))
{
	ImVec2 pos = ImGui::GetCursorScreenPos();
	ImVec2 text = ImGui::CalcTextSize(label);

	// If no height provided, choose something reasonable
	if (size.x <= 0) size.x = ImGui::CalcItemWidth();
	if (size.y <= 0) size.y = text.y + 6.0f;   // simple padding (edit if needed)

	ImGui::InvisibleButton(label, size);

	bool hovered = ImGui::IsItemHovered();
	bool pressed = ImGui::IsItemClicked();

	ImDrawList* dl = ImGui::GetWindowDrawList();

	// top & bottom colors (edit these however you want)
	ImVec4 top = hovered ? ImVec4(0.35f, 0.65f, 1.0f, 1.0f) : ImVec4(0.25f, 0.55f, 1.0f, 1.0f);
	ImVec4 bot = hovered ? ImVec4(0.20f, 0.40f, 0.85f, 1.0f) : ImVec4(0.10f, 0.30f, 0.75f, 1.0f);

	dl->AddRectFilledMultiColor(
		pos,
		ImVec2(pos.x + size.x, pos.y + size.y),
		ImGui::ColorConvertFloat4ToU32(top),
		ImGui::ColorConvertFloat4ToU32(top),
		ImGui::ColorConvertFloat4ToU32(bot),
		ImGui::ColorConvertFloat4ToU32(bot)
	);

	// text centered
	dl->AddText(
		ImVec2(
			pos.x + (size.x - text.x) * 0.5f,
			pos.y + (size.y - text.y) * 0.5f
		),
		IM_COL32_WHITE,
		label
	);

	return pressed;
}



struct AnimatedTab
{
	float t = 0.0f;       // animation 0 → 1
	bool lastActive = false;
};


inline float ClampF(float v, float lo, float hi)
{
	return v < lo ? lo : (v > hi ? hi : v);
}


inline bool Tab(const char* label, bool active, AnimatedTab& state, ImVec2 size = ImVec2(0, 0))
{
	if (active)
	{
		if (!state.lastActive)
			state.t = 0.0f;

		state.t += ImGui::GetIO().DeltaTime * 4.0f;
	}
	else
	{
		state.t -= ImGui::GetIO().DeltaTime * 4.0f;
	}
	state.t = ClampF(state.t, 0.0f, 1.0f);
	state.lastActive = active;


	ImVec2 pos = ImGui::GetCursorScreenPos();
	ImVec2 text = ImGui::CalcTextSize(label);

	if (size.x <= 0) size.x = ImGui::CalcItemWidth();
	if (size.y <= 0) size.y = text.y + 6.0f;

	ImGui::InvisibleButton(label, size);
	bool pressed = ImGui::IsItemClicked();

	ImDrawList* dl = ImGui::GetWindowDrawList();
	float rounding = 8.0f;

	ImVec4 defaultCol = ImVec4(0.16f, 0.16f, 0.18f, 0.0f);

	ImVec4 leftActive = ImVec4(0.70f, 0.20f, 1.00f, state.t);
	ImVec4 rightActive = ImVec4(0.70f, 0.20f, 1.00f, 0.0f);

	float glowStrength = state.t * 0.8f;
	ImU32 glowColor = ImGui::ColorConvertFloat4ToU32(ImVec4(0.70f, 0.20f, 1.00f, glowStrength));


	if (state.t > 0.01f)
	{
		//dl->AddRect(
		//	ImVec2(pos.x - 4, pos.y - 4),
		//	ImVec2(pos.x + size.x + 4, pos.y + size.y + 4),
		//	glowColor,
		//	rounding + 4,
		//	0,
		//	5.0f                // thickness = softness
		//);
	}


	if (state.t <= 0.01f)
	{
		dl->AddRectFilled(
			pos,
			ImVec2(pos.x + size.x, pos.y + size.y),
			ImGui::ColorConvertFloat4ToU32(defaultCol),
			rounding
		);
	}
	else
	{
		dl->AddRectFilledMultiColor(
			pos,
			ImVec2(pos.x + size.x, pos.y + size.y),
			ImGui::ColorConvertFloat4ToU32(leftActive),
			ImGui::ColorConvertFloat4ToU32(rightActive),
			ImGui::ColorConvertFloat4ToU32(rightActive),
			ImGui::ColorConvertFloat4ToU32(leftActive)
		);

		dl->AddRect(
			pos,
			ImVec2(pos.x + size.x, pos.y + size.y),
			IM_COL32_BLACK_TRANS,
			rounding
		);
	}

	dl->AddText(
		{
			pos.x + (size.x - text.x) * 0.5f,
			pos.y + (size.y - text.y) * 0.5f
		},
		IM_COL32_WHITE,
		label
	);

	return pressed;
}


struct AnimatedCheckbox
{
	float t = 0.0f;
	bool lastState = false;
};

inline bool CheckBox(const char* label, bool* v, AnimatedCheckbox& anim, float size = 20.0f, float padding = 3.0f, float rounding = 4.0f)
{
	if (*v)
	{
		if (!anim.lastState) anim.t = 0.0f;
		anim.t += ImGui::GetIO().DeltaTime * 8.0f;
	}
	else
	{
		anim.t -= ImGui::GetIO().DeltaTime * 8.0f;
	}
	anim.t = anim.t < 0.0f ? 0.0f : (anim.t > 1.0f ? 1.0f : anim.t);
	anim.lastState = *v;

	ImVec2 pos = ImGui::GetCursorScreenPos();
	ImVec2 labelSize = ImGui::CalcTextSize(label);
	ImVec2 totalSize(size + 5.0f + labelSize.x, size);

	ImGui::InvisibleButton(label, totalSize);
	if (ImGui::IsItemClicked())
		*v = !*v;

	ImDrawList* dl = ImGui::GetWindowDrawList();

	ImU32 frameColor = IM_COL32(150, 150, 150, 255); // outline
	ImU32 fillColor = IM_COL32(180, 100, 250, 255); // check fill
	ImU32 bgColor = ImGui::GetColorU32(ImGuiCol_WindowBg); // background

	dl->AddRectFilled(pos, ImVec2(pos.x + size, pos.y + size), bgColor, rounding);

	dl->AddRect(pos, ImVec2(pos.x + size, pos.y + size), frameColor, rounding);

	if (anim.t > 0.01f)
	{
		float innerSize = (size - 2 * padding) * anim.t;
		float offset = padding + (size - 2 * padding - innerSize) * 0.5f;
		ImVec2 fillPos = ImVec2(pos.x + offset, pos.y + offset);
		dl->AddRectFilled(fillPos, ImVec2(fillPos.x + innerSize, fillPos.y + innerSize), fillColor, rounding * 0.5f);
	}

	dl->AddText(ImVec2(pos.x + size + 5.0f, pos.y + (size - labelSize.y) * 0.5f), IM_COL32_WHITE, label);

	return ImGui::IsItemClicked();
}