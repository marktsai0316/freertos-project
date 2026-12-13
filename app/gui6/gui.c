#include "gui.h"
#include "gui_config.h"
#include "gui_manager.h"
#include "gui_event.h"
#include "gui_theme.h"
#include "bsp_display.h"
#include "bsp_input.h"
#include "task.h"
static uint32_t tick(void) { return (uint32_t)((uint64_t)xTaskGetTickCount()*1000/configTICK_RATE_HZ); }
void gui_task(void *argument) {
 (void)argument; lv_init(); lv_tick_set_cb(tick);
 lv_display_t *display=bsp_display_init();
 if(!display) { vTaskDelete(NULL); return; }
 if(!bsp_input_init(display)) { bsp_display_deinit(); vTaskDelete(NULL); return; }
 gui_theme_init(display); gui_manager_init(); gui_manager_show(GUI_SCREEN_HOME);
 TickType_t delay=pdMS_TO_TICKS(GUI_REFRESH_MS); if(!delay) delay=1;
 for(;;) { bsp_input_poll(); gui_event_process(); lv_timer_handler(); vTaskDelay(delay); }
}
BaseType_t gui_start(void) {
 if(!gui_event_init()) return pdFAIL;
 BaseType_t rc=xTaskCreate(gui_task,"GUI",GUI_TASK_STACK,NULL,GUI_TASK_PRIORITY,NULL);
 if(rc!=pdPASS) gui_event_deinit(); return rc;
}
