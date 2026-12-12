#ifndef BSP_IRQ_H
#define BSP_IRQ_H

#include <stdint.h>

#define IRQ_ESPI_CH0  (1UL << 0)
#define IRQ_ESPI_CH1  (1UL << 1)
#define IRQ_ESPI_CH2  (1UL << 2)
#define IRQ_ESPI_CH3  (1UL << 3)
#define IRQ_MAILBOX   (1UL << 4)
#define IRQ_POWER     (1UL << 5)
#define IRQ_GPIO      (1UL << 6)

#define IRQ_ALL       0x7FUL

void bsp_irq_init(void);

void bsp_irq_raise(uint32_t irq);

uint32_t bsp_irq_wait(
    uint32_t mask,
    uint32_t timeout_ms
);

#endif