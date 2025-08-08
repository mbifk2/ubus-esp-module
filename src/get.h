#ifndef GET_H
#define GET_H

int handle_get(struct ubus_context *ctx, struct ubus_object *obj, struct ubus_request_data *req, const char *m, struct blob_attr *msg);

#endif