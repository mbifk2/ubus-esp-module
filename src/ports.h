#ifndef PORTS_H
#define PORTS_H

#include <libserialport.h>

int check_esp(struct sp_port *port);
struct sp_port *get_port(const char *name, int baud);
void close_all_ports();

#endif