#include "gui_internal.h"
lv_obj_t *screen_settings_create(void)
{
    lv_obj_t *body = gui_screen_base("Settings", GUI_SCREEN_SETTINGS);
    widget_status_create(body, "Theme", "Dark");
    widget_status_create(body, "GUI refresh", "10 ms nominal");
    widget_status_create(body, "Configuration", "Read-only preview");
    return lv_obj_get_parent(body);
}
