#include "../zako_api.h"
#include <cstring>
#define CHECK(condition) do { if (!(condition)) return __LINE__; } while (0)
int main() {
    CHECK(std::strcmp(ZAKO_GetVersion(), "0.3.0") == 0);
    CHECK(ZAKO_GetApiVersion() == ZAKO_API_VERSION);
    CHECK(ZAKO_HealthCheck() == 1);
    CHECK((ZAKO_GetCapabilities() & ZAKO_CAP_REQUIRED_MASK) == ZAKO_CAP_REQUIRED_MASK);
    ZAKO_RuntimeInfo info{};
    CHECK(ZAKO_GetRuntimeInfo(&info, sizeof(info)) == ZAKO_OK);
    CHECK(info.struct_size == sizeof(info));
    CHECK(info.api_version == ZAKO_API_VERSION);
    CHECK(std::strcmp(info.version, "0.3.0") == 0);
    CHECK(info.abi[0] != '\0');
    CHECK(std::strcmp(info.platform, "Android") == 0);
    CHECK(ZAKO_GetRuntimeInfo(nullptr, sizeof(info)) == ZAKO_ERROR_INVALID_ARGUMENT);
    CHECK(ZAKO_GetRuntimeInfo(&info, sizeof(info) - 1) == ZAKO_ERROR_INVALID_ARGUMENT);
    CHECK((ZAKO_RunSelfTest() & ZAKO_SELFTEST_ALL_PASSED) != 0);
    return 0;
}
