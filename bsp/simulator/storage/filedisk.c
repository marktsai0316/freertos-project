#include <stdio.h>
#include <stdint.h>
#include <string.h>
#include <errno.h>
#include <io.h>

#include "FreeRTOS.h"
#include "semphr.h"

#include "ff_headers.h"
#include "bsp_storage.h"
//add mark
#include "ff_sys.h"

#define DISK_IMAGE_PATH     "storage.img"
#define DISK_SECTOR_SIZE    512U
#define DISK_SECTOR_COUNT   8192U
#define DISK_SIZE           (DISK_SECTOR_SIZE * DISK_SECTOR_COUNT)

#define DISK_CACHE_SIZE     4096U
#define DISK_SIGNATURE      0x46415431UL

static FILE *g_image = NULL;

static FF_Disk_t g_disk;

static SemaphoreHandle_t g_io_mutex;
static SemaphoreHandle_t g_file_mutex;

static BaseType_t g_ready = pdFALSE;

static int32_t disk_read(
    uint8_t *buffer,
    uint32_t sector,
    uint32_t count,
    FF_Disk_t *disk)
{
    int32_t result = FF_ERR_NONE;

    (void)disk;

    if (g_image == NULL ||
        sector >= DISK_SECTOR_COUNT ||
        count > DISK_SECTOR_COUNT - sector)
    {
        return FF_ERR_DEVICE_DRIVER_FAILED | FF_ERRFLAG;
    }

    xSemaphoreTake(g_file_mutex, portMAX_DELAY);

    if (fseek(g_image,
              (long)(sector * DISK_SECTOR_SIZE),
              SEEK_SET) != 0)
    {
        result = FF_ERR_DEVICE_DRIVER_FAILED | FF_ERRFLAG;
    }
    else if (fread(buffer,
                   DISK_SECTOR_SIZE,
                   count,
                   g_image) != count)
    {
        result = FF_ERR_DEVICE_DRIVER_FAILED | FF_ERRFLAG;
    }

    xSemaphoreGive(g_file_mutex);

    return result;
}

static int32_t disk_write(
    uint8_t *buffer,
    uint32_t sector,
    uint32_t count,
    FF_Disk_t *disk)
{
    int32_t result = FF_ERR_NONE;

    (void)disk;

    if (g_image == NULL ||
        sector >= DISK_SECTOR_COUNT ||
        count > DISK_SECTOR_COUNT - sector)
    {
        return FF_ERR_DEVICE_DRIVER_FAILED | FF_ERRFLAG;
    }

    xSemaphoreTake(g_file_mutex, portMAX_DELAY);

    if (fseek(g_image,
              (long)(sector * DISK_SECTOR_SIZE),
              SEEK_SET) != 0)
    {
        result = FF_ERR_DEVICE_DRIVER_FAILED | FF_ERRFLAG;
    }
    else if (fwrite(buffer,
                    DISK_SECTOR_SIZE,
                    count,
                    g_image) != count)
    {
        result = FF_ERR_DEVICE_DRIVER_FAILED | FF_ERRFLAG;
    }

    xSemaphoreGive(g_file_mutex);

    return result;
}
static BaseType_t disk_image_open(BaseType_t *created)
{
    *created = pdFALSE;

    g_image = fopen(DISK_IMAGE_PATH, "r+b");

    if (g_image == NULL)
    {
        if (errno != ENOENT)
        {
            return pdFAIL;
        }

        g_image = fopen(DISK_IMAGE_PATH, "w+b");

        if (g_image == NULL)
        {
            return pdFAIL;
        }

        static uint8_t zero[DISK_SECTOR_SIZE];

        for (uint32_t i = 0; i < DISK_SECTOR_COUNT; i++)
        {
            if (fwrite(zero,
                       DISK_SECTOR_SIZE,
                       1,
                       g_image) != 1)
            {
                fclose(g_image);
                g_image = NULL;
                return pdFAIL;
            }
        }

        if (fflush(g_image) != 0)
        {
            fclose(g_image);
            g_image = NULL;
            return pdFAIL;
        }

        *created = pdTRUE;

        printf("[STORAGE] Created %s\n", DISK_IMAGE_PATH);
    }
    else
    {
        printf("[STORAGE] Opened %s\n", DISK_IMAGE_PATH);
    }

    if (fseek(g_image, 0, SEEK_END) != 0 ||
        ftell(g_image) != (long)DISK_SIZE)
    {
        fclose(g_image);
        g_image = NULL;

        printf("[STORAGE] Invalid image size\n");

        return pdFAIL;
    }

    rewind(g_image);

    return pdPASS;
}

