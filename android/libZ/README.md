# ZAKO libZ — native shared library only

**Version:** 0.3.0  
**Output:** `libZ.so`  
**ABI:** `arm64-v8a`  
**Minimum Android API:** 23  
**Native API version:** 1

## Project identity
Official ZAKO libZ assets are in [branding/](branding/): [vector icon](branding/zako-libz-icon.svg), [horizontal logo](branding/zako-logo.svg), and [brand guide](branding/BRAND.md). The palette is midnight navy, chrome, electric cyan, blue, and violet.

## Build and verification
The GitHub Actions workflow **Build and test ZAKO libZ** runs native host smoke tests and independently cross-compiles the ARM64 Android shared library with NDK r27. It does not package an APK. The downloadable artifact is `ZAKO-libZ-v0.3.0-arm64-SO-only`.

## Public C API
Include `zako_api.h` in an application or test harness that you own or are authorized to modify:
- `ZAKO_GetVersion()` — library version.
- `ZAKO_GetBuildInfo()` — platform and ABI string.
- `ZAKO_GetApiVersion()` — public API compatibility version.
- `ZAKO_GetCapabilities()` — supported read-only API flags.
- `ZAKO_HealthCheck()` — basic library health check.
- `ZAKO_GetRuntimeInfo(...)` — bounded runtime information structure.
- `ZAKO_RunSelfTest()` — checks exported metadata and API consistency.

All current functions are read-only. The library does not inspect or modify other processes, change game state, bypass app protections, or inject into third-party apps. A shared library alone does not create an Android floating interface; any UI must be implemented by an authorized host application through its supported UI mechanisms.

## Local build and tests
From this directory:

```sh
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build --parallel
ctest --test-dir build --output-on-failure
```

For Android ARM64, configure with the Android NDK CMake toolchain, `ANDROID_ABI=arm64-v8a`, and `ANDROID_PLATFORM=android-23`. GitHub Actions publishes only `libZ.so`.
