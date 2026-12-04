# ZAKO libZ — native library only

This directory is maintained separately from the existing ZAKO PS4 HOST website.

## Build output
The GitHub Actions workflow builds and publishes **only**:
- `libZ.so`
- ABI: `arm64-v8a`
- Android API baseline: `android-23`

No APK is built, uploaded, or included in the release artifact.

## CI build
Push a change to `android/libZ/app/src/main/cpp/**` on branch `android/libz-v0.1`, or manually run the workflow named **Build ZAKO libZ (SO only)** from the GitHub Actions tab.

The artifact is named `ZAKO-libZ-v0.1.1-arm64-SO-only`.

## Current native functionality
The current C++ library is a minimal JNI smoke-test implementation that returns its version string. It is not yet the complete in-process overlay/ImGui interface.

The existing Kotlin overlay prototype is Android application code and is not compiled into `libZ.so`. Loading this native library alone through a loader such as JSHook will therefore not create a floating icon or panel. Those native UI and loader-integration components must be implemented separately and tested only in an app/device environment you own or are authorized to assess.

## Scope
This project does not bypass licensing, anti-cheat, or app protections and does not alter third-party app/game state.
