# ZAKO KURO ENGINE — Android Surface build

ARM64 Android shared library built with Android NDK r27c, API 23, Dear ImGui 1.93.1 and Lua 5.4.9.

## What was adapted from the libTool analysis
Static inspection of the supplied stripped `libTool.so` showed references to Android `SurfaceView` / `GLSurfaceView`, EGL/OpenGL ES 3, ImGui, touch dispatch and a floating toggler. Those observations informed a clean-room Surface/EGL integration design. No proprietary implementation was copied, and no game hooks, memory editing, license bypass or game manipulation are included.

## New native surface API
- `zke_attach_surface(JNIEnv*, jobject)`: create an EGL ES3 context and EGL window surface from an Android `Surface`. Call on the dedicated GL thread after the Java Surface is valid.
- `zke_render_surface(float)`: render one ImGui frame and swap buffers. Call repeatedly on that same GL thread.
- `zke_surface_touch(x,y,action,pointerId)`: forward touch input. Call on the GL thread (queue UI-thread events to it).
- `zke_detach_surface()`: shut down ImGui/EGL and release the native window. Call on the GL thread before the Surface is destroyed.

Legacy host-managed GL functions remain available. Lua is restricted and capped; execute only trusted scripts.

## Important Android host requirements
This file is a native library, not an APK and not an Android overlay service. A host app must still:
1. Request the user's explicit `SYSTEM_ALERT_WINDOW` permission where needed.
2. Create and manage a `WindowManager` overlay window and its `SurfaceView`.
3. Provide a valid `Surface` to `zke_attach_surface`.
4. Run attach/render/touch/detach on one dedicated GL thread and handle Android lifecycle/surface recreation.
5. Keep the overlay within Android's rules and respect user interaction.

A separate overlay window can appear above another app; it does not draw inside or hook the target app's rendering pipeline.

## Build
Pushes to `zako-kuro-engine` trigger GitHub Actions. The workflow validates ARM64 ELF and all exported native API symbols, then publishes the shared library and checksums as a release.
