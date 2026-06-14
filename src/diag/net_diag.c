#include "net_diag.h"

#include "net_config.h"

#include <stdio.h>

void net_diag_print_boot(void) {
    printf("PSoC 6 PDL bare-metal Ethernet middleware demo\n");
    printf("Backend: host simulation for PDL EMAC/PHY + lwIP raw API integration points\n");
    printf("TCP echo port: %u\n", (unsigned int)NET_CFG_TCP_ECHO_PORT);
}

void net_diag_print_status(const net_status_t *status) {
    char ip[16];

    if (status == NULL) {
        return;
    }

    net_format_ipv4(status->ip, ip, sizeof(ip));
    printf("[net] state=%s link=%s ip=%s mode=%s last_error=%s\n",
           net_state_name(status->state),
           status->link_up ? "up" : "down",
           ip,
           status->using_static_fallback ? "static" : "dhcp",
           net_error_name(status->last_error));
}

void net_diag_print_echo_status(const tcp_echo_status_t *status) {
    if (status == NULL) {
        return;
    }

    printf("[tcp_echo] listening=%s client=%s connections=%u rx=%u tx=%u last=\"%s\"\n",
           status->listening ? "yes" : "no",
           status->client_active ? "active" : "none",
           (unsigned int)status->connections_accepted,
           (unsigned int)status->rx_bytes,
           (unsigned int)status->tx_bytes,
           status->last_payload);
}

void net_diag_print_summary(const net_counters_t *counters, const tcp_echo_status_t *echo_status) {
    if ((counters == NULL) || (echo_status == NULL)) {
        return;
    }

    printf("[summary] rx_packets=%u tx_packets=%u drops=%u link_changes=%u dhcp_failures=%u tcp_connections=%u\n",
           (unsigned int)counters->rx_packets,
           (unsigned int)counters->tx_packets,
           (unsigned int)counters->dropped_packets,
           (unsigned int)counters->link_changes,
           (unsigned int)counters->dhcp_failures,
           (unsigned int)counters->tcp_connections);
    printf("[summary] echo_connections=%u echo_rx=%u echo_tx=%u echo_errors=%u\n",
           (unsigned int)echo_status->connections_accepted,
           (unsigned int)echo_status->rx_bytes,
           (unsigned int)echo_status->tx_bytes,
           (unsigned int)echo_status->errors);
}
