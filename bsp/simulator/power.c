#include "FreeRTOS.h"
#include "task.h"

#include "bsp.h"
#include "bsp_power.h"
#include "bsp_pch.h"

int bsp_power_on(void)
{
    if (bsp_pch_get_state() != PCH_S5)
        return -1;

    bsp_gpio_write(
        BSP_GPIO_POWER_BUTTON, false
    );

    vTaskDelay(pdMS_TO_TICKS(100));

    bsp_gpio_write(
        BSP_GPIO_POWER_BUTTON, true
    );

    return bsp_pch_set_state(PCH_S0);
}

int bsp_power_off(void)
{
    return bsp_pch_set_state(PCH_S5);
}

int bsp_power_reset(void)
{
    if (bsp_pch_get_state() != PCH_S0)
        return -1;

    bsp_gpio_write(BSP_GPIO_RESET, false);

    vTaskDelay(pdMS_TO_TICKS(100));

    bsp_gpio_write(BSP_GPIO_RESET, true);

    return 0;
}

int bsp_power_sleep(void)
{
    if (bsp_pch_get_state() != PCH_S0)
        return -1;

    return bsp_pch_set_state(PCH_S3);
}

int bsp_power_wake(void)
{
    pch_state_t state = bsp_pch_get_state();

    if (state != PCH_S3 && state != PCH_S4)
        return -1;

    return bsp_pch_set_state(PCH_S0);
}

int bsp_power_hibernate(void)
{
    if (bsp_pch_get_state() != PCH_S0)
        return -1;

    return bsp_pch_set_state(PCH_S4);
}