#ifndef LACON_EXPERIMENT_H
#define LACON_EXPERIMENT_H
#include "src/misc/lv_style.h"
#include "src/draw/lv_draw.h"
#include "src/draw/lv_draw_buf.h"

namespace lacon {
class Object;
class Display;

/* Borrowed styles must outlive every attached object. Call stylesChanged after edits.
 * Only the properties listed in CPP_CORE.md are supported. Single UI thread. */
class Style {
public:
    Style();
    ~Style();
    bool set(lv_style_prop_t property, lv_style_value_t value);
    bool color(lv_style_prop_t property, uint32_t rgb);
    bool number(lv_style_prop_t property, int32_t value);
    bool font(const lv_font_t *font);
    Style(const Style &) = delete;
    Style &operator=(const Style &) = delete;
private:
    friend class Object;
    lv_style_t data_;
};

enum class EventCode { Click };
struct Event { EventCode code; Object *target; };
using EventCallback = void (*)(Event &, void *context);

class Object {
public:
    static Object *create(Display &display, Object *parent = nullptr);
    /* False during event dispatch/render. Caller must retry after callback returns.
     * Never use delete directly. Parent owns children; returned pointers are borrowed. */
    bool destroy();
    Object *parent() const { return parent_; }
    unsigned childCount() const { return count_; }
    Object *child(unsigned index) const;
    bool frame(int x, int y, int width, int height);
    lv_area_t bounds() const { return bounds_; }
    bool visible(bool visible);
    bool front();
    bool back();
    bool style(const Style *borrowed);
    bool stylesChanged();
    bool onClick(EventCallback callback, void *context = nullptr);
    bool invalidate();
    Object(const Object &) = delete;
    Object &operator=(const Object &) = delete;
protected:
    explicit Object(Display &display);
    virtual ~Object();
    bool finish(Object *parent); // call once, after most-derived constructor completes
    virtual void draw(lv_layer_t *layer);
    /* Synchronous pre-dispatch hook for tasks created directly by draw().
     * Task/descriptor/layer are borrowed until return. May edit descriptors or
     * append tasks; appended tasks do not recursively invoke this hook.
     * Added labels copy temporary text when text_local is set. Replacement
     * resources in existing descriptors must survive refresh; preserve their
     * ownership flags. No tree/style mutation or delete. No allocation by hook dispatch. */
    virtual void drawTaskAdded(lv_draw_task_t *task);
    virtual void event(Event &event);
    virtual bool covers(const lv_area_t &area) const;
    lv_style_value_t value(lv_style_prop_t property) const;
    bool canChange() const;
    static void *operator new(size_t size) noexcept;
    static void operator delete(void *ptr) noexcept;
private:
    friend class Display;
    Display &display_;
    Object *parent_;
    Object **children_;
    const Style *style_;
    EventCallback callback_;
    void *context_;
    lv_area_t bounds_;
    unsigned count_;
    bool hidden_, attached_;
    void translate(int dx, int dy);
    void redraw(lv_layer_t *layer);
    void refresh(lv_layer_t *layer);
    Object *hit(int x, int y);
    Object *topCover(const lv_area_t &area);
    static void taskAdded(void *context, lv_draw_task_t *task);
};

class Label : public Object {
public:
    static Label *create(Display &display, Object *parent, const char *text);
    bool text(const char *text); // UTF-8 copied; null rejected
protected:
    explicit Label(Display &display);
    ~Label() override;
    void draw(lv_layer_t *layer) override;
private:
    char *text_;
};

class Button : public Object {
public:
    static Button *create(Display &display, Object *parent);
protected:
    explicit Button(Display &display);
    ~Button() override = default;
    void event(Event &event) override;
};

class Image : public Object {
public:
    static Image *create(Display &display, Object *parent, const lv_image_dsc_t *source);
    bool source(const lv_image_dsc_t *borrowed); // descriptor/pixels outlive Image and refresh
protected:
    explicit Image(Display &display);
    ~Image() override = default;
    void draw(lv_layer_t *layer) override;
    bool covers(const lv_area_t &area) const override;
private:
    const lv_image_dsc_t *source_;
};

/* One display/runtime at a time; no SDL dependency in the library. */
class Display {
public:
    Display(int width, int height);
    ~Display();
    bool valid() const { return buffer_ != nullptr; }
    Object *screen() const { return root_; }
    bool refresh();
    bool click(int x, int y);
    const lv_draw_buf_t *buffer() const { return buffer_; }
    bool invalidate(const lv_area_t &area);
    Display(const Display &) = delete;
    Display &operator=(const Display &) = delete;
private:
    friend class Object;
    Object *root_;
    lv_draw_buf_t *buffer_;
    static constexpr unsigned InvalidAreaCount = 32; // LVGL LV_INV_BUF_SIZE
    lv_area_t dirty_[InvalidAreaCount];
    unsigned dirty_count_, event_depth_;
    bool rendering_, owns_runtime_;
};
}
#endif
