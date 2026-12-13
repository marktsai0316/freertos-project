#include "gui_internal.h"
lv_obj_t *screen_services_create(void){lv_obj_t *s=gui_create_screen();lv_obj_t *c=gui_layout_create(s);lv_obj_t *t=lv_label_create(c);lv_label_set_text(t,"Services");widget_card_create(c,"HTTP","Unknown");widget_card_create(c,"Redfish","Unknown");widget_card_create(c,"SSDP","Unknown");return s;}
