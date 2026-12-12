#ifndef BSP_FLASH_H
#define BSP_FLASH_H

#include <stdint.h>
#include <stddef.h>

#define BSP_FLASH_SIZE        (1024U * 1024U)
#define BSP_FLASH_SECTOR_SIZE 4096U
#define BSP_FLASH_PAGE_SIZE   256U

int bsp_flash_init(void);

int bsp_flash_read(
    uint32_t addr,
    void *data,
    size_t len
);

int bsp_flash_write(
    uint32_t addr,
    const void *data,
    size_t len
);

int bsp_flash_erase(uint32_t addr);

#endif