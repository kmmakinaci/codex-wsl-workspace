#include "net_manager.h"

#include "net_config.h"
#include "psoc6_ethif.h"

#include <stdio.h>
#include <string.h>

typedef struct {
    bool initialized;
    psoc6_ethif_t ethif;
    net_status_t status;
    net_counters_t counters;
    uint32_t dhcp_started_ms;
} net_context_t;

static net_context_t g_net;

static void net_set_state(net_state_t state, uint32_t now_ms) {
    g_net.status.state = state;
    g_net.status.state_entered_ms = now_ms;
}

static void net_clear_ip(void) {
    g_net.status.ip = net_make_ipv4(0u, 0u, 0u, 0u);
    g_net.status.ip_ready = false;
    g_net.status.using_static_fallback = false;
}

static void net_assign_dhcp_address(uint32_t now_ms) {
    g_net.status.ip = net_make_ipv4(192u, 168u, 1u, 123u);
    g_net.status.netmask = net_make_ipv4(NET_CFG_NETMASK_0, NET_CFG_NETMASK_1, NET_CFG_NETMASK_2, NET_CFG_NETMASK_3);
    g_net.status.gateway = net_make_ipv4(NET_CFG_GATEWAY_0, NET_CFG_GATEWAY_1, NET_CFG_GATEWAY_2, NET_CFG_GATEWAY_3);
    g_net.status.dns = net_make_ipv4(NET_CFG_DNS_0, NET_CFG_DNS_1, NET_CFG_DNS_2, NET_CFG_DNS_3);
    g_net.status.ip_ready = true;
    g_net.status.using_static_fallback = false;
    g_net.status.last_error = NET_ERROR_NONE;
    net_set_state(NET_STATE_IP_READY, now_ms);
}

static void net_assign_static_fallback(uint32_t now_ms) {
    g_net.status.ip = net_make_ipv4(NET_CFG_STATIC_IP_0, NET_CFG_STATIC_IP_1, NET_CFG_STATIC_IP_2, NET_CFG_STATIC_IP_3);
    g_net.status.netmask = net_make_ipv4(NET_CFG_NETMASK_0, NET_CFG_NETMASK_1, NET_CFG_NETMASK_2, NET_CFG_NETMASK_3);
    g_net.status.gateway = net_make_ipv4(NET_CFG_GATEWAY_0, NET_CFG_GATEWAY_1, NET_CFG_GATEWAY_2, NET_CFG_GATEWAY_3);
    g_net.status.dns = net_make_ipv4(NET_CFG_DNS_0, NET_CFG_DNS_1, NET_CFG_DNS_2, NET_CFG_DNS_3);
    g_net.status.ip_ready = true;
    g_net.status.using_static_fallback = true;
    g_net.status.last_error = NET_ERROR_DHCP_TIMEOUT;
    g_net.counters.dhcp_failures++;
    net_set_state(NET_STATE_STATIC_FALLBACK, now_ms);
}

static void net_handle_link_state(uint32_t now_ms) {
    const bool link_now = psoc6_ethif_link_is_up(&g_net.ethif);

    if (link_now == g_net.status.link_up) {
        return;
    }

    g_net.status.link_up = link_now;
    g_net.counters.link_changes++;

    if (!link_now) {
        net_clear_ip();
        g_net.status.last_error = NET_ERROR_LINK_LOST;
        net_set_state(NET_STATE_LINK_DOWN, now_ms);
        return;
    }

    g_net.status.last_error = NET_ERROR_NONE;
    net_set_state(NET_STATE_LINK_UP, now_ms);
}

static void net_drain_rx_packets(void) {
    uint8_t frame[NET_CFG_PACKET_BUFFER_SIZE];
    size_t length = sizeof(frame);

    while (psoc6_ethif_receive(&g_net.ethif, frame, &length)) {
        length = sizeof(frame);
    }
}

bool net_init(void) {
    static const uint8_t default_mac[6] = NET_CFG_MAC_ADDRESS;

    memset(&g_net, 0, sizeof(g_net));
    g_net.status.state = NET_STATE_INIT;
    g_net.status.netmask = net_make_ipv4(NET_CFG_NETMASK_0, NET_CFG_NETMASK_1, NET_CFG_NETMASK_2, NET_CFG_NETMASK_3);
    g_net.status.gateway = net_make_ipv4(NET_CFG_GATEWAY_0, NET_CFG_GATEWAY_1, NET_CFG_GATEWAY_2, NET_CFG_GATEWAY_3);
    g_net.status.dns = net_make_ipv4(NET_CFG_DNS_0, NET_CFG_DNS_1, NET_CFG_DNS_2, NET_CFG_DNS_3);

    if (psoc6_ethif_init(&g_net.ethif, default_mac) != PSOC6_ETHIF_OK) {
        g_net.status.last_error = NET_ERROR_DRIVER_INIT;
        g_net.status.state = NET_STATE_ERROR;
        return false;
    }

    g_net.initialized = true;
    net_set_state(NET_STATE_LINK_DOWN, 0u);
    return true;
}

