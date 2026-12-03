# Architecture

- **Core** owns lifecycle and scheduling.
- **Vulkan** owns instance/device/queues/resources/compute pipelines.
- **Capture** acquires already-presented desktop/window frames.
- **Integration** exposes pre-present frames and optional motion/depth data.
- **Upscaler** reconstructs a target-resolution image.
- **FrameGen** interpolates between source frames.
- **Neural** will host optional learned reconstruction models.
- **Performance** records native FPS, generated FPS, frametime and latency.
- **ControlCenter** will configure profiles and display telemetry.

Data paths:
1. Universal post-process: Capture -> Vulkan -> Upscaler/Enhancement -> Output.
2. Integrated game path: Game Integration -> Vulkan -> Upscaler -> FrameGen -> Present.

The second path is required for genuine in-game render-resolution reduction.
