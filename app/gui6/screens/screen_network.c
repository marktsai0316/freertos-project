#include "gui_internal.h"
lv_obj_t *screen_network_create(void){lv_obj_t *s=gui_create_screen();lv_obj_t *c=gui_layout_create(s);lv_obj_t *t=lv_label_create(c);lv_label_set_text(t,"Network");gui_model_bind(0,widget_card_create(c,"Link","--"));widget_card_create(c,"IPv4","Not connected to provider");return s;}
