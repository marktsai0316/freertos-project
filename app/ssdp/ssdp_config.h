#ifndef SSDP_CONFIG_H
#define SSDP_CONFIG_H

#define SSDP_PORT              1900
#define SSDP_MULTICAST_IP      "239.255.255.250"

#define SSDP_HTTP_PORT         8080
#define SSDP_MAX_AGE           1800

#define SSDP_RX_BUFFER_SIZE    1536
#define SSDP_TX_BUFFER_SIZE    1024

#define SSDP_TASK_STACK_SIZE   2048
#define SSDP_TASK_PRIORITY     2

#define SSDP_UUID \
    "uuid:12345678-1234-1234-1234-123456789abc"

#define SSDP_SEARCH_TARGET \
    "urn:dmtf-org:service:redfish-rest:1"

#define SSDP_SERVER_NAME \
    "FreeRTOS/1.0 UPnP/1.1 Redfish/1.0"

#endif