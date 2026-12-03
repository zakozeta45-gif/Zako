#pragma once
#include <stdint.h>
#if defined(__GNUC__)
# define ZKE_API __attribute__((visibility("default")))
#else
# define ZKE_API
#endif
#ifdef __cplusplus
extern "C" {
#endif
/* Call initialize/render/touch/shutdown on the host GL thread with GLES3 context current. */
ZKE_API int32_t zke_initialize(void);
ZKE_API void zke_render_frame(int32_t width, int32_t height, float delta_seconds);
ZKE_API void zke_touch_event(float x, float y, int32_t action, int32_t pointer_id);
ZKE_API int32_t zke_execute_lua(const char* source);
ZKE_API const char* zke_last_error(void);
ZKE_API void zke_shutdown(void);
#ifdef __cplusplus
}
#endif
