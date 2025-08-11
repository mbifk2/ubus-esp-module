#include <stdio.h>

#include <libubus.h>
#include <libubox/blobmsg_json.h>
#include <libserialport.h>

int read_res(struct ubus_context *ctx, struct ubus_request_data *req, struct sp_port *port) {
    char response_json[256] = {0};
    int n = sp_blocking_read(port, response_json, sizeof(response_json)-1, 1500);
    if (n > 0) {
        response_json[n] = '\0';
        char *end = response_json + strlen(response_json) - 1;
        while (end > response_json && (*end == '\n' || *end == '\r')) {
            *end = '\0';
            end--;
        }
        struct blob_buf b = {0};
        blob_buf_init(&b, 0);
        blobmsg_add_json_from_string(&b, response_json);
        ubus_send_reply(ctx, req, b.head);
        blob_buf_free(&b);
        return 0;
    }
    return UBUS_STATUS_NO_DATA;
}