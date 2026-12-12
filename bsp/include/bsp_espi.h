#ifndef BSP_ESPI_H
#define BSP_ESPI_H

#include <stdint.h>
#include <stddef.h>

#define ESPI_MAX_PAYLOAD 64

typedef enum
{
    ESPI_CH0_PERIPHERAL = 0,
    ESPI_CH1_VWIRE,
    ESPI_CH2_OOB,
    ESPI_CH3_FLASH

} espi_channel_t;

typedef enum
{
    ESPI_OP_READ = 0,
    ESPI_OP_WRITE,
    ESPI_OP_ERASE,
    ESPI_OP_MESSAGE

} espi_opcode_t;

typedef struct
{
    espi_channel_t channel;
    espi_opcode_t opcode;

    uint32_t address;

    uint16_t length;

    uint8_t data[ESPI_MAX_PAYLOAD];

} espi_packet_t;

void bsp_espi_init(void);

int bsp_espi_host_send(
    const espi_packet_t *packet
);

int bsp_espi_receive(
    espi_packet_t *packet,
    uint32_t timeout_ms
);

int bsp_espi_slave_send(
    const espi_packet_t *packet
);

int bsp_espi_host_receive(
    espi_packet_t *packet,
    uint32_t timeout_ms
);

#endif