/* Original, deliberately small examples; no code or assets copied from Brass. */
#include "playground.h"
#include "src/misc/cache/instance/lv_image_cache.h"
#include <math.h>
#include <stdlib.h>
#include <string.h>

const char * const pg_scene_names[PG_SCENE_COUNT] = {
    "Widgets", "Shared styles / states / parts", "Flex / Grid", "Events / timers / animation",
    "Create / delete", "Draw primitives / images", "Synthetic spectrum", "Synthetic waterfall",
    "Table draw descriptors", "Layered opacity"
};
static lv_obj_t *page, *primary, *secondary, *status_label, *dynamic, *binary_image;
static lv_obj_t *button, *dropdown, *slider, *bar, *toggle, *spinbox, *textarea, *keyboard, *matrix;
static char png_path[4096], binary_path[4096];
bool pg_set_assets(const char *directory)
{
    int p = snprintf(png_path, sizeof(png_path), "A:%s/checker.png", directory);
    int b = snprintf(binary_path, sizeof(binary_path), "A:%s/checker.bin", directory);
    return p >= 0 && (size_t)p < sizeof(png_path) && b >= 0 && (size_t)b < sizeof(binary_path);
}

static lv_style_t shared;
static lv_draw_buf_t *water_buffer;
static unsigned scene, phase, timer_calls, deleted, async_calls;
static uint64_t updates, update_ns, clicks;
static bool style_ready;
static const char * const keys[] = {"One", "Two", "Three", ""};
static const int32_t columns[] = {LV_GRID_FR(1), LV_GRID_FR(1), LV_GRID_TEMPLATE_LAST};
static const int32_t rows[] = {70, 70, 70, LV_GRID_TEMPLATE_LAST};

static lv_obj_t *label(lv_obj_t *parent, const char *text, int x, int y)
{
    lv_obj_t *obj = lv_label_create(parent);
    lv_label_set_text(obj, text);
    lv_obj_set_pos(obj, x, y);
    return obj;
}

static void clicked(lv_event_t *event)
{
    (void)event;
    clicks++;
    if(status_label) lv_label_set_text_fmt(status_label, "Button events: %llu", (unsigned long long)clicks);
}

static void on_delete(lv_event_t *event)
{
    (void)event;
    deleted++;
    dynamic = NULL;
}

static void delete_from_event(lv_event_t *event)
{
    lv_obj_delete(lv_event_get_target(event));
}

static void deferred(void *context)
{
    (void)context;
    async_calls++;
}

static void opacity(void *obj, int32_t value)
{
    lv_obj_set_style_opa_layered(obj, (lv_opa_t)value, 0);
}

static void animate(lv_obj_t *obj)
{
    lv_anim_t animation;
    lv_anim_init(&animation);
    lv_anim_set_var(&animation, obj);
    lv_anim_set_values(&animation, 70, 255);
    lv_anim_set_duration(&animation, 400);
    lv_anim_set_reverse_duration(&animation, 400);
    lv_anim_set_repeat_count(&animation, LV_ANIM_REPEAT_INFINITE);
    lv_anim_set_exec_cb(&animation, opacity);
    lv_anim_start(&animation);
}

