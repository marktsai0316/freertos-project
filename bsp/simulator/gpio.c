#include "bsp.h"
#include <stdio.h>

static bool gpio_state[BSP_GPIO_MAX];

static const char *gpio_name[BSP_GPIO_MAX] =
{
    "LED",
    "POWER_BUTTON",
    "POWER_GOOD",
    "RESET"
};

void bsp_gpio_init(void)
{
    for (int i = 0; i < BSP_GPIO_MAX; i++)
    {
        gpio_state[i] = false;
    }
}

void bsp_gpio_write(bsp_gpio_t pin, bool value)
{
    if ((unsigned int)pin >= BSP_GPIO_MAX)
        return;

    gpio_state[pin] = value;

    printf("[GPIO] %s = %d\n",
           gpio_name[pin],
           value);

    fflush(stdout);
}

bool bsp_gpio_read(bsp_gpio_t pin)
{
    if ((unsigned int)pin >= BSP_GPIO_MAX)
        return false;

    return gpio_state[pin];
}

void bsp_gpio_toggle(bsp_gpio_t pin)
{
    bsp_gpio_write(pin, !bsp_gpio_read(pin));
}