// Simple H-Shifter Overlay - On-screen H-shifter overlay for ETS2 via SPF-Framework.
// Supports Single-Gate (5S/6S/7S) and Range (8S/9S/12S/16S) layouts with proportional font & padding.

#include <SPF_Plugin.h>
#include <SPF_Manifest_API.h>
#include <SPF_Logger_API.h>
#include <SPF_Config_API.h>
#include <SPF_KeyBinds_API.h>
#include <SPF_Telemetry_API.h>
#include <SPF_TelemetryData.h>
#include <SPF_GameWorld_API.h>
#include <SPF_Vehicle_API.h>
#include <SPF_UI_API.h>

#include <algorithm>
#include <atomic>
#include <cmath>
#include <cstdio>
#include <cstring>
#include <mutex>

namespace SimpleHShifter {

// ===== Base Configuration =====
static const bool  kShowDebugText = false;  // Set to true to show "slot N | gear G" at the bottom

static const float kDefPosX = 40.0f;
static const float kDefPosY = 400.0f;
static const float kDefWidth = 220.0f;
static const float kDefHeight = 160.0f;
static const float kDefBgOpacity = 0.80f;
static const float kDefBorderRadius = 12.0f;
static const int   kDefLayoutIdx = 0;  // 6s_1 (MB G60-6 / G85-6 / GO 210-6)
// ==============================

enum LayoutMode {
  MODE_SINGLE = 0,  // Fixed single-gate labels (5S, 6S, 7S)
  MODE_RANGE = 1,   // Low/High stacked boxes, 1-to-1 gear sync (8S, 9S, 12S, 16S)
};

struct GearPos {
  int col;
  int row;  // 0 = top, 1 = bottom
};

struct LayoutDef {
  const char* id;
  LayoutMode mode;
  int cols;
  int slotCount;  // Number of forward H-gate positions (excluding C and R)
  int neutralCol;
  float baseW;
  float baseH;
  GearPos reverse;
  bool hasCrawler;
  GearPos crawler;
  GearPos slots[8];
};

static const LayoutDef kLayouts[] = {
    // --- Single-Gate 6-Speed ---
    // 6S | MB G60-6 / G85-6 / GO 210-6 (1-3-5 / R-2-4-6)
    {"6s_1", MODE_SINGLE, 4, 6, 2, 220.0f, 160.0f, {0, 1}, false, {0, 0}, {{1, 0}, {1, 1}, {2, 0}, {2, 1}, {3, 0}, {3, 1}, {0, 0}, {0, 0}}},
    // 6S | ZF 6S-850 / QJS6 / FS-6306 (R-1-3-5 / 2-4-6)
    {"6s_2", MODE_SINGLE, 4, 6, 2, 220.0f, 160.0f, {0, 0}, false, {0, 0}, {{1, 0}, {1, 1}, {2, 0}, {2, 1}, {3, 0}, {3, 1}, {0, 0}, {0, 0}}},
    // 6S | M036S6 / MYY6S / RE61 (1-3-5 / 2-4-6-R)
    {"6s_3", MODE_SINGLE, 4, 6, 1, 220.0f, 160.0f, {3, 1}, false, {0, 0}, {{0, 0}, {0, 1}, {1, 0}, {1, 1}, {2, 0}, {2, 1}, {0, 0}, {0, 0}}},
    // 6S | Hino MX06 / LJ06S / ZF S6-85 (R-2-4-6 / 1-3-5)
    {"6s_4", MODE_SINGLE, 4, 6, 2, 220.0f, 160.0f, {0, 0}, false, {0, 0}, {{0, 1}, {1, 0}, {1, 1}, {2, 0}, {2, 1}, {3, 0}, {0, 0}, {0, 0}}},

    // --- Single-Gate 5-Speed ---
    // 5S | M035S5 / MYY5T / RE50 (1-3-5 / 2-4-R)
    {"5s_1", MODE_SINGLE, 3, 5, 1, 168.0f, 160.0f, {2, 1}, false, {0, 0}, {{0, 0}, {0, 1}, {1, 0}, {1, 1}, {2, 0}, {0, 0}, {0, 0}, {0, 0}}},
    // 5S | MB G3-50 / G3-60 (1-3-5 / R-2-4)
    {"5s_2", MODE_SINGLE, 4, 5, 2, 220.0f, 160.0f, {0, 1}, false, {0, 0}, {{1, 0}, {1, 1}, {2, 0}, {2, 1}, {3, 0}, {0, 0}, {0, 0}, {0, 0}}},
    // 5S | ZF S5-36 / S5-42 (R-1-3-5 / 2-4)
    {"5s_3", MODE_SINGLE, 4, 5, 2, 220.0f, 160.0f, {0, 0}, false, {0, 0}, {{1, 0}, {1, 1}, {2, 0}, {2, 1}, {3, 0}, {0, 0}, {0, 0}, {0, 0}}},
    // 5S | Dog-Leg 5-Speed (R-2-4 / 1-3-5)
    {"5s_4", MODE_SINGLE, 3, 5, 1, 168.0f, 160.0f, {0, 0}, false, {0, 0}, {{0, 1}, {1, 0}, {1, 1}, {2, 0}, {2, 1}, {0, 0}, {0, 0}, {0, 0}}},

    // --- Single-Gate 7-Speed ---
    // 7S | Hino MX07 (R-2-4-6 / 1-3-5-7)
    {"7s_1", MODE_SINGLE, 4, 7, 2, 220.0f, 160.0f, {0, 0}, false, {0, 0}, {{0, 1}, {1, 0}, {1, 1}, {2, 0}, {2, 1}, {3, 0}, {3, 1}, {0, 0}}},
    // 7S | Inline R-Top (R-1-3-5-7 / 2-4-6)
    {"7s_2", MODE_SINGLE, 5, 7, 2, 272.0f, 160.0f, {0, 0}, false, {0, 0}, {{1, 0}, {1, 1}, {2, 0}, {2, 1}, {3, 0}, {3, 1}, {4, 0}, {0, 0}}},
    // 7S | Inline R-Bottom (1-3-5-7 / R-2-4-6)
    {"7s_3", MODE_SINGLE, 5, 7, 2, 272.0f, 160.0f, {0, 1}, false, {0, 0}, {{1, 0}, {1, 1}, {2, 0}, {2, 1}, {3, 0}, {3, 1}, {4, 0}, {0, 0}}},

    // --- Range Layouts (1-to-1 gear sync, stacked Low/High boxes) ---
    // 8S | Fast 8JS (R1-R2 / 1-4 / 5-8)
    {"8s_range", MODE_RANGE, 3, 4, 1, 176.0f, 190.0f, {0, 0}, false, {0, 0}, {{1, 0}, {1, 1}, {2, 0}, {2, 1}, {0, 0}, {0, 0}, {0, 0}, {0, 0}}},
    // 9S | Hino M009 / ZF 9S / Fast 9JS (R1-R2, C, 1-4 / 5-8)
    {"9s_range", MODE_RANGE, 3, 4, 1, 176.0f, 190.0f, {0, 0}, true, {0, 1}, {{1, 0}, {1, 1}, {2, 0}, {2, 1}, {0, 0}, {0, 0}, {0, 0}, {0, 0}}},
    // 12S | Range 12-Speed (R1-R2 / 1-6 / 7-12)
    {"12s_range", MODE_RANGE, 4, 6, 2, 228.0f, 190.0f, {0, 0}, false, {0, 0}, {{1, 0}, {1, 1}, {2, 0}, {2, 1}, {3, 0}, {3, 1}, {0, 0}, {0, 0}}},
    // 16S | Range 16-Speed (R1-R2 / 1-8 / 9-16)
    {"16s_range", MODE_RANGE, 5, 8, 2, 280.0f, 190.0f, {0, 0}, false, {0, 0}, {{1, 0}, {1, 1}, {2, 0}, {2, 1}, {3, 0}, {3, 1}, {4, 0}, {4, 1}}},
};

static int FindLayoutIndex(const char* id) {
  if (!id) return kDefLayoutIdx;
  const int count = (int)(sizeof(kLayouts) / sizeof(kLayouts[0]));
  for (int i = 0; i < count; ++i) {
    if (std::strcmp(kLayouts[i].id, id) == 0) return i;
  }
  return kDefLayoutIdx;
}

struct OverlaySettings {
  float posX = kDefPosX;
  float posY = kDefPosY;
  float width = kDefWidth;
  float height = kDefHeight;
  float bgOpacity = kDefBgOpacity;
  float borderRadius = kDefBorderRadius;
  int layoutIndex = kDefLayoutIdx;
};

struct Snapshot {
  uint32_t slot = 0;
  int32_t gear = 0;
  int32_t displayedGear = 0;
  bool haveGearbox = false;
  SPF_GearboxConstants gb{};
  bool haveTruck = false;
  uint32_t forwardGears = 0;
};

struct Segment {
  float x1, y1, x2, y2, len;
};

static const SPF_Load_API* g_loadAPI = nullptr;
static const SPF_Core_API* g_coreAPI = nullptr;
static SPF_Logger_Handle* g_log = nullptr;
static const SPF_Config_API* g_cfgApi = nullptr;
static SPF_Config_Handle* g_cfg = nullptr;
static SPF_KeyBinds_Handle* g_keybinds = nullptr;
static SPF_Telemetry_Handle* g_tel = nullptr;

static std::mutex g_mu;
static Snapshot g_state;
static OverlaySettings g_settings;
static std::atomic<bool> g_overlayVisible{true};
static std::atomic<bool> g_worldReady{false};

static void Log(SPF_LogLevel level, const char* text) {
  if (g_loadAPI && g_loadAPI->logger && g_log) g_loadAPI->logger->Log(g_log, level, text);
}

static void LoadSettings() {
  if (!g_cfgApi || !g_cfg) return;
  OverlaySettings next;
  next.posX = std::clamp((float)g_cfgApi->Cfg_GetFloat(g_cfg, "settings.position.x", kDefPosX), 0.0f, 3840.0f);
  next.posY = std::clamp((float)g_cfgApi->Cfg_GetFloat(g_cfg, "settings.position.y", kDefPosY), 0.0f, 2160.0f);
  next.width = std::clamp((float)g_cfgApi->Cfg_GetFloat(g_cfg, "settings.size.width", kDefWidth), 100.0f, 600.0f);
  next.height = std::clamp((float)g_cfgApi->Cfg_GetFloat(g_cfg, "settings.size.height", kDefHeight), 80.0f, 500.0f);
  next.bgOpacity = std::clamp((float)g_cfgApi->Cfg_GetFloat(g_cfg, "settings.appearance.bg_opacity", kDefBgOpacity), 0.0f, 1.0f);
  next.borderRadius = std::clamp((float)g_cfgApi->Cfg_GetFloat(g_cfg, "settings.appearance.border_radius", kDefBorderRadius), 0.0f, 40.0f);

  char layoutBuf[32] = "6s_1";
  g_cfgApi->Cfg_GetString(g_cfg, "settings.appearance.layout", kLayouts[kDefLayoutIdx].id, layoutBuf, sizeof(layoutBuf));
  next.layoutIndex = FindLayoutIndex(layoutBuf);

  std::lock_guard<std::mutex> lk(g_mu);
  g_settings = next;
}

static void ResetToDefaults() {
  const OverlaySettings def;
  {
    std::lock_guard<std::mutex> lk(g_mu);
    g_settings = def;
  }
  if (!g_cfgApi || !g_cfg) return;
  g_cfgApi->Cfg_SetFloat(g_cfg, "settings.position.x", def.posX);
  g_cfgApi->Cfg_SetFloat(g_cfg, "settings.position.y", def.posY);
  g_cfgApi->Cfg_SetFloat(g_cfg, "settings.size.width", def.width);
  g_cfgApi->Cfg_SetFloat(g_cfg, "settings.size.height", def.height);
  g_cfgApi->Cfg_SetFloat(g_cfg, "settings.appearance.bg_opacity", def.bgOpacity);
  g_cfgApi->Cfg_SetFloat(g_cfg, "settings.appearance.border_radius", def.borderRadius);
  g_cfgApi->Cfg_SetString(g_cfg, "settings.appearance.layout", kLayouts[kDefLayoutIdx].id);
  g_cfgApi->Cfg_Save(g_cfg);
}

// ---------------------------------------------------------------------------------------------
// Manifest
// ---------------------------------------------------------------------------------------------
static void BuildManifest(SPF_Manifest_Builder_Handle* h, const SPF_Manifest_Builder_API* api) {
  api->Info_SetName(h, PLUGIN_NAME);
  api->Info_SetVersion(h, PLUGIN_VERSION);
  api->Info_SetMinFrameworkVersion(h, "1.2.8");
  api->Info_SetAuthor(h, PLUGIN_AUTHOR);
  api->Info_SetDescriptionLiteral(h, "Lightweight display-only H-shifter overlay for ETS2.");

  api->Policy_SetAllowUserConfig(h, true);
  api->Policy_AddConfigurableSystem(h, "settings");

  const char* defaultSettings = R"json({
    "position": {
      "x": 40.0,
      "y": 400.0
    },
    "size": {
      "width": 220.0,
      "height": 160.0
    },
    "appearance": {
      "layout": "6s_1",
      "bg_opacity": 0.80,
      "border_radius": 12.0
    },
    "actions": {
      "reset_defaults": false
    }
  })json";
  api->Settings_SetJson(h, defaultSettings);

  api->Defaults_SetLogging(h, "info", false);

  // Default shortcut: Ctrl+H (customizable in the Keybinds tab)
  api->Defaults_AddKeybind(h, "Overlay", "toggle", "chord", "keyboard:KEY_LCONTROL+keyboard:KEY_H", "always");
  api->Meta_AddKeybind(h, "Overlay", "toggle", "Toggle Overlay",
                       "Show or hide the H-shifter overlay.");

  // Non-interactive overlay window (prevents double cursor during gameplay)
  api->Defaults_AddWindow(h, "Shifter", true, false, 40, 400, 220, 160, false, false);
  api->Meta_AddWindow(h, "Shifter", "Simple H-Shifter", "Displays the current H-shifter gear position.");

  // Settings tab (4K position range; Ctrl+Click any slider to type an exact value)
  api->Meta_AddCustomSetting(h, "position.x", "Horizontal Position (X)",
                             "Distance from the left edge of the screen in pixels. Ctrl+Click to type an exact value.",
                             "slider", R"json({ "min": 0.0, "max": 3840.0, "format": "%.0f px" })json", false);
  api->Meta_AddCustomSetting(h, "position.y", "Vertical Position (Y)",
                             "Distance from the top edge of the screen in pixels. Ctrl+Click to type an exact value.",
                             "slider", R"json({ "min": 0.0, "max": 2160.0, "format": "%.0f px" })json", false);
  api->Meta_AddCustomSetting(h, "size.width", "Width",
                             "Overlay width in pixels (auto-adjusted when switching layouts). Ctrl+Click to type an exact value.",
                             "slider", R"json({ "min": 100.0, "max": 600.0, "format": "%.0f px" })json", false);
  api->Meta_AddCustomSetting(h, "size.height", "Height",
                             "Overlay height in pixels (auto-adjusted when switching layouts). Ctrl+Click to type an exact value.",
                             "slider", R"json({ "min": 80.0, "max": 500.0, "format": "%.0f px" })json", false);

  const char* layoutOptions = R"json({
    "options": [
      { "value": "6s_1", "labelKey": "6S | MB G60-6 / G85-6 / GO 210-6 (1-3-5 / R-2-4-6)" },
      { "value": "6s_2", "labelKey": "6S | ZF 6S-850 / QJS6 / FS-6306 (R-1-3-5 / 2-4-6)" },
      { "value": "6s_3", "labelKey": "6S | M036S6 / MYY6S / RE61 (1-3-5 / 2-4-6-R)" },
      { "value": "6s_4", "labelKey": "6S | Hino MX06 / LJ06S / ZF S6-85 (R-2-4-6 / 1-3-5)" },
      { "value": "5s_1", "labelKey": "5S | M035S5 / MYY5T / RE50 (1-3-5 / 2-4-R)" },
      { "value": "5s_2", "labelKey": "5S | MB G3-50 / G3-60 (1-3-5 / R-2-4)" },
      { "value": "5s_3", "labelKey": "5S | ZF S5-36 / S5-42 (R-1-3-5 / 2-4)" },
      { "value": "5s_4", "labelKey": "5S | Dog-Leg 5-Speed (R-2-4 / 1-3-5)" },
      { "value": "7s_1", "labelKey": "7S | Hino MX07 (R-2-4-6 / 1-3-5-7)" },
      { "value": "7s_2", "labelKey": "7S | Inline R-Top (R-1-3-5-7 / 2-4-6)" },
      { "value": "7s_3", "labelKey": "7S | Inline R-Bottom (1-3-5-7 / R-2-4-6)" },
      { "value": "8s_range", "labelKey": "8S | Fast 8JS (R1-R2 / 1-4 / 5-8)" },
      { "value": "9s_range", "labelKey": "9S | Hino M009 / ZF 9S (R1-R2, C, 1-8)" },
      { "value": "12s_range", "labelKey": "12S | Range 12-Speed (R1-R2 / 1-6 / 7-12)" },
      { "value": "16s_range", "labelKey": "16S | Range 16-Speed (R1-R2 / 1-8 / 9-16)" }
    ]
  })json";
  api->Meta_AddCustomSetting(
      h, "appearance.layout", "Shifter Layout",
      "Select the H-shifter gear pattern. IMPORTANT: Match this layout with your truck's transmission gear count (e.g., use 6S for 6-speed, 9S for Crawler+8, 12S for 12-speed) so gear positions stay accurate.",
      "combo", layoutOptions, false);

  api->Meta_AddCustomSetting(h, "appearance.bg_opacity", "Background Opacity",
                             "Background transparency (0.00 = transparent, 1.00 = opaque).",
                             "slider", R"json({ "min": 0.0, "max": 1.0, "format": "%.2f" })json", false);
  api->Meta_AddCustomSetting(h, "appearance.border_radius", "Border Radius",
                             "Corner rounding of the overlay background in pixels.",
                             "slider", R"json({ "min": 0.0, "max": 40.0, "format": "%.0f px" })json", false);
  api->Meta_AddCustomSetting(h, "actions.reset_defaults", "Default",
                             "Reset all overlay settings to their default values.",
                             nullptr, nullptr, false);
}

