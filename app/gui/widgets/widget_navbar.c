#include "gui_internal.h"
static gui_screen_id_t ids[] = { GUI_SCREEN_HOME, GUI_SCREEN_NETWORK, GUI_SCREEN_STORAGE, GUI_SCREEN_SETTINGS };
static void nav_cb(lv_event_t *e)
{
    const gui_screen_id_t *id = lv_event_get_user_data(e);
    gui_switch_screen(*id);
}
void widget_navbar_create(lv_obj_t *parent, gui_screen_id_t active)
{
    static const char *names[] = { "Home", "Network", "Storage", "Settings" };
    lv_obj_t *bar = lv_obj_create(parent);
    gui_theme_apply(bar, true);
    lv_obj_set_size(bar, LV_PCT(100), 42);
    lv_obj_set_flex_flow(bar, LV_FLEX_FLOW_ROW);
    //lv_obj_remove_flag(bar, LV_OBJ_FLAG_SCROLLABLE);
    lv_obj_set_scrollable(bar, false);
    for (unsigned i = 0; i < GUI_SCREEN_MAX; ++i) {
        lv_obj_t *btn = lv_button_create(bar);
        lv_obj_set_flex_grow(btn, 1);
        lv_obj_set_height(btn, LV_PCT(100));
        lv_obj_set_style_pad_all(btn, 2, 0);
        lv_obj_set_style_bg_color(btn, lv_color_hex(ids[i] == active ? 0x2563EB : 0x344155), 0);
        lv_obj_add_event_cb(btn, nav_cb, LV_EVENT_CLICKED, &ids[i]);
        lv_obj_t *label = lv_label_create(btn);
        lv_label_set_text(label, names[i]);
        lv_obj_center(label);
    }
}
