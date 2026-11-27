#ifndef LACON_FIXTURE_H
#define LACON_FIXTURE_H
#include "lvgl.h"
/* Fixed comparison data, not a scene/plugin framework. */
static uint32_t pixels[32*32];
static lv_image_dsc_t image_source;
static void init_image(void)
{
    for(unsigned y=0;y<32;++y) for(unsigned x=0;x<32;++x)
        pixels[y*32+x]=0xff000000u | (((x/8+y/8)%2) ? 0xe99a38u : 0x307ac0u);
    lv_memzero(&image_source,sizeof(image_source));
    image_source.header.magic=LV_IMAGE_HEADER_MAGIC;
    image_source.header.cf=LV_COLOR_FORMAT_ARGB8888;
    image_source.header.w=32; image_source.header.h=32; image_source.header.stride=128;
    image_source.data_size=sizeof(pixels); image_source.data=(const uint8_t *)pixels;
}
static void custom_draw(lv_layer_t *layer,const lv_area_t *area)
{
    lv_draw_rect_dsc_t rect; lv_draw_rect_dsc_init(&rect);
    rect.bg_color=lv_color_hex(0x289aab); rect.radius=12;
    lv_area_t a={area->x1+10,area->y1+10,area->x1+160,area->y1+65};
    lv_draw_rect(layer,&rect,&a);
    lv_draw_line_dsc_t line; lv_draw_line_dsc_init(&line);
    line.color=lv_color_hex(0xe6ac30); line.width=3;
    line.p1.x=area->x1; line.p1.y=area->y2;
    line.p2.x=area->x2; line.p2.y=area->y1;
    lv_draw_line(layer,&line);
}
#endif
