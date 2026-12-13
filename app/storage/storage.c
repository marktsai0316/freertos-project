#include <stdio.h>
#include <stdint.h>

#include "FreeRTOS.h"
#include "task.h"
#include "ff_stdio.h"

#include "storage.h"
#include "bsp_storage.h"

static void storage_create_directories(void)
{
    ff_mkdir("/config");
    ff_mkdir("/log");
    ff_mkdir("/www");
    ff_mkdir("/firmware");
}

static void storage_boot_counter(void)
{
    unsigned long count = 0;

    FF_FILE *file;
    char buffer[64] = { 0 };

    file = ff_fopen("/config/boot.txt", "r");

    if (file != NULL)
    {
        ff_fread(buffer, 1, sizeof(buffer) - 1, file);
        ff_fclose(file);

        sscanf(buffer, "%lu", &count);
    }

    count++;

    file = ff_fopen("/config/boot.txt", "w");

    if (file == NULL)
    {
        printf("[STORAGE] Open boot.txt failed\n");
        return;
    }

    int len = snprintf(
        buffer,
        sizeof(buffer),
        "%lu\n",
        count
    );

    size_t written = ff_fwrite(buffer, 1, len, file);
    int closed = ff_fclose(file);

    if (written != (size_t)len || closed != 0)
    {
        printf("[STORAGE] Write failed\n");
        return;
    }

    if (bsp_storage_flush() == pdPASS)
    {
        printf("[STORAGE] Boot count: %lu (in %s)\n", count, "/config/boot.txt");
    }
    else
    {
        printf("[STORAGE] Flush failed\n");
    }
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

    printf("[STORAGE] Self-test Start (in %s)\n", path);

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

void storage_task(void *arg)
{
    (void)arg;

    if (bsp_storage_init() != pdPASS)
    {
        printf("[STORAGE] Init failed\n");

        vTaskDelete(NULL);
        return;
    }

    storage_create_directories();

    storage_boot_counter();
    storage_self_test();

    for (;;)
    {
        vTaskDelay(pdMS_TO_TICKS(5000));

        if (bsp_storage_flush() != pdPASS)
        {
            printf("[STORAGE] Flush failed\n");
        }
    }
}