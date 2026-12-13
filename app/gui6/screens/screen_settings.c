#include "gui_internal.h"
lv_obj_t *screen_settings_create(void){lv_obj_t *s=gui_create_screen();lv_obj_t *c=gui_layout_create(s);lv_obj_t *t=lv_label_create(c);lv_label_set_text(t,"Settings");widget_card_create(c,"Theme","Dark");widget_card_create(c,"GUI","LVGL");return s;}
