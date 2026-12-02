#pragma once

#include "imgui.h"

namespace SPF::UI {
namespace Colors {
// --- iOS Dark Glass Semantic Palette (znavPlugins) ---
constexpr ImVec4 IOS_BLUE = ImVec4(0.039f, 0.518f, 1.000f, 1.00f);            // #0A84FF
constexpr ImVec4 IOS_BLUE_HOVER = ImVec4(0.160f, 0.590f, 1.000f, 1.00f);      // #2997FF
constexpr ImVec4 IOS_GREEN = ImVec4(0.188f, 0.820f, 0.345f, 1.00f);           // #30D158
constexpr ImVec4 IOS_RED = ImVec4(1.000f, 0.271f, 0.227f, 1.00f);             // #FF453A
constexpr ImVec4 IOS_ORANGE = ImVec4(1.000f, 0.624f, 0.039f, 1.00f);          // #FF9F0A
constexpr ImVec4 IOS_YELLOW = ImVec4(1.000f, 0.839f, 0.039f, 1.00f);          // #FFD60A
constexpr ImVec4 IOS_PURPLE = ImVec4(0.749f, 0.353f, 0.949f, 1.00f);          // #BF5AF2
constexpr ImVec4 IOS_TEAL = ImVec4(0.392f, 0.824f, 1.000f, 1.00f);            // #64D2FF

constexpr ImVec4 IOS_GLASS_BG = ImVec4(0.086f, 0.086f, 0.102f, 0.88f);        // Frosted Dark Window
constexpr ImVec4 IOS_CARD_BG = ImVec4(0.141f, 0.141f, 0.165f, 0.84f);         // Grouped Card Surface
constexpr ImVec4 IOS_CARD_ELEVATED = ImVec4(0.188f, 0.188f, 0.216f, 0.90f);   // Elevated Surface
constexpr ImVec4 IOS_CONTROL_BG = ImVec4(0.220f, 0.220f, 0.255f, 0.85f);      // Buttons / Inputs
constexpr ImVec4 IOS_CONTROL_HOVER = ImVec4(0.275f, 0.275f, 0.318f, 0.92f);
constexpr ImVec4 IOS_BORDER = ImVec4(1.000f, 1.000f, 1.000f, 0.11f);          // Glass Rim Border
constexpr ImVec4 IOS_SEPARATOR = ImVec4(0.330f, 0.330f, 0.355f, 0.55f);       // Hairline Divider
constexpr ImVec4 IOS_LABEL_PRIMARY = ImVec4(0.965f, 0.965f, 0.980f, 1.00f);
constexpr ImVec4 IOS_LABEL_SECONDARY = ImVec4(0.922f, 0.922f, 0.961f, 0.62f);
constexpr ImVec4 IOS_LABEL_TERTIARY = ImVec4(0.922f, 0.922f, 0.961f, 0.36f);

// --- Legacy Palette Mapped to Harmonious iOS Tones ---
constexpr ImVec4 GOLD = IOS_BLUE;
constexpr ImVec4 RED = IOS_RED;
constexpr ImVec4 GREEN = IOS_GREEN;
constexpr ImVec4 VERY_LIGHT_GREEN = ImVec4(0.42f, 0.92f, 0.58f, 1.00f);
constexpr ImVec4 BLUE = IOS_BLUE;
constexpr ImVec4 LIGHT_BLUE = IOS_BLUE_HOVER;
constexpr ImVec4 VERY_LIGHT_BLUE = IOS_TEAL;
constexpr ImVec4 URL_LINK = IOS_BLUE_HOVER;
constexpr ImVec4 GRAY = IOS_LABEL_SECONDARY;
constexpr ImVec4 LIGHT_GRAY = ImVec4(0.80f, 0.80f, 0.84f, 1.00f);
constexpr ImVec4 YELLOW = IOS_YELLOW;
constexpr ImVec4 ORANGE = IOS_ORANGE;
constexpr ImVec4 WHITE = IOS_LABEL_PRIMARY;
constexpr ImVec4 BLACK = ImVec4(0.00f, 0.00f, 0.00f, 1.00f);
constexpr ImVec4 CODE_BG = ImVec4(0.12f, 0.12f, 0.15f, 0.85f);
constexpr ImVec4 SILVER = ImVec4(0.85f, 0.85f, 0.88f, 1.00f);
constexpr ImVec4 LIME = IOS_GREEN;
constexpr ImVec4 BRIGHT_RED = IOS_RED;
constexpr ImVec4 DARK_RED = ImVec4(0.80f, 0.18f, 0.16f, 1.00f);
constexpr ImVec4 PURPLE = IOS_PURPLE;
constexpr ImVec4 SEPIA = ImVec4(0.62f, 0.45f, 0.28f, 1.00f);
constexpr ImVec4 CYAN = IOS_TEAL;
constexpr ImVec4 MAGENTA = ImVec4(1.00f, 0.22f, 0.55f, 1.00f);
}  // namespace Colors

class Style {
 public:
  /**
   * @brief Rebuilds the framework style from scratch at the given scale.
   * @details Always starts from a fresh ImGuiStyle, so applying a new scale never compounds with the previous one.
   *          Fonts follow the scale through ImGuiStyle::FontScaleMain (crisp at any size since ImGui 1.92).
   */
  static void ApplyGameStyle(float scaleFactor = 1.0f);

  /** @brief Scale currently applied to the whole UI (resolution scale x user setting). */
  static float GetScale();

  /**
   * @brief Scale derived from the screen resolution, 1080p being the reference.
   * @details 1080p (and 2560x1080 ultrawide) -> 1.0, 1440p -> 1.33, 4K -> 2.0. Never below 1.0, so small screens keep
   *          the sizes they always had.
   */
  static float ComputeResolutionScale(float displayHeight);
};

/** @brief Converts a size designed for 1080p into the current UI scale. Use it for every hard-coded pixel size. */
inline float Scaled(float px) { return px * Style::GetScale(); }
inline ImVec2 Scaled(const ImVec2& px) { return ImVec2(px.x * Style::GetScale(), px.y * Style::GetScale()); }
}  // namespace SPF::UI
