#include "FreeRTOS.h"
#include "task.h"

#include "FreeRTOS_IP.h"
#include "FreeRTOS_Routing.h"

#include "network.h"
#include "http_server.h"

#include <stdio.h>

static NetworkInterface_t interface;
static NetworkEndPoint_t endpoint;

static const uint8_t ip[4] =
{
    192, 168, 18, 200
};

static const uint8_t mask[4] =
{
    255, 255, 255, 0
};

static const uint8_t gateway[4] =
{
    192, 168, 18, 1
};

static const uint8_t dns[4] =
{
    192, 168, 18, 1
};

static const uint8_t mac[6] =
{
    0x02, 0x12, 0x00,
    0x00, 0x00, 0x01
};

extern NetworkInterface_t *
pxWinPcap_FillInterfaceDescriptor(
    BaseType_t index,
    NetworkInterface_t *interface
);

void network_init(void)
{
    pxWinPcap_FillInterfaceDescriptor(
        0,
        &interface
    );

    FreeRTOS_FillEndPoint(
        &interface,
        &endpoint,
        ip,
        mask,
        gateway,
        dns,
        mac
    );

    /* Enable DHCP client */
    //endpoint.bits.bWantDHCP = pdTRUE;

    configASSERT(
        FreeRTOS_IPInit_Multi() == pdPASS
    );
}

void vApplicationIPNetworkEventHook_Multi(
    eIPCallbackEvent_t event,
    NetworkEndPoint_t *ep)
{
    static BaseType_t started = pdFALSE;
    static TaskHandle_t pingHandle = NULL;
    char buffer[16];

    if (ep != &endpoint)
    {
        return;
    }

    if (event == eNetworkUp)
    {
        printf("[NET] Network UP\n");

        FreeRTOS_inet_ntoa(
            ep->ipv4_settings.ulIPAddress,
            buffer);
        printf("[NET] IP Address : %s\n", buffer);

        FreeRTOS_inet_ntoa(
            ep->ipv4_settings.ulNetMask,
            buffer);
        printf("[NET] Netmask    : %s\n", buffer);

        FreeRTOS_inet_ntoa(
            ep->ipv4_settings.ulGatewayAddress,
            buffer);
        printf("[NET] Gateway    : %s\n", buffer);

        FreeRTOS_inet_ntoa(
            ep->ipv4_settings.ulDNSServerAddresses[0],
            buffer);
        printf("[NET] DNS        : %s\n", buffer);

        if (!started)
        {



            if (xTaskCreate(
                    http_server_task,
                    "HTTP",
                    2048,
                    NULL,
                    2,
                    NULL) == pdPASS)
            {
                started = pdTRUE;
            }
            else
            {
                printf("[HTTP] Task creation failed\n");
            }
extern void ping_gateway(NetworkEndPoint_t *ep);
            ping_gateway(ep);

            /* Start Ping Task */
            if (pingHandle == NULL)
            {
extern void ping_task(void *param);
                xTaskCreate(
                    ping_task, //see network/ping.c
                    "PING",
                    1024,
                    ep,
                    2,
                    &pingHandle
                );
            }




        }
    }

    if (event == eNetworkDown)
    {
        printf("[NET] Network DOWN\n");
    }
}