static void widget_scene(void)
{
    button = lv_button_create(page);
    lv_obj_set_pos(button, 12, 12);
    lv_obj_set_size(button, 125, 42);
    lv_obj_t *text = label(button, "Click / Enter", 0, 0);
    lv_obj_center(text);
    lv_obj_add_event_cb(button, clicked, LV_EVENT_CLICKED, NULL);
    status_label = label(page, "Button events: 0", 160, 24);
    dropdown = lv_dropdown_create(page);
    lv_obj_set_pos(dropdown, 12, 72);
    lv_dropdown_set_options(dropdown, "First\nSecond\nThird");
    slider = lv_slider_create(page);
    lv_obj_set_pos(slider, 235, 85);
    lv_obj_set_size(slider, 170, 15);
    lv_slider_set_range(slider, 0, 100);
    lv_slider_set_value(slider, 65, LV_ANIM_OFF);
    bar = lv_bar_create(page);
    lv_obj_set_pos(bar, 460, 80);
    lv_obj_set_size(bar, 170, 20);
    lv_bar_set_value(bar, 45, LV_ANIM_OFF);
    toggle = lv_switch_create(page);
    lv_obj_set_pos(toggle, 12, 128);
    spinbox = lv_spinbox_create(page);
    lv_obj_set_pos(spinbox, 100, 125);
    lv_obj_set_width(spinbox, 140);
    lv_spinbox_set_range(spinbox, -999, 999);
    lv_spinbox_set_digit_format(spinbox, 3, 0);
    lv_spinbox_set_value(spinbox, 123);
    matrix = lv_buttonmatrix_create(page);
    lv_obj_set_pos(matrix, 280, 125);
    lv_obj_set_size(matrix, 350, 60);
    lv_buttonmatrix_set_map(matrix, keys);
    textarea = lv_textarea_create(page);
    lv_obj_set_pos(textarea, 12, 190);
    lv_obj_set_size(textarea, 245, 55);
    lv_textarea_set_one_line(textarea, true);
    lv_textarea_set_text(textarea, "Edit me");
    keyboard = lv_keyboard_create(page);
    lv_obj_set_align(keyboard, LV_ALIGN_TOP_LEFT);
    lv_obj_set_pos(keyboard, 280, 195);
    lv_obj_set_size(keyboard, LV_PCT(60), 160);
    lv_keyboard_set_textarea(keyboard, textarea);
}

static void style_scene(void)
{
    lv_style_init(&shared);
    style_ready = true;
    lv_style_set_bg_color(&shared, lv_color_hex(0x286d8f));
    lv_style_set_border_width(&shared, 3);
    lv_style_set_border_color(&shared, lv_color_hex(0x59daca));
    lv_style_set_radius(&shared, 12);
    for(int i = 0; i < 3; i++) {
        lv_obj_t *obj = lv_button_create(page);
        lv_obj_set_pos(obj, 25 + i * 230, 45);
        lv_obj_set_size(obj, 200, 85);
        lv_obj_add_style(obj, &shared, 0);
        lv_obj_add_flag(obj, LV_OBJ_FLAG_CHECKABLE);
        lv_obj_set_style_bg_color(obj, lv_color_hex(0xd37435), LV_STATE_CHECKED);
        if(i == 1) lv_obj_add_state(obj, LV_STATE_CHECKED);
        if(i == 2) lv_obj_add_state(obj, LV_STATE_DISABLED);
        lv_obj_t *caption = label(obj, i == 0 ? "Shared normal" : i == 1 ? "Checked" : "Disabled", 0, 0);
        lv_obj_center(caption);
    }
    primary = lv_slider_create(page);
    lv_obj_set_pos(primary, 45, 210);
    lv_obj_set_size(primary, 560, 22);
    lv_obj_set_style_bg_color(primary, lv_color_hex(0xe5ac41), LV_PART_INDICATOR);
    lv_obj_set_style_bg_color(primary, lv_color_hex(0xff6655), LV_PART_KNOB);
    lv_slider_set_value(primary, 70, LV_ANIM_OFF);
    label(page, "One shared style; local state overrides; indicator and knob parts", 25, 290);
}

static void layout_scene(void)
{
    lv_obj_t *flex = lv_obj_create(page);
    lv_obj_set_pos(flex, 12, 15);
    lv_obj_set_size(flex, LV_PCT(45), 270);
    lv_obj_set_flex_flow(flex, LV_FLEX_FLOW_ROW_WRAP);
    for(int i = 0; i < 8; i++) {
        lv_obj_t *obj = lv_button_create(flex);
        lv_obj_set_size(obj, 95, 55);
        lv_obj_t *text = lv_label_create(obj);
        lv_label_set_text_fmt(text, "Flex %d", i);
        lv_obj_center(text);
    }
    lv_obj_t *grid = lv_obj_create(page);
    lv_obj_set_pos(grid, lv_pct(50), 15);
    lv_obj_set_size(grid, LV_PCT(45), 270);
    lv_obj_set_grid_dsc_array(grid, columns, rows);
    for(int i = 0; i < 6; i++) {
        lv_obj_t *obj = lv_button_create(grid);
        lv_obj_set_grid_cell(obj, LV_GRID_ALIGN_STRETCH, i % 2, 1, LV_GRID_ALIGN_STRETCH, i / 2, 1);
        lv_obj_t *text = lv_label_create(obj);
        lv_label_set_text_fmt(text, "Grid %d", i);
        lv_obj_center(text);
    }
    label(page, "Flex wraps and scrolls; Grid uses fractional columns", 12, 310);
}

