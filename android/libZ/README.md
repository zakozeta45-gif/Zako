# ZAKO libZ — native shared library only

Version: 0.2.0  
Output: `libZ.so`  
ABI: `arm64-v8a`  
Minimum Android API: 23

## Build from GitHub
The workflow **Build ZAKO libZ (SO only)** builds the native C++ target directly with Android NDK/CMake. It does not run Gradle, build an APK, or upload an APK.

It runs on pushes affecting the native source/workflow on branch `android/libz-v0.1`, or manually from the GitHub Actions tab. The artifact is named `ZAKO-libZ-v0.2.0-arm64-SO-only`.

## Public native API
Include `zako_api.h` in an authorized native host or test harness:
- `ZAKO_GetVersion()`
- `ZAKO_GetBuildInfo()`
- `ZAKO_GetCapabilities()`
- `ZAKO_HealthCheck()`

These functions expose read-only build metadata and a basic health check. This version does not implement an in-game overlay, ImGui renderer, process injection, memory editing, anti-cheat bypass, or game-state modification. A shared library alone cannot display a floating Android UI; that requires a host application's supported UI/overlay component and explicit integration.

## Output
CMake writes the library to `app/src/main/cpp/build/libZ.so` when built locally from the repository root's corresponding native directory. GitHub Actions publishes only that `.so` file.


## Branding
Official ZAKO libZ visual assets are in [branding/](branding/): the square crest icon and horizontal logo use the crowned metallic Z, wings, and electric cyan/blue/violet palette. See [BRAND.md](branding/BRAND.md) for usage guidance. These assets are separate from the native `libZ.so` build.
