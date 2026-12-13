#include <stdio.h>
#include <stdint.h>

#include "bsp_display.h"

#include <SDL2/SDL.h>

static lv_display_t *display = NULL;

uint32_t bsp_display_get_tick(void)
{
    return SDL_GetTicks();
}

int bsp_display_init(void)
{
    if (display != NULL)
    {
        return 0;
    }

    printf("[DISPLAY] SDL2 init\n");

    display = lv_sdl_window_create(
        BSP_DISPLAY_WIDTH,
        BSP_DISPLAY_HEIGHT
    );

    if (display == NULL)
    {
        printf("[DISPLAY] Create failed\n");
        return -1;
    }

    lv_sdl_window_set_title(
        display,
        "FreeRTOS GUI Simulator"
    );

    lv_display_set_default(display);

    printf("[DISPLAY] Resolution: %dx%d\n",
           BSP_DISPLAY_WIDTH,
           BSP_DISPLAY_HEIGHT);

    return 0;
}

lv_display_t *bsp_display_get(void)
{
    return display;
}

void bsp_display_deinit(void)
{
    if (display != NULL)
    {
        lv_display_delete(display);

        display = NULL;
    }

    printf("[DISPLAY] Deinit\n");
}