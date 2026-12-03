# ZAKO KURO Overlay Host v2
Android ARM64 overlay companion for Android 6+.

The launcher requests Android's explicit Display-over-other-apps permission. The service shows a draggable Z bubble above other apps. Tapping it opens a panel with a transparent SurfaceView; the app passes that Surface to the ZAKO native EGL renderer on a dedicated HandlerThread and forwards touch events.

This is a separate Android overlay window, not code injected into a game. It does not read or modify game memory, bypass protections, or hook game processes. Android may restrict overlays in secure/system windows.

## Install
1. Install the APK and open ZAKO KURO.
2. Tap START FLOATING ZAKO.
3. Enable "Display over other apps" in Android settings.
4. Return to the app/game. Drag the Z bubble; tap it to open the renderer panel.
5. Stop it from the launcher using STOP OVERLAY (or stop the service from Android settings).

## Build
GitHub Actions downloads the verified ARM64 native engine from release zke-build-17, builds the JNI bridge and APK, and publishes the APK artifact. Native renderer requires a compatible GLES 3 device. The ImGui renderer has not been runtime-tested on every device; report Android model and logcat output if the renderer fails.