static void primitives(lv_event_t *event)
{
    lv_layer_t *layer = lv_event_get_layer(event);
    lv_area_t coords;
    lv_obj_get_coords(lv_event_get_target(event), &coords);
    lv_draw_rect_dsc_t rect;
    lv_draw_rect_dsc_init(&rect);
    rect.bg_color = lv_color_hex(0x2598b0);
    rect.radius = 14;
    lv_area_t box = {coords.x1 + 25, coords.y1 + 35, coords.x1 + 210, coords.y1 + 135};
    lv_draw_rect(layer, &rect, &box);
    lv_draw_line_dsc_t line;
    lv_draw_line_dsc_init(&line);
    line.color = lv_color_hex(0xffc14d);
    line.width = 4;
    line.p1.x = coords.x1 + 15; line.p1.y = coords.y1 + 170;
    line.p2.x = coords.x1 + 270; line.p2.y = coords.y1 + 40;
    lv_draw_line(layer, &line);
    lv_draw_label_dsc_t text;
    lv_draw_label_dsc_init(&text);
    text.text = "Draw descriptors: rect + line + text";
    text.color = lv_color_hex(0xffffff);
    box.y1 = coords.y1 + 200; box.y2 = box.y1 + 30; box.x2 = coords.x2;
    lv_draw_label(layer, &text, &box);
}

static void spectrum(lv_event_t *event)
{
    lv_obj_t *obj = lv_event_get_target(event);
    lv_area_t coords;
    lv_obj_get_coords(obj, &coords);
    int width = lv_obj_get_width(obj), height = lv_obj_get_height(obj);
    lv_draw_line_dsc_t line;
    lv_draw_line_dsc_init(&line);
    line.color = lv_color_hex(0x51dfba);
    line.width = 2;
    int previous = height - 20;
    for(int x = 0; x < width; x += 3) {
        float wave = sinf(x * 0.035f + phase * 0.06f);
        float peak = expf(-powf((x - width * (0.5f + 0.25f * sinf(phase * 0.02f))) / 35.0f, 2));
        int y = height - 30 - (int)(18 * wave + peak * (height - 80));
        if(x) {
            line.p1.x = coords.x1 + x - 3; line.p1.y = coords.y1 + previous;
            line.p2.x = coords.x1 + x; line.p2.y = coords.y1 + y;
            lv_draw_line(lv_event_get_layer(event), &line);
        }
        previous = y;
    }
}

static void table_style(lv_event_t *event)
{
    lv_draw_task_t *task = lv_event_get_draw_task(event);
    lv_draw_label_dsc_t *text = lv_draw_task_get_label_dsc(task);
    if(text) text->color = lv_color_hex(text->base.id1 % 2 ? 0xe07030 : 0x176fa0);
}

void pg_init(lv_obj_t *parent)
{
    page = lv_obj_create(parent);
    lv_obj_set_pos(page, 0, 56);
    lv_obj_set_size(page, LV_PCT(100), lv_display_get_vertical_resolution(NULL) - 56);
    lv_obj_set_style_pad_all(page, 8, 0);
}

