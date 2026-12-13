#ifndef BSP_DISPLAY_H
#define BSP_DISPLAY_H

#include <stdint.h>
#include "lvgl.h"

#ifdef __cplusplus
extern "C" {
#endif

#ifndef BSP_DISPLAY_WIDTH
#define BSP_DISPLAY_WIDTH  800
#endif

#ifndef BSP_DISPLAY_HEIGHT
#define BSP_DISPLAY_HEIGHT 480
#endif

int bsp_display_init(void);

void bsp_display_deinit(void);

lv_display_t *bsp_display_get(void);

uint32_t bsp_display_get_tick(void);

#ifdef __cplusplus
}
#endif

#endif