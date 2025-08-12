#include <stdlib.h>
#include <unistd.h>

#include <libubus.h>
#include <libubox/blobmsg_json.h>
#include <libserialport.h>

#include "ports.h"
#include "onoff_pin.h"
#include "io.h"

int handle_onoff(struct ubus_context *ctx, struct ubus_object *obj, struct ubus_request_data *req, const char *m, struct blob_attr *msg) {
    int size = 2;
    struct blob_attr *tb[size];
    blobmsg_parse(onoff_policy, size, tb, blob_data(msg), blob_len(msg));

    if (!tb[0] || !tb[1]) return UBUS_STATUS_INVALID_ARGUMENT;

    const char *name = blobmsg_get_string(tb[0]);
    if (!check_esp(name)) return UBUS_STATUS_NO_DATA;
    int pin = blobmsg_get_u32(tb[1]);
    int baud = 9600;

    struct sp_port *port = get_port(name, baud);
    if (!port) return UBUS_STATUS_INVALID_COMMAND;
    char json[64];
    snprintf(json, sizeof(json), "{\"action\":\"%s\", \"pin\":%d}", m, pin);

    if (sp_blocking_write(port, json, strlen(json), 1000) < 0) {
        return UBUS_STATUS_NOT_SUPPORTED;
    }

    read_res(ctx, req, port);
    
    return 0;
}