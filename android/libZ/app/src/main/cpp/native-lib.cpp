#include "zako_api.h"

#include <stddef.h>
#include <stdint.h>
#include <string.h>

#if defined(__GNUC__)
#define ZAKO_EXPORT __attribute__((visibility("default")))
#else
#define ZAKO_EXPORT
#endif

#define ZAKO_VERSION_STRING "0.3.0"
#define ZAKO_API_VERSION_VALUE 1u

#if defined(__aarch64__)
#define ZAKO_ABI_STRING "arm64-v8a"
#elif defined(__arm__)
#define ZAKO_ABI_STRING "armeabi-v7a"
#elif defined(__x86_64__)
#define ZAKO_ABI_STRING "x86_64"
#elif defined(__i386__)
#define ZAKO_ABI_STRING "x86"
#else
#define ZAKO_ABI_STRING "unknown"
#endif

#if defined(__ANDROID_API__)
#define ZAKO_ANDROID_API_VALUE __ANDROID_API__
#else
#define ZAKO_ANDROID_API_VALUE 0
#endif

static void bounded_copy(char* destination, size_t capacity, const char* source) {
    if (destination == nullptr || capacity == 0 || source == nullptr) return;
    const size_t length = strnlen(source, capacity - 1);
    memcpy(destination, source, length);
    destination[length] = '\0';
}

extern "C" {
ZAKO_EXPORT const char* ZAKO_GetVersion(void) { return ZAKO_VERSION_STRING; }
ZAKO_EXPORT const char* ZAKO_GetBuildInfo(void) {
    return "ZAKO libZ " ZAKO_VERSION_STRING " | Android | " ZAKO_ABI_STRING;
}
ZAKO_EXPORT unsigned int ZAKO_GetApiVersion(void) { return ZAKO_API_VERSION_VALUE; }
ZAKO_EXPORT unsigned int ZAKO_GetCapabilities(void) {
    return ZAKO_CAP_VERSION | ZAKO_CAP_BUILD_INFO | ZAKO_CAP_HEALTH_CHECK |
           ZAKO_CAP_RUNTIME_INFO | ZAKO_CAP_SELF_TEST;
}
ZAKO_EXPORT int ZAKO_HealthCheck(void) { return 1; }
ZAKO_EXPORT int ZAKO_GetRuntimeInfo(ZAKO_RuntimeInfo* out_info, unsigned int out_size) {
    if (out_info == nullptr || out_size < sizeof(ZAKO_RuntimeInfo)) {
        return ZAKO_ERROR_INVALID_ARGUMENT;
    }
    ZAKO_RuntimeInfo info{};
    info.struct_size = static_cast<uint32_t>(sizeof(ZAKO_RuntimeInfo));
    info.api_version = ZAKO_API_VERSION_VALUE;
    info.android_api = ZAKO_ANDROID_API_VALUE;
    bounded_copy(info.version, sizeof(info.version), ZAKO_VERSION_STRING);
    bounded_copy(info.abi, sizeof(info.abi), ZAKO_ABI_STRING);
    bounded_copy(info.platform, sizeof(info.platform), "Android");
    memcpy(out_info, &info, sizeof(info));
    return ZAKO_OK;
}
ZAKO_EXPORT unsigned int ZAKO_RunSelfTest(void) {
    unsigned int result = ZAKO_SELFTEST_VERSION | ZAKO_SELFTEST_BUILD_INFO |
                          ZAKO_SELFTEST_API_VERSION | ZAKO_SELFTEST_CAPABILITIES;
    if (ZAKO_GetVersion() != nullptr && ZAKO_GetVersion()[0] != '\0' &&
        ZAKO_GetBuildInfo() != nullptr && ZAKO_GetBuildInfo()[0] != '\0' &&
        ZAKO_GetApiVersion() == ZAKO_API_VERSION_VALUE &&
        (ZAKO_GetCapabilities() & ZAKO_CAP_REQUIRED_MASK) == ZAKO_CAP_REQUIRED_MASK) {
        result |= ZAKO_SELFTEST_ALL_PASSED;
    }
    return result;
}
}
