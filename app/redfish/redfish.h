#ifndef REDFISH_H
#define REDFISH_H

#include <stddef.h>

int redfish_handle(
    const char *method,
    const char *uri,
    const char *body,
    char *response,
    size_t response_size
);

#endif