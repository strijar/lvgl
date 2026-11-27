add_executable(lacon_playground main.c scenes.c metrics.c)
target_link_libraries(lacon_playground PRIVATE lvgl)
target_compile_features(lacon_playground PRIVATE c_std_11)
target_compile_options(lacon_playground PRIVATE -Wall -Wextra -Werror)
target_compile_definitions(lacon_playground PRIVATE
    LACON_WIDTH=${LACON_WIDTH} LACON_HEIGHT=${LACON_HEIGHT})
foreach(asset checker.png checker.bin)
    configure_file(assets/${asset} ${CMAKE_CURRENT_BINARY_DIR}/assets/${asset} COPYONLY)
endforeach()
# Counters wrap only the allocator boundary, never the rendering implementation.
target_link_options(lacon_playground PRIVATE
    -Wl,--wrap=lv_malloc_core -Wl,--wrap=lv_realloc_core -Wl,--wrap=lv_free_core)
