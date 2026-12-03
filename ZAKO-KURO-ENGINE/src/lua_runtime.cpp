#include "internal.hpp"
#include "lauxlib.h"
#include "lualib.h"
#include <cstdlib>
#include <cstring>
namespace {
constexpr size_t kLuaMemoryLimit = 4 * 1024 * 1024;
void* limited_alloc(void* ud, void* ptr, size_t old_size, size_t new_size) {
    auto* used = static_cast<size_t*>(ud);
    if (new_size == 0) {
        if (ptr) { *used = (*used >= old_size) ? (*used - old_size) : 0; std::free(ptr); }
        return nullptr;
    }
    const size_t base = ptr ? old_size : 0;
    const size_t current = *used > kLuaMemoryLimit ? kLuaMemoryLimit : *used;
    if (new_size > base && new_size - base > kLuaMemoryLimit - current) return nullptr;
    void* next = std::realloc(ptr, new_size);
    if (!next) return nullptr;
    *used = *used - base + new_size;
    return next;
}
int lua_print(lua_State* L) {
    char line[2048] = {};
    size_t used = 0;
    for (int i=1, n=lua_gettop(L); i<=n && used<sizeof(line)-4; ++i) {
        size_t len=0; const char* value=luaL_tolstring(L,i,&len);
        if (i>1 && used<sizeof(line)-2) line[used++]='\t';
        size_t copy = len < sizeof(line)-used-2 ? len : sizeof(line)-used-2;
        std::memcpy(line+used,value,copy); used+=copy; lua_pop(L,1);
    }
    line[used]='\0'; zke::append_log(line); return 0;
}
}
namespace zke {
bool init_lua() {
    auto& s=state(); static size_t bytes=0; bytes=0;
    s.lua=lua_newstate(limited_alloc,&bytes);
    if (!s.lua) { s.last_error="Unable to create Lua state."; return false; }
    luaL_requiref(s.lua,"_G",luaopen_base,1); lua_pop(s.lua,1);
    luaL_requiref(s.lua,LUA_MATHLIBNAME,luaopen_math,1); lua_pop(s.lua,1);
    luaL_requiref(s.lua,LUA_STRLIBNAME,luaopen_string,1); lua_pop(s.lua,1);
    luaL_requiref(s.lua,LUA_TABLIBNAME,luaopen_table,1); lua_pop(s.lua,1);
    const char* blocked[]={"dofile","loadfile","load","collectgarbage","require",nullptr};
    for (const char** p=blocked; *p; ++p) { lua_pushnil(s.lua); lua_setglobal(s.lua,*p); }
    lua_pushcfunction(s.lua,lua_print); lua_setglobal(s.lua,"print");
    return true;
}
void close_lua() { auto& s=state(); if (s.lua) { lua_close(s.lua); s.lua=nullptr; } }
}
