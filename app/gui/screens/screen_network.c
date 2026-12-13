#include "gui_internal.h"
lv_obj_t *screen_network_create(void)
{
    lv_obj_t *body = gui_screen_base("Network", GUI_SCREEN_NETWORK);
    widget_status_create(body, "Link", "Unknown");
    widget_status_create(body, "IPv4 address", "Unknown");
    widget_status_create(body, "DHCP", "Unknown");
    widget_status_create(body, "HTTP / SSDP", "Not connected");
    return lv_obj_get_parent(body);
}
