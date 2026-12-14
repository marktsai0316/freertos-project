#include "gui_internal.h"
lv_obj_t *widget_header_create(lv_obj_t *parent, const char *title)
{
    lv_obj_t *header = lv_obj_create(parent);
    gui_theme_apply(header, true);
    lv_obj_set_size(header, LV_PCT(100), 36);
    //lv_obj_remove_flag(header, LV_OBJ_FLAG_SCROLLABLE);
    lv_obj_set_scrollable(header, false);
    lv_obj_t *label = lv_label_create(header);
    lv_label_set_text(label, title);
    lv_obj_align(label, LV_ALIGN_LEFT_MID, 0, 0);
    return header;
}