// ---------------------------------------------------------------------------------------------
// Callbacks
// ---------------------------------------------------------------------------------------------
static void OnToggleOverlayState(const char*, bool active, void*) {
  g_overlayVisible.store(!active);
}

static void OnToggleOverlayLegacy() {
  g_overlayVisible.store(!g_overlayVisible.load());
}

static void OnTruckData(const SPF_TruckData* data, void*) {
  if (!data) return;
  std::lock_guard<std::mutex> lk(g_mu);
  g_state.slot = data->hshifter_slot;
  g_state.gear = data->gear;
  g_state.displayedGear = data->displayed_gear;
}

static void OnTruckConstants(const SPF_TruckConstants* data, void*) {
  if (!data) return;
  std::lock_guard<std::mutex> lk(g_mu);
  g_state.forwardGears = data->forward_gear_count;
  g_state.haveTruck = data->forward_gear_count > 0;
}

static void OnGearboxConstants(const SPF_GearboxConstants* data, void*) {
  if (!data) return;
  std::lock_guard<std::mutex> lk(g_mu);
  g_state.gb = *data;
  g_state.haveGearbox = data->slot_count > 0;
}

// ---------------------------------------------------------------------------------------------
// Telemetry & Gameplay State
// ---------------------------------------------------------------------------------------------
static void RefreshTelemetry() {
  if (!g_coreAPI || !g_coreAPI->telemetry || !g_tel) return;
  const SPF_Telemetry_API* tel = g_coreAPI->telemetry;

  if (tel->Tel_GetTruckData) {
    SPF_TruckData data{};
    tel->Tel_GetTruckData(g_tel, &data, sizeof(data));
    std::lock_guard<std::mutex> lk(g_mu);
    g_state.slot = data.hshifter_slot;
    g_state.gear = data.gear;
    g_state.displayedGear = data.displayed_gear;
  }

  bool needTruck = false;
  bool needGearbox = false;
  {
    std::lock_guard<std::mutex> lk(g_mu);
    needTruck = !g_state.haveTruck;
    needGearbox = !g_state.haveGearbox;
  }

  if (needTruck && tel->Tel_GetTruckConstants) {
    SPF_TruckConstants data{};
    tel->Tel_GetTruckConstants(g_tel, &data, sizeof(data));
    if (data.forward_gear_count > 0) {
      std::lock_guard<std::mutex> lk(g_mu);
      g_state.forwardGears = data.forward_gear_count;
      g_state.haveTruck = true;
    }
  }

  if (needGearbox && tel->Tel_GetGearboxConstants) {
    SPF_GearboxConstants data{};
    tel->Tel_GetGearboxConstants(g_tel, &data, sizeof(data));
    if (data.slot_count > 0) {
      std::lock_guard<std::mutex> lk(g_mu);
      g_state.gb = data;
      g_state.haveGearbox = true;
    }
  }
}

