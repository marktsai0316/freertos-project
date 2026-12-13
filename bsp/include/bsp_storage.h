#ifndef BSP_STORAGE_H
#define BSP_STORAGE_H

#include "FreeRTOS.h"

BaseType_t bsp_storage_init(void);

BaseType_t bsp_storage_is_ready(void);

BaseType_t bsp_storage_flush(void);

#endif