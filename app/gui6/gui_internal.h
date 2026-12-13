#pragma once
#include "gui_manager.h"
lv_obj_t *screen_home_create(void);
lv_obj_t *screen_network_create(void);
lv_obj_t *screen_storage_create(void);
lv_obj_t *screen_services_create(void);
lv_obj_t *screen_settings_create(void);
lv_obj_t *gui_layout_create(lv_obj_t *screen);
lv_obj_t *widget_header_create(lv_obj_t *parent);
lv_obj_t *widget_navbar_create(lv_obj_t *parent);
lv_obj_t *widget_footer_create(lv_obj_t *parent);
lv_obj_t *widget_card_create(lv_obj_t *parent,const char *title,const char *value);
void widget_status_create(lv_obj_t *parent);
void gui_model_event(unsigned type,uint32_t value);
void gui_model_refresh(void);
void gui_model_bind(unsigned slot,lv_obj_t *label);
