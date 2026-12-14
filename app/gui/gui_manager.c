#include "gui_internal.h"
static lv_obj_t *screens[GUI_SCREEN_MAX];
static lv_obj_t *(*const factories[GUI_SCREEN_MAX])(void) = {
    screen_home_create, screen_network_create, screen_storage_create, screen_settings_create
};
lv_obj_t *gui_manager_get_screen(gui_screen_id_t id)
{
    if ((unsigned)id >= GUI_SCREEN_MAX) return NULL;
    if (!screens[id]) screens[id] = factories[id]();
    return screens[id];
}
void gui_switch_screen(gui_screen_id_t id)
{
    lv_obj_t *scr = gui_manager_get_screen(id);
    if (scr) lv_screen_load(scr);
}
/* Return scrollable content area; root is its parent. */
lv_obj_t *gui_screen_base(const char *title, gui_screen_id_t id)
{
    lv_obj_t *root = lv_obj_create(NULL);
    gui_theme_apply(root, false);
    lv_obj_set_flex_flow(root, LV_FLEX_FLOW_COLUMN);
    //lv_obj_remove_flag(root, LV_OBJ_FLAG_SCROLLABLE);
    lv_obj_set_scrollable(root, false);
    widget_header_create(root, title);
    lv_obj_t *body = lv_obj_create(root);
    gui_theme_apply(body, false);
    lv_obj_set_width(body, LV_PCT(100));
    lv_obj_set_flex_grow(body, 1);
    lv_obj_set_flex_flow(body, LV_FLEX_FLOW_COLUMN);
    widget_navbar_create(root, id);
    return body;
}
