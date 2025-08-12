#include <string.h>

#include <libserialport.h>

#include "ports.h"

int check_esp(const char *name) {
    int vid, pid;
    struct sp_port *port = get_port(name, 9600);
    if (!port) return 0;

    if (sp_get_port_usb_vid_pid(port, &vid, &pid) != SP_OK)
        return 0;

    int i;
    for (i = 0; i < sizeof(ESP_VIDS)/sizeof(ESP_VIDS[0]); i++) {
        if (vid == ESP_VIDS[i])
            return 1;
    }
    return 0;
}

struct sp_port *get_port(const char *name, int baud) {
    for (int i = 0; i < MAX_PORTS; ++i) {
        if (ports[i].port && strcmp(ports[i].name, name) == 0) {
            return ports[i].port;
        }
    }
    struct sp_port *port = NULL;
    if (sp_get_port_by_name(name, &port) != SP_OK) return NULL;
    if (sp_open(port, SP_MODE_READ_WRITE) != SP_OK) {
        sp_free_port(port);
        return NULL;
    }
    sp_set_baudrate(port, baud);
    for (int i = 0; i < MAX_PORTS; ++i) {
        if (!ports[i].port) {
            strncpy(ports[i].name, name, sizeof(ports[i].name)-1);
            ports[i].port = port;
            return port;
        }
    }
    sp_close(port);
    sp_free_port(port);
    return NULL;
}

void close_all_ports() {
    for (int i = 0; i < MAX_PORTS; ++i) {
        if (ports[i].port) {
            sp_close(ports[i].port);
            sp_free_port(ports[i].port);
            ports[i].port = NULL;
        }
    }
}