static bool IsInGameplay() {
  if (!g_worldReady.load()) return false;

  if (g_coreAPI && g_coreAPI->gameworld && g_coreAPI->gameworld->GW_IsGamePaused &&
      g_coreAPI->gameworld->GW_IsGamePaused()) {
    return false;
  }

  if (g_coreAPI && g_coreAPI->telemetry && g_tel) {
    if (g_coreAPI->telemetry->Tel_GetGameState) {
      SPF_GameState gs{};
      g_coreAPI->telemetry->Tel_GetGameState(g_tel, &gs, sizeof(gs));
      if (gs.paused || gs.game_id[0] == '\0') return false;
    }
    if (g_coreAPI->telemetry->Tel_GetTimestamps) {
      SPF_Timestamps ts{};
      g_coreAPI->telemetry->Tel_GetTimestamps(g_tel, &ts, sizeof(ts));
      if (ts.simulation == 0) return false;
    }
  }

  if (g_coreAPI && g_coreAPI->vehicle && g_coreAPI->vehicle->Veh_GetPlayerVehicle) {
    const bool vehOffsets = g_coreAPI->vehicle->Veh_AreAllOffsetsFound
                                ? g_coreAPI->vehicle->Veh_AreAllOffsetsFound()
                                : false;
    if (vehOffsets && !g_coreAPI->vehicle->Veh_GetPlayerVehicle()) return false;
  }

  bool haveTruck = false;
  {
    std::lock_guard<std::mutex> lk(g_mu);
    haveTruck = g_state.haveTruck;
  }
  if (!haveTruck) {
    RefreshTelemetry();
    std::lock_guard<std::mutex> lk(g_mu);
    haveTruck = g_state.haveTruck;
    if (!haveTruck) return false;
  }

  return true;
}

