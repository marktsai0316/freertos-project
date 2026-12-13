#include "FreeRTOS.h"
#include "task.h"

#include "bsp.h"
#include "bsp_espi.h"
#include "bsp_irq.h"
#include "bsp_pch.h"
#include "bsp_power.h"
#include "bsp_mailbox.h"
#include "bsp_i2c.h"
#include "bsp_flash.h"
#include "bsp_reg.h"
#include "network.h" //bsp_network.h
#include "storage.h" //bsp_storage.h


#include <stdio.h>
#include <string.h>

#if defined(ENABLE_GUI) && ENABLE_GUI
#include "gui.h"
#endif

static const char *power_name(
    pch_state_t state)
{
    switch (state)
    {
        case PCH_G3: return "G3";
        case PCH_S5: return "S5";
        case PCH_S4: return "S4";
        case PCH_S3: return "S3";
        case PCH_S0: return "S0";
        default: return "UNKNOWN";
    }
}

/* eSPI CH0 Peripheral */

static void handle_ch0(
    const espi_packet_t *packet)
{
    if (packet->opcode == ESPI_OP_WRITE &&
        packet->address == 0x80 &&
        packet->length >= 1)
    {
        printf(
            "[CH0] POST CODE: 0x%02X\n",
            (unsigned)packet->data[0]
        );
    }
}

/* eSPI CH1 Virtual Wire */

static void handle_ch1(
    const espi_packet_t *packet)
{
    if (packet->length < 2)
        return;

    uint8_t vw = packet->data[0];

    pch_state_t state =
        (pch_state_t)packet->data[1];

    bsp_reg_write(REG_POWER_STATE, state);

    printf(
        "[CH1] SLP_S3#=%d SLP_S4#=%d "
        "SLP_S5#=%d PLTRST#=%d\n",
        !!(vw & VW_SLP_S3),
        !!(vw & VW_SLP_S4),
        !!(vw & VW_SLP_S5),
        !!(vw & VW_PLTRST)
    );

    printf(
        "[POWER] Host State = %s\n",
        power_name(state)
    );
}

/* eSPI CH2 OOB */

static void handle_ch2(
    const espi_packet_t *packet)
{
    printf(
        "[CH2] OOB message: %u bytes\n",
        (unsigned)packet->length
    );

    /* Echo response for simulator testing */
    if (bsp_espi_slave_send(packet) != 0)
        printf("[CH2] Response queue full\n");
}

/* eSPI CH3 Flash */

static void handle_ch3(
    const espi_packet_t *packet)
{
    espi_packet_t response = *packet;

    int result = -1;

    switch (packet->opcode)
    {
        case ESPI_OP_READ:

            result = bsp_flash_read(
                packet->address,
                response.data,
                packet->length
            );

            break;

        case ESPI_OP_WRITE:

            result = bsp_flash_write(
                packet->address,
                packet->data,
                packet->length
            );

            response.length = 0;

            break;

        case ESPI_OP_ERASE:

            result = bsp_flash_erase(
                packet->address
            );

            response.length = 0;

            break;

        default:
            break;
    }

    /*
     * Simulator completion format:
     * MESSAGE with data[0] = status.
     */
    if (result != 0 ||
        packet->opcode != ESPI_OP_READ)
    {
        response.opcode = ESPI_OP_MESSAGE;
        response.length = 1;
        response.data[0] =
            result == 0 ? 0 : 1;
    }

    if (bsp_espi_slave_send(&response) != 0)
        printf("[CH3] Response queue full\n");

    printf(
        "[CH3] Flash result: %d\n",
        result
    );
}

/* eSPI Task */

static void espi_task(void *param)
{
    (void)param;

    espi_packet_t packet;

    while (1)
    {
        if (bsp_espi_receive(
                &packet, 1000) != 0)
            continue;

        switch (packet.channel)
        {
            case ESPI_CH0_PERIPHERAL:
                handle_ch0(&packet);
                break;

            case ESPI_CH1_VWIRE:
                handle_ch1(&packet);
                break;

            case ESPI_CH2_OOB:
                handle_ch2(&packet);
                break;

            case ESPI_CH3_FLASH:
                handle_ch3(&packet);
                break;

            default:
                break;
        }
    }
}

/* Mailbox Task */

