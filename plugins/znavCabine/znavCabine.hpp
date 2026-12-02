#pragma once

#include "SPF/SPF_API/SPF_Camera_API.h"
#include "SPF/SPF_API/SPF_Config_API.h"
#include "SPF/SPF_API/SPF_Formatting_API.h"
#include "SPF/SPF_API/SPF_KeyBinds_API.h"
#include "SPF/SPF_API/SPF_Logger_API.h"
#include "SPF/SPF_API/SPF_Manifest_API.h"
#include "SPF/SPF_API/SPF_Plugin.h"
#include "SPF/SPF_API/SPF_TelemetryData.h"
#include "SPF/SPF_API/SPF_Telemetry_API.h"
#include "SPF/SPF_API/SPF_UI_API.h"

#include <chrono>

namespace znavCabine {

struct CabinSettings {
  bool enabled = true;

  // Movimento inercial (curvas, aceleracao, frenagem)
  bool headMotionEnabled = true;
  float swayStrength = 1.0f;       // Balanco lateral em curvas
  float nodStrength = 1.0f;        // Aceno ao acelerar/frear
  float rollStrength = 1.0f;       // Inclinacao (roll) da cabeca em curvas
  float smoothing = 0.14f;         // Suavizacao exponencial (segundos)

  // Camera de direcao (acompanha o volante)
  bool steeringCamEnabled = true;
  float steeringMaxDeg = 18.0f;    // Rotacao maxima em graus
  float steeringSmoothing = 0.22f; // Suavizacao da camera de direcao
  bool steeringDisableReverse = true;
  bool steeringDisableStopped = true;

  // Estrada, suspensao e velocidade
  bool roadShakeEnabled = true;
  float suspensionStrength = 1.0f; // Quique vertical/buracos
  float speedShakeStrength = 0.65f; // Trepidação por velocidade
  float engineVibStrength = 0.45f; // Micro-vibracao do motor

  // Atalhos (espiar espelhos e zoom)
  float glanceAngleDeg = 28.0f;
  float glanceSmoothing = 0.12f;
};

struct PhysicsState {
  // Valores suavizados atuais
  float posX = 0.0f;
  float posY = 0.0f;
  float posZ = 0.0f;
  float yawRad = 0.0f;
  float pitchRad = 0.0f;
  float rollDeg = 0.0f;

  // Sub-estados filtrados
  float steerYawRad = 0.0f;
  float glanceTargetRad = 0.0f;
  float glanceYawRad = 0.0f;
  float zoomTarget = 0.0f;
  float zoomCurrent = 0.0f;
  float timeAccum = 0.0f;

  // Ultimo offset aplicado (para somar de forma aditiva sem travar o banco/mouse do jogador)
  bool hasApplied = false;
  float lastPosX = 0.0f;
  float lastPosY = 0.0f;
  float lastPosZ = 0.0f;
  float lastYawRad = 0.0f;
  float lastPitchRad = 0.0f;

  std::chrono::steady_clock::time_point lastTick{};
  bool clockInit = false;
};

struct PluginContext {
  const SPF_Load_API* loadAPI = nullptr;
  const SPF_Core_API* coreAPI = nullptr;
  SPF_UI_API* uiAPI = nullptr;
  SPF_Logger_Handle* logger = nullptr;
  SPF_Config_Handle* config = nullptr;
  SPF_Telemetry_Handle* telemetry = nullptr;
  SPF_KeyBinds_Handle* keybinds = nullptr;
  SPF_Window_Handle* quickWindow = nullptr;

  SPF_Telemetry_Callback_Handle* truckDataCb = nullptr;
  SPF_Telemetry_Callback_Handle* gameStateCb = nullptr;

  SPF_TruckData truckData{};
  SPF_GameState gameState{};
  bool hasTruckData = false;

  CabinSettings settings{};
  PhysicsState state{};
};

extern PluginContext g_ctx;

}  // namespace znavCabine
