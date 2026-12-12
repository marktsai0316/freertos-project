#ifndef BSP_MAILBOX_H
#define BSP_MAILBOX_H

#include <stdint.h>

#define MAILBOX_MAX_DATA 32

#define MB_CMD_GET_VERSION  0x01
#define MB_CMD_GET_TEMP     0x02
#define MB_CMD_GET_POWER    0x03

typedef struct
{
    uint8_t command;
    uint8_t length;
    uint8_t data[MAILBOX_MAX_DATA];

} mailbox_message_t;

void bsp_mailbox_init(void);

int bsp_mailbox_host_write(
    const mailbox_message_t *msg
);

int bsp_mailbox_bmc_read(
    mailbox_message_t *msg,
    uint32_t timeout_ms
);

int bsp_mailbox_bmc_write(
    const mailbox_message_t *msg
);

int bsp_mailbox_host_read(
    mailbox_message_t *msg,
    uint32_t timeout_ms
);

#endif