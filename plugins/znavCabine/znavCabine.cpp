#include "znavCabine.hpp"

#include <algorithm>
#include <cmath>

namespace znavCabine {

PluginContext g_ctx;

namespace {
constexpr float kPi = 3.14159265358979323846f;
constexpr float kDegToRad = kPi / 180.0f;

float ClampF(float v, float lo, float hi) {
  return (std::max)(lo, (std::min)(v, hi));
}

float SmoothExp(float current, float target, float dt, float tau) {
  if (tau <= 0.001f) return target;
  float alpha = 1.0f - std::exp(-dt / tau);
  return current + (target - current) * alpha;
}

void ApplyPreset(int presetIndex) {
  auto& s = g_ctx.settings;
  if (presetIndex == 0) {
    // Suave
    s.swayStrength = 0.65f;
    s.nodStrength = 0.65f;
    s.rollStrength = 0.60f;
    s.smoothing = 0.18f;
    s.steeringMaxDeg = 14.0f;
    s.steeringSmoothing = 0.26f;
    s.suspensionStrength = 0.60f;
    s.speedShakeStrength = 0.40f;
    s.engineVibStrength = 0.30f;
  } else if (presetIndex == 1) {
    // Realista (Padrao)
    s.swayStrength = 1.00f;
    s.nodStrength = 1.00f;
    s.rollStrength = 1.00f;
    s.smoothing = 0.14f;
    s.steeringMaxDeg = 18.0f;
    s.steeringSmoothing = 0.22f;
    s.suspensionStrength = 1.00f;
    s.speedShakeStrength = 0.65f;
    s.engineVibStrength = 0.45f;
  } else {
    // Pesado / Estrada de Terra
    s.swayStrength = 1.45f;
    s.nodStrength = 1.40f;
    s.rollStrength = 1.45f;
    s.smoothing = 0.10f;
    s.steeringMaxDeg = 22.0f;
    s.steeringSmoothing = 0.18f;
    s.suspensionStrength = 1.50f;
    s.speedShakeStrength = 1.10f;
    s.engineVibStrength = 0.75f;
  }
}

void RestoreCameraOffsets() {
  if (!g_ctx.coreAPI || !g_ctx.coreAPI->camera) return;
  auto* cam = g_ctx.coreAPI->camera;
  auto& st = g_ctx.state;

  if (st.hasApplied) {
    float sx = 0, sy = 0, sz = 0;
    if (cam->Cam_GetInteriorSeatPos && cam->Cam_SetInteriorSeatPos && cam->Cam_GetInteriorSeatPos(&sx, &sy, &sz)) {
      cam->Cam_SetInteriorSeatPos(sx - st.lastPosX, sy - st.lastPosY, sz - st.lastPosZ);
    }
    float yaw = 0, pitch = 0;
    if (cam->Cam_GetInteriorHeadRot && cam->Cam_SetInteriorHeadRot && cam->Cam_GetInteriorHeadRot(&yaw, &pitch)) {
      cam->Cam_SetInteriorHeadRot(yaw - st.lastYawRad, pitch - st.lastPitchRad);
    }
    if (cam->Cam_SetInteriorRollOffset) {
      cam->Cam_SetInteriorRollOffset(0.0f);
    }
    st.hasApplied = false;
    st.lastPosX = st.lastPosY = st.lastPosZ = 0.0f;
    st.lastYawRad = st.lastPitchRad = 0.0f;
  }
}

void OnTruckData(const SPF_TruckData* data, void* /*user_data*/) {
  if (!data) return;
  g_ctx.truckData = *data;
  g_ctx.hasTruckData = true;
}

void OnGameState(const SPF_GameState* data, void* /*user_data*/) {
  if (!data) return;
  g_ctx.gameState = *data;
}

// --- Keybind Callbacks ---
void OnToggleQuickUI() {
  if (!g_ctx.uiAPI || !g_ctx.quickWindow) return;
  bool visible = g_ctx.uiAPI->UI_IsVisible(g_ctx.quickWindow);
  g_ctx.uiAPI->UI_SetVisibility(g_ctx.quickWindow, !visible);
}

void OnGlanceLeft() {
  const float target = g_ctx.settings.glanceAngleDeg * kDegToRad;
  g_ctx.state.glanceTargetRad = (std::fabs(g_ctx.state.glanceTargetRad - target) < 0.05f) ? 0.0f : target;
}

void OnGlanceRight() {
  const float target = -g_ctx.settings.glanceAngleDeg * kDegToRad;
  g_ctx.state.glanceTargetRad = (std::fabs(g_ctx.state.glanceTargetRad - target) < 0.05f) ? 0.0f : target;
}

void OnLookCenter() {
  g_ctx.state.glanceTargetRad = 0.0f;
  g_ctx.state.zoomTarget = 0.0f;
}

void OnToggleZoom() {
  g_ctx.state.zoomTarget = (g_ctx.state.zoomTarget > 0.5f) ? 0.0f : 1.0f;
}

// --- Quick Settings Window (iOS Dark Glass theme inherited from znavPlugins) ---
void RenderQuickSettings(SPF_UI_API* ui, void* /*user_data*/) {
  if (!ui) return;
  auto& s = g_ctx.settings;

  ui->UI_TextColored(0.039f, 0.518f, 1.000f, 1.0f, "znavCabine v1.0");
  ui->UI_SameLine(0.0f, 12.0f);
  ui->UI_TextColored(0.922f, 0.922f, 0.961f, 0.62f, "Fisica Dinamica de Cabine");
  ui->UI_Separator();
  ui->UI_Spacing();

  ui->UI_Checkbox("Ativar znavCabine", &s.enabled);
  ui->UI_Spacing();

  // Presets rapidos
  ui->UI_TextColored(0.922f, 0.922f, 0.961f, 0.62f, "PRESETS RAPIDOS");
  if (ui->UI_Button("Suave", 100.0f, 0.0f)) ApplyPreset(0);
  ui->UI_SameLine(0.0f, 8.0f);
  if (ui->UI_Button("Realista", 100.0f, 0.0f)) ApplyPreset(1);
  ui->UI_SameLine(0.0f, 8.0f);
  if (ui->UI_Button("Pesado", 100.0f, 0.0f)) ApplyPreset(2);

  ui->UI_Spacing();
  ui->UI_Separator();
  ui->UI_Spacing();

  // Movimento inercial da cabeca
  const SPF_TreeNodeFlags kDefaultOpen = static_cast<SPF_TreeNodeFlags>(32);
  const SPF_TreeNodeFlags kNoTreeFlags = static_cast<SPF_TreeNodeFlags>(0);
  const SPF_SliderFlags kNoSliderFlags = static_cast<SPF_SliderFlags>(0);

  if (ui->UI_CollapsingHeader("Movimento da Cabeca & Inercia", kDefaultOpen)) {
    ui->UI_Checkbox("Ativar movimento inercial", &s.headMotionEnabled);
    ui->UI_SliderFloat("Balanco lateral (curvas)", &s.swayStrength, 0.0f, 2.0f, "%.2fx", kNoSliderFlags);
    ui->UI_SliderFloat("Aceno (freio/aceleracao)", &s.nodStrength, 0.0f, 2.0f, "%.2fx", kNoSliderFlags);
    ui->UI_SliderFloat("Inclinacao da cabeca (roll)", &s.rollStrength, 0.0f, 2.0f, "%.2fx", kNoSliderFlags);
    ui->UI_SliderFloat("Suavizacao", &s.smoothing, 0.04f, 0.40f, "%.2fs", kNoSliderFlags);
  }

  ui->UI_Spacing();

  // Camera de direcao
  if (ui->UI_CollapsingHeader("Camera de Direcao (Volante)", kDefaultOpen)) {
    ui->UI_Checkbox("Ativar camera de direcao", &s.steeringCamEnabled);
    ui->UI_SliderFloat("Rotacao maxima", &s.steeringMaxDeg, 0.0f, 35.0f, "%.0f deg", kNoSliderFlags);
    ui->UI_SliderFloat("Suavizacao do giro", &s.steeringSmoothing, 0.06f, 0.50f, "%.2fs", kNoSliderFlags);
    ui->UI_Checkbox("Desativar na marcha a re", &s.steeringDisableReverse);
    ui->UI_Checkbox("Desativar com caminhao parado", &s.steeringDisableStopped);
  }

  ui->UI_Spacing();

  // Estrada e velocidade
  if (ui->UI_CollapsingHeader("Estrada, Suspensao & Motor", kDefaultOpen)) {
    ui->UI_Checkbox("Ativar vibracao de estrada", &s.roadShakeEnabled);
    ui->UI_SliderFloat("Impacto de suspensao", &s.suspensionStrength, 0.0f, 2.0f, "%.2fx", kNoSliderFlags);
    ui->UI_SliderFloat("Tremor de velocidade", &s.speedShakeStrength, 0.0f, 2.0f, "%.2fx", kNoSliderFlags);
    ui->UI_SliderFloat("Vibracao do motor", &s.engineVibStrength, 0.0f, 2.0f, "%.2fx", kNoSliderFlags);
  }

  ui->UI_Spacing();

  // Atalhos de visao
  if (ui->UI_CollapsingHeader("Espiar Espelhos & Zoom", kNoTreeFlags)) {
    ui->UI_SliderFloat("Angulo ao espiar espelho", &s.glanceAngleDeg, 10.0f, 55.0f, "%.0f deg", kNoSliderFlags);
    ui->UI_SliderFloat("Suavizacao da olhada", &s.glanceSmoothing, 0.05f, 0.35f, "%.2fs", kNoSliderFlags);
  }

  ui->UI_Spacing();
  ui->UI_Separator();
  if (ui->UI_Button("Restaurar Padrao", 160.0f, 0.0f)) {
    ApplyPreset(1);
    s.enabled = true;
    s.headMotionEnabled = true;
    s.steeringCamEnabled = true;
    s.roadShakeEnabled = true;
  }
}

}  // namespace

// =================================================================================================
// 1. Manifest
// =================================================================================================

void BuildManifest(SPF_Manifest_Builder_Handle* h, const SPF_Manifest_Builder_API* api) {
  api->Info_SetName(h, PLUGIN_NAME);
  api->Info_SetVersion(h, PLUGIN_VERSION);
  api->Info_SetMinFrameworkVersion(h, "1.0.0");
  api->Info_SetAuthor(h, PLUGIN_AUTHOR);
  api->Info_SetDescriptionLiteral(h, "Fisica dinamica de cabine, camera de direcao, vibracao de estrada e atalhos suaves para ETS2 e ATS.");

  api->Policy_SetAllowUserConfig(h, true);
  api->Policy_AddConfigurableSystem(h, "ui");
  api->Policy_AddConfigurableSystem(h, "keybinds");

  // Janela rapida do znavCabine (oculta por padrao; abre com F7 ou pelo menu)
  api->Defaults_AddWindow(h, "QuickSettings", false, true, 120, 120, 420, 560, false, false);

  // Atalhos padrao
  api->Defaults_AddKeybind(h, "znavCabine", "toggle_ui", "keyboard", "KEY_F7", "always");
  api->Defaults_AddKeybind(h, "znavCabine", "glance_left", "keyboard", "KEY_Q", "on_ui_focus");
  api->Defaults_AddKeybind(h, "znavCabine", "glance_right", "keyboard", "KEY_E", "on_ui_focus");
  api->Defaults_AddKeybind(h, "znavCabine", "look_center", "keyboard", "KEY_C", "on_ui_focus");
  api->Defaults_AddKeybind(h, "znavCabine", "zoom", "keyboard", "KEY_Z", "on_ui_focus");

  api->Meta_AddKeybind(h, "znavCabine", "toggle_ui", "Abrir/Fechar znavCabine", "Mostra ou oculta a janela de configuracoes rapidas do znavCabine.");
  api->Meta_AddKeybind(h, "znavCabine", "glance_left", "Espiar espelho esquerdo", "Gira suavemente a camera para o espelho esquerdo.");
  api->Meta_AddKeybind(h, "znavCabine", "glance_right", "Espiar espelho direito", "Gira suavemente a camera para o espelho direito.");
  api->Meta_AddKeybind(h, "znavCabine", "look_center", "Centralizar visao", "Volta a camera suavemente para a frente.");
  api->Meta_AddKeybind(h, "znavCabine", "zoom", "Zoom suave", "Aproxima ou afasta suavemente a visao da cabine.");
}

// =================================================================================================
// 2. Lifecycle
// =================================================================================================

void OnLoad(const SPF_Load_API* load_api) {
  g_ctx.loadAPI = load_api;
  if (load_api && load_api->logger) {
    g_ctx.logger = load_api->logger->Log_GetContext(PLUGIN_NAME);
    load_api->logger->Log(g_ctx.logger, SPF_LOG_INFO, "znavCabine v1.0.0 carregado.");
  }
}

void OnActivated(const SPF_Core_API* core_api) {
  g_ctx.coreAPI = core_api;
  if (!core_api) return;

  if (core_api->telemetry) {
    g_ctx.telemetry = core_api->telemetry->Tel_GetContext(PLUGIN_NAME);
    if (g_ctx.telemetry) {
      g_ctx.truckDataCb = core_api->telemetry->Tel_RegisterForTruckData(g_ctx.telemetry, OnTruckData, &g_ctx);
      g_ctx.gameStateCb = core_api->telemetry->Tel_RegisterForGameState(g_ctx.telemetry, OnGameState, &g_ctx);
    }
  }

  if (core_api->keybinds) {
    g_ctx.keybinds = core_api->keybinds->Kbind_GetContext(PLUGIN_NAME);
    if (g_ctx.keybinds) {
      core_api->keybinds->Kbind_Register(g_ctx.keybinds, "znavCabine.toggle_ui", OnToggleQuickUI);
      core_api->keybinds->Kbind_Register(g_ctx.keybinds, "znavCabine.glance_left", OnGlanceLeft);
      core_api->keybinds->Kbind_Register(g_ctx.keybinds, "znavCabine.glance_right", OnGlanceRight);
      core_api->keybinds->Kbind_Register(g_ctx.keybinds, "znavCabine.look_center", OnLookCenter);
      core_api->keybinds->Kbind_Register(g_ctx.keybinds, "znavCabine.zoom", OnToggleZoom);
    }
  }
}

void OnRegisterUI(SPF_UI_API* ui_api) {
  g_ctx.uiAPI = ui_api;
  if (!ui_api) return;

  ui_api->UI_RegisterDrawCallback(PLUGIN_NAME, "QuickSettings", RenderQuickSettings, nullptr);
  g_ctx.quickWindow = ui_api->UI_GetWindowHandle(PLUGIN_NAME, "QuickSettings");
}

void OnUpdate() {
  if (!g_ctx.coreAPI || !g_ctx.coreAPI->camera) return;
  auto* cam = g_ctx.coreAPI->camera;
  auto& s = g_ctx.settings;
  auto& st = g_ctx.state;

  const auto now = std::chrono::steady_clock::now();
  if (!st.clockInit) {
    st.lastTick = now;
    st.clockInit = true;
    return;
  }
  float dt = std::chrono::duration<float>(now - st.lastTick).count();
  st.lastTick = now;
  dt = ClampF(dt, 0.001f, 0.05f);

  SPF_CameraType currentCam = SPF_CAMERA_BEHIND;
  if (!cam->Cam_GetCurrentCamera || !cam->Cam_GetCurrentCamera(&currentCam) || currentCam != SPF_CAMERA_INTERIOR) {
    RestoreCameraOffsets();
    return;
  }

  if (!s.enabled || !g_ctx.hasTruckData || g_ctx.gameState.paused) {
    RestoreCameraOffsets();
    return;
  }

  const auto& td = g_ctx.truckData;
  const float speedMs = td.speed;
  const float absSpeedKmh = std::fabs(speedMs) * 3.6f;
  st.timeAccum += dt;

  // --- 1. Movimento Inercial da Cabeca (Sway / Nod / Roll) ---
  float targetPosX = 0.0f;
  float targetPosY = 0.0f;
  float targetPosZ = 0.0f;
  float targetPitchRad = 0.0f;
  float targetRollDeg = 0.0f;

  if (s.headMotionEnabled) {
    // Aceleracao lateral (X) empurra a cabeca para fora da curva e inclina o roll
    const float latAccel = ClampF(td.local_linear_acceleration.x, -8.0f, 8.0f);
    // Aceleracao longitudinal (Z): frenagem joga a cabeca para frente, aceleracao para tras
    const float longAccel = ClampF(td.local_linear_acceleration.z, -10.0f, 10.0f);
    // Aceleracao vertical (Y): buracos e desniveis
    const float vertAccel = ClampF(td.local_linear_acceleration.y, -12.0f, 12.0f);

    targetPosX += ClampF(-latAccel * 0.0065f * s.swayStrength, -0.055f, 0.055f);
    targetPosZ += ClampF(longAccel * 0.0055f * s.nodStrength, -0.045f, 0.045f);
    targetPosY += ClampF(-vertAccel * 0.0038f * s.suspensionStrength, -0.035f, 0.035f);

    targetPitchRad += ClampF(longAccel * 0.0065f * s.nodStrength, -0.08f, 0.08f);
    targetRollDeg += ClampF(-latAccel * 0.55f * s.rollStrength - td.cabin_angular_velocity.z * 2.2f * s.rollStrength, -5.5f, 5.5f);
  }

  // --- 2. Vibracao de Estrada, Velocidade & Motor ---
  if (s.roadShakeEnabled) {
    // Tremor proporcional a velocidade (multi-frequencia suave)
    const float speedFactor = ClampF((absSpeedKmh - 20.0f) / 80.0f, 0.0f, 1.2f);
    if (speedFactor > 0.0f && s.speedShakeStrength > 0.0f) {
      const float shakeX = std::sin(st.timeAccum * 11.3f) * 0.6f + std::sin(st.timeAccum * 19.7f) * 0.4f;
      const float shakeY = std::cos(st.timeAccum * 14.1f) * 0.6f + std::sin(st.timeAccum * 23.3f) * 0.4f;
      targetPosX += shakeX * 0.0028f * speedFactor * s.speedShakeStrength;
      targetPosY += shakeY * 0.0032f * speedFactor * s.speedShakeStrength;
      targetRollDeg += shakeX * 0.25f * speedFactor * s.speedShakeStrength;
    }

    // Micro-vibracao do motor (mais perceptivel em marcha lenta e aceleracao)
    if (td.engine_enabled && s.engineVibStrength > 0.0f) {
      const float rpmFactor = ClampF(td.engine_rpm / 1500.0f, 0.35f, 1.2f);
      const float vib = std::sin(st.timeAccum * (28.0f + rpmFactor * 16.0f));
      targetPosY += vib * 0.0007f * rpmFactor * s.engineVibStrength;
    }
  }

  // --- 3. Camera de Direcao (Volante) ---
  float targetSteerYaw = 0.0f;
  if (s.steeringCamEnabled) {
    bool allowSteer = true;
    if (s.steeringDisableReverse && td.gear < 0) allowSteer = false;
    if (s.steeringDisableStopped && absSpeedKmh < 2.0f) allowSteer = false;

    if (allowSteer) {
      const float steer = ClampF(td.effective_steering, -1.0f, 1.0f);
      targetSteerYaw = steer * (s.steeringMaxDeg * kDegToRad);
    }
  }

  // --- 4. Suavizacao Exponencial ---
  st.posX = SmoothExp(st.posX, targetPosX, dt, s.smoothing);
  st.posY = SmoothExp(st.posY, targetPosY, dt, s.smoothing * 0.8f);
  st.posZ = SmoothExp(st.posZ, targetPosZ, dt, s.smoothing);
  st.pitchRad = SmoothExp(st.pitchRad, targetPitchRad, dt, s.smoothing);
  st.rollDeg = SmoothExp(st.rollDeg, targetRollDeg, dt, s.smoothing);

  st.steerYawRad = SmoothExp(st.steerYawRad, targetSteerYaw, dt, s.steeringSmoothing);
  st.glanceYawRad = SmoothExp(st.glanceYawRad, st.glanceTargetRad, dt, s.glanceSmoothing);
  st.yawRad = st.steerYawRad + st.glanceYawRad;

  // --- 5. Aplicacao Aditiva Segura na Camera Interna ---
  float curX = 0, curY = 0, curZ = 0;
  if (cam->Cam_GetInteriorSeatPos && cam->Cam_SetInteriorSeatPos && cam->Cam_GetInteriorSeatPos(&curX, &curY, &curZ)) {
    const float baseX = curX - (st.hasApplied ? st.lastPosX : 0.0f);
    const float baseY = curY - (st.hasApplied ? st.lastPosY : 0.0f);
    const float baseZ = curZ - (st.hasApplied ? st.lastPosZ : 0.0f);
    cam->Cam_SetInteriorSeatPos(baseX + st.posX, baseY + st.posY, baseZ + st.posZ);
  }

  float curYaw = 0, curPitch = 0;
  if (cam->Cam_GetInteriorHeadRot && cam->Cam_SetInteriorHeadRot && cam->Cam_GetInteriorHeadRot(&curYaw, &curPitch)) {
    const float baseYaw = curYaw - (st.hasApplied ? st.lastYawRad : 0.0f);
    const float basePitch = curPitch - (st.hasApplied ? st.lastPitchRad : 0.0f);
    cam->Cam_SetInteriorHeadRot(baseYaw + st.yawRad, basePitch + st.pitchRad);
  }

  if (cam->Cam_SetInteriorRollOffset) {
    cam->Cam_SetInteriorRollOffset(st.rollDeg);
  }

  if (cam->Cam_SetInteriorZoomLive && (st.zoomTarget > 0.01f || st.zoomCurrent > 0.01f)) {
    st.zoomCurrent = SmoothExp(st.zoomCurrent, st.zoomTarget, dt, 0.14f);
    cam->Cam_SetInteriorZoomLive(st.zoomCurrent);
  }

  st.lastPosX = st.posX;
  st.lastPosY = st.posY;
  st.lastPosZ = st.posZ;
  st.lastYawRad = st.yawRad;
  st.lastPitchRad = st.pitchRad;
  st.hasApplied = true;
}

void OnUnload() {
  RestoreCameraOffsets();
  g_ctx.telemetry = nullptr;
  g_ctx.keybinds = nullptr;
  g_ctx.quickWindow = nullptr;
  g_ctx.coreAPI = nullptr;
  g_ctx.uiAPI = nullptr;
}

extern "C" {

SPF_PLUGIN_EXPORT bool SPF_GetManifestAPI(SPF_Manifest_API* out_api) {
  if (out_api) {
    out_api->BuildManifest = BuildManifest;
    return true;
  }
  return false;
}

SPF_PLUGIN_EXPORT bool SPF_GetPlugin(SPF_Plugin_Exports* exports) {
  if (exports) {
    exports->OnLoad = OnLoad;
    exports->OnActivated = OnActivated;
    exports->OnUnload = OnUnload;
    exports->OnUpdate = OnUpdate;
    exports->OnRegisterUI = OnRegisterUI;
    return true;
  }
  return false;
}

}  // extern "C"

}  // namespace znavCabine
