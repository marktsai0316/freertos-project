#include "redfish.h"
#include "bsp_pch.h"
#include "bsp_power.h"
#include "bsp_i2c.h"
#include "cJSON.h"

#include <stdio.h>
#include <string.h>
#include <stdint.h>

#define ROOT "/redfish/v1"

#define SYSTEM_URI ROOT "/Systems/1"

#define RESET_URI SYSTEM_URI \
    "/Actions/ComputerSystem.Reset"

#define SENSOR_URI ROOT \
    "/Chassis/1/Sensors/Temperature"

static const char *acpi_state(void)
{
    switch (bsp_pch_get_state())
    {
        case PCH_S0: return "S0";
        case PCH_S3: return "S3";
        case PCH_S4: return "S4";
        case PCH_S5: return "S5";
        case PCH_G3: return "G3";
        default: return "Unknown";
    }
}

static const char *power_state(void)
{
    return bsp_pch_get_state() == PCH_S0
        ? "On" : "Off";
}

static int error_response(
    char *out,
    size_t size,
    int status,
    const char *message)
{
    snprintf(out, size,
        "{\"error\":{"
        "\"code\":\"Simulator.Error\","
        "\"message\":\"%s\"}}",
        message);

    return status;
}

static int handle_reset(
    const char *body,
    char *out,
    size_t size)
{
    cJSON *json = cJSON_Parse(body);

    if (!json)
        return error_response(
            out, size, 400, "Invalid JSON");

    cJSON *type =
        cJSON_GetObjectItemCaseSensitive(
            json, "ResetType");

    int result = -1;

    if (cJSON_IsString(type))
    {
        const char *value = type->valuestring;

        if (strcmp(value, "On") == 0)
        {
            pch_state_t state =
                bsp_pch_get_state();

            if (state == PCH_S0)
                result = 0;
            else if (state == PCH_S3 ||
                     state == PCH_S4)
                result = bsp_power_wake();
            else
                result = bsp_power_on();
        }
        else if (strcmp(value, "ForceOff") == 0)
        {
            result =
                bsp_pch_get_state() == PCH_S5
                ? 0 : bsp_power_off();
        }
        else if (strcmp(
                     value, "ForceRestart") == 0)
        {
            result = bsp_power_reset();
        }
    }

    cJSON_Delete(json);

    if (result != 0)
        return error_response(
            out, size, 400,
            "Unsupported action or power state");

    out[0] = '\0';

    return 204;
}

static int collection(
    const char *uri,
    const char *member,
    char *out,
    size_t size)
{
    snprintf(out, size,
        "{"
        "\"@odata.id\":\"%s\","
        "\"Members@odata.count\":1,"
        "\"Members\":["
        "{\"@odata.id\":\"%s\"}"
        "]}",
        uri, member);

    return 200;
}

int redfish_handle(
    const char *method,
    const char *uri,
    const char *body,
    char *out,
    size_t size)
{
    out[0] = '\0';

    if (strcmp(method, "POST") == 0 &&
        strcmp(uri, RESET_URI) == 0)
    {
        return handle_reset(body, out, size);
    }

    if (strcmp(method, "GET") != 0)
        return error_response(
            out, size, 405,
            "Method not allowed");

    /* Service Root */

    if (strcmp(uri, ROOT) == 0 ||
        strcmp(uri, ROOT "/") == 0)
    {
        snprintf(out, size,
            "{"
            "\"@odata.id\":\"/redfish/v1/\","
            "\"@odata.type\":"
            "\"#ServiceRoot.v1_0_0.ServiceRoot\","
            "\"Id\":\"RootService\","
            "\"Name\":\"Virtual eBMC\","
            "\"RedfishVersion\":\"1.0.0\","
            "\"Systems\":{"
            "\"@odata.id\":\"/redfish/v1/Systems\"},"
            "\"Chassis\":{"
            "\"@odata.id\":\"/redfish/v1/Chassis\"},"
            "\"Managers\":{"
            "\"@odata.id\":\"/redfish/v1/Managers\"}"
            "}");

        return 200;
    }

    /* Collections */

    if (strcmp(uri, ROOT "/Systems") == 0)
        return collection(
            uri, SYSTEM_URI, out, size);

    if (strcmp(uri, ROOT "/Chassis") == 0)
        return collection(
            uri, ROOT "/Chassis/1", out, size);

    if (strcmp(uri, ROOT "/Managers") == 0)
        return collection(
            uri, ROOT "/Managers/1", out, size);

    if (strcmp(
            uri, ROOT "/Chassis/1/Sensors") == 0)
        return collection(
            uri, SENSOR_URI, out, size);

    /* Computer System */

    if (strcmp(uri, SYSTEM_URI) == 0)
    {
        snprintf(out, size,
            "{"
            "\"@odata.id\":\"%s\","
            "\"@odata.type\":"
            "\"#ComputerSystem.v1_0_0.ComputerSystem\","
            "\"Id\":\"1\","
            "\"Name\":\"Virtual Host\","
            "\"SystemType\":\"Physical\","
            "\"PowerState\":\"%s\","
            "\"Oem\":{"
            "\"Simulator\":{\"ACPIState\":\"%s\"}},"
            "\"Actions\":{"
            "\"#ComputerSystem.Reset\":{"
            "\"target\":\"%s\","
            "\"ResetType@Redfish.AllowableValues\":"
            "[\"On\",\"ForceOff\",\"ForceRestart\"]"
            "}}}",
            SYSTEM_URI,
            power_state(),
            acpi_state(),
            RESET_URI);

        return 200;
    }

    /* Chassis */

    if (strcmp(uri, ROOT "/Chassis/1") == 0)
    {
        snprintf(out, size,
            "{"
            "\"@odata.id\":\"%s\","
            "\"Id\":\"1\","
            "\"Name\":\"Virtual Chassis\","
            "\"ChassisType\":\"Desktop\","
            "\"PowerState\":\"%s\","
            "\"Sensors\":{"
            "\"@odata.id\":"
            "\"/redfish/v1/Chassis/1/Sensors\"}"
            "}",
            uri, power_state());

        return 200;
    }

    /* Temperature Sensor */

    if (strcmp(uri, SENSOR_URI) == 0)
    {
        uint8_t temp;

        if (bsp_i2c_read(
                0x48, 0, &temp, 1) != 0)
            return error_response(
                out, size, 500,
                "Sensor read failed");

        snprintf(out, size,
            "{"
            "\"@odata.id\":\"%s\","
            "\"Id\":\"Temperature\","
            "\"Name\":\"Board Temperature\","
            "\"Reading\":%u,"
            "\"ReadingUnits\":\"Cel\","
            "\"ReadingType\":\"Temperature\""
            "}",
            uri, (unsigned)temp);

        return 200;
    }

    /* Manager */

    if (strcmp(uri, ROOT "/Managers/1") == 0)
    {
        snprintf(out, size,
            "{"
            "\"@odata.id\":\"%s\","
            "\"Id\":\"1\","
            "\"Name\":\"Virtual eBMC\","
            "\"ManagerType\":\"BMC\","
            "\"FirmwareVersion\":\"0.4.0\","
            "\"Model\":\"Simulator BSP\""
            "}", uri);

        return 200;
    }

    return error_response(
        out, size, 404, "Resource not found");
}