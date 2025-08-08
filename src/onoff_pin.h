#ifndef ONOFF_PIN_H
#define ONOFF_PIN_H

int handle_onoff(struct ubus_context *ctx, struct ubus_object *obj, struct ubus_request_data *req, const char *m, struct blob_attr *msg);

#endif