// ---------------------------------------------------------------------------------------------
// Drawing & EaseOut Gate Animation
// ---------------------------------------------------------------------------------------------
static uint32_t Color(SPF_UI_API* ui, float r, float g, float b, float a) {
  return ui->UI_ColorConvertFloat4ToU32(r, g, b, a);
}

static void CalcScaledText(SPF_UI_API* ui, float fontPx, const char* text, float* outW, float* outH) {
  if (ui->UI_CalcTextSizeWithFont) {
    ui->UI_CalcTextSizeWithFont(SPF_FONT_BOLD, fontPx, text, outW, outH);
  } else {
    ui->UI_CalcTextSize(text, outW, outH);
  }
}

static void DrawCenteredFont(SPF_UI_API* ui, SPF_DrawList_Handle dl, float fontPx,
                             float cx, float cy, uint32_t col, const char* text) {
  float tw = 0, th = 0;
  CalcScaledText(ui, fontPx, text, &tw, &th);
  const float tx = std::round(cx - tw * 0.5f);
  const float ty = std::round(cy - th * 0.5f);
  if (ui->UI_DrawList_AddTextWithFont) {
    ui->UI_DrawList_AddTextWithFont(dl, SPF_FONT_BOLD, fontPx, tx, ty, col, text, 0.0f);
  } else {
    ui->UI_DrawList_AddText(dl, tx, ty, col, text);
  }
}

static void DrawRangeBox(SPF_UI_API* ui, SPF_DrawList_Handle dl, float cx, float cy, float boxW, float boxH,
                         float fontPx, float scMin, const char* highText, const char* lowText,
                         bool highRangeActive, bool isSlotActive,
                         uint32_t cBoxBg, uint32_t cBoxBorder, uint32_t cActiveText, uint32_t cDimText,
                         uint32_t cOn, uint32_t cDarkText) {
  const float x1 = cx - boxW * 0.5f;
  const float y1 = cy - boxH * 0.5f;
  const float x2 = cx + boxW * 0.5f;
  const float y2 = cy + boxH * 0.5f;
  const float yMid = cy;
  const float rad = 5.0f * scMin;

  ui->UI_DrawList_AddRectFilled(dl, x1, y1, x2, y2, cBoxBg, rad, SPF_DRAW_FLAG_ROUND_CORNERS_ALL);

  // High half (top)
  if (isSlotActive && highRangeActive) {
    ui->UI_DrawList_AddRectFilled(dl, x1, y1, x2, yMid, cOn, rad, SPF_DRAW_FLAG_ROUND_CORNERS_TOP);
    DrawCenteredFont(ui, dl, fontPx, cx, (y1 + yMid) * 0.5f, cDarkText, highText);
  } else {
    DrawCenteredFont(ui, dl, fontPx, cx, (y1 + yMid) * 0.5f, highRangeActive ? cActiveText : cDimText, highText);
  }

  // Low half (bottom)
  if (isSlotActive && !highRangeActive) {
    ui->UI_DrawList_AddRectFilled(dl, x1, yMid, x2, y2, cOn, rad, SPF_DRAW_FLAG_ROUND_CORNERS_BOTTOM);
    DrawCenteredFont(ui, dl, fontPx, cx, (yMid + y2) * 0.5f, cDarkText, lowText);
  } else {
    DrawCenteredFont(ui, dl, fontPx, cx, (yMid + y2) * 0.5f, !highRangeActive ? cActiveText : cDimText, lowText);
  }

  ui->UI_DrawList_AddRect(dl, x1, y1, x2, y2, cBoxBorder, rad, SPF_DRAW_FLAG_ROUND_CORNERS_ALL, 1.0f);
}

