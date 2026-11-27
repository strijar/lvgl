#ifndef LACON_RENDER_RUNTIME_H
#define LACON_RENDER_RUNTIME_H
#include "lvgl.h"
#ifdef __cplusplus
extern "C" {
#endif
bool lacon_render_init(int width, int height);
void lacon_render_deinit(void);
lv_layer_t *lacon_render_begin(lv_draw_buf_t *buffer, const lv_area_t *clip);
void lacon_render_end(void);
/* Borrowed UI draw context, installed only for synchronous Object::draw.
 * No allocation; single UI thread. Tasks/context must not escape the callback. */
typedef void (*lacon_task_hook_t)(void *context, lv_draw_task_t *task);
void lacon_render_set_task_hook(lacon_task_hook_t hook, void *context);
void lacon_render_task_added(lv_draw_task_t *task);
#ifdef __cplusplus
}
#endif
#endif
