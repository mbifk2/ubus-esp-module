#include <stdio.h>

#include <libubus.h>
#include <libubox/uloop.h>

#include "ubus_paths.h"
#include "ports.h"

int main(void)
{
    struct ubus_context *ctx = ubus_connect(NULL);

    uloop_init();
    if (!ctx) return 1;

    ubus_add_uloop(ctx);

    if (load_paths(ctx) != 0) {
        ubus_free(ctx);
        return 1;
    }

    uloop_run();
    ubus_free(ctx);
    uloop_done();
    close_all_ports();
    return 0;
}
