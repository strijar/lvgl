#include "lvgl.h"
#include "../fixture.h"
#include "../capture.h"
#include <sys/stat.h>
#include <time.h>
#define CHECK(x) do { if(!(x)) { fprintf(stderr,"FAIL line %d: %s\n",__LINE__,#x); abort(); } } while(0)
static void flush(lv_display_t *d,const lv_area_t *a,uint8_t *p) { (void)a;(void)p;lv_display_flush_ready(d); }
static void custom(lv_event_t *e) { lv_area_t area;lv_obj_get_coords(lv_event_get_target(e),&area);custom_draw(lv_event_get_layer(e),&area); }
static void click(lv_event_t *e) { lv_label_set_text(lv_event_get_user_data(e),"Clicked"); }
static void setup(lv_obj_t *o,int x,int y,int w,int h,lv_style_t *style)
{
    lv_obj_remove_style_all(o);lv_obj_remove_flag(o,LV_OBJ_FLAG_SCROLLABLE);
    lv_obj_set_pos(o,x,y);lv_obj_set_size(o,w,h);if(style) lv_obj_add_style(o,style,0);
}
static uint64_t now_ns(void) { struct timespec t;clock_gettime(CLOCK_MONOTONIC,&t);return (uint64_t)t.tv_sec*1000000000+t.tv_nsec; }
int main(int argc,char **argv)
{
    if(argc!=2) return 2;
    mkdir(argv[1],0755);lv_init();init_image();
    lv_display_t *d=lv_display_create(800,480);lv_display_set_color_format(d,LV_COLOR_FORMAT_XRGB8888);
    lv_draw_buf_t *buffer=lv_draw_buf_create(800,480,LV_COLOR_FORMAT_XRGB8888,0);CHECK(buffer);
    lv_display_set_draw_buffers(d,buffer,NULL);lv_display_set_render_mode(d,LV_DISPLAY_RENDER_MODE_DIRECT);lv_display_set_flush_cb(d,flush);
    lv_style_t white,blue,orange,transparent,group;
    lv_style_init(&white);lv_style_init(&blue);lv_style_init(&orange);lv_style_init(&transparent);lv_style_init(&group);
    lv_style_set_bg_color(&white,lv_color_hex(0xffffff));lv_style_set_bg_opa(&white,255);
    lv_style_set_bg_color(&blue,lv_color_hex(0x306b90));lv_style_set_bg_opa(&blue,255);lv_style_set_radius(&blue,12);
    lv_style_set_border_width(&blue,2);lv_style_set_border_color(&blue,lv_color_hex(0x18354a));
    lv_style_set_bg_color(&orange,lv_color_hex(0xe59037));lv_style_set_bg_opa(&orange,255);
    lv_style_set_bg_color(&group,lv_color_hex(0x306b90));lv_style_set_bg_opa(&group,255);
    lv_style_set_bg_opa(&transparent,0);
    lv_obj_t *root=lv_screen_active();setup(root,0,0,800,480,&white);
    lv_obj_t *panel=lv_obj_create(root);setup(panel,20,20,230,170,&group);
    lv_obj_t *a=lv_obj_create(panel);setup(a,100,80,180,120,&orange);
    lv_obj_t *b=lv_obj_create(panel);setup(b,60,50,110,70,&blue);
    lv_obj_t *button=lv_button_create(root);setup(button,300,30,180,60,&blue);
    lv_obj_t *caption=lv_label_create(button);lv_label_set_text(caption,"Click me");setup(caption,10,18,150,25,&transparent);
    lv_obj_add_event_cb(button,click,LV_EVENT_CLICKED,caption);
    lv_obj_t *label=lv_label_create(root);lv_label_set_text(label,"Native C++17 / preserved C renderer");setup(label,30,230,600,30,NULL);
    lv_obj_t *image=lv_image_create(root);lv_image_set_src(image,&image_source);setup(image,300,130,32,32,NULL);
    lv_obj_t *widget=lv_obj_create(root);setup(widget,30,300,500,100,NULL);lv_obj_add_event_cb(widget,custom,LV_EVENT_DRAW_MAIN,NULL);
    uint64_t elapsed=0;
    for(unsigned scene=0;scene<3;++scene) {
        uint64_t start=now_ns();lv_refr_now(d);elapsed+=now_ns()-start;
        CHECK(capture(buffer,argv[1],scene));
        if(scene==0) { lv_style_set_opa_layered(&group,128);lv_obj_report_style_change(&group); }
        if(scene==1) {
            lv_obj_set_pos(panel,40,40);lv_obj_set_size(panel,210,150);lv_obj_move_foreground(a);lv_obj_add_flag(b,LV_OBJ_FLAG_HIDDEN);
            lv_label_set_text(label,"Changed text");lv_obj_set_pos(image,430,160);lv_obj_send_event(button,LV_EVENT_CLICKED,NULL);
        }
    }
    printf("C reference render_mean_us=%.3f\n",elapsed/3000.0);
    lv_obj_clean(root);lv_obj_remove_style_all(root);
    lv_style_reset(&white);lv_style_reset(&blue);lv_style_reset(&orange);lv_style_reset(&group);lv_style_reset(&transparent);
    lv_display_delete(d);lv_draw_buf_destroy(buffer);lv_deinit();return 0;
}
