#include "bsp.h"
#include "bsp_i2c.h"
#include "bsp_spi.h"
#include "bsp_flash.h"
#include "bsp_reg.h"

#include "bsp_irq.h"
#include "bsp_espi.h"
#include "bsp_pch.h"
#include "bsp_mailbox.h"

#include <stdlib.h>

void bsp_init(void)
{
    /* v0.1 */
    bsp_gpio_init();
    bsp_uart_init();

    /* Active-low signals idle HIGH */
    bsp_gpio_write(BSP_GPIO_POWER_BUTTON, true);
    bsp_gpio_write(BSP_GPIO_RESET, true);

    /* v0.2 */
    bsp_i2c_init();
    bsp_spi_init();
    bsp_reg_init();

    if (bsp_flash_init() != 0)
        exit(EXIT_FAILURE);

    /* v0.3 */
    bsp_irq_init();
    bsp_espi_init();
    bsp_mailbox_init();
    bsp_pch_init();


    
    bsp_uart_write(
        "[BSP] Simulator BSP v0.3 initialized\n"
    );
}