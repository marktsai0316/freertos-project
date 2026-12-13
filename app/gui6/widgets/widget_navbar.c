#include "gui_internal.h"
static void clicked(lv_event_t *e){gui_manager_show((gui_screen_id_t)(uintptr_t)lv_event_get_user_data(e));}
lv_obj_t *widget_navbar_create(lv_obj_t *parent){const char *names[]={"Home","Network","Storage","Services","Settings"};lv_obj_t *o=lv_obj_create(parent);lv_obj_set_flex_flow(o,LV_FLEX_FLOW_COLUMN);for(unsigned i=0;i<GUI_SCREEN_COUNT;i++){lv_obj_t *b=lv_button_create(o);lv_obj_set_width(b,LV_PCT(100));lv_obj_t *l=lv_label_create(b);lv_label_set_text(l,names[i]);lv_obj_center(l);lv_obj_add_event_cb(b,clicked,LV_EVENT_CLICKED,(void *)(uintptr_t)i);}return o;}
