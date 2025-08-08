#include <stdlib.h>
#include <unistd.h>

#include <libubus.h>
#include <libubox/blobmsg_json.h>
#include <libserialport.h>

#include "ports.h"

static const struct blobmsg_policy get_policy[5] = {
    [0] = { .name = "port", .type = BLOBMSG_TYPE_STRING },
    [1] = { .name = "pin", .type = BLOBMSG_TYPE_INT32 },
    [2] = { .name = "sensor", .type = BLOBMSG_TYPE_STRING },
    [3] = { .name = "model", .type = BLOBMSG_TYPE_STRING },
    [4] = { .name = "baud", .type = BLOBMSG_TYPE_INT32 },
};

int handle_get(struct ubus_context *ctx, struct ubus_object *obj, struct ubus_request_data *req, const char *m, struct blob_attr *msg) {
    int size = 5;
    struct blob_attr *tb[size];
    blobmsg_parse(get_policy, size, tb, blob_data(msg), blob_len(msg));

    if (!tb[0] || !tb[1] || !tb[2] || !tb[3] || !tb[4]) return UBUS_STATUS_UNKNOWN_ERROR;

    const char *name = blobmsg_get_string(tb[0]);
    int pin = blobmsg_get_u32(tb[1]);
    const char *sensor = blobmsg_get_string(tb[2]);
    const char *model = blobmsg_get_string(tb[3]);
    int baud = blobmsg_get_u32(tb[4]);

    struct sp_port *port = get_port(name, baud);
    if (!port) return UBUS_STATUS_CONNECTION_FAILED;

    char json[128];
    snprintf(json, sizeof(json), "{\"action\": \"get\", \"sensor\":\"%s\", \"pin\":%d, \"model\":\"%s\"}", sensor, pin, model);

    if (sp_blocking_write(port, json, strlen(json), 1000) < 0) {
        return UBUS_STATUS_UNKNOWN_ERROR;
    }

    struct blob_buf b = {0};
    blob_buf_init(&b, 0);
    char resp[256];

    char response_json[256] = {0};
    int n = sp_blocking_read(port, response_json, sizeof(response_json)-1, 1500);
    if (n > 0) {
        response_json[n] = '\0';
        char *end = response_json + strlen(response_json) - 1;
        while (end > response_json && (*end == '\n' || *end == '\r')) {
            *end = '\0';
            end--;
        }
        blobmsg_add_json_from_string(&b, response_json);
    } else return UBUS_STATUS_PARSE_ERROR;

    ubus_send_reply(ctx, req, b.head);
    blob_buf_free(&b);
    return 0;
}