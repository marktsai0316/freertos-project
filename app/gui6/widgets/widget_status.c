#include "gui_internal.h"
void widget_status_create(lv_obj_t *p){gui_model_bind(0,widget_card_create(p,"Network","--"));gui_model_bind(1,widget_card_create(p,"Storage","--"));}