static void mailbox_task(void *param)
{
    (void)param;

    mailbox_message_t msg;

    while (1)
    {
        if (bsp_mailbox_bmc_read(
                &msg, 1000) != 0)
            continue;

        mailbox_message_t response = {0};

        response.command = msg.command;

        switch (msg.command)
        {
            case MB_CMD_GET_VERSION:

                response.length = 3;

                response.data[0] = 0;
                response.data[1] = 3;
                response.data[2] = 0;

                break;

            case MB_CMD_GET_TEMP:

                if (bsp_i2c_read(
                        0x48,
                        0,
                        response.data,
                        1) == 0)
                {
                    response.length = 1;
                }

                break;

            case MB_CMD_GET_POWER:

                response.length = 1;

                response.data[0] =
                    bsp_pch_get_state();

                break;

            default:
                break;
        }

        if (bsp_mailbox_bmc_write(
                &response) != 0)
        {
            printf("[MAILBOX] Queue full\n");
        }
    }
}

/* Virtual Host Task */

static void host_task(void *param)
{
    (void)param;

    mailbox_message_t request = {0};
    mailbox_message_t response;

    vTaskDelay(pdMS_TO_TICKS(1000));

    printf("[HOST] Power On\n");

    configASSERT(bsp_power_on() == 0);

    /* Virtual BIOS POST codes */

    const uint8_t codes[] =
    {
        0x10, 0x20, 0x30,
        0x60, 0x90, 0xAA
    };

    for (size_t i = 0; i < sizeof(codes); i++)
    {
        configASSERT(
            bsp_pch_post_code(codes[i]) == 0
        );

        vTaskDelay(pdMS_TO_TICKS(300));
    }

    /* Mailbox request */

    request.command = MB_CMD_GET_TEMP;

    configASSERT(
        bsp_mailbox_host_write(&request) == 0
    );

    if (bsp_mailbox_host_read(
            &response, 1000) == 0 &&
        response.length == 1)
    {
        printf(
            "[HOST] BMC Temperature = %u C\n",
            (unsigned)response.data[0]
        );
    }

    /* OOB request */

    espi_packet_t packet = {0};

    packet.channel = ESPI_CH2_OOB;
    packet.opcode = ESPI_OP_MESSAGE;
    packet.length = 4;

    memcpy(packet.data, "PING", 4);

    configASSERT(
        bsp_espi_host_send(&packet) == 0
    );

    if (bsp_espi_host_receive(
            &packet, 1000) == 0)
    {
        printf("[HOST] OOB response received\n");
    }

    /* Flash read */

    memset(&packet, 0, sizeof(packet));

    packet.channel = ESPI_CH3_FLASH;
    packet.opcode = ESPI_OP_READ;
    packet.address = 0;
    packet.length = 16;

    configASSERT(
        bsp_espi_host_send(&packet) == 0
    );

    if (bsp_espi_host_receive(
            &packet, 1000) == 0 &&
        packet.opcode == ESPI_OP_READ)
    {
        printf("[HOST] Flash read PASS\n");
    }

    /* Power State Test */

    vTaskDelay(pdMS_TO_TICKS(3000));

    printf("[HOST] Enter S3\n");

    configASSERT(bsp_power_sleep() == 0);

    vTaskDelay(pdMS_TO_TICKS(3000));

    printf("[HOST] Wake Up\n");

    configASSERT(bsp_power_wake() == 0);

    vTaskDelay(pdMS_TO_TICKS(3000));

    printf("[HOST] Power Off\n");

    configASSERT(bsp_power_off() == 0);

    printf("[HOST] Simulation completed\n");

    vTaskDelete(NULL);
}

#include "storage.h"
/*
static void storage_task(void *arg)
{
    (void)arg;

    if (storage_init() == pdPASS)
    {
        storage_self_test();
    }
    else
    {
        printf("[STORAGE] Initialization failed\n");
    }

    vTaskDelete(NULL);
}
*/

int main(void)
{
    bsp_init();

    configASSERT(
        xTaskCreate(
            espi_task,
            "eSPI",
            512,
            NULL,
            3,
            NULL
        ) == pdPASS
    );

    configASSERT(
        xTaskCreate(
            mailbox_task,
            "Mailbox",
            512,
            NULL,
            2,
            NULL
        ) == pdPASS
    );
extern void storage_task(void *arg);    
    configASSERT(
        xTaskCreate(
            storage_task,
            "Storage",
            2048,
            NULL,
            2,
            NULL
        ) == pdPASS
    );

/*
    configASSERT(
        xTaskCreate(
            host_task,
            "Host",
            512,
            NULL,
            1,
            NULL
        ) == pdPASS
    );
*/
    //storage_init(); //see app/storage/storage.c
    network_init(); //see app/network/network.c

#if defined(ENABLE_GUI)
    if (xTaskCreate(
            gui_task,
            "GUI",
            4096,
            NULL,
            2,
            NULL
        ) != pdPASS)
    {
        printf("[MAIN] GUI Task create failed\n");
    }
#endif
    vTaskStartScheduler();

    return 1;
}