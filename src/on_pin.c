#include <stdlib.h>
#include <unistd.h>

#include <libubus.h>
#include <libubox/blobmsg_json.h>
#include <libserialport.h>

#include "on_pin.h"
#include "ports.h"

static const struct blobmsg_policy on_policy[4] = {
    [0] = { .name = "port", .type = BLOBMSG_TYPE_STRING },
    [1] = { .name = "pin", .type = BLOBMSG_TYPE_INT32 },
    [2] = { .name = "baud", .type = BLOBMSG_TYPE_INT32 },
};

int on_pin(struct ubus_context *ctx, struct ubus_object *obj, struct ubus_request_data *req, const char *m, struct blob_attr *msg) {
    int size = 4;
    struct blob_attr *tb[size];
    blobmsg_parse(on_policy, size, tb, blob_data(msg), blob_len(msg));

    if (!tb[0] || !tb[1] || !tb[2]) return UBUS_STATUS_UNKNOWN_ERROR;

    const char *name = blobmsg_get_string(tb[0]);
    int pin = blobmsg_get_u32(tb[1]);
    int baud = blobmsg_get_u32(tb[2]);

    struct sp_port *port = get_port(name, baud);
    if (!port) return UBUS_STATUS_CONNECTION_FAILED;

    char json[39];
    snprintf(json, sizeof(json), "{\"action\":\"on\", \"pin\":%d}", pin);
    if (sp_blocking_write(port, json, strlen(json), 1000) < 0) {
        return UBUS_STATUS_UNKNOWN_ERROR;
    }

    struct blob_buf b = {0};
    blob_buf_init(&b, 0);
    blobmsg_add_string(&b, "status", "sent");
    ubus_send_reply(ctx, req, b.head);
    blob_buf_free(&b);
    return 0;
}