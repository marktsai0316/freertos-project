#include <stdio.h>
#include <string.h>

#include "FreeRTOS.h"

#include "ff_headers.h"
#include "ff_stdio.h"

#include "bsp_storage.h"
#include "storage.h"

BaseType_t storage_rmdisk_init(void)
{
    if (bsp_storage_ramdisk_init() != pdPASS)
    {
        return pdFAIL;
    }

    if (ff_mkdir("/config") != 0 ||
        ff_mkdir("/log") != 0 ||
        ff_mkdir("/www") != 0 ||
        ff_mkdir("/firmware") != 0)
    {
        printf("[STORAGE] mkdir failed\n");
        return pdFAIL;
    }

    printf("[STORAGE] Directory initialized\n");

    return pdPASS;
}

BaseType_t storage_self_test(void)
{
    const char *path = "/config/test.json";

    const char *data =
        "{\"hostname\":\"eBMC\","
        "\"version\":\"0.1\"}";

    char buffer[128] = {0};

    size_t length;
    FF_FILE *fp;

    printf("[STORAGE] Self-test Start(%s)\n", path);

    /* Write file */

    fp = ff_fopen(path, "w");

    if (fp == NULL)
    {
        printf("[STORAGE] Open for write failed\n");
        return pdFAIL;
    }

    length = ff_fwrite(
        data,
        1,
        strlen(data),
        fp
    );

    ff_fclose(fp);

    if (length != strlen(data))
    {
        printf("[STORAGE] Write failed\n");
        return pdFAIL;
    }

    printf("[STORAGE] Write: %s\n", data);

    /* Read file */

    fp = ff_fopen(path, "r");

    if (fp == NULL)
    {
        printf("[STORAGE] Open for read failed\n");
        return pdFAIL;
    }

    length = ff_fread(
        buffer,
        1,
        sizeof(buffer) - 1,
        fp
    );

    ff_fclose(fp);

    buffer[length] = '\0';

    printf("[STORAGE] Read: %s\n", buffer);

    if (strcmp(data, buffer) != 0)
    {
        printf("[STORAGE] Verify failed\n");
        return pdFAIL;
    }

    bsp_storage_flush();

    printf("[STORAGE] Self-test PASS\n");

    return pdPASS;
}