void pg_cleanup(void)
{
    if(!page) return;
    lv_obj_clean(page);
    if(water_buffer) {
        lv_image_cache_drop(water_buffer);
        lv_draw_buf_destroy(water_buffer);
        water_buffer = NULL;
    }
    if(style_ready) {
        lv_style_reset(&shared);
        style_ready = false;
    }
    primary = secondary = status_label = dynamic = NULL;
    button = dropdown = slider = bar = toggle = spinbox = textarea = keyboard = matrix = NULL;
}

void pg_show(unsigned selected)
{
    pg_cleanup();
    scene = selected;
    phase = timer_calls = deleted = async_calls = 0;
    updates = update_ns = clicks = 0;
    if(scene == 0) widget_scene();
    else if(scene == 1) style_scene();
    else if(scene == 2) layout_scene();
    else if(scene == 3) {
        primary = lv_obj_create(page);
        lv_obj_set_pos(primary, 30, 55);
        lv_obj_set_size(primary, 400, 160);
        lv_obj_set_style_bg_color(primary, lv_color_hex(0x309cba), 0);
        status_label = label(primary, "Timer", 10, 20);
        label(primary, "Opacity animation (400 ms)", 10, 60);
        animate(primary);
        lv_async_call(deferred, NULL);
    }
    else if(scene == 4) {
        status_label = label(page, "Objects are created/deleted by timer", 20, 20);
    }
    else if(scene == 5) {
        primary = lv_obj_create(page);
        lv_obj_set_pos(primary, 10, 15);
        lv_obj_set_size(primary, 370, 270);
        lv_obj_set_style_bg_color(primary, lv_color_hex(0x182c40), 0);
        lv_obj_add_event_cb(primary, primitives, LV_EVENT_DRAW_MAIN_END, NULL);
        secondary = lv_image_create(page);
        lv_image_set_src(secondary, png_path);
        lv_obj_set_pos(secondary, 420, 40);
        lv_obj_set_size(secondary, 100, 100);
        lv_image_set_inner_align(secondary, LV_IMAGE_ALIGN_STRETCH);
        label(page, "PNG", 425, 155);
        binary_image = lv_image_create(page);
        lv_image_set_src(binary_image, binary_path);
        lv_obj_set_pos(binary_image, 570, 40);
        lv_obj_set_size(binary_image, 100, 100);
        lv_image_set_inner_align(binary_image, LV_IMAGE_ALIGN_STRETCH);
        label(page, "Binary ARGB8888", 540, 155);
    }
    else if(scene == 6 || scene == 7) {
        label(page, scene == 6 ? "Synthetic spectrum; no SDR dependencies" : "Synthetic waterfall; RGB buffer + Image", 15, 8);
        primary = scene == 6 ? lv_obj_create(page) : lv_image_create(page);
        lv_obj_set_pos(primary, 15, 40);
        int width = lv_display_get_horizontal_resolution(NULL) - 65;
        int height = lv_display_get_vertical_resolution(NULL) - 145;
        lv_obj_set_size(primary, width, height);
        if(scene == 6) {
            lv_obj_set_style_bg_color(primary, lv_color_hex(0x101d30), 0);
            lv_obj_add_event_cb(primary, spectrum, LV_EVENT_DRAW_MAIN_END, NULL);
        }
        else {
            water_buffer = lv_draw_buf_create(width, height, LV_COLOR_FORMAT_XRGB8888, 0);
            if(!water_buffer) abort();
            lv_draw_buf_clear(water_buffer, NULL);
            lv_image_set_src(primary, water_buffer);
        }
    }
    else if(scene == 8) {
        primary = lv_table_create(page);
        lv_obj_set_pos(primary, 20, 20);
        lv_table_set_column_count(primary, 3);
        lv_table_set_row_count(primary, 6);
        for(unsigned col = 0; col < 3; col++) {
            lv_table_set_column_width(primary, col, 210);
            for(unsigned row = 0; row < 6; row++) lv_table_set_cell_value_fmt(primary, row, col, "Cell %u:%u", row, col);
        }
        lv_obj_add_flag(primary, LV_OBJ_FLAG_SEND_DRAW_TASK_EVENTS);
        lv_obj_add_event_cb(primary, table_style, LV_EVENT_DRAW_TASK_ADDED, NULL);
    }
    else {
        label(page, "Same overlapping children: opaque / opacity applied to the whole group", 15, 12);
        for(int i = 0; i < 2; i++) {
            lv_obj_t *group = lv_obj_create(page);
            lv_obj_set_pos(group, 30 + 350 * i, 65);
            lv_obj_set_size(group, 300, 245);
            lv_obj_set_style_bg_color(group, lv_color_hex(0x307080), 0);
            for(int j = 0; j < 3; j++) {
                lv_obj_t *child = lv_obj_create(group);
                lv_obj_set_pos(child, j * 60, j * 45);
                lv_obj_set_size(child, 140, 100);
                lv_obj_set_style_bg_color(child, lv_color_hex(0xd07930 + j * 0x002025), 0);
            }
            lv_obj_set_style_opa_layered(group, i ? 128 : 255, 0);
            if(i) primary = group;
        }
    }
    lv_obj_update_layout(page);
}

