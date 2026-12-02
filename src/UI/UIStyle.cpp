#include "SPF/UI/UIStyle.hpp"

#include "imgui.h"

#include <algorithm>

namespace SPF::UI {
namespace {
constexpr float kReferenceHeight = 1080.0f;
constexpr float kMaxResolutionScale = 4.0f;
float s_currentScale = 1.0f;
}  // namespace

float Style::GetScale() { return s_currentScale; }

float Style::ComputeResolutionScale(float displayHeight) {
  if (displayHeight <= 0.0f) return 1.0f;
  return std::clamp(displayHeight / kReferenceHeight, 1.0f, kMaxResolutionScale);
}

void Style::ApplyGameStyle(float scaleFactor) {
  if (scaleFactor <= 0.0f) scaleFactor = 1.0f;
  s_currentScale = scaleFactor;

  // Start from a fresh style: ScaleAllSizes() multiplies the current values, so re-applying on top of an already
  // scaled style would compound the scales.
  ImGuiStyle& style = ImGui::GetStyle();
  style = ImGuiStyle();

  // --- znavPlugins iOS Dark Glass Palette ---
  style.Colors[ImGuiCol_Text] = Colors::IOS_LABEL_PRIMARY;
  style.Colors[ImGuiCol_TextDisabled] = Colors::IOS_LABEL_TERTIARY;

  // Frosted dark glass surfaces
  style.Colors[ImGuiCol_WindowBg] = Colors::IOS_GLASS_BG;
  style.Colors[ImGuiCol_ChildBg] = ImVec4(0.125f, 0.125f, 0.148f, 0.72f);
  style.Colors[ImGuiCol_PopupBg] = ImVec4(0.118f, 0.118f, 0.142f, 0.95f);

  // Subtle translucent glass rim borders
  style.Colors[ImGuiCol_Border] = Colors::IOS_BORDER;
  style.Colors[ImGuiCol_BorderShadow] = ImVec4(0.00f, 0.00f, 0.00f, 0.00f);

  // Inputs, combos, checkboxes
  style.Colors[ImGuiCol_FrameBg] = Colors::IOS_CONTROL_BG;
  style.Colors[ImGuiCol_FrameBgHovered] = Colors::IOS_CONTROL_HOVER;
  style.Colors[ImGuiCol_FrameBgActive] = ImVec4(0.039f, 0.518f, 1.000f, 0.35f);

  // Window Title Bar (blended glass header)
  style.Colors[ImGuiCol_TitleBg] = ImVec4(0.075f, 0.075f, 0.090f, 0.94f);
  style.Colors[ImGuiCol_TitleBgActive] = ImVec4(0.095f, 0.095f, 0.115f, 0.96f);
  style.Colors[ImGuiCol_TitleBgCollapsed] = ImVec4(0.075f, 0.075f, 0.090f, 0.78f);
  style.Colors[ImGuiCol_MenuBarBg] = ImVec4(0.110f, 0.110f, 0.130f, 0.92f);

  // Minimalist iOS Scrollbar
  style.Colors[ImGuiCol_ScrollbarBg] = ImVec4(0.00f, 0.00f, 0.00f, 0.00f);
  style.Colors[ImGuiCol_ScrollbarGrab] = ImVec4(1.00f, 1.00f, 1.00f, 0.22f);
  style.Colors[ImGuiCol_ScrollbarGrabHovered] = ImVec4(1.00f, 1.00f, 1.00f, 0.36f);
  style.Colors[ImGuiCol_ScrollbarGrabActive] = ImVec4(1.00f, 1.00f, 1.00f, 0.52f);

  // Checkmarks & Sliders (iOS Blue accent + bright knob)
  style.Colors[ImGuiCol_CheckMark] = Colors::IOS_BLUE;
  style.Colors[ImGuiCol_SliderGrab] = Colors::IOS_LABEL_PRIMARY;
  style.Colors[ImGuiCol_SliderGrabActive] = Colors::IOS_BLUE;

  // Buttons (frosted pill surfaces)
  style.Colors[ImGuiCol_Button] = Colors::IOS_CONTROL_BG;
  style.Colors[ImGuiCol_ButtonHovered] = Colors::IOS_CONTROL_HOVER;
  style.Colors[ImGuiCol_ButtonActive] = Colors::IOS_BLUE;

  // Selectables / Collapsing Headers
  style.Colors[ImGuiCol_Header] = ImVec4(0.176f, 0.176f, 0.208f, 0.85f);
  style.Colors[ImGuiCol_HeaderHovered] = ImVec4(0.235f, 0.235f, 0.275f, 0.90f);
  style.Colors[ImGuiCol_HeaderActive] = ImVec4(0.039f, 0.518f, 1.000f, 0.45f);

  // Tables
  style.Colors[ImGuiCol_TableHeaderBg] = ImVec4(0.145f, 0.145f, 0.172f, 0.92f);
  style.Colors[ImGuiCol_TableRowBg] = ImVec4(0.105f, 0.105f, 0.125f, 0.55f);
  style.Colors[ImGuiCol_TableRowBgAlt] = ImVec4(0.135f, 0.135f, 0.160f, 0.65f);
  style.Colors[ImGuiCol_TableBorderStrong] = Colors::IOS_BORDER;
  style.Colors[ImGuiCol_TableBorderLight] = ImVec4(1.00f, 1.00f, 1.00f, 0.06f);

  // Separators
  style.Colors[ImGuiCol_Separator] = Colors::IOS_SEPARATOR;
  style.Colors[ImGuiCol_SeparatorHovered] = Colors::IOS_BLUE_HOVER;
  style.Colors[ImGuiCol_SeparatorActive] = Colors::IOS_BLUE;

  // Resize Grip
  style.Colors[ImGuiCol_ResizeGrip] = ImVec4(1.00f, 1.00f, 1.00f, 0.10f);
  style.Colors[ImGuiCol_ResizeGripHovered] = ImVec4(0.039f, 0.518f, 1.000f, 0.55f);
  style.Colors[ImGuiCol_ResizeGripActive] = Colors::IOS_BLUE;

  // Tabs (iOS Pill-style Tabs)
  style.Colors[ImGuiCol_Tab] = ImVec4(0.155f, 0.155f, 0.184f, 0.78f);
  style.Colors[ImGuiCol_TabHovered] = ImVec4(0.235f, 0.235f, 0.278f, 0.92f);
  style.Colors[ImGuiCol_TabSelected] = Colors::IOS_BLUE;
  style.Colors[ImGuiCol_TabSelectedOverline] = ImVec4(0.00f, 0.00f, 0.00f, 0.00f);
  style.Colors[ImGuiCol_TabDimmed] = ImVec4(0.125f, 0.125f, 0.150f, 0.72f);
  style.Colors[ImGuiCol_TabDimmedSelected] = ImVec4(0.039f, 0.518f, 1.000f, 0.55f);

  // Plots
  style.Colors[ImGuiCol_PlotLines] = Colors::IOS_TEAL;
  style.Colors[ImGuiCol_PlotLinesHovered] = Colors::IOS_ORANGE;
  style.Colors[ImGuiCol_PlotHistogram] = Colors::IOS_BLUE;
  style.Colors[ImGuiCol_PlotHistogramHovered] = Colors::IOS_BLUE_HOVER;

  // Selection & Modals
  style.Colors[ImGuiCol_TextSelectedBg] = ImVec4(0.039f, 0.518f, 1.000f, 0.35f);
  style.Colors[ImGuiCol_DragDropTarget] = Colors::IOS_BLUE;
  style.Colors[ImGuiCol_NavHighlight] = Colors::IOS_BLUE;
  style.Colors[ImGuiCol_NavWindowingHighlight] = ImVec4(1.00f, 1.00f, 1.00f, 0.70f);
  style.Colors[ImGuiCol_NavWindowingDimBg] = ImVec4(0.04f, 0.04f, 0.06f, 0.35f);
  style.Colors[ImGuiCol_ModalWindowDimBg] = ImVec4(0.02f, 0.02f, 0.04f, 0.58f);

  // --- iOS Generous Rounding & Crisp Hairline Borders ---
  style.WindowRounding = 16.0f;
  style.ChildRounding = 14.0f;
  style.FrameRounding = 10.0f;
  style.GrabRounding = 10.0f;
  style.PopupRounding = 14.0f;
  style.ScrollbarRounding = 8.0f;
  style.TabRounding = 9.0f;

  style.WindowBorderSize = 1.0f;
  style.ChildBorderSize = 1.0f;
  style.FrameBorderSize = 0.0f;
  style.PopupBorderSize = 1.0f;
  style.TabBorderSize = 0.0f;
  style.TabBarBorderSize = 1.0f;
  style.TabBarOverlineSize = 0.0f;

  // --- Airy iOS Spacing ---
  style.WindowPadding = ImVec2(16.0f, 14.0f);
  style.FramePadding = ImVec2(12.0f, 7.0f);
  style.CellPadding = ImVec2(8.0f, 8.0f);
  style.ItemSpacing = ImVec2(10.0f, 8.0f);
  style.ItemInnerSpacing = ImVec2(8.0f, 6.0f);
  style.IndentSpacing = 20.0f;
  style.ScrollbarSize = 8.0f;

  // Alignment
  style.WindowTitleAlign = ImVec2(0.50f, 0.50f);
  style.WindowMenuButtonPosition = ImGuiDir_Right;

  // Scale all sizes
  style.GrabMinSize = 14.0f;
  style.ScaleAllSizes(scaleFactor);
  style.MouseCursorScale = 1.0f;
  style.FontScaleMain = scaleFactor;
}
}  // namespace SPF::UI
