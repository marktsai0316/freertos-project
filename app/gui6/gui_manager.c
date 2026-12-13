#include "gui_internal.h"
static lv_obj_t *screens[GUI_SCREEN_COUNT];
static gui_screen_id_t current=GUI_SCREEN_COUNT;
static lv_obj_t *(*const factory[])(void)={screen_home_create,screen_network_create,screen_storage_create,screen_services_create,screen_settings_create};
void gui_manager_init(void) { current=GUI_SCREEN_COUNT; }
gui_screen_id_t gui_manager_get_current(void) { return current; }
void gui_manager_show(gui_screen_id_t id) { if((unsigned)id>=GUI_SCREEN_COUNT)return; if(!screens[id])screens[id]=factory[id](); if(screens[id]) {current=id;lv_screen_load(screens[id]);gui_model_refresh();} }
lv_obj_t *gui_create_screen(void) { lv_obj_t *s=lv_obj_create(NULL);lv_obj_set_scrollable(s,false);lv_obj_set_style_pad_all(s,0,0);return s; }
lv_obj_t *gui_layout_create(lv_obj_t *s) {
 lv_obj_set_flex_flow(s,LV_FLEX_FLOW_COLUMN);lv_obj_set_style_pad_row(s,0,0);
 lv_obj_set_size(widget_header_create(s),LV_PCT(100),48);
 lv_obj_t *body=lv_obj_create(s);lv_obj_set_width(body,LV_PCT(100));lv_obj_set_flex_grow(body,1);lv_obj_set_flex_flow(body,LV_FLEX_FLOW_ROW);lv_obj_set_style_pad_all(body,0,0);lv_obj_set_style_pad_column(body,0,0);lv_obj_set_style_border_width(body,0,0);lv_obj_set_scrollable(body,false);
 lv_obj_set_size(widget_navbar_create(body),160,LV_PCT(100));
 lv_obj_t *content=lv_obj_create(body);lv_obj_set_height(content,LV_PCT(100));lv_obj_set_flex_grow(content,1);lv_obj_set_flex_flow(content,LV_FLEX_FLOW_COLUMN);
 lv_obj_set_size(widget_footer_create(s),LV_PCT(100),32);return content;
}
