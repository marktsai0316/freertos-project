#ifndef BSP_I2C_H
#define BSP_I2C_H

#include <stdint.h>
#include <stddef.h>

void bsp_i2c_init(void);

int bsp_i2c_read(
    uint8_t addr,
    uint8_t reg,
    uint8_t *data,
    size_t len
);

int bsp_i2c_write(
    uint8_t addr,
    uint8_t reg,
    const uint8_t *data,
    size_t len
);

#endif