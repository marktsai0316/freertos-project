#include "gui_internal.h"
lv_obj_t *screen_home_create(void)
{
    lv_obj_t *body = gui_screen_base("FreeRTOS Dashboard", GUI_SCREEN_HOME);
    widget_status_create(body, "Network", "Unknown");
    widget_status_create(body, "Storage", "Unknown");
    widget_status_create(body, "HTTP / Redfish", "Not connected");
    widget_status_create(body, "SSDP", "Unknown");
    return lv_obj_get_parent(body);
}
