#pragma once
// imgui-notify by patrickcjk
// https://github.com/patrickcjk/imgui-notify

#ifndef IMGUI_NOTIFY
#define IMGUI_NOTIFY

#pragma once
#include <vector>
#include <string>
#include "icons.h"
#include <imgui.h>
#include <wtypes.h>

#define NOTIFY_MAX_MSG_LENGTH			4096		// Max message content length
#define NOTIFY_PADDING_X				20.f		// Bottom-left X padding
#define NOTIFY_PADDING_Y				20.f		// Bottom-left Y padding
#define NOTIFY_PADDING_MESSAGE_Y		10.f		// Padding Y between each message
#define NOTIFY_FADE_IN_OUT_TIME			150			// Fade in and out duration
#define NOTIFY_DEFAULT_DISMISS			3000		// Auto dismiss after X ms (default, applied only of no data provided in constructors)
#define NOTIFY_OPACITY					1.0f		// 0-1 Toast opacity
#define NOTIFY_TOAST_FLAGS				ImGuiWindowFlags_AlwaysAutoResize | ImGuiWindowFlags_NoDecoration | ImGuiWindowFlags_NoInputs | ImGuiWindowFlags_NoNav /*| ImGuiWindowFlags_NoBringToFrontOnFocus*/ | ImGuiWindowFlags_NoFocusOnAppearing
// Comment out if you don't want any separator between title and content
#define NOTIFY_USE_SEPARATOR

#define NOTIFY_INLINE					inline
#define NOTIFY_NULL_OR_EMPTY(str)		(!str ||! strlen(str))
#define NOTIFY_FORMAT(fn, format, ...)	if (format) { va_list args; va_start(args, format); fn(format, args, __VA_ARGS__); va_end(args); }

typedef int ImGuiToastType;
typedef int ImGuiToastPhase;
typedef int ImGuiToastPos;

enum ImGuiToastType_
{
	ImGuiToastType_None,
	ImGuiToastType_Success,
	ImGuiToastType_Warning,
	ImGuiToastType_Error,
	ImGuiToastType_Info,
	ImGuiToastType_COUNT
};

enum ImGuiToastPhase_
{
	ImGuiToastPhase_FadeIn,
	ImGuiToastPhase_Wait,
	ImGuiToastPhase_FadeOut,
	ImGuiToastPhase_Expired,
	ImGuiToastPhase_COUNT
};

enum ImGuiToastPos_
{
	ImGuiToastPos_TopLeft,
	ImGuiToastPos_TopCenter,
	ImGuiToastPos_TopRight,
	ImGuiToastPos_BottomLeft,
	ImGuiToastPos_BottomCenter,
	ImGuiToastPos_BottomRight,
	ImGuiToastPos_Center,
	ImGuiToastPos_COUNT
};

class ImGuiToast
{
private:
	ImGuiToastType	type = ImGuiToastType_None;
	char			title[NOTIFY_MAX_MSG_LENGTH];
	char			content[NOTIFY_MAX_MSG_LENGTH];
	int				dismiss_time = NOTIFY_DEFAULT_DISMISS;
	uint64_t		creation_time = 0;

private:
	// Setters

	NOTIFY_INLINE auto set_title(const char* format, va_list args) { vsnprintf(this->title, sizeof(this->title), format, args); }

	NOTIFY_INLINE auto set_content(const char* format, va_list args) { vsnprintf(this->content, sizeof(this->content), format, args); }

public:

	NOTIFY_INLINE auto set_title(const char* format, ...) -> void { NOTIFY_FORMAT(this->set_title, format); }

	NOTIFY_INLINE auto set_content(const char* format, ...) -> void { NOTIFY_FORMAT(this->set_content, format); }

	NOTIFY_INLINE auto set_type(const ImGuiToastType& type) -> void { IM_ASSERT(type < ImGuiToastType_COUNT); this->type = type; };

public:
	// Getters

	NOTIFY_INLINE auto get_title() -> char* { return this->title; };

