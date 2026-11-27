/* Same fixed descriptor inputs for native and upstream C object dispatch. */
#include "lvgl.h"
#include "src/draw/lv_draw_private.h"
#include "src/draw/sw/lv_draw_sw.h"
#include "capture.h"
#include "allocation.h"
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <sys/stat.h>
#if defined(LACON_CPP_CORE) && LACON_CPP_CORE
#include "lacon.h"
#endif

#define CHECK(x) do { if(!(x)) { std::fprintf(stderr,"FAIL %d: %s\n",__LINE__,#x); std::abort(); } } while(0)
static unsigned hooks, executed;
static const unsigned expected[] = {9, 10, 11, 12};
static bool in_hook;

static void trace(lv_draw_task_t *task)
{
    auto *base = static_cast<lv_draw_dsc_base_t *>(task->draw_dsc);
    if(!base->id1) return;
    CHECK(!in_hook);
    CHECK(executed < 4 && base->id1 == expected[executed++]);
    CHECK(base->id2 == 7);
    std::printf("execute id=%u part=%u area=%d,%d,%d,%d clip=%d,%d,%d,%d\n",
        base->id1,base->id2,task->area.x1,task->area.y1,task->area.x2,task->area.y2,
        task->clip_area.x1,task->clip_area.y1,task->clip_area.x2,task->clip_area.y2);
}
extern "C" {
void __real_lv_draw_sw_fill(lv_draw_task_t *, const lv_draw_fill_dsc_t *, const lv_area_t *);
void __wrap_lv_draw_sw_fill(lv_draw_task_t *task, const lv_draw_fill_dsc_t *dsc, const lv_area_t *area)
{
    trace(task);
    __real_lv_draw_sw_fill(task,dsc,area);
}
void __real_lv_draw_sw_label(lv_draw_task_t *, const lv_draw_label_dsc_t *, const lv_area_t *);
void __wrap_lv_draw_sw_label(lv_draw_task_t *task, const lv_draw_label_dsc_t *dsc, const lv_area_t *area)
{
    trace(task);
    if(dsc->base.id1==11) CHECK(!std::strcmp(dsc->text,"cell 7"));
    __real_lv_draw_sw_label(task,dsc,area);
}
}

