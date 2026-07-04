#include "screen_manager.h"
#include "theme.h"

namespace {
    constexpr int MAX_PAGES = 12;
    Page  pages[MAX_PAGES];
    int   page_count = 0;
    int   active = -1;
}

namespace ScreenManager {

void init() { page_count = 0; active = -1; }

int add(const char *name, PageBuildFn build, PageUpdateFn update)
{
    if (page_count >= MAX_PAGES) return -1;
    Page &p = pages[page_count];
    p.name = name;
    p.build = build;
    p.update = update;
    p.root = nullptr;
    return page_count++;
}

void show(int index)
{
    if (index < 0 || index >= page_count) return;
    if (index == active) return;

    if (!pages[index].root) {
        pages[index].root = lv_obj_create(nullptr);
        lv_obj_set_style_bg_color(pages[index].root, COL_BG, 0);
        lv_obj_set_style_bg_opa(pages[index].root, LV_OPA_COVER, 0);
        lv_obj_clear_flag(pages[index].root, LV_OBJ_FLAG_SCROLLABLE);
        if (pages[index].build) pages[index].build(pages[index].root);
    }
    lv_screen_load(pages[index].root);
    active = index;
}

void next() { show((active + 1) % (page_count ? page_count : 1)); }
void prev() { show((active - 1 + page_count) % (page_count ? page_count : 1)); }

void tick()
{
    if (active >= 0 && pages[active].update) pages[active].update();
}

int current() { return active; }
int count()   { return page_count; }

} // namespace ScreenManager
