#ifndef GET_H
#define GET_H

static const struct blobmsg_policy get_policy[4] = {
    [0] = { .name = "port", .type = BLOBMSG_TYPE_STRING },
    [1] = { .name = "pin", .type = BLOBMSG_TYPE_INT32 },
    [2] = { .name = "sensor", .type = BLOBMSG_TYPE_STRING },
    [3] = { .name = "model", .type = BLOBMSG_TYPE_STRING },
};

int handle_get(struct ubus_context *ctx, struct ubus_object *obj, struct ubus_request_data *req, const char *m, struct blob_attr *msg);

#endif