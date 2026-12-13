#ifndef GUI_INTERNAL_H
#define GUI_INTERNAL_H
#include "gui_manager.h"
void gui_theme_apply(lv_obj_t *obj, bool panel);
lv_obj_t *gui_screen_base(const char *title, gui_screen_id_t id);
lv_obj_t *widget_header_create(lv_obj_t *parent, const char *title);
lv_obj_t *widget_status_create(lv_obj_t *parent, const char *title, const char *value);
void widget_navbar_create(lv_obj_t *parent, gui_screen_id_t active);
lv_obj_t *screen_home_create(void);
lv_obj_t *screen_network_create(void);
lv_obj_t *screen_storage_create(void);
lv_obj_t *screen_settings_create(void);
#endif
