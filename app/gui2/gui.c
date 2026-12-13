#include "gui.h"
#include "gui_manager.h"
#include "FreeRTOS.h"
#include "task.h"
lv_obj_t *gui_create_screen(void)
{
    return gui_manager_get_screen(GUI_SCREEN_HOME);
}
//static void gui_task(void *arg)
void gui_task(void *arg)
{
    (void)arg;
    gui_switch_screen(GUI_SCREEN_HOME);
    for (;;) {
        lv_timer_handler();
        TickType_t delay = pdMS_TO_TICKS(10);
        vTaskDelay(delay ? delay : 1);
    }
}
void gui_init(void)
{
    static BaseType_t started = pdFALSE;
    if (!started) {
        started = (xTaskCreate(gui_task, "GUI", 4096, NULL,
                               tskIDLE_PRIORITY + 2, NULL) == pdPASS);
        configASSERT(started);
    }
}
