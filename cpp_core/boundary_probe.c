#include "runtime.h"
int main(void)
{
    lacon_render_init(64, 64);
    lv_draw_buf_t *buffer = lv_draw_buf_create(64,64,LV_COLOR_FORMAT_XRGB8888,0);
    if(!buffer) return 1;
    lv_area_t area = {0,0,63,63};
    lv_layer_t *layer = lacon_render_begin(buffer, &area);
    lv_draw_rect_dsc_t rect;
    lv_draw_rect_dsc_init(&rect);
    rect.bg_color = lv_color_hex(0x123456);
    lv_draw_rect(layer, &rect, &area);
    lacon_render_end();
    int failed=0;
    for(unsigned y=0;y<64;++y) for(unsigned x=0;x<64;++x) {
        const uint8_t *pixel=buffer->data+y*buffer->header.stride+x*4;
        if(pixel[0]!=0x56 || pixel[1]!=0x34 || pixel[2]!=0x12) failed=1;
    }
    lv_draw_buf_destroy(buffer);
    lacon_render_deinit();
    return failed;
}
