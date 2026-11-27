#include "lacon.h"
#include "fixture.h"
#include "capture.h"
#include "allocation.h"
#include <SDL.h>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <sys/stat.h>
#include <time.h>
using namespace lacon;
#define CHECK(x) do { if(!(x)) { std::fprintf(stderr,"FAIL %d: %s\n",__LINE__,#x); std::abort(); } } while(0)
static unsigned deaths,clicks;
static bool test_mode;
static Style *tested_style;
class Custom : public Object {
public:
    static Custom *create(Display &d,Object *parent) {
        Custom *o=new Custom(d); if(o && !o->finish(parent)) { delete o;return nullptr; }return o;
    }
protected:
    explicit Custom(Display &d) : Object(d) {}
    ~Custom() override { ++deaths; }
    void draw(lv_layer_t *layer) override {
        if(test_mode) {
            CHECK(!destroy()); CHECK(!frame(0,0,5,5));
            CHECK(!tested_style->number(LV_STYLE_OPA,1));
        }
        Object::draw(layer);lv_area_t area=bounds();custom_draw(layer,&area);
    }
};
static void clicked(Event &event,void *context)
{
    ++clicks;
    CHECK(!event.target->destroy()); // explicit rejection, object remains usable
    CHECK(static_cast<Label *>(context)->text("Clicked"));
}
static uint64_t now_ns() { timespec t;clock_gettime(CLOCK_MONOTONIC,&t);return (uint64_t)t.tv_sec*1000000000+t.tv_nsec; }
int main(int argc,char **argv)
{
    bool test=false,headless=false;const char *output=nullptr;
    for(int i=1;i<argc;++i) {
        if(!strcmp(argv[i],"--test")) test=true;
        else if(!strcmp(argv[i],"--headless")) headless=true;
        else if(!strcmp(argv[i],"--output") && i+1<argc) output=argv[++i];
        else return 2;
    }
    if(headless && !test) return 2;
    test_mode=test;
    if(output) mkdir(output,0755);
    SDL_Window *window=nullptr;
    SDL_Renderer *renderer=nullptr;
    SDL_Texture *texture=nullptr;
    if(!headless) {
        CHECK(SDL_Init(SDL_INIT_VIDEO)==0);
        window=SDL_CreateWindow("Lacon native C++ experiment",0,0,800,480,0);CHECK(window);
        renderer=SDL_CreateRenderer(window,-1,SDL_RENDERER_SOFTWARE);CHECK(renderer);
        texture=SDL_CreateTexture(renderer,SDL_PIXELFORMAT_ARGB8888,SDL_TEXTUREACCESS_STREAMING,800,480);CHECK(texture);
    }
    init_image();
    {
        Display display(800,480);CHECK(display.valid());
        Style white,blue,orange,transparent,group;
        tested_style=&blue;
        CHECK(white.color(LV_STYLE_BG_COLOR,0xffffff));CHECK(white.number(LV_STYLE_BG_OPA,255));
        CHECK(blue.color(LV_STYLE_BG_COLOR,0x306b90));CHECK(blue.number(LV_STYLE_BG_OPA,255));
        CHECK(blue.number(LV_STYLE_RADIUS,12));CHECK(blue.number(LV_STYLE_BORDER_WIDTH,2));CHECK(blue.color(LV_STYLE_BORDER_COLOR,0x18354a));
        CHECK(orange.color(LV_STYLE_BG_COLOR,0xe59037));CHECK(orange.number(LV_STYLE_BG_OPA,255));
        CHECK(group.color(LV_STYLE_BG_COLOR,0x306b90));CHECK(group.number(LV_STYLE_BG_OPA,255));
        CHECK(transparent.number(LV_STYLE_BG_OPA,0));
        auto before_tree=allocation_stats();
        Object *root=Object::create(display);CHECK(root);CHECK(root->frame(0,0,800,480));CHECK(root->style(&white));
        Object *panel=Object::create(display,root);CHECK(panel);CHECK(panel->frame(20,20,230,170));CHECK(panel->style(&group));
        Object *a=Object::create(display,panel);CHECK(a);CHECK(a->frame(100,80,180,120));CHECK(a->style(&orange));
        Object *b=Object::create(display,panel);CHECK(b);CHECK(b->frame(60,50,110,70));CHECK(b->style(&blue));
        Button *button=Button::create(display,root);CHECK(button);CHECK(button->frame(300,30,180,60));CHECK(button->style(&blue));
        Label *caption=Label::create(display,button,"Click me");CHECK(caption);CHECK(caption->frame(12,20,150,25));CHECK(caption->style(&transparent));
        CHECK(button->onClick(clicked,caption));
        Label *label=Label::create(display,root,"Native C++17 / preserved C renderer");CHECK(label);CHECK(label->frame(30,230,600,30));
        Image *image=Image::create(display,root,&image_source);CHECK(image);CHECK(image->frame(300,130,32,32));
        Custom *custom=Custom::create(display,root);CHECK(custom);CHECK(custom->frame(30,300,500,100));
        auto tree=allocation_stats();
        std::printf("tree_usable_bytes=%zu tree_alloc=%zu tree_realloc=%zu\n",tree.live-before_tree.live,tree.allocations-before_tree.allocations,tree.reallocations-before_tree.reallocations);
        if(test) {
            allocation_fail_after(0); CHECK(Object::create(display,root)==nullptr);
            allocation_fail_after(1); CHECK(Object::create(display,root)==nullptr);
            CHECK(root->childCount()==5); CHECK(allocation_stats().live==tree.live);
        }
        CHECK(root->childCount()==5); CHECK(panel->child(0)==a);CHECK(panel->child(2)==nullptr);
        bool running=true, pointer_down=false;unsigned scene=0;uint64_t render_ns=0;unsigned renders=0;
        while(running) {
            SDL_Event e;
            while(!headless && SDL_PollEvent(&e)) {
                if(e.type==SDL_QUIT || (e.type==SDL_KEYDOWN && e.key.keysym.sym==SDLK_ESCAPE)) running=false;
                if(e.type==SDL_MOUSEBUTTONDOWN && e.button.button==SDL_BUTTON_LEFT) pointer_down=true;
                if(e.type==SDL_MOUSEBUTTONUP && e.button.button==SDL_BUTTON_LEFT) {
                    if(pointer_down) display.click(e.button.x,e.button.y);
                    pointer_down=false;
                }
            }
            uint64_t begin=now_ns();CHECK(display.refresh());render_ns+=now_ns()-begin;++renders;
            const lv_draw_buf_t *buffer=display.buffer();
            if(!headless) {
                SDL_UpdateTexture(texture,nullptr,buffer->data,buffer->header.stride);SDL_RenderCopy(renderer,texture,nullptr,nullptr);SDL_RenderPresent(renderer);
            }
            if(output) CHECK(capture(buffer,output,scene));
            if(test) {
                // Compare incremental refresh with a full redraw at identical input.
                size_t size=(size_t)buffer->header.stride*buffer->header.h;
                void *saved=malloc(size);CHECK(saved);memcpy(saved,buffer->data,size);
                CHECK(root->invalidate());CHECK(display.refresh());CHECK(!memcmp(saved,buffer->data,size));free(saved);
                if(scene==0) { CHECK(group.number(LV_STYLE_OPA_LAYERED,128));CHECK(panel->stylesChanged()); }
                else if(scene==1) {
                    CHECK(panel->frame(40,40,210,150));CHECK(a->front());CHECK(b->visible(false));
                    CHECK(label->text("Changed text"));CHECK(image->frame(430,160,32,32));
                    Object *subtree=Object::create(display,root);CHECK(subtree);CHECK(Custom::create(display,subtree));CHECK(subtree->destroy());CHECK(deaths==1);
                    if(headless) CHECK(display.click(340,55));
                    else {
                        SDL_Event click{};click.type=SDL_MOUSEBUTTONDOWN;click.button.button=SDL_BUTTON_LEFT;
                        click.button.x=340;click.button.y=55;CHECK(SDL_PushEvent(&click)==1);
                        click.type=SDL_MOUSEBUTTONUP;CHECK(SDL_PushEvent(&click)==1);
                    }
                }
                else { CHECK(clicks==1);running=false; }
                ++scene;
            }
            else SDL_Delay(16);
        }
        std::printf("Object=%zu Label=%zu Button=%zu Image=%zu render_mean_us=%.3f\n",sizeof(Object),sizeof(Label),sizeof(Button),sizeof(Image),renders ? render_ns/1000.0/renders:0);
        CHECK(root->destroy());CHECK(display.screen()==nullptr);CHECK(deaths==2);
    }
    CHECK(allocation_stats().live==0);
    std::printf("allocator_live=%zu peak=%zu\n",allocation_stats().live,allocation_stats().peak);
    if(!headless) {
        SDL_DestroyTexture(texture);SDL_DestroyRenderer(renderer);SDL_DestroyWindow(window);SDL_Quit();
    }
    return 0;
}