static void task_added(lv_draw_task_t *task)
{
    auto *base = static_cast<lv_draw_dsc_base_t *>(task->draw_dsc);
    if(!base->id1) return;
    CHECK(!in_hook && base->id1 != 11); // generated label must not recurse
    in_hook = true;
    ++hooks;
    CHECK(base->layer == task->target_layer && base->id2 == 7);
    std::printf("hook id=%u part=%u\n",base->id1,base->id2);
    if(base->id1 == 10) {
        CHECK(executed == 1);
        auto *original = lv_draw_task_get_label_dsc(task);
        CHECK(original);
        original->color = lv_color_hex(0xffffff);
        char text[32];
        std::snprintf(text,sizeof(text),"cell %u",base->id2);
        lv_draw_label_dsc_t label;
        lv_draw_label_dsc_init(&label);
        label.base.id1=11; label.base.id2=7;
        label.base.obj=base->obj;
        label.text=text; label.text_local=1;
        label.color=lv_color_hex(0xffffff);
        lv_area_t area={64,4,120,30};
        lv_draw_label(base->layer,&label,&area);
        CHECK(task->state == LV_DRAW_TASK_STATE_WAITING && executed == 1);
        CHECK(task->next && task->next->state == LV_DRAW_TASK_STATE_WAITING);
        auto *copy=lv_draw_task_get_label_dsc(task->next);
        CHECK(copy && copy->text != text && !std::strcmp(copy->text,text));
        std::memset(text,'X',sizeof(text));
        CHECK(!std::strcmp(copy->text,"cell 7"));
    }
    in_hook = false;
}
static void draw(lv_layer_t *layer, lv_obj_t *owner)
{
    lv_draw_rect_dsc_t rect;
    lv_draw_rect_dsc_init(&rect);
    rect.base.obj=owner; rect.base.id1=9; rect.base.id2=7;
    rect.bg_color=lv_color_hex(0x306b90);
    lv_area_t area={0,0,127,63};
    lv_draw_rect(layer,&rect,&area);
    lv_draw_label_dsc_t label;
    lv_draw_label_dsc_init(&label);
    label.base.obj=owner; label.base.id1=10; label.base.id2=7;
    label.text="value"; label.color=lv_color_hex(0xff0000);
    area={4,4,60,30};
    lv_draw_label(layer,&label,&area);
    rect.base.id1=12; rect.bg_color=lv_color_hex(0xe59037);
    area={20,20,80,40}; // overlaps label: order matters to the pixels
    lv_draw_rect(layer,&rect,&area);
}
#if defined(LACON_CPP_CORE) && LACON_CPP_CORE
class Probe : public lacon::Object {
public:
    static Probe *create(lacon::Display &display) {
        Probe *o=new Probe(display);
        if(o && !o->finish(nullptr)) { delete o; return nullptr; }
        return o;
    }
protected:
    explicit Probe(lacon::Display &display) : Object(display) {}
    void draw(lv_layer_t *layer) override { ::draw(layer,nullptr); }
    void drawTaskAdded(lv_draw_task_t *task) override {
        CHECK(!destroy()); CHECK(!frame(0,0,1,1));
        CHECK(!parent());
        task_added(task);
    }
};
#else
static void flush(lv_display_t *display,const lv_area_t *,uint8_t *) { lv_display_flush_ready(display); }
static void event(lv_event_t *e)
{
    if(lv_event_get_code(e)==LV_EVENT_DRAW_MAIN) draw(lv_event_get_layer(e),lv_event_get_target_obj(e));
    else if(lv_event_get_code(e)==LV_EVENT_DRAW_TASK_ADDED) task_added(static_cast<lv_draw_task_t *>(lv_event_get_param(e)));
}
#endif
int main(int argc,char **argv)
{
    CHECK(argc <= 2);
    if(argc==2) mkdir(argv[1],0755);
#if defined(LACON_CPP_CORE) && LACON_CPP_CORE
    {
        lacon::Display display(128,64); CHECK(display.valid());
        Probe *root=Probe::create(display); CHECK(root);
        CHECK(root->frame(0,0,128,64));
        CHECK(display.refresh());
        if(argc==2) CHECK(capture(display.buffer(),argv[1],0));
        CHECK(root->destroy());
    }
#else
    lv_init();
    lv_display_t *display=lv_display_create(128,64); CHECK(display);
    lv_display_set_color_format(display,LV_COLOR_FORMAT_XRGB8888);
    lv_draw_buf_t *buffer=lv_draw_buf_create(128,64,LV_COLOR_FORMAT_XRGB8888,0); CHECK(buffer);
    lv_draw_buf_clear(buffer,nullptr);
    lv_display_set_draw_buffers(display,buffer,nullptr);
    lv_display_set_render_mode(display,LV_DISPLAY_RENDER_MODE_DIRECT);
    lv_display_set_flush_cb(display,flush);
    lv_obj_t *root=lv_screen_active();
    lv_obj_remove_style_all(root);
    lv_obj_set_style_bg_color(root,lv_color_hex(0xffffff),0);
    lv_obj_set_style_bg_opa(root,255,0);
    lv_obj_add_flag(root,LV_OBJ_FLAG_SEND_DRAW_TASK_EVENTS);
    lv_obj_add_event_cb(root,event,LV_EVENT_ALL,nullptr);
    lv_refr_now(display);
    if(argc==2) CHECK(capture(buffer,argv[1],0));
    lv_display_delete(display); lv_draw_buf_destroy(buffer); lv_deinit();
#endif
    CHECK(hooks==3 && executed==4);
    CHECK(allocation_stats().live==0);
    std::puts("PASS: hooks=3 executions=4 allocator_live=0");
}
