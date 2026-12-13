#include <stdio.h>
#include <stdint.h>

#include "FreeRTOS.h"

#include "ff_headers.h"
#include "ff_ramdisk.h"

#include "bsp_storage.h"

#define RAM_DISK_SECTOR_SIZE    512U
#define RAM_DISK_SECTOR_COUNT   8192U
#define RAM_DISK_CACHE_SIZE     4096U

#define RAM_DISK_SIZE \
    (RAM_DISK_SECTOR_SIZE * RAM_DISK_SECTOR_COUNT)

static uint8_t ucRamDisk[RAM_DISK_SIZE];

static FF_Disk_t *pxRamDisk = NULL;

BaseType_t bsp_storage_init(void)
{
    if (pxRamDisk != NULL)
    {
        return pdPASS;
    }

    printf("[STORAGE] Initializing RAM Disk\n");

    pxRamDisk = FF_RAMDiskInit(
        "/",
        ucRamDisk,
        RAM_DISK_SECTOR_COUNT,
        RAM_DISK_CACHE_SIZE
    );

    if (pxRamDisk == NULL)
    {
        printf("[STORAGE] RAM Disk init failed\n");
        return pdFAIL;
    }

    printf("[STORAGE] RAM Disk mounted at /\n");

    printf("[STORAGE] Capacity: %lu bytes\n",
           (unsigned long)RAM_DISK_SIZE);

    return pdPASS;
}

BaseType_t bsp_storage_is_ready(void)
{
    return (pxRamDisk != NULL) ? pdTRUE : pdFALSE;
}

void bsp_storage_flush(void)
{
    if (pxRamDisk != NULL)
    {
        FF_FlushCache(pxRamDisk->pxIOManager);
    }
}