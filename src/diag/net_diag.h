#ifndef NET_DIAG_H
#define NET_DIAG_H

#include "net_manager.h"
#include "tcp_echo.h"

void net_diag_print_boot(void);
void net_diag_print_status(const net_status_t *status);
void net_diag_print_echo_status(const tcp_echo_status_t *status);
void net_diag_print_summary(const net_counters_t *counters, const tcp_echo_status_t *echo_status);

#endif
