#include <stdio.h>

#include "lvgl.h"

#include "bsp_gui.h"
#include "bsp_display.h"
#include "bsp_input.h"

static int initialized = 0;

uint32_t bsp_gui_get_tick(void)
{
    return bsp_display_get_tick();
}

int bsp_gui_init(void)
{
    if (initialized)
    {
        return 0;
    }

    printf("[GUI BSP] v0.2 init\n");

    /* Display BSP */

    if (bsp_display_init() != 0)
    {
        printf("[GUI BSP] Display failed\n");

        return -1;
    }

    /* LVGL tick source */

    lv_tick_set_cb(bsp_gui_get_tick);

    /* Input BSP */

    if (bsp_input_init(
            bsp_display_get()) != 0)
    {
        printf("[GUI BSP] Input failed\n");

        bsp_display_deinit();

        return -1;
    }

    initialized = 1;

    printf("[GUI BSP] Init OK\n");

    return 0;
}

void bsp_gui_deinit(void)
{
    if (!initialized)
    {
        return;
    }

    /* Reverse initialization order */

    bsp_input_deinit();

    bsp_display_deinit();

    initialized = 0;

    printf("[GUI BSP] Deinit OK\n");
}