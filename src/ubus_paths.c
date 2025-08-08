#include <stdlib.h>

#include <libubus.h>
#include <libubox/blobmsg_json.h>

#include "devices.h"
#include "onoff_pin.h"
#include "get.h"

int load_paths(struct ubus_context *ctx) {
    static const struct ubus_method methods[] = {
        UBUS_METHOD_NOARG("devices", get_devices),
        UBUS_METHOD_NOARG("on", handle_onoff),
        UBUS_METHOD_NOARG("off", handle_onoff),
        UBUS_METHOD_NOARG("get", handle_get),
    };

    static struct ubus_object_type obj_type = UBUS_OBJECT_TYPE("esp-devices", methods);

    static struct ubus_object obj = {
        .name = "esp.devices",
        .type = &obj_type,
        .methods = methods,
        .n_methods = ARRAY_SIZE(methods),
    };

    return ubus_add_object(ctx, &obj);
}