void net_process(uint32_t now_ms) {
    psoc6_ethif_events_t events;

    if (!g_net.initialized) {
        return;
    }

    psoc6_ethif_process(&g_net.ethif, now_ms, &events);
    if (events.rx_ready) {
        net_drain_rx_packets();
    }

    net_handle_link_state(now_ms);

    switch (g_net.status.state) {
    case NET_STATE_LINK_UP:
        g_net.dhcp_started_ms = now_ms;
        net_set_state(NET_STATE_DHCP_WAIT, now_ms);
        break;

    case NET_STATE_DHCP_WAIT:
        if (!g_net.status.link_up) {
            break;
        }
#if NET_CFG_DEMO_DHCP_SUCCESS
        if ((now_ms - g_net.dhcp_started_ms) >= NET_CFG_DEMO_DHCP_SUCCESS_MS) {
            net_assign_dhcp_address(now_ms);
            break;
        }
#endif
        if ((now_ms - g_net.dhcp_started_ms) >= NET_CFG_DHCP_TIMEOUT_MS) {
            net_assign_static_fallback(now_ms);
        }
        break;

    case NET_STATE_INIT:
    case NET_STATE_LINK_DOWN:
    case NET_STATE_IP_READY:
    case NET_STATE_STATIC_FALLBACK:
    case NET_STATE_ERROR:
    default:
        break;
    }
}

bool net_is_ready(void) {
    return g_net.initialized && g_net.status.ip_ready &&
           ((g_net.status.state == NET_STATE_IP_READY) || (g_net.status.state == NET_STATE_STATIC_FALLBACK));
}

net_status_t net_get_status(void) {
    return g_net.status;
}

net_counters_t net_get_counters(void) {
    psoc6_ethif_counters_t eth_counters;
    net_counters_t counters = g_net.counters;

    psoc6_ethif_get_counters(&g_net.ethif, &eth_counters);
    counters.rx_packets += eth_counters.rx_packets;
    counters.tx_packets += eth_counters.tx_packets;
    counters.dropped_packets += eth_counters.dropped_packets;

    return counters;
}

void net_note_tcp_connection(void) {
    g_net.counters.tcp_connections++;
}

void net_note_tcp_error(void) {
    g_net.status.last_error = NET_ERROR_TCP;
}

net_ipv4_addr_t net_make_ipv4(uint8_t a, uint8_t b, uint8_t c, uint8_t d) {
    net_ipv4_addr_t addr = {{a, b, c, d}};
    return addr;
}

void net_format_ipv4(net_ipv4_addr_t addr, char *buffer, size_t buffer_size) {
    if ((buffer == NULL) || (buffer_size == 0u)) {
        return;
    }

    (void)snprintf(buffer, buffer_size, "%u.%u.%u.%u",
                   (unsigned int)addr.octet[0],
                   (unsigned int)addr.octet[1],
                   (unsigned int)addr.octet[2],
                   (unsigned int)addr.octet[3]);
}

const char *net_state_name(net_state_t state) {
    switch (state) {
    case NET_STATE_INIT:
        return "INIT";
    case NET_STATE_LINK_DOWN:
        return "LINK_DOWN";
    case NET_STATE_LINK_UP:
        return "LINK_UP";
    case NET_STATE_DHCP_WAIT:
        return "DHCP_WAIT";
    case NET_STATE_IP_READY:
        return "IP_READY";
    case NET_STATE_STATIC_FALLBACK:
        return "STATIC_FALLBACK";
    case NET_STATE_ERROR:
        return "ERROR";
    default:
        return "UNKNOWN";
    }
}

const char *net_error_name(net_error_t error) {
    switch (error) {
    case NET_ERROR_NONE:
        return "NONE";
    case NET_ERROR_DRIVER_INIT:
        return "DRIVER_INIT";
    case NET_ERROR_DHCP_TIMEOUT:
        return "DHCP_TIMEOUT";
    case NET_ERROR_LINK_LOST:
        return "LINK_LOST";
    case NET_ERROR_TCP:
        return "TCP";
    default:
        return "UNKNOWN";
    }
}
