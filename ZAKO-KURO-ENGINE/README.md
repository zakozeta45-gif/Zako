# ZAKO KURO ENGINE — Android ARM64

Independent C++17 + Dear ImGui + restricted Lua shared-library starter.

- Output: `libzako_kuro_engine.so` (`arm64-v8a`)
- Renderer: OpenGL ES 3; host must own the EGL context.
- Script runtime: Lua 5.4 with base/math/string/table only; 4 MiB allocator cap.
- UI: Dashboard, Lua Console information, Diagnostics and Console Log.
- No login service is included.

This is a native shared library, not an APK and not a standalone app. A compatible Android host must load it, create a current GLES3/EGL context, call the exported API, forward touch events, and manage lifecycle. The original `libKuro.so` is not included, modified, patched, or linked. No license/authentication bypass or process/game memory modification is implemented.

## Automatic build
The repository workflow builds on pushes to branch `zako-kuro-engine` and publishes the ARM64 .so as a GitHub Release asset. A build artifact is also attached to the Actions run.

## Exported API
See `include/zke_api.h`. GL lifecycle/render/input calls must be made on the host GL thread with the EGL context current. Lua execution is serialized with the runtime mutex; execute trusted scripts only.

## Example Lua
```lua
print("ZAKO KURO ENGINE ready")
local total = 0
for i = 1, 5 do total = total + i end
print("sum:", total)
```

The 4 MiB allocator cap is not a complete hostile-code sandbox; this starter has no instruction/time quota. Runtime integration and device testing remain required.


CI branch setup: automated workflow enabled on `zako-kuro-engine`.

Build pipeline updated: Android SDK setup uses supported platform-tools package only.

CI setup simplified to use runner CMake/Ninja and install only the pinned NDK.
