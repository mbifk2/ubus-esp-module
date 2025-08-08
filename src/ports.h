#ifndef PORTS_H
#define PORTS_H

#include <libserialport.h>

struct sp_port *get_port(const char *name, int baud);
void close_all_ports();

#endif