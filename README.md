# Simple H-Shifter Overlay

A simple plugin built on **SPF Framework** to display H-shifter transmission patterns on screen in **Euro Truck Simulator 2 (ETS2)**.

![Version](https://img.shields.io/badge/version-1.1-blue)
![ETS2](https://img.shields.io/badge/ETS2-1.62%20%7C%20Windows%20x64-orange)
![SPF](https://img.shields.io/badge/SPF%20Framework-1.2.8%2B-green)
![License](https://img.shields.io/badge/license-MIT-lightgrey)

## Table of Contents

- [About](#about)
- [Preview](#preview)
- [Features](#features)
- [Requirements](#requirements)
- [Installation](#installation)
- [Usage & Configuration](#usage--configuration)
- [Supported Layouts](#supported-layouts)
- [How It Works](#how-it-works)
- [Notes & Troubleshooting](#notes--troubleshooting)
- [Security & Transparency](#security--transparency)
- [Building from Source](#building-from-source)
- [License & Credits](#license--credits)

## About

**Simple H-Shifter Overlay** reads telemetry data from ETS2 to animate gear shifts along an on-screen H-shifter pattern. While it is strictly a visual overlay (not a control tool), it adds a POV / cabin vlog-style driving vibe to your gameplay.

Layouts range from 5-speed up to 16-speed, including Crawler (`C`), `R1`, and `R2`. Although it does not auto-detect your active transmission, you can easily choose the matching layout in the settings.

Based on how it works, it should support **Simple Automatic**, **Real Automatic**, **Sequential**, and **H-Shifter** transmission modes. So far it has been tested with **keyboard + mouse**—gamepad and steering wheel users are welcome to try it and share feedback.

Hopefully this plugin makes your driving experience more enjoyable. Updates will be released if bugs, crashes, ETS2 update incompatibilities, or new layout requests come up.

## Preview

![Overlay Preview](screenshots/preview-1.png)

![Settings Preview](screenshots/preview-2.png)

## Features

- **Variety of layouts:** Covers single-gate patterns (`5S`, `6S`, `7S`) and Range patterns (`8S`, `9S` with Crawler, `12S`, `16S`).
- **Instant response:** The indicator moves immediately as soon as you shift gears.
- **Smooth gate animation:** Uses `EaseOutCubic` motion strictly along the H-shifter rails.
- **Proportional overlay:** Keeps proportions, font size, line thickness, and padding clean when resized, repositioned, or switching layouts.
- **Driving-only visibility:** Automatically hides while you are in menus, the map, dealers, job market, or pause screens.
- **Non-interactive:** Does not capture mouse clicks or create a double cursor while the overlay is displayed.
- **Lightweight:** Keeps FPS stable with no extra dependencies required besides **SPF Framework**.

## Requirements

Based on testing, the requirements are straightforward:

- **OS:** Windows 64-bit
- **Game:** Euro Truck Simulator 2 *(tested on **1.62**)*
- **Framework:** [SPF Framework](https://github.com/TrackAndTruckDevs/SPF-Framework) **v1.2.8** or newer

Other game versions, ATS, or other input setups are untested—feel free to try them.

## Installation

### For Players

1. Download the latest release (`SimpleHShifterOverlay-v1.1.zip`) from the **[Releases](https://github.com/iskandeni/SimpleHShifterOverlay/releases)** page.
   *(Do **not** download from **Code → Download ZIP** — that contains source code only.)*
2. Extract the `SimpleHShifterOverlay` folder into your ETS2 SPF plugins directory:
   ```text
   <ETS2 Folder>\bin\win_x64\plugins\spfPlugins\
   ```
3. Verify the final file location:
   ```text
   <ETS2 Folder>\bin\win_x64\plugins\spfPlugins\SimpleHShifterOverlay\SimpleHShifterOverlay.dll
   ```
4. Launch ETS2, drive into the game world, and verify the plugin is enabled in the SPF Framework menu (**`Delete`** key).

### Updating

Overwrite `SimpleHShifterOverlay.dll` in the same folder with the latest version from the **[Releases](https://github.com/iskandeni/SimpleHShifterOverlay/releases)** page.

### Uninstall

Delete the `SimpleHShifterOverlay\` folder from `spfPlugins\` inside your ETS2 directory.

## Usage & Configuration

Press **`Delete`** while driving to open the **SPF Framework** menu, then select **`SimpleHShifterOverlay`**.

### Settings Tab

> **Tip:** Hold **`Ctrl + Click`** on any slider to type an exact value using your keyboard.

| Setting | Default | Range | Description |
| :--- | :---: | :---: | :--- |
| **Horizontal Position (X)** | `40 px` | `0 – 3840 px` | Distance from the left edge of the screen (automatically clamped inside your viewport). |
| **Vertical Position (Y)** | `400 px` | `0 – 2160 px` | Distance from the top edge of the screen (automatically clamped inside your viewport). |
| **Width** | `220 px` | `100 – 600 px` | Overlay width in pixels (auto-adjusted when switching layouts). |
| **Height** | `160 px` | `80 – 500 px` | Overlay height in pixels (auto-adjusted when switching layouts). |
| **Shifter Layout** | `6S \| MB G60-6 / G85-6` | 15 presets | Selects the H-shifter gear pattern. Match this with your vehicle's transmission. |
| **Background Opacity** | `0.80` | `0.00 – 1.00` | Background transparency (`0.00` = transparent, `1.00` = opaque). |
| **Border Radius** | `12 px` | `0 – 40 px` | Corner rounding of the overlay background in pixels. |
| **Default** | Unchecked | Checkbox | Resets all settings above back to their default values. |

### Keybinds Tab

| Action | Default Keybind | Description |
| :--- | :---: | :--- |
| **Toggle Overlay** | `Ctrl + H` | Show or hide the H-shifter overlay during gameplay. Fully rebindable. |

## Supported Layouts

> **Note:** Ignore the transmission brand/model name—any layout still works as long as the gear pattern matches what you use in-game. If your preferred layout is missing, feel free to request it in **[Issues](https://github.com/iskandeni/SimpleHShifterOverlay/issues)**, or download the source code, edit, and build it yourself.

### Single-Gate Layouts (5S / 6S / 7S)

Fixed gear labels with direct 1-to-1 slot mapping.

| Label | Pattern (Top / Bottom) |
| :--- | :--- |
| `6S \| MB G60-6 / G85-6 / GO 210-6` *(Default)* | `1-3-5 / R-2-4-6` |
| `6S \| ZF 6S-850 / QJS6 / FS-6306` | `R-1-3-5 / 2-4-6` |
| `6S \| M036S6 / MYY6S / RE61` | `1-3-5 / 2-4-6-R` |
| `6S \| Hino MX06 / LJ06S / ZF S6-85` | `R-2-4-6 / 1-3-5` |
| `5S \| M035S5 / MYY5T / RE50` | `1-3-5 / 2-4-R` |
| `5S \| MB G3-50 / G3-60` | `1-3-5 / R-2-4` |
| `5S \| ZF S5-36 / S5-42` | `R-1-3-5 / 2-4` |
| `5S \| Dog-Leg 5-Speed` | `R-2-4 / 1-3-5` |
| `7S \| Hino MX07` | `R-2-4-6 / 1-3-5-7` |
| `7S \| Inline R-Top` | `R-1-3-5-7 / 2-4-6` |
| `7S \| Inline R-Bottom` | `1-3-5-7 / R-2-4-6` |

### Range Layouts (8S / 9S / 12S / 16S)

Stacked rounded gear boxes (`High` on top, `Low` on bottom). The active range stays at 100% brightness, the inactive range dims to 30%, and the currently engaged gear is inverted in solid orange—synced 1-to-1 with game gear numbers and without a separate `H/L` indicator.

| Label | Pattern |
| :--- | :--- |
| `8S \| Fast 8JS` | `R1-R2 / 1-4 / 5-8` |
| `9S \| Hino M009 / ZF 9S` | `R1-R2, C, 1-8` |
| `12S \| Range 12-Speed` | `R1-R2 / 1-6 / 7-12` |
| `16S \| Range 16-Speed` | `R1-R2 / 1-8 / 9-16` |

## How It Works

1. **Data Detection:** Reads live state through SPF Framework's `SPF_Telemetry_API` (`displayed_gear`, `gear`, `hshifter_slot`, `game_state.paused`, `timestamps.simulation`, `forward_gear_count`, and gearbox constants), `SPF_GameWorld_API` (`GW_IsGamePaused`), and `SPF_Vehicle_API` (`Veh_GetPlayerVehicle`, `Veh_AreAllOffsetsFound`).
2. **Gear & Layout Processing:** Prioritizes `displayed_gear` (falling back to `gear`, then `slot_gear[slot]` if holding the clutch on a physical H-shifter) and maps it to the chosen layout definition. When the target slot changes, a segmented gate path is computed and sampled using `EaseOutCubic` interpolation.
3. **Rendering Output:** Draws the background, continuous gate lines, neutral circle marker, boxes, labels, and moving indicator through `SPF_UI_API`'s ImGui DrawList with uniform scaling and proportional bold fonts (`UI_DrawList_AddTextWithFont`). When hidden or in a menu, the draw callback returns immediately.
4. **What This Plugin Does NOT Do:** It does **not** alter driving controls, send virtual inputs, hook or patch game functions, modify game/save files, or connect to the internet.

## Notes & Troubleshooting

- **Always match `Shifter Layout` to your transmission:** For single-gate layouts (`5S`/`6S`/`7S`), gears higher than the selected layout are clamped to the highest slot (e.g., gears `7–12` stay on `6` when using a `6S` layout). If your transmission uses a **Crawler (`C`)** gear, select **`9S`**—the SCS Telemetry SDK reports Crawler as forward gear `1` and does not expose the `crawls` count to plugins, so non-Crawler layouts will appear shifted by one gear.
- **Upgrading from an older `HShifterOverlay` build:** Delete the old `spfPlugins\HShifterOverlay\` folder so two overlays do not render at the same time.
- **Overlay is hidden when pressing `Esc` + `Delete`:** Because the overlay automatically hides whenever the game is paused, press **`Delete` directly while driving** (without opening the `Esc` menu) if you want to preview position or size changes live.
- **Not captured by ETS2 `F10` screenshots:** ETS2's built-in `F10` screenshot captures the game frame *before* SPF Framework renders ImGui overlays. Use **`Win + PrtScn`**, **`Win + Shift + S`**, your GPU overlay (NVIDIA/AMD), or **OBS** to capture screenshots that include the overlay.
- **Shortcut not responding:** Make sure `Ctrl + H` is not blocked by another plugin or background app. You can rebind **Toggle Overlay** to any single key in the SPF **Keybinds** tab.

## Security & Transparency

- **Open Source:** The complete source code (`MyPlugin.cpp`, `CMakeLists.txt`, and build configuration) is publicly available in this repository—you are welcome to inspect it or compile the DLL yourself.
- **VirusTotal Verification:** Prebuilt release archives include VirusTotal scan links and SHA-256 hashes on the **[Releases](https://github.com/iskandeni/SimpleHShifterOverlay/releases)** page.
- **Zero External Activity:** The plugin makes no network requests, downloads no extra files, accesses no personal data, and never modifies ETS2 executables or save files.
- **Windows SmartScreen / Browser Warnings:** Because prebuilt DLLs are distributed without a paid code-signing certificate, browsers or Windows SmartScreen may display an *"Unknown Publisher"* or *"not commonly downloaded"* warning. This is normal for unsigned indie plugins and does not indicate malware.
- **Official Downloads Only:** Always download compiled releases exclusively from this repository's official **[Releases](https://github.com/iskandeni/SimpleHShifterOverlay/releases)** page.

## Building from Source

### Build Requirements

- Windows 64-bit
- **Build Tools for Visual Studio** (with **C++ CMake tools for Windows** installed)
- CMake 3.21+ and Ninja (bundled with Visual Studio CMake tools)

### Build Steps (Windows MSVC + Ninja)

1. Clone this repository:
   ```bat
   git clone https://github.com/iskandeni/SimpleHShifterOverlay.git
   cd SimpleHShifterOverlay
   ```
2. Open a **Visual Studio Developer Command Prompt (x64)** (or run `VsDevCmd.bat -arch=x64`).
3. Configure and build in **Release** mode:
   ```bat
   cmake -S . -B build -G Ninja -DCMAKE_BUILD_TYPE=Release
   cmake --build build
   ```
4. The compiled DLL will be generated at:
   ```text
   build\plugins\SimpleHShifterOverlay\SimpleHShifterOverlay.dll
   ```

*(Static MSVC runtime `/MT` is enabled by default in `CMakeLists.txt`. Preset configurations for Visual Studio, Ninja, and MinGW cross-compilation are also available in `CMakePresets.json`, which requires CMake 4.4+ when using `--preset`.)*

## License & Credits

- **Plugin License:** Released under the **[MIT License](LICENSE)** — Copyright (c) 2026 Deni Iskandar.
- **SPF Framework Headers & Build Template:** The headers in `SPF_API/` and build template files (`CMakeLists.txt`, `CMakePresets.json`, `version.rc.in`, `cmake/toolchain-mingw.cmake`) are provided by **[SPF Framework (TrackAndTruckDevs)](https://github.com/TrackAndTruckDevs/SPF-Framework)** under the **Apache License 2.0** (see **[SPF_API/LICENSE](SPF_API/LICENSE)**).
- **Bug Reports & Feedback:** Please open an issue on the **[Issues](https://github.com/iskandeni/SimpleHShifterOverlay/issues)** tab.

---

*Note: This README was originally written in Indonesian and translated/adapted into English with AI assistance. If anything is unclear, feel free to open an issue.*
