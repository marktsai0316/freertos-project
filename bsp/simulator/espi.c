#include "FreeRTOS.h"
#include "queue.h"

#include "bsp_espi.h"
#include "bsp_irq.h"

static QueueHandle_t host_to_slave;
static QueueHandle_t slave_to_host;

static int packet_valid(
    const espi_packet_t *packet)
{
    return packet != NULL &&
           (unsigned)packet->channel <=
               ESPI_CH3_FLASH &&
           (unsigned)packet->opcode <=
               ESPI_OP_MESSAGE &&
           packet->length <= ESPI_MAX_PAYLOAD;
}

void bsp_espi_init(void)
{
    host_to_slave = xQueueCreate(
        32,
        sizeof(espi_packet_t)
    );

    slave_to_host = xQueueCreate(
        32,
        sizeof(espi_packet_t)
    );

    configASSERT(host_to_slave != NULL);
    configASSERT(slave_to_host != NULL);
}

int bsp_espi_host_send(
    const espi_packet_t *packet)
{
    if (!packet_valid(packet))
        return -1;

    if (xQueueSend(
            host_to_slave,
            packet,
            0) != pdPASS)
        return -1;

    bsp_irq_raise(
        1UL << packet->channel
    );

    return 0;
}

int bsp_espi_receive(
    espi_packet_t *packet,
    uint32_t timeout_ms)
{
    if (!packet)
        return -1;

    return xQueueReceive(
        host_to_slave,
        packet,
        pdMS_TO_TICKS(timeout_ms)
    ) == pdPASS ? 0 : -1;
}

int bsp_espi_slave_send(
    const espi_packet_t *packet)
{
    if (!packet_valid(packet))
        return -1;

    return xQueueSend(
        slave_to_host,
        packet,
        0
    ) == pdPASS ? 0 : -1;
}

int bsp_espi_host_receive(
    espi_packet_t *packet,
    uint32_t timeout_ms)
{
    if (!packet)
        return -1;

    return xQueueReceive(
        slave_to_host,
        packet,
        pdMS_TO_TICKS(timeout_ms)
    ) == pdPASS ? 0 : -1;
}