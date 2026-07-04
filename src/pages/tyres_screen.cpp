#include "tyres_screen.h"
#include "../ui/theme.h"
#include "../telemetry.h"
#include <stdio.h>

static lv_obj_t *s_temp[4];
static lv_obj_t *s_press[4];

static const char *CORNER[4] = {"FL", "FR", "RL", "RR"};
// grid positions for FL,FR,RL,RR
static const lv_coord_t GX[4] = {70, 290, 70, 290};
static const lv_coord_t GY[4] = {50, 50, 150, 150};

void tyres_screen_build(lv_obj_t *root)
{
    lv_obj_t *title = lv_label_create(root);
    lv_obj_set_pos(title, 0, 6);
    lv_obj_set_width(title, 480);
    lv_obj_set_style_text_align(title, LV_TEXT_ALIGN_CENTER, 0);
    lv_obj_set_style_text_font(title, FONT_M, 0);
    lv_obj_set_style_text_color(title, COL_TEXT, 0);
    lv_label_set_text(title, "TYRES");

    for (int i = 0; i < 4; i++) {
        lv_obj_t *p = lv_obj_create(root);
        lv_obj_remove_style_all(p);
        lv_obj_set_pos(p, GX[i], GY[i]);
        lv_obj_set_size(p, 120, 90);
        lv_obj_set_style_bg_color(p, COL_PANEL, 0);
        lv_obj_set_style_bg_opa(p, LV_OPA_COVER, 0);
        lv_obj_set_style_border_color(p, COL_PANEL_LINE, 0);
        lv_obj_set_style_border_width(p, 1, 0);
        lv_obj_set_style_radius(p, 4, 0);
        lv_obj_clear_flag(p, LV_OBJ_FLAG_SCROLLABLE);

        lv_obj_t *c = lv_label_create(p);
        lv_obj_set_pos(c, 8, 4);
        lv_obj_set_style_text_font(c, FONT_S, 0);
        lv_obj_set_style_text_color(c, COL_TEXT_DIM, 0);
        lv_label_set_text(c, CORNER[i]);

        s_temp[i] = lv_label_create(p);
        lv_obj_set_pos(s_temp[i], 8, 24);
        lv_obj_set_style_text_font(s_temp[i], FONT_L, 0);
        lv_obj_set_style_text_color(s_temp[i], COL_TEXT, 0);
        lv_label_set_text(s_temp[i], "--");

        s_press[i] = lv_label_create(p);
        lv_obj_set_pos(s_press[i], 8, 62);
        lv_obj_set_style_text_font(s_press[i], FONT_S, 0);
        lv_obj_set_style_text_color(s_press[i], COL_ACCENT, 0);
        lv_label_set_text(s_press[i], "-- psi");
    }
}

void tyres_screen_update()
{
    char buf[24];
    for (int i = 0; i < 4; i++) {
        snprintf(buf, sizeof(buf), "%dC", g_tel.tyre_temp[i]);
        lv_label_set_text(s_temp[i], buf);
        snprintf(buf, sizeof(buf), "%.1f psi", g_tel.tyre_press[i]);
        lv_label_set_text(s_press[i], buf);
    }
}
