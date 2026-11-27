#ifndef LACON_PLAYGROUND_H
#define LACON_PLAYGROUND_H
#include "lvgl.h"
#include <stdio.h>
#include <stdint.h>

#define PG_SCENE_COUNT 10
extern const char * const pg_scene_names[PG_SCENE_COUNT];
bool pg_set_assets(const char *directory);
void pg_init(lv_obj_t *parent);
void pg_show(unsigned scene);
void pg_step(void);
void pg_cleanup(void);
bool pg_self_test(void);
unsigned pg_current_scene(void);
uint64_t pg_updates(void);
uint64_t pg_update_ns(void);
uint64_t pg_clicks(void);

typedef struct {
    uint64_t allocations, reallocations, frees, failures;
    size_t live, peak;
} pg_memory_t;
pg_memory_t pg_memory(void);
uint64_t pg_now_ns(void);
void pg_write_sizes(FILE *file);
#endif