	NOTIFY_INLINE auto get_default_title() -> const char*
	{
		if (!strlen(this->title))
		{
			switch (this->type)
			{
			case ImGuiToastType_None:
				return (const char*)"";
			case ImGuiToastType_Success:
				return (const char*)"Success";
			case ImGuiToastType_Warning:
				return (const char*)"Warning";
			case ImGuiToastType_Error:
				return (const char*)"Error";
			case ImGuiToastType_Info:
				return (const char*)"Info";
			}
		}

		return this->title;
	};

	NOTIFY_INLINE auto get_type() -> const ImGuiToastType& { return this->type; };

	NOTIFY_INLINE auto get_color() -> const ImVec4&
	{
		switch (this->type)
		{
		case ImGuiToastType_None:
			return { 255, 255, 255, 255 }; // White
		case ImGuiToastType_Success:
			return { 0, 255, 0, 255 }; // Green
		case ImGuiToastType_Warning:
			return { 255, 255, 0, 255 }; // Yellow
		case ImGuiToastType_Error:
			return { 255, 0, 0, 255 }; // Error
		case ImGuiToastType_Info:
			return { 0, 157, 255, 255 }; // Blue
		}
	}

	NOTIFY_INLINE auto get_icon() -> const char*
	{
		switch (this->type)
		{
		case ImGuiToastType_None:
			return NULL;
		case ImGuiToastType_Success:
			return ICON_FA_CHECK_CIRCLE;
		case ImGuiToastType_Warning:
			return ICON_FA_EXCLAMATION_TRIANGLE;
		case ImGuiToastType_Error:
			return ICON_FA_TIMES_CIRCLE;
		case ImGuiToastType_Info:
			return ICON_FA_INFO_CIRCLE;
		}
	}

	NOTIFY_INLINE auto get_content() -> const char* { return this->content; };

	NOTIFY_INLINE auto get_elapsed_time() { return GetTickCount64() - this->creation_time; }

	NOTIFY_INLINE auto get_phase() -> const ImGuiToastPhase&
	{
		const auto elapsed = get_elapsed_time();

		if (elapsed > NOTIFY_FADE_IN_OUT_TIME + this->dismiss_time + NOTIFY_FADE_IN_OUT_TIME)
		{
			return ImGuiToastPhase_Expired;
		}
		else if (elapsed > NOTIFY_FADE_IN_OUT_TIME + this->dismiss_time)
		{
			return ImGuiToastPhase_FadeOut;
		}
		else if (elapsed > NOTIFY_FADE_IN_OUT_TIME)
		{
			return ImGuiToastPhase_Wait;
		}
		else
		{
			return ImGuiToastPhase_FadeIn;
		}
	}

	NOTIFY_INLINE auto get_fade_percent() -> const float
	{
		const auto phase = get_phase();
		const auto elapsed = get_elapsed_time();

		if (phase == ImGuiToastPhase_FadeIn)
		{
			return ((float)elapsed / (float)NOTIFY_FADE_IN_OUT_TIME) * NOTIFY_OPACITY;
		}
		else if (phase == ImGuiToastPhase_FadeOut)
		{
			return (1.f - (((float)elapsed - (float)NOTIFY_FADE_IN_OUT_TIME - (float)this->dismiss_time) / (float)NOTIFY_FADE_IN_OUT_TIME)) * NOTIFY_OPACITY;
		}

		return 1.f * NOTIFY_OPACITY;
	}

public:
	// Constructors

	ImGuiToast(ImGuiToastType type, int dismiss_time = NOTIFY_DEFAULT_DISMISS)
	{
		IM_ASSERT(type < ImGuiToastType_COUNT);

		this->type = type;
		this->dismiss_time = dismiss_time;
		this->creation_time = GetTickCount64();

		memset(this->title, 0, sizeof(this->title));
		memset(this->content, 0, sizeof(this->content));
	}

	ImGuiToast(ImGuiToastType type, const char* format, ...) : ImGuiToast(type) { NOTIFY_FORMAT(this->set_content, format); }

	ImGuiToast(ImGuiToastType type, int dismiss_time, const char* format, ...) : ImGuiToast(type, dismiss_time) { NOTIFY_FORMAT(this->set_content, format); }
};

namespace ImGui
{
	NOTIFY_INLINE std::vector<ImGuiToast> notifications;
	/// <summary>
	/// Insert a new toast in the list
	/// </summary>
	static NOTIFY_INLINE VOID InsertNotification(const ImGuiToast& toast)
	{
		notifications.emplace_back(toast);
	}

