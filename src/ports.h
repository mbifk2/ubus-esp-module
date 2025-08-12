#ifndef PORTS_H
#define PORTS_H

#include <libserialport.h>

#define MAX_PORTS 16
static int ESP_VIDS[] = { 0x10C4, 0x303A };
#define NUM_ESP_VIDS (sizeof(ESP_VIDS)/sizeof(ESP_VIDS[0]))

static struct {
    char name[128];
    struct sp_port *port;
} ports[MAX_PORTS];

int check_esp(const char *name);
struct sp_port *get_port(const char *name, int baud);
void close_all_ports();

#endif