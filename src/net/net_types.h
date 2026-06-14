#ifndef NET_TYPES_H
#define NET_TYPES_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

typedef struct {
    uint8_t octet[4];
} net_ipv4_addr_t;

typedef enum {
    NET_STATE_INIT = 0,
    NET_STATE_LINK_DOWN,
    NET_STATE_LINK_UP,
    NET_STATE_DHCP_WAIT,
    NET_STATE_IP_READY,
    NET_STATE_STATIC_FALLBACK,
    NET_STATE_ERROR
} net_state_t;

typedef enum {
    NET_ERROR_NONE = 0,
    NET_ERROR_DRIVER_INIT,
    NET_ERROR_DHCP_TIMEOUT,
    NET_ERROR_LINK_LOST,
    NET_ERROR_TCP
} net_error_t;

typedef struct {
    net_state_t state;
    bool link_up;
    bool ip_ready;
    bool using_static_fallback;
    net_ipv4_addr_t ip;
    net_ipv4_addr_t netmask;
    net_ipv4_addr_t gateway;
    net_ipv4_addr_t dns;
    uint32_t state_entered_ms;
    net_error_t last_error;
} net_status_t;

typedef struct {
    uint32_t rx_packets;
    uint32_t tx_packets;
    uint32_t dropped_packets;
    uint32_t link_changes;
    uint32_t dhcp_failures;
    uint32_t tcp_connections;
} net_counters_t;

net_ipv4_addr_t net_make_ipv4(uint8_t a, uint8_t b, uint8_t c, uint8_t d);
void net_format_ipv4(net_ipv4_addr_t addr, char *buffer, size_t buffer_size);
const char *net_state_name(net_state_t state);
const char *net_error_name(net_error_t error);

#endif
