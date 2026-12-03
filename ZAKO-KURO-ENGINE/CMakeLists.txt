cmake_minimum_required(VERSION 3.22)
project(zako_kuro_engine LANGUAGES C CXX)
if(NOT ANDROID)
  message(FATAL_ERROR "Build with the Android NDK toolchain.")
endif()
if(NOT ANDROID_ABI STREQUAL "arm64-v8a")
  message(FATAL_ERROR "Only arm64-v8a is supported by this build.")
endif()
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_VISIBILITY_PRESET hidden)
set(CMAKE_VISIBILITY_INLINES_HIDDEN YES)
set(IMGUI_DIR "${CMAKE_CURRENT_SOURCE_DIR}/third_party/imgui")
set(LUA_DIR "${CMAKE_CURRENT_SOURCE_DIR}/third_party/lua")
if(NOT EXISTS "${IMGUI_DIR}/imgui.cpp" OR NOT EXISTS "${LUA_DIR}/lua.h")
  message(FATAL_ERROR "Pinned third_party sources are missing.")
endif()
add_library(zako_kuro_engine SHARED
  src/engine.cpp src/ui.cpp src/lua_runtime.cpp src/android_surface.cpp
  ${IMGUI_DIR}/imgui.cpp ${IMGUI_DIR}/imgui_draw.cpp
  ${IMGUI_DIR}/imgui_tables.cpp ${IMGUI_DIR}/imgui_widgets.cpp
  ${IMGUI_DIR}/backends/imgui_impl_opengl3.cpp
  ${LUA_DIR}/lapi.c ${LUA_DIR}/lauxlib.c ${LUA_DIR}/lbaselib.c
  ${LUA_DIR}/lcode.c ${LUA_DIR}/lctype.c ${LUA_DIR}/ldebug.c
  ${LUA_DIR}/ldo.c ${LUA_DIR}/ldump.c ${LUA_DIR}/lfunc.c
  ${LUA_DIR}/lgc.c ${LUA_DIR}/llex.c ${LUA_DIR}/lmathlib.c
  ${LUA_DIR}/lmem.c ${LUA_DIR}/lobject.c ${LUA_DIR}/lopcodes.c
  ${LUA_DIR}/lparser.c ${LUA_DIR}/lstate.c ${LUA_DIR}/lstring.c
  ${LUA_DIR}/lstrlib.c ${LUA_DIR}/ltable.c ${LUA_DIR}/ltablib.c
  ${LUA_DIR}/ltm.c ${LUA_DIR}/lundump.c ${LUA_DIR}/lvm.c ${LUA_DIR}/lzio.c
)
target_include_directories(zako_kuro_engine PRIVATE include src "${IMGUI_DIR}" "${IMGUI_DIR}/backends" "${LUA_DIR}")
target_compile_definitions(zako_kuro_engine PRIVATE IMGUI_IMPL_OPENGL_ES3)
target_compile_options(zako_kuro_engine PRIVATE -Wall -Wextra -Wpedantic
  $<$<COMPILE_LANGUAGE:CXX>:-Wno-unused-parameter>
  $<$<COMPILE_LANGUAGE:CXX>:-fno-exceptions>
  $<$<COMPILE_LANGUAGE:CXX>:-fno-rtti>)
target_link_libraries(zako_kuro_engine PRIVATE EGL GLESv3 android log)
set_target_properties(zako_kuro_engine PROPERTIES OUTPUT_NAME "zako_kuro_engine" POSITION_INDEPENDENT_CODE ON C_VISIBILITY_PRESET hidden)
