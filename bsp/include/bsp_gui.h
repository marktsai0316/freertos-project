#ifndef BSP_GUI_H
#define BSP_GUI_H

#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

#define BSP_GUI_WIDTH   800
#define BSP_GUI_HEIGHT  480

int bsp_gui_init(void);

void bsp_gui_deinit(void);

uint32_t bsp_gui_get_tick(void);

#ifdef __cplusplus
}
#endif

#endif