static BaseType_t disk_format(void)
{
    FF_PartitionParameters_t params = { 0 };
    FF_Error_t error;

    params.ulSectorCount = DISK_SECTOR_COUNT;
    params.ulHiddenSectors = 8;
    params.ulInterSpace = 0;
    params.xPrimaryCount = 1;
    params.eSizeType = eSizeIsSectors;

    params.xSizes[0] = DISK_SECTOR_COUNT - 8;

    error = FF_Partition(&g_disk, &params);

    if (FF_isERR(error))
    {
        printf("[STORAGE] Partition failed\n");
        return pdFAIL;
    }

    error = FF_Format(
        &g_disk,
        0,
        pdTRUE,
        pdTRUE
    );

    if (FF_isERR(error))
    {
        printf("[STORAGE] Format failed\n");
        return pdFAIL;
    }

    printf("[STORAGE] FAT format complete\n");

    return pdPASS;
}

BaseType_t bsp_storage_init(void)
{
    FF_CreationParameters_t params = { 0 };
    FF_Error_t error;
    BaseType_t created;

    if (g_ready == pdTRUE)
    {
        return pdPASS;
    }

    if (disk_image_open(&created) != pdPASS)
    {
        return pdFAIL;
    }

    g_io_mutex = xSemaphoreCreateRecursiveMutex();
    g_file_mutex = xSemaphoreCreateMutex();

    if (g_io_mutex == NULL || g_file_mutex == NULL)
    {
        goto fail;
    }

    memset(&g_disk, 0, sizeof(g_disk));

    g_disk.ulSignature = DISK_SIGNATURE;
    //add mark g_disk.ulSectorCount = DISK_SECTOR_COUNT;
    g_disk.ulNumberOfSectors = DISK_SECTOR_COUNT; //removemark
    g_disk.xStatus.bIsInitialised = pdTRUE;

    params.pucCacheMemory = NULL;
    params.ulMemorySize = DISK_CACHE_SIZE;
    params.ulSectorSize = DISK_SECTOR_SIZE;

    params.fnReadBlocks = disk_read;
    params.fnWriteBlocks = disk_write;

    params.pxDisk = &g_disk;
    params.pvSemaphore = g_io_mutex;
    params.xBlockDeviceIsReentrant = pdFALSE;

    g_disk.pxIOManager =
        FF_CreateIOManager(&params, &error);

    if (g_disk.pxIOManager == NULL)
    {
        goto fail;
    }

    if (created == pdTRUE)
    {
        if (disk_format() != pdPASS)
        {
            goto fail;
        }
    }

    error = FF_Mount(&g_disk, 0);

    if (FF_isERR(error))
    {
        printf("[STORAGE] Mount failed: 0x%08lx\n",
               (unsigned long)error);

        goto fail;
    }

    g_disk.xStatus.bIsMounted = pdTRUE;

    if (FF_FS_Add("/", &g_disk) == pdFALSE)
    {
        goto fail;
    }

    g_ready = pdTRUE;

    printf("[STORAGE] Mounted /\n");
    printf("[STORAGE] Capacity: %lu bytes\n",
           (unsigned long)DISK_SIZE);

    return pdPASS;

fail:

    if (g_disk.xStatus.bIsMounted)
    {
        FF_Unmount(&g_disk);
    }

    if (g_disk.pxIOManager != NULL)
    {
        FF_DeleteIOManager(g_disk.pxIOManager);
    }

    if (g_io_mutex != NULL)
    {
        vSemaphoreDelete(g_io_mutex);
        g_io_mutex = NULL;
    }

    if (g_file_mutex != NULL)
    {
        vSemaphoreDelete(g_file_mutex);
        g_file_mutex = NULL;
    }

    if (g_image != NULL)
    {
        fclose(g_image);
        g_image = NULL;
    }

    memset(&g_disk, 0, sizeof(g_disk));

    return pdFAIL;
}

BaseType_t bsp_storage_is_ready(void)
{
    return g_ready;
}

BaseType_t bsp_storage_flush(void)
{
    FF_Error_t error;
    int result;

    if (g_ready == pdFALSE)
    {
        return pdFAIL;
    }

    error = FF_FlushCache(g_disk.pxIOManager);

    if (FF_isERR(error))
    {
        return pdFAIL;
    }

    xSemaphoreTake(g_file_mutex, portMAX_DELAY);

    result = fflush(g_image);

    if (result == 0)
    {
        result = _commit(_fileno(g_image));
    }

    xSemaphoreGive(g_file_mutex);

    return result == 0 ? pdPASS : pdFAIL;
}