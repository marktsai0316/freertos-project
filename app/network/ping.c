#include <stdio.h>
#include "FreeRTOS.h"
#include "task.h"
#include "FreeRTOS_IP.h"
#include "FreeRTOS_Routing.h"

void ping_gateway(NetworkEndPoint_t *ep)
{
    uint32_t gateway =
        ep->ipv4_settings.ulGatewayAddress;

    if (gateway == 0)
    {
        printf("[PING] No gateway configured\n");
        return;
    }

    BaseType_t id = FreeRTOS_SendPingRequest(
        gateway,
        32,
        pdMS_TO_TICKS(100)
    );

    printf("[PING] Request ID=%ld\n", (long)id);
}

//detect Gateway Link Status.
void ping_task(void *pvParameters)
{
    NetworkEndPoint_t *ep =
        (NetworkEndPoint_t *)pvParameters;

    for (;;)
    {
        uint32_t gateway =
            ep->ipv4_settings.ulGatewayAddress;

        if (FreeRTOS_IsEndPointUp(ep) &&
            gateway != 0)
        {
            BaseType_t id = FreeRTOS_SendPingRequest(
                gateway,
                32,
                pdMS_TO_TICKS(1000)
            );

            if (id != pdFAIL)
            {
                printf("detect Gateway Link Status...");
                printf("[PING] Request ID=%ld\n",
                       (long)id);
            }
            else
            {
                printf("[PING] Send failed\n");
            }
        }

        vTaskDelay(pdMS_TO_TICKS(3000));
    }
}

