#include "gui_internal.h"
lv_obj_t *screen_storage_create(void)
{
    lv_obj_t *body = gui_screen_base("Storage", GUI_SCREEN_STORAGE);
    widget_status_create(body, "FAT volume", "Unknown");
    widget_status_create(body, "Capacity", "Unknown");
    widget_status_create(body, "Free space", "Unknown");
    return lv_obj_get_parent(body);
}
