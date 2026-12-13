# rendering (`vob::aoegl`)

OpenGL 4.6 forward+ renderer: light clustering, CSM sun shadows + spot shadows, depth pre-pass, opaque g-buffer (normal/surface/geometric-normal/depth), SSAO, SSR, opaque composition, translucent, skybox, anti-aliasing, present, debug geometry, ImGui.

- `GraphicTypes.h` — GL type aliases (`GraphicId`=GLuint, etc), `k_invalidId`.
- `GpuInfo.h` — GPU capabilities queried once at startup (max anisotropy, parallel shader compile).
- `resources/` — `GpuResource<>` RAII wrappers owning one GL name each (`GpuBuffer`, `GpuTexture`, `GpuFramebuffer`, `GpuVertexArray`, `GpuProgram`, `GpuQuery`); deletion is deferred through `GpuDeleteQueue`, drained once per frame. Composites: `GpuMesh`, `GpuMaterial`, `GpuShader` (shared via `shared_ptr`), `GpuRenderTarget`, `GpuRenderScenePrograms`, `GpuRenderSceneResources`.
- `GpuState.h` — tracked GL state wrapper (avoids redundant `glEnable`/`glBindFramebuffer`/etc calls), templated on expected-change likelihood.
- `Model.h`, `ShadedMesh.h`, `StaticModelTemplate.h` — in-memory model/mesh representations (shared mesh + material + shading pass), template = mesh+material+lights bundle for spawning instances.
- `data/` — `ImageData`/`ImageLoader` (image → pixels), `ModelData`/`ModelLoader` (assimp-backed static/rigged mesh+bone loading), `ShaderSource`/`ShaderSourceLoader` (expands `#include` at load).
- Shaders, textures and materials are data (`ShaderDefinition`, `TextureDefinition`, `MaterialDefinition`), referencing their sources and images as `SoftPtr`s. Every program is compiled with the engine's `CoreShaderSources`.
- `components/` — `CameraComponent`, `LightComponent`, `StaticModelComponent`/`RiggedModelComponent`, `InstancedModelsComponent`, `ModelTransformComponent` (per-entity model UBO).
- `contexts/` — `CameraDirectorContext`/`DebugCameraDirectorContext` (active/debug camera), `RenderSceneContext` (config ref, applied config + window size, programs, resources), `GpuDeleteQueueContext`, `DebugMeshContext` (line/tri debug draw builder: addLine/addObb/addSphere/etc), `DebugProgramContext` (shader recompile from source paths).
- `systems/` — `ApplyRenderSceneConfigSystem` (updates GPU resources to config), `RenderSceneSystem` (main draw), `DebugCameraDirectorSystem`, `DebugRenderLightsSystem`, `ReleaseUnusedGpuResourcesSystem` (drains `GpuDeleteQueue`), `PrepareImGuiFrameSystem`/`RenderImGuiFrameSystem`, `SwapBuffersSystem`.
- `RenderSceneConfig.h`, `RenderSceneConfigUtils.h`, `RenderSceneResourcesUtils.h/.cpp` — render config, and config → GPU resources.
- `*CreateInfo.h` (buffer, texture, vertex array, mesh, program) — everything needed to create a GL object except its bulk data, built on the CPU by `make…CreateInfo`.
- `BufferUtils`, `TextureUtils`, `VertexArrayUtils`, `ModelUtils`, `ProgramUtils` — the `make…CreateInfo` functions, and the GL creation steps (`create…`) shared by immediate creation and the command executor.
- `commands/` — `GlCommand` (create buffer/texture/vertex array/program, await a program link, release results), run on the main thread in strict order within a budget by `ExecuteGlCommandsSystem` (budget from `KestenGlCommandExecutionBudgetSystem`). A command input can reference an earlier command by `GlCommandId`. Contexts: `GlCommandPostingContext` (inbox + next id), `GlCommandExecutionStateContext` (queue, current step, results window resolving inputs), `GlCommandResultsContext` (this update's `GlCommandResult`s, in id order). Exchange parts: `GlCommandImporter`, `GlCommandResultExporter`.
- `CameraUtils.h` — camera property extraction, view-frustum plane culling.
- `Color.h` — `Rgb`/`Rgba` + named color constants.
- `ImGuiUtils.h/.cpp` — ImGui init/teardown for GLFW+GL.
- `shaders/` — GLSL sources for the pipeline above + `bindings.glsl`/`defines.h` (shared UBO/SSBO/texture binding indices, capacity constants).
