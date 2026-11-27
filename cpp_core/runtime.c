/* Private render state: no LVGL objects, classes, screens or input tree. */
#include "runtime.h"
#include "src/core/lv_global.h"
#include "src/display/lv_display_private.h"
#include "src/draw/lv_draw_private.h"
#include "src/draw/sw/lv_draw_sw_mask_private.h"
#include "src/libs/bin_decoder/lv_bin_decoder.h"
#include "src/libs/lodepng/lv_lodepng.h"
#include "src/misc/lv_style_private.h"
#include "src/misc/lv_fs_private.h"
#include "src/draw/lv_image_decoder_private.h"

lv_global_t lv_global;
static lv_display_t display;
static lv_layer_t layer;
static lacon_task_hook_t task_hook;
static void *task_context;

void lacon_render_set_task_hook(lacon_task_hook_t hook, void *context)
{
    task_hook = hook;
    task_context = context;
}

void lacon_render_task_added(lv_draw_task_t *task)
{
    if(task_hook) task_hook(task_context, task);
}

/* Queries used by retained C task scheduling / SW image code, not UI API. */
lv_display_t *lv_refr_get_disp_refreshing(void) { return &display; }
int32_t lv_display_get_horizontal_resolution(const lv_display_t *d) { return d->hor_res; }
int32_t lv_display_get_vertical_resolution(const lv_display_t *d) { return d->ver_res; }
lv_color_format_t lv_display_get_color_format(lv_display_t *d) { return d->color_format; }

bool lacon_render_init(int width, int height)
{
    lv_memzero(&lv_global, sizeof(lv_global));
    lv_memzero(&display, sizeof(display));
    lv_global.memory_zero = ZERO_MEM_SENTINEL;
    lv_global.style_last_custom_prop_id = LV_STYLE_LAST_BUILT_IN_PROP;
    lv_global.event_last_register_id = LV_EVENT_LAST;
    lv_mem_init();
    lv_draw_buf_init_handlers();
    lv_fs_init();
    lv_draw_init();
    lv_draw_sw_init();
    lv_image_decoder_init(0, 0);
    lv_bin_decoder_init();
    lv_lodepng_init();
    display.hor_res = width;
    display.ver_res = height;
    display.color_format = LV_COLOR_FORMAT_XRGB8888;
    display.antialiasing = 1;
    lv_global.inited = true;
    return true;
}

lv_layer_t *lacon_render_begin(lv_draw_buf_t *buffer, const lv_area_t *clip)
{
    lv_layer_init(&layer);
    layer.draw_buf = buffer;
    layer.buf_area = (lv_area_t){0, 0, buffer->header.w - 1, buffer->header.h - 1};
    layer._clip_area = *clip;
    layer.phy_clip_area = *clip;
    layer.color_format = LV_COLOR_FORMAT_XRGB8888;
    display.layer_head = &layer;
    return &layer;
}

void lacon_render_end(void)
{
    layer.all_tasks_added = true;
    while(layer.draw_task_head) {
        lv_draw_dispatch_wait_for_request();
        lv_draw_dispatch();
    }
    lv_draw_sw_mask_cleanup();
    display.layer_head = NULL;
}

void lacon_render_deinit(void)
{
    lacon_render_set_task_hook(NULL, NULL);
    lv_image_decoder_deinit();
    lv_draw_sw_mask_cleanup();
    lv_draw_sw_deinit();
    lv_draw_deinit();
    lv_fs_deinit();
    lv_mem_deinit();
    lv_global.inited = false;
}
