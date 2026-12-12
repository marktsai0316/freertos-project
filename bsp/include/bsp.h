#ifndef BSP_H
#define BSP_H

#include <stdint.h>
#include <stdbool.h>

typedef enum
{
    BSP_GPIO_LED = 0,
    BSP_GPIO_POWER_BUTTON,
    BSP_GPIO_POWER_GOOD,
    BSP_GPIO_RESET,
    BSP_GPIO_MAX

} bsp_gpio_t;

/* Board initialization */
void bsp_init(void);

/* GPIO */
void bsp_gpio_init(void);

void bsp_gpio_write(bsp_gpio_t pin, bool value);

bool bsp_gpio_read(bsp_gpio_t pin);

void bsp_gpio_toggle(bsp_gpio_t pin);

/* UART */
void bsp_uart_init(void);

void bsp_uart_write(const char *str);

#endif