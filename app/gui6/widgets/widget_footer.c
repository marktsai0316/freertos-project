#include "gui_internal.h"
lv_obj_t *widget_footer_create(lv_obj_t *parent){lv_obj_t *o=lv_obj_create(parent);lv_obj_set_scrollable(o,false);lv_obj_set_style_pad_all(o,0,0);lv_obj_t *l=lv_label_create(o);lv_label_set_text(l,"FreeRTOS | LVGL | GUI v0.2");lv_obj_center(l);return o;}
