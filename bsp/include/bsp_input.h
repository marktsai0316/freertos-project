#ifndef BSP_INPUT_H
#define BSP_INPUT_H

#include "lvgl.h"

#ifdef __cplusplus
extern "C" {
#endif

int bsp_input_init(lv_display_t *display);

void bsp_input_deinit(void);

lv_indev_t *bsp_input_get_mouse(void);

lv_indev_t *bsp_input_get_keyboard(void);

#ifdef __cplusplus
}
#endif

#endif