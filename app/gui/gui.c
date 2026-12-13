#include <stdio.h>

#include "FreeRTOS.h"
#include "task.h"

#include "lvgl.h"

#include "gui.h"
#include "bsp_gui.h"

void gui_task(void *arg)
{
    (void)arg;

    printf("[GUI] Task started\n");

    lv_init();

    if (bsp_gui_init() != 0)
    {
        printf("[GUI] BSP init failed\n");

        vTaskDelete(NULL);

        return;
    }

    gui_create_screen();

    printf("[GUI] Screen ready\n");

    while (1)
    {
        lv_timer_handler();

        TickType_t delay = pdMS_TO_TICKS(5);

        vTaskDelay(delay > 0 ? delay : 1);
    }
}