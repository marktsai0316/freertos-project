//使用 FreeRTOS Event Group 模擬 eBMC Interrupt Controller。


#include "FreeRTOS.h"
#include "event_groups.h"
#include "bsp_irq.h"

static EventGroupHandle_t irq_events;

void bsp_irq_init(void)
{
    irq_events = xEventGroupCreate();

    configASSERT(irq_events != NULL);
}

void bsp_irq_raise(uint32_t irq)
{
    xEventGroupSetBits(
        irq_events,
        irq & IRQ_ALL
    );
}

uint32_t bsp_irq_wait(
    uint32_t mask,
    uint32_t timeout_ms)
{
    return xEventGroupWaitBits(
        irq_events,
        mask & IRQ_ALL,
        pdTRUE,
        pdFALSE,
        pdMS_TO_TICKS(timeout_ms)
    ) & mask;
}