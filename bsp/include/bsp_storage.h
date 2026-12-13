#ifndef BSP_STORAGE_H
#define BSP_STORAGE_H

#include "FreeRTOS.h"

#ifdef __cplusplus
extern "C" {
#endif

BaseType_t bsp_storage_init(void);

BaseType_t bsp_storage_is_ready(void);

void bsp_storage_flush(void);

#ifdef __cplusplus
}
#endif

#endif