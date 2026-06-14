#ifndef NET_MANAGER_H
#define NET_MANAGER_H

#include "net_types.h"

#include <stdbool.h>
#include <stdint.h>

bool net_init(void);
void net_process(uint32_t now_ms);
bool net_is_ready(void);
net_status_t net_get_status(void);
net_counters_t net_get_counters(void);
void net_note_tcp_connection(void);
void net_note_tcp_error(void);

#endif