static void DrawSingleBox(SPF_UI_API* ui, SPF_DrawList_Handle dl, float cx, float cy, float boxW, float boxH,
                          float fontPx, float scMin, const char* text, bool isActive,
                          uint32_t cBoxBg, uint32_t cBoxBorder, uint32_t cActiveText,
                          uint32_t cOn, uint32_t cDarkText) {
  const float x1 = cx - boxW * 0.5f;
  const float y1 = cy - boxH * 0.5f;
  const float x2 = cx + boxW * 0.5f;
  const float y2 = cy + boxH * 0.5f;
  const float rad = 5.0f * scMin;

  ui->UI_DrawList_AddRectFilled(dl, x1, y1, x2, y2, isActive ? cOn : cBoxBg, rad, SPF_DRAW_FLAG_ROUND_CORNERS_ALL);
  if (!isActive) {
    ui->UI_DrawList_AddRect(dl, x1, y1, x2, y2, cBoxBorder, rad, SPF_DRAW_FLAG_ROUND_CORNERS_ALL, 1.0f);
  }
  DrawCenteredFont(ui, dl, fontPx, cx, cy, isActive ? cDarkText : cActiveText, text);
}

static int BuildGateSegments(float sx, float sy, float tx, float ty, float yMid, Segment outSegs[3], float& outTotalLen) {
  int count = 0;
  outTotalLen = 0.0f;
  const float eps = 0.05f;

  auto push = [&](float x1, float y1, float x2, float y2) {
    const float dx = x2 - x1;
    const float dy = y2 - y1;
    const float len = std::sqrt(dx * dx + dy * dy);
    if (len > 0.01f && count < 3) {
      outSegs[count++] = {x1, y1, x2, y2, len};
      outTotalLen += len;
    }
  };

  if (std::fabs(sx - tx) <= eps) {
    push(tx, sy, tx, ty);
  } else {
    push(sx, sy, sx, yMid);
    push(sx, yMid, tx, yMid);
    push(tx, yMid, tx, ty);
  }
  return count;
}

static void SamplePath(const Segment* segs, int segCount, float dist, float& outX, float& outY) {
  if (segCount <= 0) return;
  for (int i = 0; i < segCount; ++i) {
    if (dist <= segs[i].len || i == segCount - 1) {
      const float frac = segs[i].len > 0.001f ? std::clamp(dist / segs[i].len, 0.0f, 1.0f) : 1.0f;
      outX = segs[i].x1 + (segs[i].x2 - segs[i].x1) * frac;
      outY = segs[i].y1 + (segs[i].y2 - segs[i].y1) * frac;
      return;
    }
    dist -= segs[i].len;
  }
}

