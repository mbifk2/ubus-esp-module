#include <stdlib.h>
#include <string.h>

#include <libubus.h>
#include <libubox/blobmsg_json.h>
#include <libserialport.h>

#include "ports.h"

int get_devices(struct ubus_context *ctx, struct ubus_object *obj, struct ubus_request_data *req, const char *m, struct blob_attr *msg) {
    void *arr;
    struct blob_buf b = {0};

    blob_buf_init(&b, 0);
    arr = blobmsg_open_array(&b, "devices");

    struct sp_port **ports;
    if (sp_list_ports(&ports) != SP_OK) {
        blob_buf_free(&b);
        return UBUS_STATUS_UNKNOWN_ERROR;
    }

    int i;
    for (i = 0; ports[i] != NULL; i++) {
        struct sp_port *port = ports[i];
        void *item = blobmsg_open_table(&b, NULL);

        const char *name = sp_get_port_name(port);
        if (name) blobmsg_add_string(&b, "port", name);

        int vid;
        int pid;
        
        if (sp_get_port_usb_vid_pid(port, &vid, &pid) == SP_OK) {
            if (!check_esp(port)) {
                blobmsg_add_string(&b, "error", "Not an ESP device");
            } else {
                blobmsg_add_u32(&b, "vendor_id", vid);
                blobmsg_add_u32(&b, "product_id", pid);
            }
        }

        blobmsg_close_table(&b, item);
    }

    sp_free_port_list(ports);
    blobmsg_close_array(&b, arr);
    ubus_send_reply(ctx, req, b.head);
    blob_buf_free(&b);
    return 0;
}