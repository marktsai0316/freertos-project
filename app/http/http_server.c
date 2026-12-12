#include "FreeRTOS.h"
#include "task.h"
#include "FreeRTOS_IP.h"
#include "FreeRTOS_Sockets.h"

#include "http_server.h"
#include "redfish.h"

#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>

#define HTTP_RX_SIZE 4096
#define HTTP_TX_SIZE 4096

static char request[HTTP_RX_SIZE];
static char response[HTTP_TX_SIZE];

static const char *status_text(int status)
{
    switch (status)
    {
        case 200: return "OK";
        case 204: return "No Content";
        case 400: return "Bad Request";
        case 404: return "Not Found";
        case 405: return "Method Not Allowed";
        case 413: return "Payload Too Large";
        default: return "Internal Server Error";
    }
}

static int send_all(
    Socket_t socket,
    const char *data,
    size_t length)
{
    while (length > 0)
    {
        BaseType_t n = FreeRTOS_send(
            socket, data, length, 0);

        if (n <= 0)
            return -1;

        data += n;
        length -= n;
    }

    return 0;
}

static void send_response(
    Socket_t socket,
    int status,
    const char *body)
{
    char header[256];

    int length = snprintf(
        header, sizeof(header),
        "HTTP/1.1 %d %s\r\n"
        "Content-Type: application/json\r\n"
        "Content-Length: %u\r\n"
        "Connection: close\r\n"
        "\r\n",
        status,
        status_text(status),
        (unsigned)strlen(body)
    );

    if (length <= 0 ||
        length >= sizeof(header))
        return;

    if (send_all(socket, header, length) == 0)
        send_all(socket, body, strlen(body));
}

/* Case-insensitive HTTP header name */

static int header_match(
    const char *line,
    const char *name)
{
    while (*name)
    {
        if (tolower((unsigned char)*line++) !=
            tolower((unsigned char)*name++))
            return 0;
    }

    return 1;
}

static void handle_client(Socket_t client)
{
    size_t used = 0;
    size_t body_length = 0;

    char *header_end = NULL;

    /* Receive HTTP header */

    while (used < sizeof(request) - 1)
    {
        BaseType_t n = FreeRTOS_recv(
            client,
            request + used,
            sizeof(request) - used - 1,
            0
        );

        if (n <= 0)
            return;

        used += n;
        request[used] = '\0';

        header_end = strstr(
            request, "\r\n\r\n");

        if (header_end)
            break;
    }

    if (!header_end)
    {
        send_response(client, 413, "{}");
        return;
    }

    char *body = header_end + 4;

    size_t header_size = body - request;

    /* Parse HTTP headers */

    char *line = strstr(request, "\r\n");

    if (!line)
        return;

    line += 2;

    int content_length_seen = 0;

    while (line < header_end)
    {
        char *next = strstr(line, "\r\n");

        if (!next)
            return;

        if (header_match(
                line, "Transfer-Encoding:"))
        {
            send_response(client, 400, "{}");
            return;
        }

        if (header_match(
                line, "Content-Length:"))
        {
            if (content_length_seen++)
            {
                send_response(client, 400, "{}");
                return;
            }

            char *start = line + 15;
            char *end;

            while (*start == ' ' ||
                   *start == '\t')
                start++;

            if (!isdigit((unsigned char)*start))
            {
                send_response(client, 400, "{}");
                return;
            }

            unsigned long value =
                strtoul(start, &end, 10);

            while (end < next &&
                   (*end == ' ' || *end == '\t'))
                end++;

            if (end != next)
            {
                send_response(client, 400, "{}");
                return;
            }

            if (value >
                sizeof(request) - header_size - 1)
            {
                send_response(client, 413, "{}");
                return;
            }

            body_length = (size_t)value;
        }

        line = next + 2;
    }

    /* Receive remaining body */

    while (used < header_size + body_length)
    {
        BaseType_t n = FreeRTOS_recv(
            client,
            request + used,
            header_size + body_length - used,
            0
        );

        if (n <= 0)
            return;

        used += n;
    }

    body[body_length] = '\0';

    char method[8];
    char uri[256];
    char version[16];

    if (sscanf(
            request,
            "%7s %255s %15s",
            method, uri, version) != 3)
    {
        send_response(client, 400, "{}");
        return;
    }

    printf("[HTTP] %s %s\n", method, uri);

    int status = redfish_handle(
        method,
        uri,
        body,
        response,
        sizeof(response)
    );

    send_response(client, status, response);
}

void http_server_task(void *param)
{
    (void)param;

    Socket_t server = FreeRTOS_socket(
        FREERTOS_AF_INET,
        FREERTOS_SOCK_STREAM,
        FREERTOS_IPPROTO_TCP
    );

    configASSERT(
        server != FREERTOS_INVALID_SOCKET
    );

    struct freertos_sockaddr address = {0};

    address.sin_port =
        FreeRTOS_htons(HTTP_PORT);

    configASSERT(
        FreeRTOS_bind(
            server,
            &address,
            sizeof(address)) == 0
    );

    configASSERT(
        FreeRTOS_listen(server, 4) == 0
    );

    printf("[HTTP] Server port %d\n",
           HTTP_PORT);

    while (1)
    {
        Socket_t client = FreeRTOS_accept(
            server, NULL, NULL);

        if (client == FREERTOS_INVALID_SOCKET ||
            client == NULL)
        {
            vTaskDelay(pdMS_TO_TICKS(100));
            continue;
        }

        TickType_t timeout =
            pdMS_TO_TICKS(2000);

        FreeRTOS_setsockopt(
            client,
            0,
            FREERTOS_SO_RCVTIMEO,
            &timeout,
            sizeof(timeout)
        );

        FreeRTOS_setsockopt(
            client,
            0,
            FREERTOS_SO_SNDTIMEO,
            &timeout,
            sizeof(timeout)
        );

        handle_client(client);

        FreeRTOS_closesocket(client);
    }
}