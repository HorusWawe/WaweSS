# WaweSS 5 Roadmap

## Phase 1 — Vulkan Core
- [x] CMake/C++20 project skeleton
- [x] Vulkan instance creation
- [x] Physical-device enumeration and compute-queue selection
- [ ] Storage buffer + compute pipeline
- [ ] SPIR-V compilation and dispatch
- [ ] GPU timestamp benchmark

## Phase 2 — Capture
- [ ] Windows Graphics Capture
- [ ] Desktop Duplication fallback
- [ ] Vulkan image upload and presentation preview

## Phase 3 — Upscaling
- [ ] Spatial baseline (bilinear/bicubic)
- [ ] Sharpening and edge-aware reconstruction
- [ ] Quality/performance presets
- [ ] Temporal inputs when integration provides motion vectors

## Phase 4 — Performance
- [ ] Native FPS and frametime telemetry
- [ ] Percentile frametime and stutter detection
- [ ] CPU/GPU timing separation
- [ ] Latency measurements

## Phase 5 — Frame Generation
- [ ] Frame interpolation prototype
- [ ] Motion estimation
- [ ] Artifact metrics and scene-cut detection
- [ ] Adaptive x2/x3/x4 experiments
- [ ] Separate native and generated FPS counters

## Phase 6 — Integrations
- [ ] Minecraft renderer bridge (first deep integration)
- [ ] Evaluate supported game APIs and injection/integration paths
- [ ] Overlay and per-application profiles

## Engineering constraints
- Desktop capture is post-processing and does not lower a game's render cost.
- True render-time savings require access before presentation.
- Generated frames do not advance game simulation or input sampling.
- Never combine native FPS and generated FPS into one misleading metric.
- Measure frame pacing and latency, not only average FPS.