static void DrawShifter(SPF_UI_API* ui, void*) {
  static bool wasHidden = true;

  if (!g_overlayVisible.load() || !IsInGameplay()) {
    wasHidden = true;
    return;
  }

  RefreshTelemetry();

  Snapshot s;
  OverlaySettings cfg;
  {
    std::lock_guard<std::mutex> lk(g_mu);
    s = g_state;
    cfg = g_settings;
  }

  // Clamp position within the current viewport so the overlay never goes off-screen
  float vpX = 0.0f, vpY = 0.0f, vpW = 1920.0f, vpH = 1080.0f;
  if (ui->UI_GetMainViewportPos) ui->UI_GetMainViewportPos(&vpX, &vpY);
  if (ui->UI_GetMainViewportSize) ui->UI_GetMainViewportSize(&vpW, &vpH);

  const float clampedX = (vpW > cfg.width) ? std::clamp(vpX + cfg.posX, vpX, vpX + vpW - cfg.width) : vpX;
  const float clampedY = (vpH > cfg.height) ? std::clamp(vpY + cfg.posY, vpY, vpY + vpH - cfg.height) : vpY;

  ui->UI_SetWindowPos(clampedX, clampedY, SPF_COND_ALWAYS);
  ui->UI_SetWindowSize(cfg.width, cfg.height, SPF_COND_ALWAYS);

  float aw = 0, ah = 0;
  ui->UI_GetContentRegionAvail(&aw, &ah);
  if (aw > 0.0f && ah > 0.0f) ui->UI_Dummy(aw, ah);

  float wx = 0, wy = 0, ww = 0, wh = 0;
  ui->UI_GetWindowPos(&wx, &wy);
  ui->UI_GetWindowSize(&ww, &wh);
  if (ww < 40.0f || wh < 40.0f) return;

  SPF_DrawList_Handle dl = ui->UI_GetWindowDrawList();
  const uint32_t cBg = Color(ui, 0.09f, 0.11f, 0.14f, cfg.bgOpacity);
  const uint32_t cGate = Color(ui, 0.28f, 0.33f, 0.41f, 1.0f);
  const uint32_t cText = Color(ui, 0.62f, 0.67f, 0.73f, 1.0f);
  const uint32_t cBrightText = Color(ui, 0.88f, 0.91f, 0.95f, 1.0f);
  const uint32_t cDimText = Color(ui, 0.62f, 0.67f, 0.73f, 0.30f);
  const uint32_t cBoxBg = Color(ui, 0.14f, 0.17f, 0.22f, 0.90f);
  const uint32_t cOn = Color(ui, 1.0f, 0.69f, 0.13f, 1.0f);
  const uint32_t cDarkText = Color(ui, 0.09f, 0.11f, 0.14f, 1.0f);

  if (cfg.bgOpacity > 0.001f) {
    const float radius = std::clamp(cfg.borderRadius, 0.0f, std::min(ww, wh) * 0.5f);
    const SPF_DrawFlags roundFlags = radius > 0.0f ? SPF_DRAW_FLAG_ROUND_CORNERS_ALL : SPF_DRAW_FLAG_ROUND_CORNERS_NONE;
    ui->UI_DrawList_AddRectFilled(dl, wx, wy, wx + ww, wy + wh, cBg, radius, roundFlags);
  }

  int32_t activeGear = s.displayedGear;
  if (activeGear == 0 && s.gear != 0) activeGear = s.gear;
  if (activeGear == 0 && s.haveGearbox && s.slot > 0 && s.slot < s.gb.slot_count &&
      s.slot < SPF_TELEMETRY_HSHIFTER_MAX_SLOTS) {
    activeGear = s.gb.slot_gear[s.slot];
  }

  const LayoutDef& layout = kLayouts[std::clamp(cfg.layoutIndex, 0, (int)(sizeof(kLayouts) / sizeof(kLayouts[0])) - 1)];
  const bool isRangeLayout = (layout.mode == MODE_RANGE);

  // Uniform scale centered cleanly inside (ww, wh) so font, lines, boxes, and padding never distort or clip
  const float sc = std::min(ww / layout.baseW, wh / layout.baseH);
  const float offX = wx + (ww - layout.baseW * sc) * 0.5f;
  const float offY = wy + (wh - layout.baseH * sc) * 0.5f;
  auto X = [&](float x) { return offX + x * sc; };
  auto Y = [&](float y) { return offY + y * sc; };

  const int cols = layout.cols;
  const float colPitch = 52.0f;
  const float spanW = (cols - 1) * colPitch;
  const float startX = (layout.baseW - spanW) * 0.5f;
  auto colX = [&](int c) { return startX + c * colPitch; };

  const float yTop = isRangeLayout ? 64.0f : 42.0f;
  const float yBot = isRangeLayout ? 126.0f : 118.0f;
  const float yMid = (yTop + yBot) * 0.5f;

  const float fontSinglePx = std::max(8.0f, 14.5f * sc);
  const float fontRangePx = std::max(7.5f, 12.5f * sc);
  const float fontNPx = std::max(8.0f, 13.5f * sc);

  // Determine which columns have top and bottom legs
  bool hasTop[6] = {};
  bool hasBot[6] = {};
  if (layout.reverse.row == 0) hasTop[layout.reverse.col] = true;
  else hasBot[layout.reverse.col] = true;
  if (layout.hasCrawler) {
    if (layout.crawler.row == 0) hasTop[layout.crawler.col] = true;
    else hasBot[layout.crawler.col] = true;
  }
  for (int i = 0; i < layout.slotCount; ++i) {
    if (layout.slots[i].row == 0) hasTop[layout.slots[i].col] = true;
    else hasBot[layout.slots[i].col] = true;
  }

  // --- Draw continuous H-gate lines ---
  const float th = std::max(2.0f, 6.0f * sc);
  const float capR = th * 0.5f;
  const float nx = X(colX(layout.neutralCol));
  const float ny = Y(yMid);
  const float xLeft = X(colX(0));
  const float xRight = X(colX(cols - 1));

  ui->UI_DrawList_AddLine(dl, xLeft, ny, xRight, ny, cGate, th);
  for (int c = 0; c < cols; ++c) {
    const float cx = X(colX(c));
    const float startColY = hasTop[c] ? Y(yTop) : ny;
    const float endColY = hasBot[c] ? Y(yBot) : ny;
    if (endColY > startColY) {
      ui->UI_DrawList_AddLine(dl, cx, startColY, cx, endColY, cGate, th);
    }
    ui->UI_DrawList_AddCircleFilled(dl, cx, startColY, capR, cGate, 12);
    ui->UI_DrawList_AddCircleFilled(dl, cx, endColY, capR, cGate, 12);
  }

  // --- Resolve active slot and Range (1-to-1 with game gear) ---
  static bool lastHighRange = false;
  int activeCol = -1;
  int activeRow = -1;
  bool highRangeActive = lastHighRange;

  if (activeGear < 0) {
    activeCol = layout.reverse.col;
    activeRow = layout.reverse.row;
    if (isRangeLayout) {
      highRangeActive = (activeGear <= -2);
      lastHighRange = highRangeActive;
    }
  } else if (activeGear > 0) {
    if (!isRangeLayout) {
      const int gIdx = std::clamp(activeGear - 1, 0, layout.slotCount - 1);
      activeCol = layout.slots[gIdx].col;
      activeRow = layout.slots[gIdx].row;
    } else {
      if (layout.hasCrawler && activeGear == 1) {
        activeCol = layout.crawler.col;
        activeRow = layout.crawler.row;
        highRangeActive = false;
      } else {
        int eff = activeGear - (layout.hasCrawler ? 1 : 0);
        eff = std::clamp(eff, 1, layout.slotCount * 2);
        highRangeActive = (eff > layout.slotCount);
        const int sIdx = (eff - 1) % layout.slotCount;
        activeCol = layout.slots[sIdx].col;
        activeRow = layout.slots[sIdx].row;
      }
      lastHighRange = highRangeActive;
    }
  }

  float targetX = colX(layout.neutralCol);
  float targetY = yMid;
  if (activeCol >= 0) {
    targetX = colX(activeCol);
    targetY = (activeRow == 0) ? yTop : yBot;
  }

  // --- Gear Labels ---
  if (!isRangeLayout) {
    const bool revActive = (activeCol == layout.reverse.col && activeRow == layout.reverse.row);
    const float revLabelY = (layout.reverse.row == 0) ? 20.0f : 140.0f;
    DrawCenteredFont(ui, dl, fontSinglePx, X(colX(layout.reverse.col)), Y(revLabelY), revActive ? cOn : cText, "R");

    for (int i = 0; i < layout.slotCount; ++i) {
      const int c = layout.slots[i].col;
      const int r = layout.slots[i].row;
      const bool isActive = (activeCol == c && activeRow == r);
      char label[16];
      std::snprintf(label, sizeof(label), "%d", i + 1);
      const float ly = (r == 0) ? 20.0f : 140.0f;
      DrawCenteredFont(ui, dl, fontSinglePx, X(colX(c)), Y(ly), isActive ? cOn : cText, label);
    }
  } else {
    float maxTw = 0.0f, maxTh = 0.0f;
    char maxSample[8];
    std::snprintf(maxSample, sizeof(maxSample), "%d", layout.slotCount * 2);
    CalcScaledText(ui, fontRangePx, maxSample, &maxTw, &maxTh);

    const float boxW = std::clamp(std::max(34.0f * sc, maxTw + 14.0f * sc), 24.0f * sc, 46.0f * sc);
    const float boxH = std::clamp(2.0f * (maxTh + 7.0f * sc), 24.0f * sc, 44.0f * sc);
    const float topBoxY = 29.0f;
    const float botBoxY = 161.0f;

    // Reverse slot (R2 over R1)
    {
      const bool revActive = (activeCol == layout.reverse.col && activeRow == layout.reverse.row);
      const float ly = (layout.reverse.row == 0) ? topBoxY : botBoxY;
      DrawRangeBox(ui, dl, X(colX(layout.reverse.col)), Y(ly), boxW, boxH, fontRangePx, sc,
                   "R2", "R1", highRangeActive, revActive,
                   cBoxBg, cGate, cBrightText, cDimText, cOn, cDarkText);
    }

    // Crawler slot (C) if present
    if (layout.hasCrawler) {
      const bool cActive = (activeCol == layout.crawler.col && activeRow == layout.crawler.row);
      const float ly = (layout.crawler.row == 0) ? topBoxY : botBoxY;
      DrawSingleBox(ui, dl, X(colX(layout.crawler.col)), Y(ly), boxW, maxTh + 10.0f * sc, fontRangePx, sc,
                    "C", cActive, cBoxBg, cGate, cBrightText, cOn, cDarkText);
    }

    // Forward Range slots (1-to-1 with game gear numbers)
    for (int i = 0; i < layout.slotCount; ++i) {
      const int c = layout.slots[i].col;
      const int r = layout.slots[i].row;
      const bool isActive = (activeCol == c && activeRow == r);
      const float ly = (r == 0) ? topBoxY : botBoxY;
      char lowLbl[8], highLbl[8];
      std::snprintf(lowLbl, sizeof(lowLbl), "%d", i + 1);
      std::snprintf(highLbl, sizeof(highLbl), "%d", i + 1 + layout.slotCount);
      DrawRangeBox(ui, dl, X(colX(c)), Y(ly), boxW, boxH, fontRangePx, sc,
                   highLbl, lowLbl, highRangeActive, isActive,
                   cBoxBg, cGate, cBrightText, cDimText, cOn, cDarkText);
    }
  }

  // Neutral circle background matching gate line color
  const float knobR = (isRangeLayout ? 10.0f : 11.0f) * sc;
  ui->UI_DrawList_AddCircleFilled(dl, nx, ny, knobR, cGate, 24);
  DrawCenteredFont(ui, dl, fontNPx, nx, ny, (activeGear == 0) ? cOn : cBrightText, "N");

  // --- Smooth EaseOutCubic animation strictly along the H-gate ---
  static float kx = 0.0f, ky = 0.0f;
  static float animStartX = 0.0f, animStartY = 0.0f;
  static float animDestX = 0.0f, animDestY = 0.0f;
  static float animT = 1.0f;
  static float animDuration = 0.15f;
  static Segment segs[3] = {};
  static int segCount = 0;
  static float totalLen = 0.0f;
  static int lastLayoutIdx = -1;
  static bool init = false;

  if (wasHidden || !init || lastLayoutIdx != cfg.layoutIndex) {
    kx = animStartX = animDestX = targetX;
    ky = animStartY = animDestY = targetY;
    animT = 1.0f;
    segCount = 0;
    totalLen = 0.0f;
    lastLayoutIdx = cfg.layoutIndex;
    init = true;
    wasHidden = false;
  } else if (std::fabs(targetX - animDestX) > 0.05f || std::fabs(targetY - animDestY) > 0.05f) {
    animStartX = kx;
    animStartY = ky;
    animDestX = targetX;
    animDestY = targetY;
    segCount = BuildGateSegments(animStartX, animStartY, animDestX, animDestY, yMid, segs, totalLen);
    if (totalLen > 0.05f && segCount > 0) {
      animT = 0.0f;
      animDuration = 0.09f + 0.10f * std::clamp(totalLen / 120.0f, 0.0f, 1.7f);
    } else {
      kx = animDestX;
      ky = animDestY;
      animT = 1.0f;
    }
  }

  if (animT < 1.0f && segCount > 0) {
    float dt = ui->UI_GetDeltaTime ? ui->UI_GetDeltaTime() : (1.0f / 60.0f);
    if (dt <= 0.0f || dt > 0.05f) dt = 1.0f / 60.0f;
    animT = std::min(1.0f, animT + dt / animDuration);
    const float inv = 1.0f - animT;
    const float ease = 1.0f - inv * inv * inv;  // EaseOutCubic
    SamplePath(segs, segCount, ease * totalLen, kx, ky);
    if (animT >= 1.0f) {
      kx = animDestX;
      ky = animDestY;
    }
  }

  const float skx = X(kx);
  const float sky = Y(ky);
  ui->UI_DrawList_AddCircleFilled(dl, skx, sky, knobR, cOn, 24);
  if (activeGear == 0 && std::hypot(skx - nx, sky - ny) < 8.0f * sc) {
    DrawCenteredFont(ui, dl, fontNPx, skx, sky, cDarkText, "N");
  }

  if (kShowDebugText) {
    char dbg[64];
    std::snprintf(dbg, sizeof(dbg), "slot %u | gear %d", s.slot, activeGear);
    ui->UI_DrawList_AddText(dl, X(8.0f), Y(layout.baseH - 16.0f), cText, dbg);
  }
}

