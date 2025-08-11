#ifndef ONOFF_PIN_H
#define ONOFF_PIN_H

static const struct blobmsg_policy onoff_policy[2] = {
    [0] = { .name = "port", .type = BLOBMSG_TYPE_STRING },
    [1] = { .name = "pin", .type = BLOBMSG_TYPE_INT32 },
};

int handle_onoff(struct ubus_context *ctx, struct ubus_object *obj, struct ubus_request_data *req, const char *m, struct blob_attr *msg);

#endif
