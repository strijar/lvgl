cmake_minimum_required(VERSION 3.20)
project(lacon_cpp_reference LANGUAGES C CXX ASM)
# Caller supplies immutable original LVGL checkout, not the experimental tree.
if(NOT LACON_LVGL_SOURCE)
    message(FATAL_ERROR "Set LACON_LVGL_SOURCE to external LVGL 9.5 checkout")
endif()
set(LACON_PLATFORM minimal CACHE STRING "" FORCE)
add_subdirectory(../../baseline baseline)
add_executable(c_reference reference.c)
target_link_libraries(c_reference PRIVATE lvgl)

target_compile_options(c_reference PRIVATE -Wall -Wextra -Werror)