	/// <summary>
	/// Remove a toast from the list by its index
	/// </summary>
	/// <param name="index">index of the toast to remove</param>
	NOTIFY_INLINE VOID RemoveNotification(int index)
	{
		notifications.erase(notifications.begin() + index);
	}

    // Constantes de style pour les notifications
    namespace NotifyStyle {
        constexpr float NOTIFY_WIDTH = 320.0f;
        constexpr float MNOTIFY_PADDING_X = 20.0f;
        constexpr float MNOTIFY_PADDING_Y = 15.0f;
        constexpr float NOTIFY_ROUNDING = 10.0f;
        constexpr float NOTIFY_SPACING = 10.0f;
        constexpr float NOTIFY_MARGIN = 20.0f;

        // Couleurs cohérentes avec le menu
        constexpr ImVec4 BG_COLOR = ImVec4(245 / 255.0f, 240 / 255.0f, 255 / 255.0f, 0.98f);
        constexpr ImVec4 TEXT_COLOR = ImVec4(50 / 255.0f, 50 / 255.0f, 55 / 255.0f, 1.0f);
        constexpr ImVec4 TITLE_COLOR = ImVec4(40 / 255.0f, 40 / 255.0f, 45 / 255.0f, 1.0f);

        // Couleurs par type
        constexpr ImVec4 SUCCESS_COLOR = ImVec4(76 / 255.0f, 175 / 255.0f, 80 / 255.0f, 1.0f);
        constexpr ImVec4 ERROR_COLOR = ImVec4(244 / 255.0f, 67 / 255.0f, 54 / 255.0f, 1.0f);
        constexpr ImVec4 WARNING_COLOR = ImVec4(255 / 255.0f, 152 / 255.0f, 0 / 255.0f, 1.0f);
        constexpr ImVec4 INFO_COLOR = ImVec4(33 / 255.0f, 150 / 255.0f, 243 / 255.0f, 1.0f);
    }

