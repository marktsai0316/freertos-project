#ifndef GUI_H
#define GUI_H
#include "lvgl.h"
void gui_task(void *arg);
void gui_init(void);
/* Call only from GUI task, after LVGL/display initialization. */
//void *gui_create_screen(void);
#endif
