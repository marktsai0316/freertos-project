#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>

#include "FreeRTOS.h"
#include "FreeRTOS_IP.h"

/*
 * FreeRTOS+TCP Random Number Hook
 *
 * For simulator development only.
 */
BaseType_t xApplicationGetRandomNumber(uint32_t *pulNumber)
{
    if (pulNumber == NULL)
    {
        return pdFALSE;
    }

    *pulNumber = ((uint32_t)rand() << 16) ^
                 ((uint32_t)rand());

    return pdTRUE;
}

/*
 * FreeRTOS+TCP Ping Reply Hook
 */
 /*
void vApplicationPingReplyHook(
    ePingReplyStatus_t eStatus,
    uint16_t usIdentifier)
{
    if (eStatus == eSuccess)
    {
        printf("[NET] Ping reply: ID=%u\n",
               (unsigned int)usIdentifier);
    }
    else
    {
        printf("[NET] Ping failed: status=%d\n",
               (int)eStatus);
    }
}
#include <stdio.h>
#include "FreeRTOS.h"
#include "FreeRTOS_IP.h"
*/
/*
void vApplicationPingReplyHook(
    ePingReplyStatus_t eStatus,
    uint16_t usIdentifier)
{
    printf("[PING] Reply ID=%u Status=%d\n",
           (unsigned int)usIdentifier,
           (int)eStatus);
}
*/
void vApplicationPingReplyHook(
    ePingReplyStatus_t eStatus,
    uint16_t usIdentifier)
{
    switch (eStatus)
    {
        case eSuccess:
            printf("[PING] Reply OK, ID=%u\n",
                   (unsigned int)usIdentifier);
            break;

        case eInvalidChecksum:
            printf("[PING] Invalid checksum\n");
            break;

        case eInvalidData:
            printf("[PING] Invalid data\n");
            break;

        default:
            printf("[PING] Unknown status\n");
            break;
    }
}
    
uint32_t ulApplicationGetNextSequenceNumber(
    uint32_t ulSourceAddress,
    uint16_t usSourcePort,
    uint32_t ulDestinationAddress,
    uint16_t usDestinationPort)
{
    uint32_t ulRandomNumber = 0;

    (void)ulSourceAddress;
    (void)usSourcePort;
    (void)ulDestinationAddress;
    (void)usDestinationPort;

    xApplicationGetRandomNumber(&ulRandomNumber);

    return ulRandomNumber;
}

#include "FreeRTOS_DHCP.h"
/*
eDHCPCallbackAnswer_t xApplicationDHCPHook_Multi(
    eDHCPCallbackPhase_t eDHCPPhase,
    struct xNetworkEndPoint *pxEndPoint,
    IP_Address_t *pxIPAddress)
{
    (void)eDHCPPhase;
    (void)pxEndPoint;
    (void)pxIPAddress;

    return eDHCPContinue;
}
*/

eDHCPCallbackAnswer_t xApplicationDHCPHook_Multi(
    eDHCPCallbackPhase_t eDHCPPhase,
    NetworkEndPoint_t *pxEndPoint,
    IP_Address_t *pxIPAddress)
{
    char buffer[16];

    (void)pxEndPoint;

    switch (eDHCPPhase)
    {
        case eDHCPPhasePreDiscover:

            printf("[DHCP] PreDiscover\n");
            break;

        case eDHCPPhasePreRequest:

            FreeRTOS_inet_ntoa(
                pxIPAddress->ulIP_IPv4,
                buffer);

            printf("[DHCP] Offered IP: %s\n", buffer);
            break;

        default:
            break;
    }

    return eDHCPContinue;
}
#include "FreeRTOS_Routing.h"

BaseType_t xApplicationDNSQueryHook_Multi(
    NetworkEndPoint_t *pxEndPoint,
    const char *pcName)
{
    (void)pxEndPoint;

    if (pcName == NULL)
    {
        return pdFALSE;
    }

    if (strcmp(pcName, "freertos-bmc") == 0)
    {
        return pdTRUE;
    }

    if (strcmp(pcName, "freertos-bmc.local") == 0)
    {
        return pdTRUE;
    }

    return pdFALSE;
}