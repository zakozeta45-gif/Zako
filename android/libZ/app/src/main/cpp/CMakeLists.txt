cmake_minimum_required(VERSION 3.22.1)
project(ZAKO_libZ VERSION 0.2.0 LANGUAGES CXX)

add_library(Z SHARED native-lib.cpp)
target_compile_features(Z PRIVATE cxx_std_17)
target_compile_options(Z PRIVATE -Wall -Wextra -Werror -fvisibility=hidden)
target_link_options(Z PRIVATE -Wl,--no-undefined)
set_target_properties(Z PROPERTIES
    OUTPUT_NAME "Z"
    CXX_VISIBILITY_PRESET hidden
    VISIBILITY_INLINES_HIDDEN YES
)
