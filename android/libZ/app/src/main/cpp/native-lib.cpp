#include "zako_api.h"

#if defined(__GNUC__)
#define ZAKO_EXPORT __attribute__((visibility("default")))
#else
#define ZAKO_EXPORT
#endif

extern "C" {

ZAKO_EXPORT const char* ZAKO_GetVersion() {
    return "0.2.0";
}

ZAKO_EXPORT const char* ZAKO_GetBuildInfo() {
#if defined(__aarch64__)
    return "ZAKO libZ 0.2.0 | Android | arm64-v8a";
#else
    return "ZAKO libZ 0.2.0 | Android | unknown-abi";
#endif
}

ZAKO_EXPORT unsigned int ZAKO_GetCapabilities() {
    // Bit 0: version metadata; Bit 1: build metadata; Bit 2: health check.
    // No process injection, memory modification, or protection bypass is provided.
    return 0x07u;
}

ZAKO_EXPORT int ZAKO_HealthCheck() {
    return 1;
}

}