// ---------------------------------------------------------------------------------------------
// Lifecycle
// ---------------------------------------------------------------------------------------------
static void OnLoad(const SPF_Load_API* load_api) {
  g_loadAPI = load_api;
  if (g_loadAPI) {
    if (g_loadAPI->logger) g_log = g_loadAPI->logger->Log_GetContext(PLUGIN_NAME);
    g_cfgApi = g_loadAPI->config;
    if (g_cfgApi) {
      g_cfg = g_cfgApi->Cfg_GetContext(PLUGIN_NAME);
      if (g_cfg) {
        g_cfgApi->Cfg_SetBool(g_cfg, "ui.windows.Shifter.is_interactive", false);
        g_cfgApi->Cfg_SetBool(g_cfg, "ui.windows.Shifter.is_visible", true);
        g_cfgApi->Cfg_SetBool(g_cfg, "settings.actions.reset_defaults", false);
        LoadSettings();
      }
    }
    Log(SPF_LOG_INFO, "SimpleHShifterOverlay loaded.");
  }
}

static void OnActivated(const SPF_Core_API* core_api) {
  g_coreAPI = core_api;
  if (!g_cfg && g_coreAPI && g_coreAPI->config) {
    g_cfgApi = g_coreAPI->config;
    g_cfg = g_cfgApi->Cfg_GetContext(PLUGIN_NAME);
  }
  LoadSettings();

  if (g_coreAPI && g_coreAPI->keybinds) {
    g_keybinds = g_coreAPI->keybinds->Kbind_GetContext(PLUGIN_NAME);
    if (g_keybinds) {
      if (g_coreAPI->keybinds->Kbind_RegisterState) {
        g_coreAPI->keybinds->Kbind_RegisterState(g_keybinds, "Overlay.toggle", OnToggleOverlayState, nullptr);
        if (g_coreAPI->keybinds->Kbind_IsActionActive) {
          g_overlayVisible.store(!g_coreAPI->keybinds->Kbind_IsActionActive(g_keybinds, "Overlay.toggle"));
        }
      } else if (g_coreAPI->keybinds->Kbind_Register) {
        g_coreAPI->keybinds->Kbind_Register(g_keybinds, "Overlay.toggle", OnToggleOverlayLegacy);
      }
    }
  }

  if (g_coreAPI && g_coreAPI->telemetry) {
    g_tel = g_coreAPI->telemetry->Tel_GetContext(PLUGIN_NAME);
    if (g_tel) {
      g_coreAPI->telemetry->Tel_RegisterForTruckData(g_tel, OnTruckData, nullptr);
      g_coreAPI->telemetry->Tel_RegisterForTruckConstants(g_tel, OnTruckConstants, nullptr);
      g_coreAPI->telemetry->Tel_RegisterForGearboxConstants(g_tel, OnGearboxConstants, nullptr);

      if (g_coreAPI->telemetry->Tel_GetTimestamps && g_coreAPI->telemetry->Tel_GetTruckConstants) {
        SPF_Timestamps ts{};
        g_coreAPI->telemetry->Tel_GetTimestamps(g_tel, &ts, sizeof(ts));
        SPF_TruckConstants tc{};
        g_coreAPI->telemetry->Tel_GetTruckConstants(g_tel, &tc, sizeof(tc));
        if (ts.simulation > 0 && tc.forward_gear_count > 0) {
          std::lock_guard<std::mutex> lk(g_mu);
          g_state.forwardGears = tc.forward_gear_count;
          g_state.haveTruck = true;
          g_worldReady.store(true);
        }
      }
    } else {
      Log(SPF_LOG_ERROR, "Failed to create telemetry context for SimpleHShifterOverlay.");
    }
  } else {
    Log(SPF_LOG_ERROR, "Telemetry API is not available in OnActivated.");
  }

  Log(SPF_LOG_INFO, "SimpleHShifterOverlay activated.");
}

