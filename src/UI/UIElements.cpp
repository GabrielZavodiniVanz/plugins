#include "SPF/UI/UIElements.hpp"

#include "SPF/UI/UIStyle.hpp"
#include "SPF/UI/UITypographyHelper.hpp"

#include "imgui.h"
#include "imgui_internal.h"

#include <algorithm>
#include <cmath>
#include <cstddef>
#include <unordered_map>

namespace SPF::UI {
namespace {
// Lightweight animation state keyed by ImGuiID for smooth iOS transitions
std::unordered_map<ImGuiID, float>& GetAnimStateMap() {
  static std::unordered_map<ImGuiID, float> s_animMap;
  return s_animMap;
}

float AnimateValue(ImGuiID id, float target, float speed = 14.0f) {
  auto& animMap = GetAnimStateMap();
  auto it = animMap.find(id);
  if (it == animMap.end()) {
    animMap[id] = target;
    return target;
  }
  float dt = ImGui::GetIO().DeltaTime;
  if (dt <= 0.0f || dt > 0.25f) dt = 1.0f / 60.0f;
  float t = 1.0f - std::exp(-speed * dt);
  it->second = it->second + (target - it->second) * t;
  if (std::abs(it->second - target) < 0.002f) {
    it->second = target;
  }
  return it->second;
}

ImVec4 LerpColor(const ImVec4& a, const ImVec4& b, float t) {
  return ImVec4(a.x + (b.x - a.x) * t, a.y + (b.y - a.y) * t, a.z + (b.z - a.z) * t, a.w + (b.w - a.w) * t);
}
}  // namespace

bool Button(const char* label, const TextStyle& style, const ImVec2& size, const char* tooltip) {
  ImGuiWindow* window = ImGui::GetCurrentWindow();
  if (window->SkipItems) return false;

  ImGuiContext& g = *GImGui;
  const ImGuiStyle& imgui_style = g.Style;
  const ImGuiID id = window->GetID(label);

  ScopedStyle scopedStyle(style);
  const ImVec2 label_size = ImGui::CalcTextSize(label, NULL, true);

  ImVec2 pos = window->DC.CursorPos;
  ImVec2 actual_size = ImGui::CalcItemSize(size, label_size.x + imgui_style.FramePadding.x * 2.0f, label_size.y + imgui_style.FramePadding.y * 2.0f);

  const ImRect bb(pos, ImVec2(pos.x + actual_size.x, pos.y + actual_size.y));
  ImGui::ItemSize(actual_size, imgui_style.FramePadding.y);
  if (!ImGui::ItemAdd(bb, id)) return false;

  bool hovered, held;
  bool pressed = ImGui::ButtonBehavior(bb, id, &hovered, &held, 0);
  const bool is_disabled = (g.CurrentItemFlags & ImGuiItemFlags_Disabled);

  // iOS Dark Glass button background & rim
  ImVec4 bg_vec;
  ImVec4 border_vec = Colors::IOS_BORDER;
  if (is_disabled) {
    bg_vec = ImVec4(0.16f, 0.16f, 0.19f, 0.45f);
    border_vec = ImVec4(1.0f, 1.0f, 1.0f, 0.05f);
  } else if (held) {
    bg_vec = Colors::IOS_BLUE;
    border_vec = ImVec4(1.0f, 1.0f, 1.0f, 0.25f);
  } else if (hovered) {
    bg_vec = Colors::IOS_CONTROL_HOVER;
    border_vec = ImVec4(1.0f, 1.0f, 1.0f, 0.18f);
  } else {
    bg_vec = Colors::IOS_CONTROL_BG;
  }

  // Determine text color
  ImVec4 final_text_color;
  if (is_disabled) {
    final_text_color = imgui_style.Colors[ImGuiCol_TextDisabled];
    final_text_color.w *= imgui_style.DisabledAlpha;
  } else if (held) {
    final_text_color = style.activeColor.value_or(Colors::IOS_LABEL_PRIMARY);
  } else if (hovered) {
    final_text_color = style.hoverColor.value_or(Colors::IOS_LABEL_PRIMARY);
  } else {
    final_text_color = style.color.value_or(Colors::IOS_LABEL_PRIMARY);
  }

  const float rounding = imgui_style.FrameRounding;
  window->DrawList->AddRectFilled(bb.Min, bb.Max, ImGui::ColorConvertFloat4ToU32(bg_vec), rounding);
  window->DrawList->AddRect(bb.Min, bb.Max, ImGui::ColorConvertFloat4ToU32(border_vec), rounding, 0, 1.0f);

  const ImVec2 text_pos = ImVec2(bb.Min.x + (actual_size.x - label_size.x) * 0.5f, bb.Min.y + (actual_size.y - label_size.y) * 0.5f);
  window->DrawList->AddText(text_pos, ImGui::ColorConvertFloat4ToU32(final_text_color), label, ImGui::FindRenderedTextEnd(label));

  if (tooltip && hovered) {
    ImGui::SetTooltip("%s", tooltip);
  }

  return pressed;
}

bool IconButton(const char* id, const char* icon, const ImVec4& iconColor, const char* tooltip, float sizePx) {
  ImGuiWindow* window = ImGui::GetCurrentWindow();
  if (window->SkipItems) return false;

  ImGuiContext& g = *GImGui;
  const ImGuiID widgetId = window->GetID(id);
  const float dim = Scaled(sizePx);
  const ImVec2 pos = window->DC.CursorPos;
  const ImRect bb(pos, ImVec2(pos.x + dim, pos.y + dim));

  ImGui::ItemSize(bb);
  if (!ImGui::ItemAdd(bb, widgetId)) return false;

  bool hovered = false;
  bool held = false;
  bool pressed = ImGui::ButtonBehavior(bb, widgetId, &hovered, &held);
  const bool isDisabled = (g.CurrentItemFlags & ImGuiItemFlags_Disabled);

  ImVec4 bg = Colors::IOS_CONTROL_BG;
  ImVec4 border = Colors::IOS_BORDER;
  if (isDisabled) {
    bg = ImVec4(0.16f, 0.16f, 0.19f, 0.35f);
    border = ImVec4(1.0f, 1.0f, 1.0f, 0.04f);
  } else if (held) {
    bg = Colors::IOS_BLUE;
    border = ImVec4(1.0f, 1.0f, 1.0f, 0.28f);
  } else if (hovered) {
    bg = Colors::IOS_CONTROL_HOVER;
    border = ImVec4(1.0f, 1.0f, 1.0f, 0.20f);
  }

  const float rounding = dim * 0.32f;  // iOS squircle-like rounded button
  window->DrawList->AddRectFilled(bb.Min, bb.Max, ImGui::ColorConvertFloat4ToU32(bg), rounding);
  window->DrawList->AddRect(bb.Min, bb.Max, ImGui::ColorConvertFloat4ToU32(border), rounding, 0, 1.0f);

  ImVec4 finalIconCol = isDisabled ? Colors::IOS_LABEL_TERTIARY : (held ? Colors::IOS_LABEL_PRIMARY : iconColor);
  const ImVec2 iconSize = ImGui::CalcTextSize(icon, NULL, true);
  const ImVec2 iconPos(bb.Min.x + (dim - iconSize.x) * 0.5f, bb.Min.y + (dim - iconSize.y) * 0.5f);
  window->DrawList->AddText(iconPos, ImGui::ColorConvertFloat4ToU32(finalIconCol), icon);

  if (tooltip && hovered) {
    ImGui::SetTooltip("%s", tooltip);
  }

  return pressed;
}

bool ToggleSwitch(const char* id, bool* v, bool disabled, const char* tooltip) {
  ImGuiWindow* window = ImGui::GetCurrentWindow();
  if (window->SkipItems || !v) return false;

  const ImGuiID widgetId = window->GetID(id);
  const float width = Scaled(46.0f);
  const float height = Scaled(26.0f);
  const float radius = height * 0.5f;

  const ImVec2 pos = window->DC.CursorPos;
  const ImRect bb(pos, ImVec2(pos.x + width, pos.y + height));
  ImGui::ItemSize(bb);
  if (!ImGui::ItemAdd(bb, widgetId)) return false;

  bool hovered = false;
  bool held = false;
  bool pressed = false;
  if (!disabled) {
    pressed = ImGui::ButtonBehavior(bb, widgetId, &hovered, &held);
    if (pressed) {
      *v = !(*v);
    }
  } else {
    hovered = ImGui::IsMouseHoveringRect(bb.Min, bb.Max);
  }

  const float t = AnimateValue(widgetId, *v ? 1.0f : 0.0f, 16.0f);

  const ImVec4 offTrack = hovered && !disabled ? ImVec4(0.28f, 0.28f, 0.31f, 1.0f) : ImVec4(0.224f, 0.224f, 0.239f, 1.0f);
  const ImVec4 onTrack = Colors::IOS_GREEN;
  ImVec4 trackCol = LerpColor(offTrack, onTrack, t);
  if (disabled) trackCol.w *= 0.45f;

  ImDrawList* dl = window->DrawList;
  dl->AddRectFilled(bb.Min, bb.Max, ImGui::ColorConvertFloat4ToU32(trackCol), radius);
  dl->AddRect(bb.Min, bb.Max, ImGui::ColorConvertFloat4ToU32(ImVec4(1.0f, 1.0f, 1.0f, disabled ? 0.05f : 0.12f)), radius, 0, 1.0f);

  // Crisp white circular iOS thumb with subtle drop shadow
  const float pad = Scaled(2.5f);
  const float knobRadius = radius - pad;
  const float minX = bb.Min.x + radius;
  const float maxX = bb.Max.x - radius;
  const float knobX = minX + (maxX - minX) * t;
  const float knobY = bb.Min.y + radius;

  // Soft shadow under thumb
  dl->AddCircleFilled(ImVec2(knobX, knobY + Scaled(1.2f)), knobRadius, IM_COL32(0, 0, 0, 75), 24);
  // White thumb
  const ImU32 knobCol = disabled ? IM_COL32(220, 220, 225, 160) : IM_COL32(255, 255, 255, 255);
  dl->AddCircleFilled(ImVec2(knobX, knobY), knobRadius, knobCol, 24);

  if (tooltip && hovered) {
    ImGui::SetTooltip("%s", tooltip);
  }

  return pressed;
}

bool SegmentedControl(const char* id, int* selectedIndex, const char* const* labels, int count, float width) {
  if (!selectedIndex || !labels || count <= 0) return false;
  ImGuiWindow* window = ImGui::GetCurrentWindow();
  if (window->SkipItems) return false;

  const ImGuiID widgetId = window->GetID(id);
  const float height = Scaled(32.0f);
  const float pad = Scaled(3.0f);
  const float rounding = Scaled(10.0f);

  float totalWidth = width;
  if (totalWidth <= 0.0f) {
    float maxLabelW = 0.0f;
    for (int i = 0; i < count; ++i) {
      maxLabelW = (std::max)(maxLabelW, ImGui::CalcTextSize(labels[i]).x);
    }
    totalWidth = (maxLabelW + Scaled(28.0f)) * count + pad * 2.0f;
  }

  const ImVec2 pos = window->DC.CursorPos;
  const ImRect bb(pos, ImVec2(pos.x + totalWidth, pos.y + height));
  ImGui::ItemSize(bb);
  if (!ImGui::ItemAdd(bb, widgetId)) return false;

  ImDrawList* dl = window->DrawList;
  // Track background
  dl->AddRectFilled(bb.Min, bb.Max, ImGui::ColorConvertFloat4ToU32(ImVec4(0.13f, 0.13f, 0.16f, 0.92f)), rounding);
  dl->AddRect(bb.Min, bb.Max, ImGui::ColorConvertFloat4ToU32(Colors::IOS_BORDER), rounding, 0, 1.0f);

  const float segW = (totalWidth - pad * 2.0f) / static_cast<float>(count);
  bool changed = false;

  // Handle clicks per segment
  for (int i = 0; i < count; ++i) {
    ImRect segBB(ImVec2(bb.Min.x + pad + segW * i, bb.Min.y + pad), ImVec2(bb.Min.x + pad + segW * (i + 1), bb.Max.y - pad));
    ImGuiID segId = window->GetID(static_cast<int>(widgetId) + i + 1);
    bool segHovered = false;
    bool segHeld = false;
    if (ImGui::ButtonBehavior(segBB, segId, &segHovered, &segHeld)) {
      if (*selectedIndex != i) {
        *selectedIndex = i;
        changed = true;
      }
    }
  }

  // Animated active thumb
  const float animIdx = AnimateValue(widgetId, static_cast<float>(*selectedIndex), 16.0f);
  const ImVec2 thumbMin(bb.Min.x + pad + segW * animIdx, bb.Min.y + pad);
  const ImVec2 thumbMax(thumbMin.x + segW, bb.Max.y - pad);
  const float thumbRounding = rounding - Scaled(2.0f);

  dl->AddRectFilled(thumbMin, thumbMax, ImGui::ColorConvertFloat4ToU32(Colors::IOS_CARD_ELEVATED), thumbRounding);
  dl->AddRect(thumbMin, thumbMax, ImGui::ColorConvertFloat4ToU32(ImVec4(1.0f, 1.0f, 1.0f, 0.16f)), thumbRounding, 0, 1.0f);

  // Segment labels
  for (int i = 0; i < count; ++i) {
    const ImVec2 textSize = ImGui::CalcTextSize(labels[i]);
    const float segLeft = bb.Min.x + pad + segW * i;
    const ImVec2 textPos(segLeft + (segW - textSize.x) * 0.5f, bb.Min.y + (height - textSize.y) * 0.5f);
    const bool isSelected = (*selectedIndex == i);
    const ImVec4 textCol = isSelected ? Colors::IOS_LABEL_PRIMARY : Colors::IOS_LABEL_SECONDARY;
    dl->AddText(textPos, ImGui::ColorConvertFloat4ToU32(textCol), labels[i]);
  }

  return changed;
}

bool BeginCard(const char* id, const ImVec2& size, ImGuiWindowFlags flags) {
  ImGui::PushStyleColor(ImGuiCol_ChildBg, Colors::IOS_CARD_BG);
  ImGui::PushStyleColor(ImGuiCol_Border, Colors::IOS_BORDER);
  ImGui::PushStyleVar(ImGuiStyleVar_ChildRounding, Scaled(14.0f));
  ImGui::PushStyleVar(ImGuiStyleVar_ChildBorderSize, 1.0f);
  ImGui::PushStyleVar(ImGuiStyleVar_WindowPadding, Scaled(ImVec2(14.0f, 12.0f)));
  ImGuiChildFlags childFlags = ImGuiChildFlags_Borders | ImGuiChildFlags_AlwaysUseWindowPadding;
  if (size.y <= 0.0f) {
    childFlags |= ImGuiChildFlags_AutoResizeY;
  }
  return ImGui::BeginChild(id, size, childFlags, flags);
}

void EndCard() {
  ImGui::EndChild();
  ImGui::PopStyleVar(3);
  ImGui::PopStyleColor(2);
}

void StatusPill(const char* label, const ImVec4& accentColor) {
  ImGuiWindow* window = ImGui::GetCurrentWindow();
  if (window->SkipItems) return;

  const ImVec2 textSize = ImGui::CalcTextSize(label, NULL, true);
  const ImVec2 pad = Scaled(ImVec2(10.0f, 3.5f));
  const ImVec2 pillSize(textSize.x + pad.x * 2.0f, textSize.y + pad.y * 2.0f);

  const ImVec2 pos = window->DC.CursorPos;
  const ImRect bb(pos, ImVec2(pos.x + pillSize.x, pos.y + pillSize.y));
  ImGui::ItemSize(bb, pad.y);
  if (!ImGui::ItemAdd(bb, 0)) return;

  const float radius = pillSize.y * 0.5f;
  ImVec4 bgCol = accentColor;
  bgCol.w = 0.20f;
  ImVec4 borderCol = accentColor;
  borderCol.w = 0.42f;

  window->DrawList->AddRectFilled(bb.Min, bb.Max, ImGui::ColorConvertFloat4ToU32(bgCol), radius);
  window->DrawList->AddRect(bb.Min, bb.Max, ImGui::ColorConvertFloat4ToU32(borderCol), radius, 0, 1.0f);
  window->DrawList->AddText(ImVec2(bb.Min.x + pad.x, bb.Min.y + pad.y), ImGui::ColorConvertFloat4ToU32(accentColor), label);
}

void SectionHeader(const char* title) {
  ImGui::Spacing();
  Typography::Text(TextStyle::Bold().Color(Colors::IOS_LABEL_SECONDARY), "%s", title);
  ImGui::Spacing();
}

}  // namespace SPF::UI
