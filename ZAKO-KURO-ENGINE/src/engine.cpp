#include "zke_api.h"
#include "internal.hpp"
#include "lauxlib.h"
#include "imgui.h"
#include "backends/imgui_impl_opengl3.h"
#include <GLES3/gl3.h>
#include <android/log.h>
#include <algorithm>
namespace zke {
State& state() { static State s; return s; }
void append_log(const char* message) {
    auto& s = state();
    std::lock_guard<std::recursive_mutex> lock(s.mutex);
    if (!s.console.empty()) s.console += "\n";
    s.console += message ? message : "(null)";
    if (s.console.size() > 12000) s.console.erase(0, s.console.size() - 9000);
    __android_log_print(ANDROID_LOG_INFO, "ZAKO-KURO", "%s", message ? message : "(null)");
}
}
extern "C" int32_t zke_initialize(void) {
    auto& s = zke::state();
    if (s.initialized) return 1;
    IMGUI_CHECKVERSION();
    ImGui::CreateContext();
    ImGuiIO& io = ImGui::GetIO();
    io.IniFilename = nullptr;
    ImGui::StyleColorsDark();
    ImGuiStyle& style = ImGui::GetStyle();
    style.WindowRounding = 8.0f;
    style.FrameRounding = 5.0f;
    style.GrabRounding = 5.0f;
    style.Colors[ImGuiCol_WindowBg] = ImVec4(.035f,.035f,.045f,.98f);
    style.Colors[ImGuiCol_TitleBg] = ImVec4(.16f,.025f,.035f,1);
    style.Colors[ImGuiCol_TitleBgActive] = ImVec4(.34f,.035f,.055f,1);
    style.Colors[ImGuiCol_Button] = ImVec4(.38f,.035f,.055f,1);
    style.Colors[ImGuiCol_ButtonHovered] = ImVec4(.62f,.055f,.075f,1);
    style.Colors[ImGuiCol_CheckMark] = ImVec4(1,.18f,.22f,1);
    if (!ImGui_ImplOpenGL3_Init("#version 300 es")) {
        ImGui::DestroyContext();
        s.last_error = "ImGui OpenGL ES 3 initialization failed.";
        return 0;
    }
    if (!zke::init_lua()) {
        ImGui_ImplOpenGL3_Shutdown();
        ImGui::DestroyContext();
        return 0;
    }
    s.initialized = true;
    zke::append_log("ZAKO KURO ENGINE initialized.");
    return 1;
}
extern "C" void zke_render_frame(int32_t width, int32_t height, float delta_seconds) {
    auto& s = zke::state();
    if (!s.initialized || width <= 0 || height <= 0) return;
    s.width = width; s.height = height;
    s.delta = std::clamp(delta_seconds, .001f, .1f);
    ImGuiIO& io = ImGui::GetIO();
    io.DisplaySize = ImVec2((float)width, (float)height);
    io.DeltaTime = s.delta;
    glViewport(0, 0, width, height);
    ImGui_ImplOpenGL3_NewFrame();
    ImGui::NewFrame();
    zke::draw_ui();
    ImGui::Render();
    ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());
}
extern "C" void zke_touch_event(float x, float y, int32_t action, int32_t) {
    auto& s = zke::state();
    if (!s.initialized) return;
    ImGuiIO& io = ImGui::GetIO();
    io.AddMousePosEvent(x, y);
    if (action == 0) io.AddMouseButtonEvent(0, true);
    else if (action == 1 || action == 3) io.AddMouseButtonEvent(0, false);
}
extern "C" int32_t zke_execute_lua(const char* source) {
    auto& s = zke::state();
    if (!s.initialized || !source) return 0;
    std::lock_guard<std::recursive_mutex> lock(s.mutex);
    int status = luaL_dostring(s.lua, source);
    if (status != LUA_OK) {
        const char* err = lua_tostring(s.lua, -1);
        s.last_error = err ? err : "Unknown Lua error";
        lua_pop(s.lua, 1);
        return 0;
    }
    s.last_error.clear();
    return 1;
}
extern "C" const char* zke_last_error(void) { return zke::state().last_error.c_str(); }
extern "C" void zke_shutdown(void) {
    auto& s = zke::state();
    if (!s.initialized) return;
    zke::close_lua();
    ImGui_ImplOpenGL3_Shutdown();
    ImGui::DestroyContext();
    s.initialized = false;
}
