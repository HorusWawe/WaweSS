# WaweSS 5

Universal graphics processing research project for Windows, initially targeting AMD Radeon RX 580.

> Current status: Phase 1 — Vulkan Core bootstrap. This is an engineering prototype, not a finished FPS booster.

## Goals
- Vulkan-based GPU compute backend.
- Frame-time and device telemetry.
- Spatial upscaling and frame-generation research.
- Desktop capture for post-processing.
- Game-specific integrations where pre-present frame access is available.

## Important distinction
Desktop capture processes an already-rendered image. It can enhance the output, but cannot reduce the game's rendering workload. Real render-time gains require integration before presentation (for example, an engine/mod/plugin integration). Generated FPS is reported separately from native FPS.

## Requirements
- Windows 10/11 x64
- Visual Studio 2022 C++ workload
- CMake 3.24+
- Vulkan SDK 1.3+
- GPU with Vulkan support

## Build
```powershell
cmake -S . -B build -A x64
cmake --build build --config Release
.\build\Release\WaweSS.exe
```

If CMake cannot find Vulkan, install the LunarG Vulkan SDK and reopen the terminal.

## Current milestone
The first executable enumerates Vulkan physical devices, selects a compute-capable GPU and prints device/queue information. Next: create a real compute pipeline, dispatch a test shader and measure GPU execution time.

See [docs/ROADMAP.md](docs/ROADMAP.md).
