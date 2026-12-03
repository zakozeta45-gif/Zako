#include "internal.hpp"
#include "imgui.h"
namespace zke {
void draw_ui() {
    auto& s=state();
    std::lock_guard<std::recursive_mutex> lock(s.mutex);
    const ImGuiIO& io=ImGui::GetIO();
    float w=io.DisplaySize.x>32 ? io.DisplaySize.x-24 : 320;
    float h=io.DisplaySize.y>32 ? io.DisplaySize.y-24 : 420;
    ImGui::SetNextWindowPos(ImVec2(12,12),ImGuiCond_FirstUseEver);
    ImGui::SetNextWindowSize(ImVec2(w<560?w:560,h<520?h:520),ImGuiCond_FirstUseEver);
    ImGui::SetNextWindowSizeConstraints(ImVec2(240,220),ImVec2(1200,1200));
    ImGui::Begin("ZAKO KURO ENGINE | ARM64",nullptr,ImGuiWindowFlags_NoCollapse);
    ImGui::TextColored(ImVec4(1,.20f,.25f,1),"NATIVE DEVELOPMENT CONSOLE");
    ImGui::SameLine(); ImGui::TextDisabled("v0.1.0");
    ImGui::Separator();
    if (ImGui::BeginTabBar("##main_tabs")) {
        if (ImGui::BeginTabItem("Dashboard")) {
            ImGui::TextUnformatted("Runtime status");
            ImGui::BulletText("Architecture: Android arm64-v8a");
            ImGui::BulletText("Renderer: OpenGL ES 3");
            ImGui::BulletText("Scripting: restricted Lua 5.4");
            ImGui::BulletText("Standalone runtime: no login service");
            ImGui::TextDisabled("Host owns EGL, lifecycle and input.");
            ImGui::EndTabItem();
        }
        if (ImGui::BeginTabItem("Lua Console")) {
            ImGui::TextWrapped("Run trusted Lua source through zke_execute_lua().");
            ImGui::TextDisabled("Example: print('Hello from ZAKO')");
            ImGui::EndTabItem();
        }
        if (ImGui::BeginTabItem("Diagnostics")) {
            ImGui::Text("Viewport: %d x %d",s.width,s.height);
            ImGui::Text("Frame delta: %.4f s",s.delta);
            if (!s.last_error.empty()) ImGui::TextColored(ImVec4(1,.3f,.3f,1),"%s",s.last_error.c_str());
            else ImGui::TextColored(ImVec4(.3f,.9f,.55f,1),"No runtime error reported.");
            ImGui::EndTabItem();
        }
        if (ImGui::BeginTabItem("Console Log")) {
            ImGui::BeginChild("##log",ImVec2(0,250),true);
            ImGui::TextUnformatted(s.console.c_str()); ImGui::EndChild();
            ImGui::EndTabItem();
        }
        ImGui::EndTabBar();
    }
    ImGui::End();
}
}
