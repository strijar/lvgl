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

add_executable(draw_task_probe ../draw_task_probe.cpp ../allocation.c)
target_link_libraries(draw_task_probe PRIVATE lvgl)
target_compile_features(draw_task_probe PRIVATE cxx_std_17)
set_target_properties(draw_task_probe PROPERTIES CXX_EXTENSIONS OFF)
target_compile_options(draw_task_probe PRIVATE $<$<COMPILE_LANGUAGE:CXX>:-fno-exceptions> $<$<COMPILE_LANGUAGE:CXX>:-fno-rtti> -Wall -Wextra -Werror)
target_link_options(draw_task_probe PRIVATE -Wl,--wrap=lv_draw_sw_fill -Wl,--wrap=lv_draw_sw_label -Wl,--wrap=lv_malloc_core -Wl,--wrap=lv_realloc_core -Wl,--wrap=lv_free_core)
