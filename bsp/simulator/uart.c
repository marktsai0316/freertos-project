#include "bsp.h"
#include <stdio.h>

void bsp_uart_init(void)
{
    printf("[UART] Initialized\n");
}

void bsp_uart_write(const char *str)
{
    printf("%s", str);
    fflush(stdout);
}