    NOTIFY_INLINE VOID RenderNotifications()
    {
        const auto vp_size = GetMainViewport()->Size;
        float height = NotifyStyle::NOTIFY_MARGIN;

        // Style setup
        ImGui::PushStyleVar(ImGuiStyleVar_WindowRounding, NotifyStyle::NOTIFY_ROUNDING);
        ImGui::PushStyleVar(ImGuiStyleVar_WindowPadding, ImVec2(NotifyStyle::MNOTIFY_PADDING_X, NotifyStyle::MNOTIFY_PADDING_Y));
        ImGui::PushStyleVar(ImGuiStyleVar_WindowBorderSize, 0.0f);

        for (auto i = 0; i < notifications.size(); i++)
        {
            auto* current_toast = &notifications[i];

            // Remove toast if expired
            if (current_toast->get_phase() == ImGuiToastPhase_Expired)
            {
                RemoveNotification(i);
                continue;
            }

            // Get notification data
            const auto title = current_toast->get_title();
            const auto content = current_toast->get_content();
            const auto default_title = current_toast->get_default_title();
            const auto type = current_toast->get_type();
            const auto opacity = current_toast->get_fade_percent();

            // Get accent color based on type
            ImVec4 accent_color;
            switch (type)
            {
            case ImGuiToastType_Success:
                accent_color = NotifyStyle::SUCCESS_COLOR;
                break;
            case ImGuiToastType_Error:
                accent_color = NotifyStyle::ERROR_COLOR;
                break;
            case ImGuiToastType_Warning:
                accent_color = NotifyStyle::WARNING_COLOR;
                break;
            case ImGuiToastType_Info:
            default:
                accent_color = NotifyStyle::INFO_COLOR;
                break;
            }
            accent_color.w = opacity;

            // Window setup
            char window_name[50];
            sprintf_s(window_name, "##TOAST%d", i);

            ImVec4 bg_color = NotifyStyle::BG_COLOR;
            bg_color.w *= opacity;

            ImGui::PushStyleColor(ImGuiCol_WindowBg, bg_color);

            ImGui::SetNextWindowPos(
                ImVec2(vp_size.x - NotifyStyle::NOTIFY_MARGIN, vp_size.y - height),
                ImGuiCond_Always,
                ImVec2(1.0f, 1.0f)
            );

            ImGui::SetNextWindowSize(ImVec2(NotifyStyle::NOTIFY_WIDTH, 0), ImGuiCond_Always);

            ImGui::Begin(window_name, NULL,
                ImGuiWindowFlags_NoDecoration |
                ImGuiWindowFlags_NoMove |
                ImGuiWindowFlags_NoSavedSettings |
                ImGuiWindowFlags_NoFocusOnAppearing |
                ImGuiWindowFlags_NoNav |
                ImGuiWindowFlags_AlwaysAutoResize
            );

            // Draw accent bar on the left
            ImDrawList* draw_list = ImGui::GetWindowDrawList();
            ImVec2 window_pos = ImGui::GetWindowPos();
            ImVec2 window_size = ImGui::GetWindowSize();

            draw_list->AddRectFilled(
                window_pos,
                ImVec2(window_pos.x + 8.0f, window_pos.y + window_size.y),
                ImGui::GetColorU32(accent_color),
                NotifyStyle::NOTIFY_ROUNDING,
                ImDrawFlags_RoundCornersLeft
            );

            // Content
            ImGui::SetCursorPosX(ImGui::GetCursorPosX() + 8.0f);

            ImGui::BeginGroup();

            bool has_title = false;

            if (!NOTIFY_NULL_OR_EMPTY(title))
            {
                ImVec4 title_color = NotifyStyle::TITLE_COLOR;
                title_color.w = opacity;
                ImGui::PushStyleColor(ImGuiCol_Text, title_color);
                ImGui::Text("%s", title);
                ImGui::PopStyleColor();
                has_title = true;
            }
            else if (!NOTIFY_NULL_OR_EMPTY(default_title))
            {
                ImVec4 title_color = NotifyStyle::TITLE_COLOR;
                title_color.w = opacity;
                ImGui::PushStyleColor(ImGuiCol_Text, title_color);
                ImGui::Text("%s", default_title);
                ImGui::PopStyleColor();
                has_title = true;
            }

            // Content text
            if (!NOTIFY_NULL_OR_EMPTY(content))
            {
                if (has_title)
                {
                    ImGui::Spacing();
                }

                ImVec4 content_color = NotifyStyle::TEXT_COLOR;
                content_color.w = opacity;
                ImGui::PushStyleColor(ImGuiCol_Text, content_color);
                ImGui::PushTextWrapPos(NotifyStyle::NOTIFY_WIDTH - NotifyStyle::MNOTIFY_PADDING_X * 2 - 12.0f);
                ImGui::TextWrapped("%s", content);
                ImGui::PopTextWrapPos();
                ImGui::PopStyleColor();
            }

            ImGui::EndGroup();

            // Update height for next notification
            height += ImGui::GetWindowHeight() + NotifyStyle::NOTIFY_SPACING;

            ImGui::End();
            ImGui::PopStyleColor(); // WindowBg
        }

        ImGui::PopStyleVar(3);
    }

    // Fonction helper pour ajouter une notification facilement
    inline void AddNotification(ImGuiToastType type, const char* title, const char* content, int duration = 3000)
    {
        ImGuiToast toast(type, duration);
        toast.set_title(title);
        toast.set_content(content);

        notifications.push_back(toast);
    }

	/// <summary>
	/// Adds font-awesome font, must be called ONCE on initialization
	/// <param name="FontDataOwnedByAtlas">Fonts are loaded from read-only memory, should be set to false!</param>
	/// </summary>
	NOTIFY_INLINE VOID MergeIconsWithLatestFont(float font_size, bool FontDataOwnedByAtlas = false)
	{
		static const ImWchar icons_ranges[] = { ICON_MIN_FA, ICON_MAX_FA, 0 };

		ImFontConfig icons_config;
		icons_config.MergeMode = true;
		icons_config.PixelSnapH = true;
		icons_config.FontDataOwnedByAtlas = FontDataOwnedByAtlas;

	//	GetIO().Fonts->AddFontFromMemoryTTF((void*)fa_solid_900, sizeof(fa_solid_900), font_size, &icons_config, icons_ranges);
	}
}

#endif