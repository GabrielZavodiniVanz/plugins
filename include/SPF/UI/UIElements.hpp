#pragma once

#include "SPF/UI/UIStyle.hpp"
#include "SPF/UI/UITypographyHelper.hpp"  // Required for TextStyle

#include "imgui.h"

namespace SPF::UI {
/**
 * @brief Renders a unified iOS Dark Glass button.
 *
 * Behavior:
 * - Idle: Frosted dark surface with hairline glass border
 * - Hover: Elevated surface with soft iOS Blue tint
 * - Active: iOS System Blue (#0A84FF) with crisp white label
 */
bool Button(const char* label, const TextStyle& style = TextStyle::DefaultButton(), const ImVec2& size = ImVec2(0, 0), const char* tooltip = nullptr);

/**
 * @brief Renders an iOS circular/rounded-square frosted toolbar icon button.
 */
bool IconButton(const char* id, const char* icon, const ImVec4& iconColor = Colors::IOS_LABEL_PRIMARY, const char* tooltip = nullptr, float sizePx = 32.0f);

/**
 * @brief Renders an authentic animated iOS UISwitch toggle.
 * @return True when toggled on this frame.
 */
bool ToggleSwitch(const char* id, bool* v, bool disabled = false, const char* tooltip = nullptr);

/**
 * @brief Renders an animated iOS Segmented Control pill bar.
 * @return True if selection changed on this frame.
 */
bool SegmentedControl(const char* id, int* selectedIndex, const char* const* labels, int count, float width = 0.0f);

/**
 * @brief Begins a frosted iOS Dark Glass grouped card container.
 * Always pair with EndCard().
 */
bool BeginCard(const char* id, const ImVec2& size = ImVec2(0.0f, 0.0f), ImGuiWindowFlags flags = 0);

/**
 * @brief Ends a card container started with BeginCard().
 */
void EndCard();

/**
 * @brief Renders a compact tinted iOS status pill badge (e.g., "DX11", "60 FPS", "Ativo").
 */
void StatusPill(const char* label, const ImVec4& accentColor);

/**
 * @brief Renders an iOS-style muted section header above a card group.
 */
void SectionHeader(const char* title);

}  // namespace SPF::UI
