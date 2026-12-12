#include "bsp_flash.h"
#include <stdio.h>
#include <string.h>

#define FLASH_FILE "flash.bin"

static uint8_t flash_memory[BSP_FLASH_SIZE];

static int flash_save(void)
{
    FILE *fp = fopen(FLASH_FILE, "wb");

    if (!fp)
        return -1;

    size_t n = fwrite(
        flash_memory,
        1,
        sizeof(flash_memory),
        fp
    );

    int result = fclose(fp);

    return (n == sizeof(flash_memory) &&
            result == 0) ? 0 : -1;
}

static int flash_range_valid(
    uint32_t addr,
    size_t len)
{
    return addr < BSP_FLASH_SIZE &&
           len <= BSP_FLASH_SIZE - addr;
}

int bsp_flash_init(void)
{
    FILE *fp = fopen(FLASH_FILE, "rb");

    if (fp)
    {
        size_t n = fread(
            flash_memory,
            1,
            sizeof(flash_memory),
            fp
        );

        fclose(fp);

        if (n != sizeof(flash_memory))
            return -1;

        printf("[FLASH] Existing image loaded\n");
    }
    else
    {
        memset(
            flash_memory,
            0xFF,
            sizeof(flash_memory)
        );

        if (flash_save() != 0)
            return -1;

        printf("[FLASH] New image created\n");
    }

    return 0;
}

int bsp_flash_read(
    uint32_t addr,
    void *data,
    size_t len)
{
    if (!data || !flash_range_valid(addr, len))
        return -1;

    memcpy(data, &flash_memory[addr], len);

    return 0;
}

int bsp_flash_write(
    uint32_t addr,
    const void *data,
    size_t len)
{
    if (!data || !flash_range_valid(addr, len))
        return -1;

    const uint8_t *src = data;

    for (size_t i = 0; i < len; i++)
    {
        flash_memory[addr + i] &= src[i];
    }

    return flash_save();
}

int bsp_flash_erase(uint32_t addr)
{
    if (addr >= BSP_FLASH_SIZE)
        return -1;

    addr &= ~(BSP_FLASH_SECTOR_SIZE - 1U);

    memset(
        &flash_memory[addr],
        0xFF,
        BSP_FLASH_SECTOR_SIZE
    );

    return flash_save();
}