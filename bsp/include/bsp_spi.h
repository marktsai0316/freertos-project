#ifndef BSP_SPI_H
#define BSP_SPI_H

#include <stdint.h>
#include <stddef.h>

void bsp_spi_init(void);

int bsp_spi_transfer(
    const uint8_t *tx,
    uint8_t *rx,
    size_t len
);

#endif