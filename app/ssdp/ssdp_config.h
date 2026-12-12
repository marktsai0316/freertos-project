#ifndef SSDP_CONFIG_H
#define SSDP_CONFIG_H

#define SSDP_PORT              1900
#define SSDP_TASK_STACK_SIZE   2048
#define SSDP_TASK_PRIORITY     2

#define SSDP_RX_BUFFER_SIZE    1024
#define SSDP_TX_BUFFER_SIZE    1024

#define SSDP_HTTP_PORT         8080
#define SSDP_MAX_AGE           1800

#define SSDP_SERVICE_TYPE \
    "urn:dmtf-org:service:redfish-rest:1"

#define SSDP_UUID \
    "550e8400-e29b-41d4-a716-446655440000"
/*
#define SSDP_SERVER_NAME \
    "FreeRTOS UPnP/1.1 BMC/0.1"
*/    
#define SSDP_SERVER_NAME \
    "FreeRTOS UPnP/1.1 BMC/0.2"

//SSDP v0.2
#define SSDP_MULTICAST_IP       "239.255.255.250"

#define SSDP_MULTICAST_MAC     \
    {0x01, 0x00, 0x5E, 0x7F, 0xFF, 0xFA}

#define SSDP_MULTICAST_ENABLE   1

#endif