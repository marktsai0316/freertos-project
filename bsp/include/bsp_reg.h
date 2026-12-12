#ifndef BSP_REG_H
#define BSP_REG_H

#include <stdint.h>

#define REG_CHIP_ID          0x00
#define REG_VERSION          0x04
#define REG_CONTROL          0x08
#define REG_STATUS           0x0C
#define REG_GPIO_DATA        0x10
#define REG_POWER_STATE      0x14
#define REG_MAILBOX_DATA     0x18
#define REG_INTERRUPT_STATUS 0x1C

void bsp_reg_init(void);

uint32_t bsp_reg_read(uint32_t offset);

void bsp_reg_write(
    uint32_t offset,
    uint32_t value
);

#endif