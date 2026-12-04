#pragma once
#include <stdint.h>
#ifdef __cplusplus
extern "C" {
#endif
#define ZAKO_API_VERSION 1u
enum ZAKO_Result { ZAKO_OK = 0, ZAKO_ERROR_INVALID_ARGUMENT = -1 };
enum ZAKO_Capability {
    ZAKO_CAP_VERSION = 1u << 0,
    ZAKO_CAP_BUILD_INFO = 1u << 1,
    ZAKO_CAP_HEALTH_CHECK = 1u << 2,
    ZAKO_CAP_RUNTIME_INFO = 1u << 3,
    ZAKO_CAP_SELF_TEST = 1u << 4,
    ZAKO_CAP_REQUIRED_MASK = (1u << 5) - 1u
};
enum ZAKO_SelfTest {
    ZAKO_SELFTEST_VERSION = 1u << 0,
    ZAKO_SELFTEST_BUILD_INFO = 1u << 1,
    ZAKO_SELFTEST_API_VERSION = 1u << 2,
    ZAKO_SELFTEST_CAPABILITIES = 1u << 3,
    ZAKO_SELFTEST_ALL_PASSED = 1u << 31
};
typedef struct ZAKO_RuntimeInfo {
    uint32_t struct_size;
    uint32_t api_version;
    uint32_t android_api;
    char version[16];
    char abi[16];
    char platform[16];
} ZAKO_RuntimeInfo;
// Read-only API. Returned string pointers are owned by the library and remain valid.
const char* ZAKO_GetVersion(void);
const char* ZAKO_GetBuildInfo(void);
unsigned int ZAKO_GetApiVersion(void);
unsigned int ZAKO_GetCapabilities(void);
int ZAKO_HealthCheck(void);
// Requires a full-size output struct; returns ZAKO_OK or ZAKO_ERROR_INVALID_ARGUMENT.
int ZAKO_GetRuntimeInfo(ZAKO_RuntimeInfo* out_info, unsigned int out_size);
// Returns check flags; ZAKO_SELFTEST_ALL_PASSED means every current check passed.
unsigned int ZAKO_RunSelfTest(void);
#ifdef __cplusplus
}
#endif
