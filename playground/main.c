#include "playground.h"
#include "src/libs/lodepng/lodepng.h"
#include <errno.h>
#include <signal.h>
#include <stdlib.h>
#include <string.h>
#include <sys/resource.h>
#include <sys/stat.h>
#include <unistd.h>
#if LV_USE_SDL
#include <SDL.h>
#endif

static volatile sig_atomic_t running = 1;
static uint32_t simulated_tick = 1;
static uint64_t render_start, render_total, render_max, render_count;
static lv_obj_t *selector;
static void stop(int sig) { (void)sig; running = 0; }
static uint32_t fixed_tick(void) { return simulated_tick; }
static void update(lv_timer_t *timer) { (void)timer; pg_step(); }

static void render_event(lv_event_t *event)
{
    if(lv_event_get_code(event) == LV_EVENT_RENDER_START) render_start = pg_now_ns();
    else if(lv_event_get_code(event) == LV_EVENT_RENDER_READY) {
        uint64_t elapsed = pg_now_ns() - render_start;
        render_total += elapsed;
        if(elapsed > render_max) render_max = elapsed;
        render_count++;
    }
}

#if LV_USE_SDL
static int quit_filter(void *context, SDL_Event *event)
{
    (void)context;
    if(event->type == SDL_QUIT ||
       (event->type == SDL_WINDOWEVENT && event->window.event == SDL_WINDOWEVENT_CLOSE)) {
        running = 0;
        return 0; /* main owns shutdown, not SDL's LVGL event handler */
    }
    if(event->type == SDL_KEYDOWN && event->key.keysym.sym == SDLK_ESCAPE) running = 0;
    return 1;
}
#endif

static void select_scene(lv_event_t *event)
{
    (void)event;
    pg_show(lv_dropdown_get_selected(selector));
}

static bool capture(const char *directory, unsigned scene)
{
    lv_draw_buf_t *buffer = lv_snapshot_take(lv_screen_active(), LV_COLOR_FORMAT_XRGB8888);
    if(!buffer) return false;
    unsigned width = buffer->header.w, height = buffer->header.h;
    uint8_t *rgba = malloc((size_t)width * height * 4);
    if(!rgba) { lv_draw_buf_destroy(buffer); return false; }
    for(unsigned y = 0; y < height; y++) {
        const uint8_t *row = buffer->data + y * buffer->header.stride;
        for(unsigned x = 0; x < width; x++) {
            size_t dst = ((size_t)y * width + x) * 4;
            rgba[dst] = row[x * 4 + 2]; rgba[dst + 1] = row[x * 4 + 1];
            rgba[dst + 2] = row[x * 4]; rgba[dst + 3] = 255;
        }
    }
    char path[1024];
    int n = snprintf(path, sizeof(path), "%s/scene-%02u.png", directory, scene);
    unsigned char *png = NULL;
    size_t png_size = 0;
    unsigned error = lodepng_encode32(&png, &png_size, rgba, width, height);
    if(!error && n >= 0 && (size_t)n < sizeof(path)) {
        FILE *file = fopen(path, "wb");
        if(!file) error = 1;
        else {
            if(fwrite(png, 1, png_size, file) != png_size) error = 1;
            if(fclose(file)) error = 1;
        }
    }
    else error = 1;
    lv_free(png);
    free(rgba);
    lv_draw_buf_destroy(buffer);
    return error == 0;
}

static int number(const char *text)
{
    char *end;
    long result = strtol(text, &end, 10);
    if(!*text || *end || result < 0 || result > 100000) return -1;
    return (int)result;
}

