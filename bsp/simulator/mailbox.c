#include "FreeRTOS.h"
#include "queue.h"

#include "bsp_mailbox.h"
#include "bsp_irq.h"

static QueueHandle_t host_queue;
static QueueHandle_t bmc_queue;

void bsp_mailbox_init(void)
{
    host_queue = xQueueCreate(
        8, sizeof(mailbox_message_t)
    );

    bmc_queue = xQueueCreate(
        8, sizeof(mailbox_message_t)
    );

    configASSERT(host_queue != NULL);
    configASSERT(bmc_queue != NULL);
}

int bsp_mailbox_host_write(
    const mailbox_message_t *msg)
{
    if (!msg || msg->length > MAILBOX_MAX_DATA)
        return -1;

    if (xQueueSend(
            host_queue, msg, 0) != pdPASS)
        return -1;

    bsp_irq_raise(IRQ_MAILBOX);

    return 0;
}

int bsp_mailbox_bmc_read(
    mailbox_message_t *msg,
    uint32_t timeout_ms)
{
    if (!msg)
        return -1;

    return xQueueReceive(
        host_queue,
        msg,
        pdMS_TO_TICKS(timeout_ms)
    ) == pdPASS ? 0 : -1;
}

int bsp_mailbox_bmc_write(
    const mailbox_message_t *msg)
{
    if (!msg || msg->length > MAILBOX_MAX_DATA)
        return -1;

    return xQueueSend(
        bmc_queue, msg, 0
    ) == pdPASS ? 0 : -1;
}

int bsp_mailbox_host_read(
    mailbox_message_t *msg,
    uint32_t timeout_ms)
{
    if (!msg)
        return -1;

    return xQueueReceive(
        bmc_queue,
        msg,
        pdMS_TO_TICKS(timeout_ms)
    ) == pdPASS ? 0 : -1;
}