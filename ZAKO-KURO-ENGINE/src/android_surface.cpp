#include "zke_api.h"
#include <android/native_window_jni.h>
#include <android/native_window.h>
#include <EGL/egl.h>
#include <GLES3/gl3.h>
#include <mutex>
#include <algorithm>

namespace {
struct SurfaceRuntime {
    ANativeWindow* window = nullptr;
    EGLDisplay display = EGL_NO_DISPLAY;
    EGLSurface surface = EGL_NO_SURFACE;
    EGLContext context = EGL_NO_CONTEXT;
    int width = 0, height = 0;
    bool ready = false;
    std::mutex mutex;
} g;

void release_egl() {
    if (g.display != EGL_NO_DISPLAY) {
        eglMakeCurrent(g.display, EGL_NO_SURFACE, EGL_NO_SURFACE, EGL_NO_CONTEXT);
        if (g.context != EGL_NO_CONTEXT) eglDestroyContext(g.display, g.context);
        if (g.surface != EGL_NO_SURFACE) eglDestroySurface(g.display, g.surface);
        eglTerminate(g.display);
    }
    g.context = EGL_NO_CONTEXT;
    g.surface = EGL_NO_SURFACE;
    g.display = EGL_NO_DISPLAY;
    g.ready = false;
}
}

extern "C" int32_t zke_attach_surface(JNIEnv* env, jobject java_surface) {
    if (!env || !java_surface) return 0;
    std::lock_guard<std::mutex> lock(g.mutex);
    release_egl();
    if (g.window) { ANativeWindow_release(g.window); g.window = nullptr; }
    g.window = ANativeWindow_fromSurface(env, java_surface);
    if (!g.window) return 0;

    g.display = eglGetDisplay(EGL_DEFAULT_DISPLAY);
    if (g.display == EGL_NO_DISPLAY) goto fail;
    if (!eglInitialize(g.display, nullptr, nullptr)) goto fail;

    const EGLint attrs[] = {
        EGL_RENDERABLE_TYPE, EGL_OPENGL_ES3_BIT,
        EGL_SURFACE_TYPE, EGL_WINDOW_BIT,
        EGL_RED_SIZE, 8, EGL_GREEN_SIZE, 8, EGL_BLUE_SIZE, 8, EGL_ALPHA_SIZE, 8,
        EGL_NONE
    };
    EGLConfig config = nullptr;
    EGLint count = 0;
    if (!eglChooseConfig(g.display, attrs, &config, 1, &count) || count < 1) goto fail;

    const EGLint ctx_attrs[] = { EGL_CONTEXT_CLIENT_VERSION, 3, EGL_NONE };
    g.context = eglCreateContext(g.display, config, EGL_NO_CONTEXT, ctx_attrs);
    if (g.context == EGL_NO_CONTEXT) goto fail;

    g.surface = eglCreateWindowSurface(g.display, config, g.window, nullptr);
    if (g.surface == EGL_NO_SURFACE) goto fail;
    if (!eglMakeCurrent(g.display, g.surface, g.surface, g.context)) goto fail;

    eglQuerySurface(g.display, g.surface, EGL_WIDTH, &g.width);
    eglQuerySurface(g.display, g.surface, EGL_HEIGHT, &g.height);
    if (!zke_initialize()) goto fail;
    g.ready = true;
    return 1;

fail:
    release_egl();
    if (g.window) { ANativeWindow_release(g.window); g.window = nullptr; }
    return 0;
}

extern "C" void zke_render_surface(float delta_seconds) {
    std::lock_guard<std::mutex> lock(g.mutex);
    if (!g.ready || !eglMakeCurrent(g.display, g.surface, g.surface, g.context)) return;
    eglQuerySurface(g.display, g.surface, EGL_WIDTH, &g.width);
    eglQuerySurface(g.display, g.surface, EGL_HEIGHT, &g.height);
    if (g.width <= 0 || g.height <= 0) return;
    glViewport(0, 0, g.width, g.height);
    glClearColor(0.f, 0.f, 0.f, 0.f);
    glClear(GL_COLOR_BUFFER_BIT);
    zke_render_frame(g.width, g.height, std::clamp(delta_seconds, .001f, .1f));
    eglSwapBuffers(g.display, g.surface);
}

extern "C" void zke_surface_touch(float x, float y, int32_t action, int32_t pointer_id) {
    if (g.ready) zke_touch_event(x, y, action, pointer_id);
}

extern "C" void zke_detach_surface(void) {
    std::lock_guard<std::mutex> lock(g.mutex);
    if (g.ready) zke_shutdown();
    release_egl();
    if (g.window) { ANativeWindow_release(g.window); g.window = nullptr; }
    g.width = g.height = 0;
}
