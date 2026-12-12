#include "FreeRTOS.h"
#include "task.h"

#include "FreeRTOS_IP.h"
#include "FreeRTOS_Sockets.h"
#include "FreeRTOS_Routing.h"

#include "ssdp.h"
#include "ssdp_config.h"

#include <stdio.h>
#include <string.h>

static char rx_buffer[SSDP_RX_BUFFER_SIZE];
static char tx_buffer[SSDP_TX_BUFFER_SIZE];

/*
 * Build SSDP Response.
 */
static int ssdp_build_response(
    NetworkEndPoint_t *ep)
{
    uint32_t ip_address = 0;
    char ip_string[16];

    FreeRTOS_GetEndPointConfiguration(
        &ip_address,
        NULL,
        NULL,
        NULL,
        ep
    );

    FreeRTOS_inet_ntop(
        FREERTOS_AF_INET,
        &ip_address,
        ip_string,
        sizeof(ip_string)
    );

    return snprintf(
        tx_buffer,
        sizeof(tx_buffer),

        "HTTP/1.1 200 OK\r\n"
        "CACHE-CONTROL: max-age=%d\r\n"
        "EXT:\r\n"
        "LOCATION: http://%s:%d/redfish/v1/\r\n"
        "SERVER: %s\r\n"
        "ST: %s\r\n"
        "USN: uuid:%s::%s\r\n"
        "\r\n",

        SSDP_MAX_AGE,
        ip_string,
        SSDP_HTTP_PORT,
        SSDP_SERVER_NAME,
        SSDP_SERVICE_TYPE,
        SSDP_UUID,
        SSDP_SERVICE_TYPE
    );
}

/*
 * Check M-SEARCH Request.
 */
static BaseType_t ssdp_is_search_request(
    const char *request)
{
    if (strncmp(
            request,
            "M-SEARCH * HTTP/1.1\r\n",
            sizeof("M-SEARCH * HTTP/1.1\r\n") - 1
        ) != 0)
    {
        return pdFALSE;
    }

    if (strstr(request, "ssdp:discover") == NULL)
    {
        return pdFALSE;
    }

    if (strstr(request, SSDP_SERVICE_TYPE) == NULL &&
        strstr(request, "ssdp:all") == NULL)
    {
        return pdFALSE;
    }

    return pdTRUE;
}

/*
 * SSDP UDP Server Task.
 */
void ssdp_server_task(void *pvParameters)
{
    NetworkEndPoint_t *ep =
        (NetworkEndPoint_t *)pvParameters;

    struct freertos_sockaddr bind_address = {0};
    struct freertos_sockaddr client_address = {0};

    Socket_t socket;

    TickType_t timeout = pdMS_TO_TICKS(1000);

    configASSERT(ep != NULL);

    for (;;)
    {
        /*
         * Wait for network.
         */
        while (FreeRTOS_IsEndPointUp(ep) == pdFALSE)
        {
            vTaskDelay(pdMS_TO_TICKS(1000));
        }

        /*
         * Create UDP socket.
         */
        socket = FreeRTOS_socket(
            FREERTOS_AF_INET,
            FREERTOS_SOCK_DGRAM,
            FREERTOS_IPPROTO_UDP
        );

        if (socket == FREERTOS_INVALID_SOCKET)
        {
            printf("[SSDP] Socket create failed\n");

            vTaskDelay(pdMS_TO_TICKS(1000));
            continue;
        }

        FreeRTOS_setsockopt(
            socket,
            0,
            FREERTOS_SO_RCVTIMEO,
            &timeout,
            sizeof(timeout)
        );

        FreeRTOS_setsockopt(
            socket,
            0,
            FREERTOS_SO_SNDTIMEO,
            &timeout,
            sizeof(timeout)
        );

        /*
         * Bind UDP Port 1900.
         */
        bind_address.sin_family = FREERTOS_AF_INET;
        bind_address.sin_port =
            FreeRTOS_htons(SSDP_PORT);

        bind_address.sin_address.ulIP_IPv4 = 0;

        if (FreeRTOS_bind(
                socket,
                &bind_address,
                sizeof(bind_address)
            ) != 0)
        {
            printf("[SSDP] Bind failed\n");

            FreeRTOS_closesocket(socket);

            vTaskDelay(pdMS_TO_TICKS(1000));
            continue;
        }

        printf(
            "[SSDP] Server UDP port %d\n",
            SSDP_PORT
        );

        /*
         * Receive SSDP Request.
         */
        while (FreeRTOS_IsEndPointUp(ep) != pdFALSE)
        {
            socklen_t client_length =
                sizeof(client_address);

            int32_t received = FreeRTOS_recvfrom(
                socket,
                rx_buffer,
                sizeof(rx_buffer) - 1,
                0,
                &client_address,
                &client_length
            );

            if (received <= 0)
            {
                continue;
            }

            rx_buffer[received] = '\0';

            printf(
                "[SSDP] RX %ld bytes\n",
                (long)received
            );

            if (ssdp_is_search_request(rx_buffer)
                == pdFALSE)
            {
                continue;
            }

            printf("[SSDP] M-SEARCH received\n");

            int response_length =
                ssdp_build_response(ep);

            if (response_length <= 0 ||
                response_length >=
                    (int)sizeof(tx_buffer))
            {
                continue;
            }

            /*
             * Reply to client IP and source port.
             */
            int32_t sent = FreeRTOS_sendto(
                socket,
                tx_buffer,
                (size_t)response_length,
                0,
                &client_address,
                sizeof(client_address)
            );

            if (sent == response_length)
            {
                printf(
                    "[SSDP] TX %ld bytes\n",
                    (long)sent
                );
            }
            else
            {
                printf("[SSDP] Send failed\n");
            }
        }

        FreeRTOS_closesocket(socket);

        printf("[SSDP] Network down\n");
    }
}