void pg_step(void)
{
    uint64_t start = pg_now_ns();
    phase++;
    timer_calls++;
    if(scene == 3) lv_label_set_text_fmt(status_label, "Timer callbacks: %u; async: %u", timer_calls, async_calls);
    if(scene == 4 && phase % 10 == 1) {
        if(dynamic) lv_obj_send_event(dynamic, LV_EVENT_CLICKED, NULL);
        else {
            dynamic = lv_button_create(page);
            lv_obj_set_pos(dynamic, 50, 90);
            lv_obj_set_size(dynamic, 260, 100);
            label(dynamic, "Delete me (or wait)", 10, 20);
            lv_obj_add_event_cb(dynamic, on_delete, LV_EVENT_DELETE, NULL);
            lv_obj_add_event_cb(dynamic, delete_from_event, LV_EVENT_CLICKED, NULL);
        }
        lv_label_set_text_fmt(status_label, "Created/deleted by timer. Delete events: %u", deleted);
    }
    if(scene == 6) lv_obj_invalidate(primary);
    if(scene == 7) {
        unsigned width = water_buffer->header.w, height = water_buffer->header.h;
        unsigned stride = water_buffer->header.stride;
        uint8_t *data = water_buffer->data;
        /* Simple scrolling baseline, intentionally not optimized into a ring. */
        memmove(data + stride, data, (height - 1) * stride);
        uint32_t *row = (uint32_t *)data;
        for(unsigned x = 0; x < width; x++) {
            float wave = sinf(x * 0.035f + phase * 0.05f);
            unsigned v = (unsigned)(127 + 126 * wave * wave);
            row[x] = ((v / 2) << 16) | ((255 - v) << 8) | v;
        }
        lv_draw_buf_flush_cache(water_buffer, NULL);
        lv_image_cache_drop(water_buffer);
        lv_obj_invalidate(primary);
    }
    updates++;
    update_ns += pg_now_ns() - start;
}

#define CHECK(condition) do { if(!(condition)) { fprintf(stderr, "FAIL scene %u: %s\n", scene, #condition); return false; } } while(0)
static unsigned test_delete_count;
static void counted_delete(lv_event_t *event) { (void)event; test_delete_count++; }

