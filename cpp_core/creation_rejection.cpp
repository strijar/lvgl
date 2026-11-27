#include "lacon.h"
#include "allocation.h"
#include <cstdio>
#include <cstdlib>

using namespace lacon;
#define CHECK(x) do { if(!(x)) { std::fprintf(stderr,"FAIL %d: %s\n",__LINE__,#x); std::abort(); } } while(0)

static unsigned callbacks, draws, deaths;
static lv_image_dsc_t image;

class Probe : public Object {
public:
    static Probe *create(Display &display, Object *parent) {
        Probe *object = new Probe(display);
        if(object && !object->finish(parent)) { delete object; return nullptr; }
        return object;
    }
protected:
    explicit Probe(Display &display) : Object(display), display_(display) {}
    ~Probe() override { ++deaths; }
    void draw(lv_layer_t *layer) override;
private:
    Display &display_;
};

static void rejected(Display &display, Object *parent)
{
    const size_t live = allocation_stats().live;
    const unsigned count = parent->childCount();
    CHECK(!Object::create(display, parent));
    CHECK(!Object::create(display));
    CHECK(!Label::create(display, parent, "temporary text"));
    CHECK(!Button::create(display, parent));
    CHECK(!Image::create(display, parent, &image));
    const unsigned before = deaths;
    CHECK(!Probe::create(display, parent));
    CHECK(deaths == before + 1);
    CHECK(parent->childCount() == count);
    CHECK(allocation_stats().live == live);
    CHECK(!parent->destroy());
    CHECK(!display.refresh());
    CHECK(!display.click(1, 1));
}

void Probe::draw(lv_layer_t *layer)
{
    ++draws;
    rejected(display_, parent());
    CHECK(!destroy());
    Object::draw(layer);
}

static void clicked(Event &event, void *context)
{
    ++callbacks;
    rejected(*static_cast<Display *>(context), event.target);
}

int main()
{
    {
        Display display(16, 16);
        CHECK(display.valid());
        Object *root = Object::create(display);
        CHECK(root && root->frame(0, 0, 16, 16));
        CHECK(root->onClick(clicked, &display));
        Probe *probe = Probe::create(display, root);
        CHECK(probe && probe->frame(0, 0, 8, 8));
        CHECK(display.click(1, 1));
        CHECK(callbacks == 1);
        CHECK(display.refresh());
        CHECK(draws == 1);
        CHECK(root->childCount() == 1);
        Object *later = Object::create(display, root);
        CHECK(later && later->destroy());
        const unsigned before = deaths;
        CHECK(root->destroy());
        CHECK(deaths == before + 1);
    }
    CHECK(allocation_stats().live == 0);
    std::puts("PASS: rejected creation in callback/draw; unchanged tree; allocator_live=0");
}
