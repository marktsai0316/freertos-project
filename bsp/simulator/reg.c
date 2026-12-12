#include "bsp_reg.h"
#include <stdio.h>
#include <string.h>

#define REGISTER_SIZE 256

static uint32_t registers[REGISTER_SIZE / 4];

void bsp_reg_init(void)
{
    memset(registers, 0, sizeof(registers));

    registers[REG_CHIP_ID / 4] = 0x12345678;
    registers[REG_VERSION / 4] = 0x00000200;
    registers[REG_STATUS / 4]  = 0x00000001;

    printf("[REG] Register bank initialized\n");
}

uint32_t bsp_reg_read(uint32_t offset)
{
    if (offset >= REGISTER_SIZE ||
        (offset & 3U))
        return 0;

    return registers[offset / 4];
}

void bsp_reg_write(
    uint32_t offset,
    uint32_t value)
{
    if (offset >= REGISTER_SIZE ||
        (offset & 3U))
        return;

    /* Read-only registers */
    if (offset == REG_CHIP_ID ||
        offset == REG_VERSION)
        return;

    registers[offset / 4] = value;
}