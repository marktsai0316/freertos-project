#ifndef GUI_MANAGER_H
#define GUI_MANAGER_H
#include "lvgl.h"
typedef enum { GUI_SCREEN_HOME, GUI_SCREEN_NETWORK, GUI_SCREEN_STORAGE, GUI_SCREEN_SETTINGS, GUI_SCREEN_MAX } gui_screen_id_t;
/* GUI task only. Screens are cached until shutdown. */
void gui_switch_screen(gui_screen_id_t id);
lv_obj_t *gui_manager_get_screen(gui_screen_id_t id);
#endif
