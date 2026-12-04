#pragma once

#ifdef __cplusplus
extern "C" {
#endif

// Stable, read-only public API for host applications and authorized test harnesses.
const char* ZAKO_GetVersion(void);
const char* ZAKO_GetBuildInfo(void);
unsigned int ZAKO_GetCapabilities(void);
int ZAKO_HealthCheck(void);

#ifdef __cplusplus
}
#endif