int main(int argc, char **argv)
{
    int width = LACON_WIDTH, height = LACON_HEIGHT, frames = 0, first_scene = 0;
    bool all = false, self_test = false;
    const char *output = NULL, *fbdev = "/dev/fb0";
    const char *assets = getenv("LACON_ASSET_DIR");
    for(int i = 1; i < argc; i++) {
        if(strcmp(argv[i], "--self-test") == 0) { self_test = all = true; }
        else if(strcmp(argv[i], "--all") == 0) all = true;
        else if(i + 1 < argc && strcmp(argv[i], "--frames") == 0) frames = number(argv[++i]);
        else if(i + 1 < argc && strcmp(argv[i], "--scene") == 0) first_scene = number(argv[++i]);
        else if(i + 1 < argc && strcmp(argv[i], "--width") == 0) width = number(argv[++i]);
        else if(i + 1 < argc && strcmp(argv[i], "--height") == 0) height = number(argv[++i]);
        else if(i + 1 < argc && strcmp(argv[i], "--output") == 0) output = argv[++i];
        else if(i + 1 < argc && strcmp(argv[i], "--assets") == 0) assets = argv[++i];
        else if(i + 1 < argc && strcmp(argv[i], "--fbdev") == 0) fbdev = argv[++i];
        else {
            fprintf(stderr, "Usage: %s [--scene 0..9 | --all | --self-test] [--frames N] [--output DIR] [--width W --height H] [--fbdev /dev/fb0] [--assets DIR]\n", argv[0]);
            return 2;
        }
    }
    if(all && frames == 0) frames = 120;
    if(width < 400 || height < 300 || width > 4096 || height > 2160 || frames < 0 ||
       first_scene < 0 || first_scene >= PG_SCENE_COUNT || (self_test && frames < 40) || (output && !frames)) {
        fprintf(stderr, "Invalid dimensions, scene or frames (self-test requires >=40; output requires finite frames).\n");
        return 2;
    }
    if(output && mkdir(output, 0755) != 0 && errno != EEXIST) { perror(output); return 2; }
    char asset_directory[4096];
    if(!assets) {
        ssize_t length = readlink("/proc/self/exe", asset_directory, sizeof(asset_directory) - 1);
        if(length < 0 || (size_t)length >= sizeof(asset_directory) - 1) {
            fprintf(stderr, "Cannot locate executable; specify --assets DIR.\n");
            return 2;
        }
        asset_directory[length] = 0;
        char *slash = strrchr(asset_directory, '/');
        if(!slash || (size_t)(slash - asset_directory) + sizeof("/assets") > sizeof(asset_directory)) return 2;
        strcpy(slash, "/assets");
        assets = asset_directory;
    }
    if(!pg_set_assets(assets)) { fprintf(stderr, "Asset path is too long.\n"); return 2; }
    signal(SIGINT, stop); signal(SIGTERM, stop);
    lv_init();
    lv_display_t *display = NULL;
#if LV_USE_SDL
    (void)fbdev;
    display = lv_sdl_window_create(width, height);
    if(!display) return 1;
    SDL_SetEventFilter(quit_filter, NULL);
    lv_sdl_window_set_title(display, "Lacon Playground - LVGL 9.5 C baseline");
    lv_sdl_window_set_resizeable(display, false);
#elif LV_USE_LINUX_FBDEV
    display = lv_linux_fbdev_create();
    if(!display || lv_linux_fbdev_set_file(display, fbdev) != LV_RESULT_OK) {
        fprintf(stderr, "Unable to open framebuffer %s\n", fbdev);
        lv_deinit();
        return 1;
    }
    /* The kernel, not the command line, defines the framebuffer dimensions. */
    width = lv_display_get_horizontal_resolution(display);
    height = lv_display_get_vertical_resolution(display);
#endif
    if(frames) lv_tick_set_cb(fixed_tick);
    lv_display_add_event_cb(display, render_event, LV_EVENT_RENDER_START, NULL);
    lv_display_add_event_cb(display, render_event, LV_EVENT_RENDER_READY, NULL);
    lv_group_t *group = lv_group_create();
    lv_group_set_default(group);
#if LV_USE_SDL
    lv_indev_t *mouse = lv_sdl_mouse_create();
    lv_indev_set_display(mouse, display);
    lv_indev_t *keys = lv_sdl_keyboard_create();
    lv_indev_set_group(keys, group);
#endif
    lv_obj_t *screen = lv_screen_active();
    selector = lv_dropdown_create(screen);
    lv_obj_set_pos(selector, 12, 8);
    lv_obj_set_size(selector, 330, 40);
    lv_dropdown_clear_options(selector);
    for(unsigned i = 0; i < PG_SCENE_COUNT; i++) lv_dropdown_add_option(selector, pg_scene_names[i], LV_DROPDOWN_POS_LAST);
    lv_obj_add_event_cb(selector, select_scene, LV_EVENT_VALUE_CHANGED, NULL);
    lv_obj_t *title = lv_label_create(screen);
    lv_label_set_text(title, "Lacon / original LVGL C / Esc to exit");
    lv_obj_align(title, LV_ALIGN_TOP_RIGHT, -15, 22);
    pg_init(screen);
    lv_timer_t *timer = lv_timer_create(update, 20, NULL);
    FILE *metrics = stdout;
    if(output) {
        char path[1024];
        snprintf(path, sizeof(path), "%s/metrics.csv", output);
        metrics = fopen(path, "w");
        if(!metrics) { perror(path); return 2; }
        snprintf(path, sizeof(path), "%s/structures.csv", output);
        FILE *sizes = fopen(path, "w");
        if(!sizes) { perror(path); return 2; }
        pg_write_sizes(sizes); fclose(sizes);
    }
    fprintf(metrics, "scene,frames,render_count,render_mean_us,render_max_us,updates,update_mean_us,alloc_calls,realloc_calls,free_calls,live_usable_bytes,peak_usable_bytes_to_date,maxrss_kib\n");
    bool ok = true;
    unsigned begin = all ? 0 : (unsigned)first_scene;
    unsigned end = all ? PG_SCENE_COUNT : begin + 1;
    for(unsigned selected = begin; running && selected < end; selected++) {
        lv_dropdown_set_selected(selector, selected);
        pg_show(selected);
        lv_timer_reset(timer);
        render_total = render_max = render_count = 0;
        pg_memory_t before = pg_memory();
        unsigned count = 0;
        while(running && (!frames || count < (unsigned)frames)) {
#if LV_USE_SDL
            if(self_test && selected == 0 && (count == 4 || count == 6)) {
                SDL_Event input = {0};
                input.type = count == 4 ? SDL_MOUSEBUTTONDOWN : SDL_MOUSEBUTTONUP;
                input.button.windowID = SDL_GetWindowID(lv_sdl_window_get_window(display));
                input.button.button = SDL_BUTTON_LEFT;
                input.button.x = 60; input.button.y = 100;
                SDL_PushEvent(&input);
            }
#endif
            if(frames) simulated_tick += 20;
            lv_timer_handler();
            count++;
            if(!frames) lv_delay_ms(5);
        }
        if(self_test && !pg_self_test()) ok = false;
        pg_memory_t after = pg_memory();
        struct rusage usage;
        getrusage(RUSAGE_SELF, &usage);
        fprintf(metrics, "%u,%u,%llu,%.3f,%.3f,%llu,%.3f,%llu,%llu,%llu,%zu,%zu,%ld\n",
                pg_current_scene(), count, (unsigned long long)render_count,
                render_count ? (double)render_total / render_count / 1000 : 0, render_max / 1000.0,
                (unsigned long long)pg_updates(), pg_updates() ? (double)pg_update_ns() / pg_updates() / 1000 : 0,
                (unsigned long long)(after.allocations - before.allocations),
                (unsigned long long)(after.reallocations - before.reallocations),
                (unsigned long long)(after.frees - before.frees), after.live, after.peak, usage.ru_maxrss);
        if(output && !capture(output, selected)) { fprintf(stderr, "Snapshot failed: %u\n", selected); ok = false; }
        /* Upstream snapshot leaves the SW mask cache for the next refresh.
         * A normal refresh drains it, including after the last snapshot. */
        if(output) lv_refr_now(display);
    }
    lv_timer_delete(timer);
    pg_cleanup();
    lv_group_set_default(NULL);
    lv_group_delete(group);
    lv_deinit();
    pg_memory_t final = pg_memory();
    if(final.live || final.failures) ok = false;
    fprintf(stderr, "LVGL allocator after deinit: live=%zu failures=%llu; %s\n", final.live,
            (unsigned long long)final.failures, ok ? "PASS" : "FAIL");
    if(output) fclose(metrics);
    return ok ? 0 : 1;
}
