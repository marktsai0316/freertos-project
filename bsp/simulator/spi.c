#include "bsp_spi.h"
#include "bsp_flash.h"

#include <stdbool.h>
#include <stdio.h>
#include <string.h>

static bool write_enable;

void bsp_spi_init(void)
{
    write_enable = false;

    printf("[SPI] Virtual bus initialized\n");
}

int bsp_spi_transfer(
    const uint8_t *tx,
    uint8_t *rx,
    size_t len)
{
    uint32_t addr;

    if (!tx || len == 0)
        return -1;

    if (rx)
        memset(rx, 0xFF, len);

    switch (tx[0])
    {
        /* Read JEDEC ID */
        case 0x9F:

            if (!rx || len < 4)
                return -1;

            rx[1] = 0xEF;
            rx[2] = 0x40;
            rx[3] = 0x14;

            return 0;

        /* Read Status Register */
        case 0x05:

            if (!rx || len < 2)
                return -1;

            rx[1] = write_enable ? 0x02 : 0x00;

            return 0;

        /* Write Enable */
        case 0x06:

            write_enable = true;
            return 0;

        /* Write Disable */
        case 0x04:

            write_enable = false;
            return 0;

        /* Read Data */
        case 0x03:

            if (!rx || len < 5)
                return -1;

            addr = ((uint32_t)tx[1] << 16) |
                   ((uint32_t)tx[2] << 8)  |
                   tx[3];

            return bsp_flash_read(
                addr,
                &rx[4],
                len - 4
            );

        /* Page Program */
        case 0x02:

            if (!write_enable || len < 5)
                return -1;

            addr = ((uint32_t)tx[1] << 16) |
                   ((uint32_t)tx[2] << 8)  |
                   tx[3];

            if (len - 4 >
                BSP_FLASH_PAGE_SIZE -
                (addr % BSP_FLASH_PAGE_SIZE))
                return -1;

            write_enable = false;

            return bsp_flash_write(
                addr,
                &tx[4],
                len - 4
            );

        /* Sector Erase */
        case 0x20:

            if (!write_enable || len < 4)
                return -1;

            addr = ((uint32_t)tx[1] << 16) |
                   ((uint32_t)tx[2] << 8)  |
                   tx[3];

            write_enable = false;

            return bsp_flash_erase(addr);

        default:

            return -1;
    }
}