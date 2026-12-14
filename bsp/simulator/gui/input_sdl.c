#include <stdio.h>

#include "bsp_input.h"

static lv_indev_t *mouse = NULL;
static lv_indev_t *keyboard = NULL;

static lv_group_t *keyboard_group = NULL;

int bsp_input_init(lv_display_t *display) //綁定顯示器
{
    if (display == NULL)
    {
        return -1;
    }

    if (mouse != NULL && keyboard != NULL)
    {
        return 0;
    }

    printf("[INPUT] SDL2 init\n");

    /* Mouse */

    mouse = lv_sdl_mouse_create();

    if (mouse == NULL)
    {
        goto fail;
    }

    lv_indev_set_display(mouse, display);

    /* Keyboard */

    keyboard = lv_sdl_keyboard_create();

    if (keyboard == NULL)
    {
        goto fail;
    }

    lv_indev_set_display(keyboard, display);

    /* Keyboard focus group */

    keyboard_group = lv_group_create();

    if (keyboard_group == NULL)
    {
        goto fail;
    }

    lv_group_set_default(keyboard_group);

    lv_indev_set_group(
        keyboard,
        keyboard_group
    );

    printf("[INPUT] Mouse ready\n");
    printf("[INPUT] Keyboard ready\n");

    return 0;

fail:

    bsp_input_deinit();

    printf("[INPUT] Init failed\n");

    return -1;
}

lv_indev_t *bsp_input_get_mouse(void)
{
    return mouse;
}

lv_indev_t *bsp_input_get_keyboard(void)
{
    return keyboard;
}

void bsp_input_deinit(void)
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

    if (keyboard_group != NULL)
    {
        if (lv_group_get_default() == keyboard_group)
        {
            lv_group_set_default(NULL);
        }

        lv_group_delete(keyboard_group);

        keyboard_group = NULL;
    }

    printf("[INPUT] Deinit\n");
}