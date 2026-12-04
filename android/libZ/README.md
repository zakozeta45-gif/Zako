# ZAKO libZ Android — v0.1.0

This is a standalone Android project added separately from the existing PS4 HOST website.

## Included
- Android launcher activity and overlay-permission flow.
- Foreground overlay service with a movable Z bubble and a small control panel.
- JNI bridge and native C++ shared library named `libZ.so`.
- ARM64-only native build target (`arm64-v8a`).
- GitHub Actions workflow to build a debug APK and publish the APK and native library as workflow artifacts.

## Build
Open this folder as an Android Gradle project, or run:
`gradle assembleDebug`

The resulting APK is under `app/build/outputs/apk/debug/`.
The native library is under `app/build/intermediates/cxx/Debug/*/obj/arm64-v8a/libZ.so`.

## Test
Install the debug APK on an Android device, open ZAKO libZ, grant "Display over other apps", then enable the floating panel. Drag the Z bubble to move it and tap it to open/close the panel.

## Scope
The initial panel is a standalone UI and JNI smoke-test scaffold. It does not inject into third-party apps, bypass licensing or anti-cheat controls, or alter game state. Future diagnostics should be limited to apps and devices you own or are authorized to test.
