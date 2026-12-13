
#include <stdio.h>
#include <string.h>

#include "FreeRTOS.h"
#include "task.h"
#include "FreeRTOS_IP.h"
#include "FreeRTOS_Sockets.h"
#include "FreeRTOS_Routing.h"

#include "ssdp.h"
#include "ssdp_config.h"

static char rx_buffer[SSDP_RX_BUFFER_SIZE];
static char tx_buffer[SSDP_TX_BUFFER_SIZE];

static const char *ssdp_get_target(const char *request)
{
    if (strstr(request, "M-SEARCH * HTTP/1.1") == NULL)
        return NULL;

    if (strstr(request, "ssdp:discover") == NULL)
        return NULL;

    if (strstr(request, "ST: ssdp:all") != NULL)
        return SSDP_SEARCH_TARGET;

    if (strstr(request, "ST: " SSDP_SEARCH_TARGET) != NULL)
        return SSDP_SEARCH_TARGET;

    return NULL;
}

void ssdp_server_task(void *pvParameters)
{
    NetworkEndPoint_t *ep =
        (NetworkEndPoint_t *)pvParameters;

    Socket_t sock;
    struct freertos_sockaddr local_addr = {0};
    struct freertos_sockaddr remote_addr = {0};

    socklen_t remote_len;
    BaseType_t received;
    TickType_t timeout = pdMS_TO_TICKS(1000);

    char ip_string[16];

    configASSERT(ep != NULL);

    sock = FreeRTOS_socket(
        FREERTOS_AF_INET,
        FREERTOS_SOCK_DGRAM,
        FREERTOS_IPPROTO_UDP
    );

    if (sock == FREERTOS_INVALID_SOCKET)
    {
        printf("[SSDP] Socket failed\n");
        vTaskDelete(NULL);
        return;
    }

    local_addr.sin_family = FREERTOS_AF_INET;
    local_addr.sin_port = FreeRTOS_htons(SSDP_PORT);
    local_addr.sin_address.ulIP_IPv4 = 0;

    FreeRTOS_setsockopt(
        sock,
        0,
        FREERTOS_SO_RCVTIMEO,
        &timeout,
        sizeof(timeout)
    );

    if (FreeRTOS_bind(
            sock,
            &local_addr,
            sizeof(local_addr)) != 0)
    {
        printf("[SSDP] Bind failed\n");

        FreeRTOS_closesocket(sock);
        vTaskDelete(NULL);
        return;
    }

    printf("[SSDP] v0.2 started\n");
    printf("[SSDP] UDP port %d\n", SSDP_PORT);
    printf("[SSDP] Multicast %s\n", SSDP_MULTICAST_IP);

    for (;;)
    {
        remote_len = sizeof(remote_addr);

        received = FreeRTOS_recvfrom(
            sock,
            rx_buffer,
            sizeof(rx_buffer) - 1,
            0,
            &remote_addr,
            &remote_len
        );

        if (received <= 0)
            continue;

        rx_buffer[received] = '\0';

        const char *target =
            ssdp_get_target(rx_buffer);

        if (target == NULL)
            continue;

        FreeRTOS_inet_ntoa(
            ep->ipv4_settings.ulIPAddress,
            ip_string
        );

        int length = snprintf(
            tx_buffer,
            sizeof(tx_buffer),

            "HTTP/1.1 200 OK\r\n"
            "CACHE-CONTROL: max-age=%d\r\n"
            "EXT:\r\n"
            "LOCATION: http://%s:%d/redfish/v1/\r\n"
            "SERVER: %s\r\n"
            "ST: %s\r\n"
            "USN: %s::%s\r\n"
            "\r\n",

            SSDP_MAX_AGE,
            ip_string,
            SSDP_HTTP_PORT,
            SSDP_SERVER_NAME,
            target,
            SSDP_UUID,
            target
        );

        if (length <= 0 ||
            length >= sizeof(tx_buffer))
            continue;

        BaseType_t sent = FreeRTOS_sendto(
            sock,
            tx_buffer,
            length,
            0,
            &remote_addr,
            remote_len
        );

        printf("[SSDP] Response: %ld bytes\n",
               (long)sent);
    }
}
