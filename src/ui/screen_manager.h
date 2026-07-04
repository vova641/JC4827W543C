#pragma once
#include <lvgl.h>

// Lightweight page/screen manager. Each page registers a build function that
// populates an lv_obj_t root; the manager swaps roots on demand and forwards
// periodic telemetry updates to the active page.

typedef void (*PageBuildFn)(lv_obj_t *root);
typedef void (*PageUpdateFn)();

struct Page {
    const char  *name;
    PageBuildFn  build;
    PageUpdateFn update;
    lv_obj_t    *root;
};

namespace ScreenManager {
    void init();
    int  add(const char *name, PageBuildFn build, PageUpdateFn update);
    void show(int index);
    void next();
    void prev();
    void tick();        // call every UI update; refreshes the active page
    int  current();
    int  count();
}
