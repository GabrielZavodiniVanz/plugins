#include "SPF/UI/PluginsWindow.hpp"

#include "SPF/Events/EventManager.hpp"
#include "SPF/Events/UIEvents.hpp"
#include "SPF/Localization/LocalizationManager.hpp"
#include "SPF/Modules/IInputService.hpp"
#include "SPF/Modules/PluginManager.hpp"
#include "SPF/UI/BaseWindow.hpp"
#include "SPF/UI/Icons.hpp"
#include "SPF/UI/UIElements.hpp"
#include "SPF/UI/UIManager.hpp"
#include "SPF/UI/UIStyle.hpp"
#include "SPF/UI/UITypographyHelper.hpp"
#include "SPF/Utils/Windows.hpp"

#include "fmt/base.h"
#include "fmt/format.h"
#include "imgui.h"

#include <algorithm>
#include <cstddef>
#include <optional>
#include <shellapi.h>
#include <string>
#include <vector>

namespace SPF::UI {
using namespace SPF::Localization;

PluginsWindow::PluginsWindow(const std::string& componentName, const std::string& windowId, Config::IConfigService& configService, Events::EventManager& eventManager)
    : BaseWindow(componentName, windowId), m_configService(configService), m_eventManager(eventManager) {
  m_titleLocalizationKey = "plugins_window.title";
  RefreshLocalization();
}

void PluginsWindow::RefreshLocalization() {
  BaseWindow::RefreshLocalization();
  auto& loc = LocalizationManager::GetInstance();
  m_locTableStatus = loc.Get("plugins_window.table.status");
  m_locTableName = loc.Get("plugins_window.table.name");
  m_locTableActions = loc.Get("plugins_window.table.actions");
  m_locBtnEnable = loc.Get("plugins_window.buttons.enable");
  m_locBtnDisable = loc.Get("plugins_window.buttons.disable");
  m_locTooltipInfo = loc.Get("plugins_window.tooltips.info");
  m_locTooltipDesc = loc.Get("plugins_window.tooltips.description");
  m_locTooltipSettings = loc.Get("plugins_window.tooltips.settings");
  m_locInfoPopupAuthor = loc.Get("plugins_window.info_popup.author");
  m_locInfoPopupVersion = loc.Get("plugins_window.info_popup.version");
  m_locStatusIncompatible = loc.Get("plugins_window.status.incompatible");
  m_locVirtInputRestartRequired = loc.Get("plugins_window.status.virt_input_restart_required");
  m_locTooltipRestartSDK = loc.Get("plugins_window.tooltips.restart_sdk");
  m_locStatusUpdateAvailable = loc.Get("plugins_window.status.update_available");
  m_locTooltipUpdateAvailable = loc.Get("plugins_window.tooltips.update_available");
}

void PluginsWindow::RenderContent() {
  auto& pluginManager = Modules::PluginManager::GetInstance();
  auto& loc = LocalizationManager::GetInstance();

  ImGui::Spacing();

  for (const auto& [componentId, componentInfo] : m_configService.GetAllComponentInfo()) {
    if (componentInfo.isFramework) continue;

    bool isLoaded = pluginManager.IsPluginLoaded(componentId);
    const bool isCompatible = !componentInfo.incompatibilityReason.has_value();
    const std::string displayName = componentInfo.name.value_or(componentId);

    bool showRestart = pluginManager.GetInputService() && pluginManager.GetInputService()->IsRestartRequiredForComponent(componentId);
    bool showIncompatible = !isCompatible;
    const auto* updateInfo = UIManager::GetInstance().GetPluginUpdate(componentId);
    bool showUpdate = (updateInfo != nullptr);

    ImGui::PushID(componentId.c_str());
    std::string cardId = "##plugin_card_" + componentId;

    if (BeginCard(cardId.c_str(), ImVec2(0.0f, 0.0f), ImGuiWindowFlags_NoScrollbar)) {
      const float iconBtnSize = Scaled(30.0f);
      const float toggleW = Scaled(46.0f);
      const float spacing = ImGui::GetStyle().ItemSpacing.x;
      const float rightControlsWidth = iconBtnSize * 3.0f + toggleW + spacing * 3.0f;

      // Left: Glowing iOS status dot + Plugin title + Version pill
      {
        ImVec2 dotCenter(ImGui::GetCursorScreenPos().x + Scaled(5.0f), ImGui::GetCursorScreenPos().y + Scaled(14.0f));
        ImDrawList* dl = ImGui::GetWindowDrawList();
        if (isLoaded) {
          dl->AddCircleFilled(dotCenter, Scaled(7.5f), ImGui::ColorConvertFloat4ToU32(ImVec4(0.188f, 0.820f, 0.345f, 0.25f)), 16);
          dl->AddCircleFilled(dotCenter, Scaled(4.5f), ImGui::ColorConvertFloat4ToU32(Colors::IOS_GREEN), 16);
        } else {
          dl->AddCircleFilled(dotCenter, Scaled(4.5f), ImGui::ColorConvertFloat4ToU32(Colors::IOS_LABEL_TERTIARY), 16);
        }
        ImGui::Dummy(Scaled(ImVec2(14.0f, 24.0f)));
        ImGui::SameLine();

        ImGui::BeginGroup();
        Typography::Text(TextStyle::Bold().Color(isLoaded ? Colors::IOS_LABEL_PRIMARY : Colors::IOS_LABEL_SECONDARY), "%s", displayName.c_str());
        if (componentInfo.version.has_value() && !componentInfo.version->empty()) {
          ImGui::SameLine();
          std::string ver = "v" + componentInfo.version.value();
          StatusPill(ver.c_str(), isLoaded ? Colors::IOS_BLUE : Colors::IOS_LABEL_SECONDARY);
        }
        if (componentInfo.author.has_value() && !componentInfo.author->empty()) {
          Typography::Text(TextStyle::Regular().Color(Colors::IOS_LABEL_SECONDARY), "%s", componentInfo.author->c_str());
        }
        ImGui::EndGroup();
      }

      // Right: Action icon buttons + authentic iOS ToggleSwitch
      ImGui::SameLine(ImGui::GetWindowWidth() - rightControlsWidth - ImGui::GetStyle().WindowPadding.x);
      ImGui::BeginGroup();
      {
        // Info button
        std::string infoTitle = m_locTooltipInfo + ": " + displayName;
        ImGui::BeginDisabled(!isLoaded || !componentInfo.hasInfo);
        if (IconButton("##btn_info", ICON_FA_CIRCLE_INFO, Colors::IOS_BLUE_HOVER, m_locTooltipInfo.c_str(), 30.0f)) {
          ImGui::OpenPopup(infoTitle.c_str());
        }
        ImGui::EndDisabled();

        // Description button
        ImGui::SameLine();
        std::string descriptionTitle = m_locTooltipDesc + ": " + displayName;
        ImGui::BeginDisabled(!isLoaded || !componentInfo.hasDescription);
        if (IconButton("##btn_desc", ICON_FA_FILE_LINES, Colors::IOS_TEAL, m_locTooltipDesc.c_str(), 30.0f)) {
          ImGui::OpenPopup(descriptionTitle.c_str());
        }
        ImGui::EndDisabled();

        // Settings button
        ImGui::SameLine();
        ImGui::BeginDisabled(!isLoaded || !componentInfo.hasSettings);
        if (IconButton("##btn_settings", ICON_FA_GEAR, Colors::IOS_LABEL_PRIMARY, m_locTooltipSettings.c_str(), 30.0f)) {
          m_eventManager.System.OnFocusComponentInSettingsWindow.Call(Events::UI::FocusComponentInSettingsWindow{.componentName = componentId});
        }
        ImGui::EndDisabled();

        // iOS ToggleSwitch
        ImGui::SameLine();
        ImGui::SetCursorPosY(ImGui::GetCursorPosY() + Scaled(2.0f));
        bool toggleState = isLoaded;
        const char* tooltipText = isLoaded ? m_locBtnDisable.c_str() : m_locBtnEnable.c_str();
        if (ToggleSwitch("##plugin_toggle", &toggleState, !isCompatible, tooltipText)) {
          m_eventManager.System.OnRequestPluginStateChange.Call({componentId, toggleState});
        }

        // --- Info Modal ---
        if (ImGui::BeginPopupModal(infoTitle.c_str(), NULL, ImGuiWindowFlags_NoResize)) {
          ImGui::BeginChild("info_scroll_region", Scaled(ImVec2(425, 100)), false, ImGuiWindowFlags_HorizontalScrollbar);

          Typography::Text(TextStyle::Bold().Color(Colors::IOS_LABEL_SECONDARY), "%s", m_locInfoPopupAuthor.c_str());
          ImGui::SameLine();
          Typography::Text(TextStyle::Bold().Color(Colors::IOS_LABEL_PRIMARY), " %s", componentInfo.author.value_or("").c_str());

          Typography::Text(TextStyle::Bold().Color(Colors::IOS_LABEL_SECONDARY), "%s", m_locInfoPopupVersion.c_str());
          ImGui::SameLine();
          Typography::Text(TextStyle::Bold().Color(Colors::IOS_LABEL_PRIMARY), " %s", componentInfo.version.value_or("").c_str());

          ImGui::Spacing();
          ImGui::Separator();
          ImGui::Spacing();

          struct SocialLink {
            const char* icon;
            std::string url;
            const char* name;
            ImVec4 color;
          };
          std::vector<SocialLink> links;
          auto addLink = [&](const std::optional<std::string>& url, const char* icon, const char* name, ImVec4 color) {
            if (url && !url->empty()) links.push_back({icon, *url, name, color});
          };

          addLink(componentInfo.websiteUrl, ICON_FA_GLOBE, "Website", Colors::IOS_BLUE);
          addLink(componentInfo.email, ICON_FA_ENVELOPE, "Email", Colors::IOS_LABEL_SECONDARY);
          addLink(componentInfo.discordUrl, ICON_FA_DISCORD, "Discord", ImVec4(0.35f, 0.40f, 0.95f, 1.0f));
          addLink(componentInfo.steamProfileUrl, ICON_FA_STEAM, "Steam", ImVec4(0.40f, 0.60f, 0.80f, 1.0f));
          addLink(componentInfo.githubUrl, ICON_FA_GITHUB, "GitHub", Colors::IOS_LABEL_PRIMARY);
          addLink(componentInfo.youtubeUrl, ICON_FA_YOUTUBE, "YouTube", Colors::IOS_RED);
          addLink(componentInfo.scsForumUrl, ICON_FA_COMMENTS, "SCS Forum", Colors::IOS_TEAL);
          addLink(componentInfo.patreonUrl, ICON_FA_PATREON, "Patreon", Colors::IOS_ORANGE);

          for (size_t i = 0; i < links.size(); ++i) {
            if (i > 0) ImGui::SameLine();
            std::string linkBtnId = "##social_" + std::to_string(i);
            if (IconButton(linkBtnId.c_str(), links[i].icon, links[i].color, links[i].name, 32.0f)) {
              ShellExecute(NULL, "open", links[i].url.c_str(), NULL, NULL, SW_SHOWNORMAL);
            }
          }

          ImGui::EndChild();
          ImGui::Separator();
          if (Button("OK", TextStyle::DefaultButton())) {
            ImGui::CloseCurrentPopup();
          }
          ImGui::EndPopup();
        }

        // --- Description Modal ---
        if (ImGui::BeginPopupModal(descriptionTitle.c_str(), NULL, ImGuiWindowFlags_NoResize)) {
          ImGui::BeginChild("description_scroll_region", Scaled(ImVec2(500, 250)), false, ImGuiWindowFlags_HorizontalScrollbar);

          std::string description;
          if (componentInfo.descriptionLiteral.has_value()) {
            description = componentInfo.descriptionLiteral.value();
          } else if (componentInfo.descriptionKey.has_value()) {
            description = loc.Get(componentId, componentInfo.descriptionKey.value());
          }

          if (!description.empty()) {
            Typography::RenderMarkdownText(description, TextStyle::Regular().Wrapped(true));
          }

          ImGui::EndChild();
          ImGui::Separator();
          if (Button("OK", TextStyle::DefaultButton())) {
            ImGui::CloseCurrentPopup();
          }
          ImGui::EndPopup();
        }
      }
      ImGui::EndGroup();

      // Optional bottom alert strip inside the card (Restart / Incompatible / Update)
      if (showRestart || showIncompatible || showUpdate) {
        ImGui::Spacing();
        ImGui::Separator();
        ImGui::Spacing();

        if (showRestart) {
          StatusPill(m_locVirtInputRestartRequired.c_str(), Colors::IOS_YELLOW);
          ImGui::SameLine();
          if (IconButton("##btn_restart_sdk", ICON_FA_ARROW_ROTATE_LEFT, Colors::IOS_YELLOW, m_locTooltipRestartSDK.c_str(), 26.0f)) {
            m_eventManager.System.OnRequestExecuteCommand.Call({"sdk reinit"});
          }
        }

        if (showIncompatible) {
          if (showRestart) ImGui::SameLine();
          std::string incompatibleText = m_locStatusIncompatible + " " + componentInfo.incompatibilityReason.value_or("");
          StatusPill(incompatibleText.c_str(), Colors::IOS_RED);
        }

        if (showUpdate) {
          if (showRestart || showIncompatible) ImGui::SameLine();
          std::string updateText = fmt::vformat(m_locStatusUpdateAvailable, fmt::make_format_args(updateInfo->latestVersion));
          StatusPill(updateText.c_str(), Colors::IOS_ORANGE);
          ImGui::SameLine();
          if (IconButton("##btn_update_gh", ICON_FA_GITHUB, Colors::IOS_ORANGE, m_locTooltipUpdateAvailable.c_str(), 26.0f)) {
            ShellExecute(NULL, "open", updateInfo->downloadUrl.c_str(), NULL, NULL, SW_SHOWNORMAL);
          }
        }
      }
    }
    EndCard();

    ImGui::PopID();
    ImGui::Spacing();
  }
}
}  // namespace SPF::UI
