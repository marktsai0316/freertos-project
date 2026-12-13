#include <stdio.h>
#include <stdint.h>

#include "bsp_gui.h"
#include "lvgl.h"

#include <SDL2/SDL.h>

static lv_display_t *display = NULL;
static lv_indev_t *mouse = NULL;
static lv_indev_t *keyboard = NULL;

uint32_t bsp_gui_get_tick(void)
{
    return SDL_GetTicks();
}

int bsp_gui_init(void)
{
    printf("[GUI BSP] SDL2 init\n");

    lv_tick_set_cb(bsp_gui_get_tick);

    display = lv_sdl_window_create(
        BSP_GUI_WIDTH,
        BSP_GUI_HEIGHT
    );

    if (display == NULL)
    {
        printf("[GUI BSP] Display init failed\n");
        return -1;
    }

    lv_sdl_window_set_title(
        display,
        "FreeRTOS GUI Simulator"
    );

    mouse = lv_sdl_mouse_create();

    if (mouse != NULL)
    {
        lv_indev_set_display(mouse, display);
    }

    keyboard = lv_sdl_keyboard_create();

    if (keyboard != NULL)
    {
        lv_indev_set_display(keyboard, display);
    }

    printf("[GUI BSP] Display: %dx%d\n",
           BSP_GUI_WIDTH,
           BSP_GUI_HEIGHT);

    printf("[GUI BSP] Init OK\n");

    return 0;
}

void bsp_gui_deinit(void)
{
    if (keyboard != NULL)
    {
        lv_indev_delete(keyboard);
        keyboard = NULL;
    }

    if (mouse != NULL)
    {
        lv_indev_delete(mouse);
        mouse = NULL;
    }

    if (display != NULL)
    {
        lv_display_delete(display);
        display = NULL;
    }
}