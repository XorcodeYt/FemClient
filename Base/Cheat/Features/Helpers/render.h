#pragma once
#include <imgui.h>
#include <color.h>
#include <sdk.h>
#include <array>

namespace Render
{
	class KH
	{
	public:
		void Text(float x, float y, FLinearColor color, std::string text);
		void CorneredBox();
		void Box3D(const Vector2& screenCenter, const Vector3& size, ImColor color, float thickness, Vector3 camloc, Vector3 camrot, float fov);
		void Box();
		void Line();
		void HorizontalBar();
		void VerticleBar();
		void DrawTextWithRoundedBackground(const char* text, const ImVec2& position, FLinearColor textColor, float padding = 15.0f);
		void DrawHealthBar(float x, float y, float w, float h, int health);
	};

	inline KH* kh;
}