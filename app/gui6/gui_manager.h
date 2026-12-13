#pragma once
#include "lvgl.h"
typedef enum { GUI_SCREEN_HOME, GUI_SCREEN_NETWORK, GUI_SCREEN_STORAGE, GUI_SCREEN_SERVICES, GUI_SCREEN_SETTINGS, GUI_SCREEN_COUNT } gui_screen_id_t;
void gui_manager_init(void);
void gui_manager_show(gui_screen_id_t id);
gui_screen_id_t gui_manager_get_current(void);
lv_obj_t *gui_create_screen(void);
