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
        const char *name = sp_get_port_name(ports[i]);
        int vid;
        int pid;

        char vid_x[32];
        char pid_x[32];

        if (check_esp(name) && sp_get_port_usb_vid_pid(ports[i], &vid, &pid) == SP_OK) {
            void *item = blobmsg_open_table(&b, NULL);
            blobmsg_add_string(&b, "port", name);
            snprintf(vid_x, sizeof(vid_x), "0x%X", vid);
            snprintf(pid_x, sizeof(pid_x), "0x%X", pid);
            blobmsg_add_string(&b, "vendor_id", vid_x);
            blobmsg_add_string(&b, "product_id", pid_x);
            blobmsg_close_table(&b, item);
        }
    }

    sp_free_port_list(ports);
    blobmsg_close_array(&b, arr);
    ubus_send_reply(ctx, req, b.head);
    blob_buf_free(&b);
    return 0;
}