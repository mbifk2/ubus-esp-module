#ifndef DEVICES_H
#define DEVICES_H

int get_devices(struct ubus_context *ctx, struct ubus_object *obj, struct ubus_request_data *req, const char *m, struct blob_attr *msg);

#endif 
