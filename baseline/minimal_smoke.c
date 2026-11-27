/* Standalone C link/lifecycle check for the driver-free profile. */
#include "lvgl.h"
int main(void)
{
    lv_init();
    lv_display_t *display = lv_display_create(800, 480);
    lv_obj_t *label = lv_label_create(lv_display_get_screen_active(display));
    lv_label_set_text(label, "Minimal C link");
    lv_deinit();
    return 0;
}
