#include "gui_internal.h"
lv_obj_t *screen_home_create(void){lv_obj_t *s=gui_create_screen();lv_obj_t *c=gui_layout_create(s);lv_obj_t *t=lv_label_create(c);lv_label_set_text(t,"System Overview");widget_status_create(c);gui_model_bind(2,widget_card_create(c,"CPU Load","--"));gui_model_bind(3,widget_card_create(c,"Free Heap","--"));return s;}