bool pg_self_test(void)
{
    CHECK(lv_obj_get_child_count(page) > 0);
    if(scene == 0) {
        lv_dropdown_set_selected(dropdown, 2);
        CHECK(lv_dropdown_get_selected(dropdown) == 2);
        lv_dropdown_open(dropdown);
        CHECK(lv_dropdown_is_open(dropdown));
        lv_dropdown_close(dropdown);
        lv_slider_set_value(slider, 75, LV_ANIM_OFF);
        CHECK(lv_slider_get_value(slider) == 75);
        CHECK(lv_bar_get_value(bar) == 45);
        lv_obj_add_state(toggle, LV_STATE_CHECKED);
        CHECK(lv_obj_has_state(toggle, LV_STATE_CHECKED));
        lv_spinbox_increment(spinbox);
        CHECK(lv_spinbox_get_value(spinbox) == 124);
        lv_textarea_set_text(textarea, "abc");
        lv_textarea_add_text(textarea, "d");
        CHECK(strcmp(lv_textarea_get_text(textarea), "abcd") == 0);
        CHECK(lv_keyboard_get_textarea(keyboard) == textarea);
        lv_buttonmatrix_set_selected_button(matrix, 1);
        CHECK(lv_buttonmatrix_get_selected_button(matrix) == 1);
#if LV_USE_SDL
        CHECK(clicks >= 1); /* injected SDL pointer input */
#endif
        lv_obj_send_event(button, LV_EVENT_CLICKED, NULL);
        CHECK(clicks >= 1);
    }
    if(scene == 1) CHECK(lv_slider_get_value(primary) == 70);
    if(scene == 2) {
        lv_obj_t *grid = lv_obj_get_child(page, 1);
        CHECK(lv_obj_get_x(lv_obj_get_child(grid, 1)) > lv_obj_get_x(lv_obj_get_child(grid, 0)));
        CHECK(lv_obj_get_y(lv_obj_get_child(grid, 2)) > lv_obj_get_y(lv_obj_get_child(grid, 0)));
    }
    if(scene == 3) { CHECK(timer_calls > 0); CHECK(async_calls == 1); CHECK(lv_anim_count_running() > 0); }
    if(scene == 4) {
        CHECK(deleted > 0);
        test_delete_count = 0;
        lv_obj_t *parent = lv_obj_create(page);
        lv_obj_t *child = lv_obj_create(parent);
        lv_obj_add_event_cb(parent, counted_delete, LV_EVENT_DELETE, NULL);
        lv_obj_add_event_cb(child, counted_delete, LV_EVENT_DELETE, NULL);
        lv_obj_add_event_cb(parent, delete_from_event, LV_EVENT_CLICKED, NULL);
        lv_obj_send_event(parent, LV_EVENT_CLICKED, NULL);
        CHECK(test_delete_count == 2);
        unsigned before = async_calls;
        CHECK(lv_async_call(deferred, NULL) == LV_RESULT_OK);
        CHECK(lv_async_call_cancel(deferred, NULL) == LV_RESULT_OK);
        lv_timer_handler();
        CHECK(async_calls == before);
    }
    if(scene == 5) {
        lv_image_header_t header;
        CHECK(lv_image_decoder_get_info(png_path, &header) == LV_RESULT_OK);
        CHECK(header.w == 32 && header.h == 32);
        CHECK(lv_image_decoder_get_info(binary_path, &header) == LV_RESULT_OK);
        CHECK(header.cf == LV_COLOR_FORMAT_ARGB8888);
        lv_draw_buf_t *png = lv_snapshot_take(secondary, LV_COLOR_FORMAT_XRGB8888);
        lv_draw_buf_t *bin = lv_snapshot_take(binary_image, LV_COLOR_FORMAT_XRGB8888);
        bool equal = png && bin && png->header.w == bin->header.w && png->header.h == bin->header.h;
        if(equal) {
            for(unsigned y = 0; y < png->header.h; y++)
                for(unsigned x = 0; x < png->header.w; x++)
                    if(memcmp(png->data + y * png->header.stride + x * 4,
                              bin->data + y * bin->header.stride + x * 4, 3)) equal = false;
        }
        if(png) lv_draw_buf_destroy(png);
        if(bin) lv_draw_buf_destroy(bin);
        CHECK(equal);
    }
    if(scene == 7) CHECK(water_buffer && ((uint32_t *)water_buffer->data)[0] != 0);
    if(scene == 8) CHECK(lv_table_get_row_count(primary) == 6);
    if(scene == 9) CHECK(lv_obj_get_style_opa_layered(primary, 0) == 128);
    return true;
}
unsigned pg_current_scene(void) { return scene; }
uint64_t pg_updates(void) { return updates; }
uint64_t pg_update_ns(void) { return update_ns; }
uint64_t pg_clicks(void) { return clicks; }
