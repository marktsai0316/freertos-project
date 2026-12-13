#pragma once
#include <stdbool.h>
#include <stdint.h>
typedef enum { GUI_EVENT_NETWORK_UP, GUI_EVENT_NETWORK_DOWN, GUI_EVENT_STORAGE_MOUNT, GUI_EVENT_STORAGE_UNMOUNT, GUI_EVENT_CPU_UPDATE, GUI_EVENT_HEAP_UPDATE, GUI_EVENT_SCREEN_CHANGE } gui_event_type_t;
bool gui_event_init(void);
bool gui_event_post(gui_event_type_t type,uint32_t value);
void gui_event_process(void);
void gui_event_deinit(void);