static void OnGameWorldReady() {
  g_worldReady.store(true);
  std::lock_guard<std::mutex> lk(g_mu);
  g_state.haveTruck = false;
  g_state.haveGearbox = false;
}

static void OnWorldUnloaded() {
  g_worldReady.store(false);
  std::lock_guard<std::mutex> lk(g_mu);
  g_state = Snapshot{};
}

static void OnSettingChanged(SPF_Config_Handle* config_handle, const char*) {
  static bool s_updating = false;
  if (s_updating) return;
  s_updating = true;

  if (config_handle) g_cfg = config_handle;
  if (g_cfgApi && g_cfg) {
    if (g_cfgApi->Cfg_GetBool(g_cfg, "settings.actions.reset_defaults", false)) {
      g_cfgApi->Cfg_SetBool(g_cfg, "settings.actions.reset_defaults", false);
      ResetToDefaults();
    } else {
      OverlaySettings prev;
      {
        std::lock_guard<std::mutex> lk(g_mu);
        prev = g_settings;
      }

      LoadSettings();

      OverlaySettings cur;
      {
        std::lock_guard<std::mutex> lk(g_mu);
        cur = g_settings;
      }

      // Auto-adjust Width/Height when switching layouts while keeping user's scale ratio
      if (cur.layoutIndex != prev.layoutIndex) {
        const LayoutDef& oldL = kLayouts[prev.layoutIndex];
        const LayoutDef& newL = kLayouts[cur.layoutIndex];
        const float curScale = std::clamp(std::min(prev.width / oldL.baseW, prev.height / oldL.baseH), 0.5f, 2.5f);
        cur.width = std::clamp(std::round(newL.baseW * curScale), 100.0f, 600.0f);
        cur.height = std::clamp(std::round(newL.baseH * curScale), 80.0f, 500.0f);
        {
          std::lock_guard<std::mutex> lk(g_mu);
          g_settings.width = cur.width;
          g_settings.height = cur.height;
        }
        g_cfgApi->Cfg_SetFloat(g_cfg, "settings.size.width", cur.width);
        g_cfgApi->Cfg_SetFloat(g_cfg, "settings.size.height", cur.height);
        g_cfgApi->Cfg_Save(g_cfg);
      }
    }
  }

  s_updating = false;
}

static void OnRegisterUI(SPF_UI_API* ui_api) {
  if (!ui_api) return;
  const SPF_WindowFlags flags = (SPF_WindowFlags)(
      SPF_WINDOW_FLAG_NO_TITLE_BAR |
      SPF_WINDOW_FLAG_NO_SCROLLBAR |
      SPF_WINDOW_FLAG_NO_SCROLL_WITH_MOUSE |
      SPF_WINDOW_FLAG_NO_COLLAPSE |
      SPF_WINDOW_FLAG_NO_BACKGROUND |
      SPF_WINDOW_FLAG_NO_RESIZE |
      SPF_WINDOW_FLAG_NO_MOVE |
      SPF_WINDOW_FLAG_NO_SAVED_SETTINGS |
      SPF_WINDOW_FLAG_NO_MOUSE_INPUTS |
      SPF_WINDOW_FLAG_NO_FOCUS_ON_APPEARING |
      SPF_WINDOW_FLAG_NO_NAV_INPUTS |
      SPF_WINDOW_FLAG_NO_NAV_FOCUS);
  ui_api->UI_RegisterDrawCallbackWithFlags(PLUGIN_NAME, "Shifter", DrawShifter, nullptr, flags);
}

static void OnUnload() {
  Log(SPF_LOG_INFO, "SimpleHShifterOverlay unloaded.");
  g_worldReady.store(false);
  g_tel = nullptr;
  g_keybinds = nullptr;
  g_cfg = nullptr;
  g_cfgApi = nullptr;
  g_coreAPI = nullptr;
  g_loadAPI = nullptr;
  g_log = nullptr;
}

}  // namespace SimpleHShifter

// ---------------------------------------------------------------------------------------------
// Required Exports
// ---------------------------------------------------------------------------------------------
extern "C" {

SPF_PLUGIN_EXPORT bool SPF_GetManifestAPI(SPF_Manifest_API* out_api) {
  if (!out_api) return false;
  out_api->BuildManifest = SimpleHShifter::BuildManifest;
  return true;
}

SPF_PLUGIN_EXPORT bool SPF_GetPlugin(SPF_Plugin_Exports* exports) {
  if (!exports) return false;
  exports->OnLoad = SimpleHShifter::OnLoad;
  exports->OnActivated = SimpleHShifter::OnActivated;
  exports->OnUnload = SimpleHShifter::OnUnload;
  exports->OnRegisterUI = SimpleHShifter::OnRegisterUI;
  exports->OnSettingChanged = SimpleHShifter::OnSettingChanged;
  exports->OnGameWorldReady = SimpleHShifter::OnGameWorldReady;
  exports->OnWorldUnloaded = SimpleHShifter::OnWorldUnloaded;
  return true;
}

}  // extern "C"