#include "FreeRTOS.h"
#include "semphr.h"

#include "bsp_pch.h"
#include "bsp_espi.h"
#include "bsp_irq.h"

static SemaphoreHandle_t pch_lock;

static pch_state_t current_state;

static uint8_t state_to_vwire(
    pch_state_t state)
{
    switch (state)
    {
        case PCH_S0:
            return VW_SLP_S3 |
                   VW_SLP_S4 |
                   VW_SLP_S5 |
                   VW_PLTRST;

        case PCH_S3:
            return VW_SLP_S4 |
                   VW_SLP_S5;

        case PCH_S4:
            return VW_SLP_S5;

        default:
            return 0;
    }
}

static int transition_valid(
    pch_state_t old,
    pch_state_t next)
{
    if (next == PCH_G3)
        return 1;

    switch (old)
    {
        case PCH_G3:
            return next == PCH_S5;

        case PCH_S5:
            return next == PCH_S0;

        case PCH_S0:
            return next == PCH_S3 ||
                   next == PCH_S4 ||
                   next == PCH_S5;

        case PCH_S3:
        case PCH_S4:
            return next == PCH_S0 ||
                   next == PCH_S5;

        default:
            return 0;
    }
}

void bsp_pch_init(void)
{
    pch_lock = xSemaphoreCreateMutex();

    configASSERT(pch_lock != NULL);

    current_state = PCH_S5;
}

pch_state_t bsp_pch_get_state(void)
{
    pch_state_t state;

    xSemaphoreTake(pch_lock, portMAX_DELAY);

    state = current_state;

    xSemaphoreGive(pch_lock);

    return state;
}

uint8_t bsp_pch_get_vwire(void)
{
    return state_to_vwire(
        bsp_pch_get_state()
    );
}

int bsp_pch_set_state(pch_state_t state)
{
    espi_packet_t packet = {0};

    if ((unsigned)state > PCH_S0)
        return -1;

    xSemaphoreTake(pch_lock, portMAX_DELAY);

    if (!transition_valid(current_state, state))
    {
        xSemaphoreGive(pch_lock);
        return -1;
    }

    packet.channel = ESPI_CH1_VWIRE;
    packet.opcode  = ESPI_OP_MESSAGE;
    packet.length  = 2;

    packet.data[0] = state_to_vwire(state);
    packet.data[1] = (uint8_t)state;

    /*
     * G3 is an out-of-band simulator state,
     * not a real eSPI transaction.
     */
    if (state != PCH_G3 &&
        bsp_espi_host_send(&packet) != 0)
    {
        xSemaphoreGive(pch_lock);
        return -1;
    }

    current_state = state;

    xSemaphoreGive(pch_lock);

    bsp_irq_raise(IRQ_POWER);

    return 0;
}

int bsp_pch_post_code(uint8_t code)
{
    espi_packet_t packet = {0};

    if (bsp_pch_get_state() != PCH_S0)
        return -1;

    packet.channel = ESPI_CH0_PERIPHERAL;
    packet.opcode  = ESPI_OP_WRITE;
    packet.address = 0x80;
    packet.length  = 1;
    packet.data[0] = code;

    return bsp_espi_host_send(&packet);
}