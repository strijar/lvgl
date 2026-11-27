/* Native object experiment. Renderer algorithms retain LVGL copyright/license. */
#include "lacon.h"
#include "runtime.h"
#include "src/draw/lv_draw_private.h"
#include "src/draw/lv_draw_rect.h"
#include "src/draw/lv_draw_label.h"
#include "src/draw/lv_draw_image.h"
#include "src/stdlib/lv_mem.h"
#include "src/stdlib/lv_string.h"
#include <cstdlib>
#include "src/misc/lv_area_private.h"

namespace lacon {
static bool active;
static bool render_active;
Style::Style() { lv_style_init(&data_); }
Style::~Style() { lv_style_reset(&data_); }
bool Style::set(lv_style_prop_t p, lv_style_value_t v)
{
    if(render_active) return false;
    switch(p) {
    case LV_STYLE_BG_COLOR: case LV_STYLE_BG_OPA: case LV_STYLE_BORDER_COLOR:
    case LV_STYLE_BORDER_WIDTH: case LV_STYLE_BORDER_OPA: case LV_STYLE_RADIUS:
    case LV_STYLE_TEXT_COLOR: case LV_STYLE_TEXT_FONT: case LV_STYLE_TEXT_OPA:
    case LV_STYLE_OPA: case LV_STYLE_OPA_LAYERED:
        lv_style_set_prop(&data_, p, v); return true;
    default: return false;
    }
}
bool Style::color(lv_style_prop_t p, uint32_t rgb) { lv_style_value_t v{}; v.color = lv_color_hex(rgb); return set(p,v); }
bool Style::number(lv_style_prop_t p, int32_t n) { lv_style_value_t v{}; v.num = n; return set(p,v); }
bool Style::font(const lv_font_t *f) { if(!f) return false; lv_style_value_t v{}; v.ptr = f; return set(LV_STYLE_TEXT_FONT,v); }

void *Object::operator new(size_t size) noexcept { return lv_malloc(size); }
void Object::operator delete(void *ptr) noexcept { lv_free(ptr); }
Object::Object(Display &d) : display_(d), parent_(nullptr), children_(nullptr), style_(nullptr),
    callback_(nullptr), context_(nullptr), bounds_{0,0,-1,-1}, count_(0), hidden_(false), attached_(false) {}
Object::~Object()
{
    // A failed finish() must be able to destroy its unpublished object.
    if(attached_ && (display_.rendering_ || display_.event_depth_)) std::abort();
    while(count_) delete children_[count_-1];
    lv_free(children_);
    if(parent_) {
        unsigned i=0;
        while(parent_->children_[i] != this) ++i;
        lv_memmove(parent_->children_+i, parent_->children_+i+1, (parent_->count_-i-1)*sizeof(Object *));
        --parent_->count_;
        if(!parent_->count_) { lv_free(parent_->children_); parent_->children_=nullptr; }
    }
    else if(display_.root_ == this) display_.root_=nullptr;
}
bool Object::finish(Object *parent)
{
    if(attached_ || !display_.valid() || display_.rendering_ || display_.event_depth_) return false;
    if(parent) {
        if(&parent->display_ != &display_ || !parent->attached_ || parent->count_ == 65535) return false;
        auto **items = static_cast<Object **>(lv_realloc(parent->children_, (parent->count_+1)*sizeof(Object *)));
        if(!items) return false;
        parent->children_=items;
        parent->children_[parent->count_++]=this;
        parent_=parent;
    }
    else {
        if(display_.root_) return false;
        display_.root_=this;
    }
    attached_=true;
    return true;
}
Object *Object::create(Display &d, Object *p)
{
    Object *o=new Object(d);
    if(o && !o->finish(p)) { delete o; return nullptr; }
    return o;
}
bool Object::destroy()
{
    if(display_.rendering_ || display_.event_depth_) return false;
    invalidate(); delete this; return true;
}
Object *Object::child(unsigned i) const { return i<count_ ? children_[i] : nullptr; }
bool Object::canChange() const { return attached_ && !display_.rendering_; }
void Object::translate(int dx, int dy)
{
    bounds_.x1+=dx; bounds_.x2+=dx; bounds_.y1+=dy; bounds_.y2+=dy;
    for(unsigned i=0;i<count_;++i) children_[i]->translate(dx,dy);
}
bool Object::frame(int x,int y,int w,int h)
{
    if(!canChange() || w<=0 || h<=0 || w>4096 || h>4096 || x < -4096 || x>4096 || y < -4096 || y>4096) return false;
    invalidate();
    int ax=x+(parent_ ? parent_->bounds_.x1:0), ay=y+(parent_ ? parent_->bounds_.y1:0);
    translate(ax-bounds_.x1,ay-bounds_.y1);
    bounds_.x2=ax+w-1; bounds_.y2=ay+h-1;
    return invalidate();
}
bool Object::visible(bool v) { if(!canChange()) return false; invalidate(); hidden_=!v; return invalidate(); }
bool Object::front()
{
    if(!canChange() || !parent_) return false;
    unsigned i=0; while(parent_->children_[i]!=this) ++i;
    lv_memmove(parent_->children_+i,parent_->children_+i+1,(parent_->count_-i-1)*sizeof(Object *));
    parent_->children_[parent_->count_-1]=this; return invalidate();
}
bool Object::back()
{
    if(!canChange() || !parent_) return false;
    unsigned i=0; while(parent_->children_[i]!=this) ++i;
    lv_memmove(parent_->children_+1,parent_->children_,i*sizeof(Object *));
    parent_->children_[0]=this; return invalidate();
}
bool Object::style(const Style *s) { if(!canChange()) return false; style_=s; return invalidate(); }
bool Object::stylesChanged() { return invalidate(); }
bool Object::invalidate() { if(!canChange()) return false; display_.invalidate(bounds_); return true; }
bool Object::onClick(EventCallback cb, void *ctx) { if(!canChange()) return false; callback_=cb; context_=ctx; return true; }
lv_style_value_t Object::value(lv_style_prop_t p) const
{
    lv_style_value_t v{};
    if(style_ && lv_style_get_prop(&style_->data_,p,&v)==LV_STYLE_RES_FOUND) return v;
    if(parent_ && (p==LV_STYLE_TEXT_FONT || p==LV_STYLE_TEXT_COLOR || p==LV_STYLE_TEXT_OPA)) return parent_->value(p);
    return lv_style_prop_get_default(p);
}
void Object::draw(lv_layer_t *layer)
{
    lv_draw_rect_dsc_t d; lv_draw_rect_dsc_init(&d);
    d.bg_color=value(LV_STYLE_BG_COLOR).color; d.bg_opa=value(LV_STYLE_BG_OPA).num;
    d.radius=value(LV_STYLE_RADIUS).num;
    d.border_color=value(LV_STYLE_BORDER_COLOR).color; d.border_width=value(LV_STYLE_BORDER_WIDTH).num;
    d.border_opa=value(LV_STYLE_BORDER_OPA).num;
    lv_draw_rect(layer,&d,&bounds_);
}
void Object::event(Event &) {}
void Object::drawTaskAdded(lv_draw_task_t *) {}
void Object::taskAdded(void *context, lv_draw_task_t *task)
{
    static_cast<Object *>(context)->drawTaskAdded(task);
}
bool Object::covers(const lv_area_t &area) const
{
    return lv_area_is_in(&area,&bounds_,value(LV_STYLE_RADIUS).num) &&
        value(LV_STYLE_BG_OPA).num>=LV_OPA_MAX && value(LV_STYLE_OPA).num>=LV_OPA_MAX;
}
Object *Object::topCover(const lv_area_t &area)
{
    if(hidden_ || !lv_area_is_in(&area,&bounds_,0) || value(LV_STYLE_OPA_LAYERED).num<LV_OPA_MAX || value(LV_STYLE_OPA).num<LV_OPA_MAX) return nullptr;
    for(unsigned i=count_;i>0;--i) { Object *o=children_[i-1]->topCover(area); if(o) return o; }
    return covers(area) ? this : nullptr;
}
Object *Object::hit(int x,int y)
{
    if(hidden_ || x<bounds_.x1 || x>bounds_.x2 || y<bounds_.y1 || y>bounds_.y2) return nullptr;
    for(unsigned i=count_;i>0;--i) { Object *o=children_[i-1]->hit(x,y); if(o) return o; }
    return callback_ ? this : nullptr;
}

Label::Label(Display &d) : Object(d),text_(nullptr) {}
Label::~Label() { lv_free(text_); }
Label *Label::create(Display &d,Object *p,const char *t)
{
    if(!t) return nullptr;
    Label *o=new Label(d);
    if(!o) return nullptr;
    size_t n=lv_strlen(t)+1; o->text_=static_cast<char *>(lv_malloc(n));
    if(!o->text_) { delete o; return nullptr; }
    lv_memcpy(o->text_,t,n);
    if(!o->finish(p)) { delete o; return nullptr; }
    return o;
}
bool Label::text(const char *t)
{
    if(!t || !canChange()) return false;
    size_t n=lv_strlen(t)+1; char *copy=static_cast<char *>(lv_malloc(n));
    if(!copy) return false;
    lv_memcpy(copy,t,n); lv_free(text_); text_=copy; return invalidate();
}
void Label::draw(lv_layer_t *layer)
{
    Object::draw(layer);
    lv_draw_label_dsc_t d; lv_draw_label_dsc_init(&d);
    d.text=text_; d.font=static_cast<const lv_font_t *>(value(LV_STYLE_TEXT_FONT).ptr);
    d.color=value(LV_STYLE_TEXT_COLOR).color; d.opa=value(LV_STYLE_TEXT_OPA).num;
    lv_area_t area=bounds(); lv_draw_label(layer,&d,&area);
}
Button::Button(Display &d) : Object(d) {}
Button *Button::create(Display &d,Object *p) { Button *o=new Button(d); if(o && !o->finish(p)) { delete o; return nullptr; } return o; }
void Button::event(Event &e) { Object::event(e); }
Image::Image(Display &d) : Object(d),source_(nullptr) {}
Image *Image::create(Display &d,Object *p,const lv_image_dsc_t *s)
{
    if(!s) return nullptr;
    Image *o=new Image(d); if(!o) return nullptr;
    o->source_=s; if(!o->finish(p)) { delete o; return nullptr; } return o;
}
bool Image::source(const lv_image_dsc_t *s) { if(!s || !canChange()) return false; source_=s; return invalidate(); }
bool Image::covers(const lv_area_t &area) const
{
    if(!source_ || lv_color_format_has_alpha(static_cast<lv_color_format_t>(source_->header.cf))) return false;
    lv_area_t image_area=bounds();
    image_area.x2=image_area.x1+source_->header.w-1;
    image_area.y2=image_area.y1+source_->header.h-1;
    return lv_area_is_in(&area,&image_area,0);
}
void Image::draw(lv_layer_t *layer)
{
    Object::draw(layer);
    lv_draw_image_dsc_t d; lv_draw_image_dsc_init(&d); d.src=source_;
    lv_area_t area=bounds(); area.x2=area.x1+source_->header.w-1; area.y2=area.y1+source_->header.h-1;
    lv_draw_image(layer,&d,&area);
}

/* Adapted from lv_obj_redraw/lv_obj_refr: rectangular clipping, forward child
 * traversal and simple opacity layers. Unsupported transform/overflow branches
 * are not exposed by the experiment. No alternate pixel implementation. */
void Object::redraw(lv_layer_t *layer)
{
    lv_area_t saved=layer->_clip_area, clip;
    if(!lv_area_intersect(&clip,&saved,&bounds_)) return;
    layer->_clip_area=clip;
    lacon_render_set_task_hook(taskAdded, this);
    draw(layer);
    lacon_render_set_task_hook(nullptr, nullptr);
    for(unsigned i=0;i<count_;++i) children_[i]->refresh(layer);
    layer->_clip_area=saved;
}
void Object::refresh(lv_layer_t *layer)
{
    if(hidden_) return;
    lv_opa_t group=value(LV_STYLE_OPA_LAYERED).num;
    if(group<=LV_OPA_MIN) return;
    lv_opa_t saved=layer->opa;
    layer->opa=LV_OPA_MIX2(saved,value(LV_STYLE_OPA).num);
    if(group>=LV_OPA_MAX) redraw(layer);
    else {
        lv_area_t area;
        if(lv_area_intersect(&area,&layer->_clip_area,&bounds_)) {
            /* LVGL simple-layer row subdivision and cover-based format selection. */
            int rows=LV_DRAW_LAYER_SIMPLE_BUF_SIZE / lv_area_get_width(&area) / 4;
            if(rows<1) rows=1;
            lv_area_t part=area;
            part.y2=part.y1;
            while(part.y2<area.y2) {
                part.y2=LV_MIN(part.y1+rows-1,area.y2);
                lv_layer_t *sub=lv_draw_layer_create(layer,covers(part) ? LV_COLOR_FORMAT_NATIVE : LV_COLOR_FORMAT_ARGB8888,&part);
                if(!sub) break;
                redraw(sub);
                lv_draw_image_dsc_t d; lv_draw_image_dsc_init(&d); d.src=sub; d.opa=group;
                lv_draw_layer(layer,&d,&part);
                part.y1=part.y2+1;
            }
        }
    }
    layer->opa=saved;
}

Display::Display(int w,int h) : root_(nullptr),buffer_(nullptr),dirty_count_(0),event_depth_(0),rendering_(false),owns_runtime_(false)
{
    if(active || w<1 || h<1 || w>4096 || h>4096) return;
    active=true; owns_runtime_=true; lacon_render_init(w,h);
    buffer_=lv_draw_buf_create(w,h,LV_COLOR_FORMAT_XRGB8888,0);
    if(buffer_) lv_draw_buf_clear(buffer_,nullptr);
}
Display::~Display()
{
    if(rendering_ || event_depth_) std::abort();
    if(root_) root_->destroy();
    if(buffer_) lv_draw_buf_destroy(buffer_);
    if(owns_runtime_) { lacon_render_deinit(); active=false; }
}
bool Display::invalidate(const lv_area_t &area)
{
    if(!valid() || rendering_) return false;
    lv_area_t screen={0,0,buffer_->header.w-1,buffer_->header.h-1}, clip;
    if(!lv_area_intersect(&clip,&area,&screen)) return false;
    for(unsigned i=0;i<dirty_count_;++i) if(lv_area_is_in(&clip,&dirty_[i],0)) return true;
    if(dirty_count_==InvalidAreaCount) { dirty_count_=0; clip=screen; }
    dirty_[dirty_count_++]=clip; return true;
}
bool Display::refresh()
{
    if(!root_ || rendering_ || event_depth_) return false;
    rendering_=true; render_active=true;
    bool joined[InvalidAreaCount]={};
    // LVGL lv_refr_join_area: merge only if union is cheaper than two regions.
    for(unsigned i=0;i<dirty_count_;++i) if(!joined[i]) {
        for(unsigned j=0;j<dirty_count_;++j) if(i!=j && !joined[j] && lv_area_is_on(&dirty_[i],&dirty_[j])) {
            lv_area_t both; lv_area_join(&both,&dirty_[i],&dirty_[j]);
            if(lv_area_get_size(&both)<lv_area_get_size(&dirty_[i])+lv_area_get_size(&dirty_[j])) { dirty_[i]=both; joined[j]=true; }
        }
    }
    for(unsigned i=0;i<dirty_count_;++i) if(!joined[i]) {
        lv_layer_t *layer=lacon_render_begin(buffer_,&dirty_[i]);
        Object *top=root_->topCover(dirty_[i]);
        if(!top) {
            // The experiment's bottom surface is opaque white; no extra UI object.
            lv_draw_rect_dsc_t background; lv_draw_rect_dsc_init(&background);
            background.bg_color=lv_color_hex(0xffffff);
            lv_draw_rect(layer,&background,&dirty_[i]);
            root_->refresh(layer);
        }
        else {
            top->refresh(layer);
            for(Object *border=top; border->parent_; border=border->parent_) {
                Object *parent=border->parent_; bool after=false;
                for(unsigned j=0;j<parent->count_;++j) {
                    if(after) parent->children_[j]->refresh(layer);
                    else if(parent->children_[j]==border) after=true;
                }
            }
        }
        lacon_render_end();
    }
    dirty_count_=0; rendering_=false; render_active=false; return true;
}
bool Display::click(int x,int y)
{
    if(!root_ || rendering_ || event_depth_) return false;
    Object *target=root_->hit(x,y); if(!target) return false;
    ++event_depth_; Event e{EventCode::Click,target};
    target->event(e); if(target->callback_) target->callback_(e,target->context_);
    --event_depth_; return true;
}
}
