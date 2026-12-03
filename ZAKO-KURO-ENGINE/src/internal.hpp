#pragma once
#include <string>
#include <mutex>
extern "C" {\n#include "lua.h"\n#include "lauxlib.h"\n#include "lualib.h"\n}
namespace zke {
struct State {
    bool initialized = false;
    int width = 0, height = 0;
    float delta = 1.0f / 60.0f;
    lua_State* lua = nullptr;
    std::string last_error;
    std::string console;
    std::recursive_mutex mutex;
};
State& state();
bool init_lua();
void close_lua();
void draw_ui();
void append_log(const char* message);
}
