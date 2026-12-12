#include "bsp_i2c.h"
#include <string.h>
#include <stdio.h>

#define I2C_TEMP_SENSOR  0x48
#define I2C_EEPROM       0x50
#define DEVICE_SIZE     256

static uint8_t temp_sensor[DEVICE_SIZE];
static uint8_t eeprom[DEVICE_SIZE];

static uint8_t *get_device(uint8_t addr)
{
    switch (addr)
    {
        case I2C_TEMP_SENSOR:
            return temp_sensor;

        case I2C_EEPROM:
            return eeprom;

        default:
            return NULL;
    }
}

void bsp_i2c_init(void)
{
    memset(temp_sensor, 0, sizeof(temp_sensor));
    memset(eeprom, 0xFF, sizeof(eeprom));

    temp_sensor[0] = 25;

    printf("[I2C] Virtual bus initialized\n");
    printf("[I2C] Device 0x48: Temperature Sensor\n");
    printf("[I2C] Device 0x50: EEPROM\n");
}

int bsp_i2c_read(
    uint8_t addr,
    uint8_t reg,
    uint8_t *data,
    size_t len)
{
    uint8_t *device = get_device(addr);

    if (!device || !data ||
        len > DEVICE_SIZE - (size_t)reg)
        return -1;

    memcpy(data, &device[reg], len);

    return 0;
}

int bsp_i2c_write(
    uint8_t addr,
    uint8_t reg,
    const uint8_t *data,
    size_t len)
{
    uint8_t *device = get_device(addr);

    if (!device || !data ||
        len > DEVICE_SIZE - (size_t)reg)
        return -1;

    memcpy(&device[reg], data, len);

    return 0;
}