/* Linux-only Playground instrumentation. The LVGL allocator itself is unchanged. */
#include "playground.h"
#include "lvgl_private.h"
#include <malloc.h>
#include <time.h>

static pg_memory_t memory;
void *__real_lv_malloc_core(size_t size);
void *__real_lv_realloc_core(void *ptr, size_t size);
void __real_lv_free_core(void *ptr);

static void add_size(void *ptr)
{
    if(ptr) {
        memory.live += malloc_usable_size(ptr);
        if(memory.live > memory.peak) memory.peak = memory.live;
    }
}

void *__wrap_lv_malloc_core(size_t size)
{
    memory.allocations++;
    void *ptr = __real_lv_malloc_core(size);
    if(!ptr) memory.failures++;
    add_size(ptr);
    return ptr;
}

void *__wrap_lv_realloc_core(void *ptr, size_t size)
{
    memory.reallocations++;
    size_t old = ptr ? malloc_usable_size(ptr) : 0;
    void *result = __real_lv_realloc_core(ptr, size);
    if(result) {
        memory.live -= old;
        add_size(result);
    }
    else if(size) memory.failures++;
    else memory.live -= old;
    return result;
}

void __wrap_lv_free_core(void *ptr)
{
    if(ptr) {
        memory.frees++;
        memory.live -= malloc_usable_size(ptr);
    }
    __real_lv_free_core(ptr);
}

pg_memory_t pg_memory(void) { return memory; }

uint64_t pg_now_ns(void)
{
    struct timespec ts;
    clock_gettime(CLOCK_MONOTONIC, &ts);
    return (uint64_t)ts.tv_sec * 1000000000ULL + (uint64_t)ts.tv_nsec;
}

void pg_write_sizes(FILE *file)
{
    fprintf(file, "type,sizeof,alignment\n");
#define SIZE(type) fprintf(file, #type ",%zu,%zu\n", sizeof(type), _Alignof(type))
    SIZE(lv_obj_t); SIZE(lv_obj_spec_attr_t); SIZE(lv_obj_class_t);
    SIZE(lv_label_t); SIZE(lv_button_t); SIZE(lv_dropdown_t);
    SIZE(lv_slider_t); SIZE(lv_bar_t); SIZE(lv_switch_t);
    SIZE(lv_spinbox_t); SIZE(lv_textarea_t); SIZE(lv_keyboard_t);
    SIZE(lv_buttonmatrix_t); SIZE(lv_table_t); SIZE(lv_image_t);
    SIZE(lv_style_t); SIZE(lv_event_t); SIZE(lv_timer_t); SIZE(lv_anim_t);
    SIZE(lv_draw_task_t); SIZE(lv_layer_t); SIZE(lv_display_t); SIZE(lv_indev_t);
#undef SIZE
}
