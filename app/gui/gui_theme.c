#include "gui_internal.h"
void gui_theme_apply(lv_obj_t *obj, bool panel)
{
    lv_obj_set_style_bg_color(obj, lv_color_hex(panel ? 0x1D2939 : 0x101722), 0);
    lv_obj_set_style_bg_opa(obj, LV_OPA_COVER, 0);
    lv_obj_set_style_text_color(obj, lv_color_white(), 0);
    lv_obj_set_style_border_width(obj, 0, 0);
    lv_obj_set_style_radius(obj, panel ? 8 : 0, 0);
    lv_obj_set_style_pad_all(obj, 6, 0);
    lv_obj_set_style_pad_row(obj, 6, 0);
    lv_obj_set_style_pad_column(obj, 6, 0);
}
