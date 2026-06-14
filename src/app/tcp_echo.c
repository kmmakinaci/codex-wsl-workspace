#include "tcp_echo.h"

#include "net_config.h"
#include "net_manager.h"

#include <stddef.h>
#include <string.h>

typedef struct {
    tcp_echo_status_t status;
    uint32_t listen_started_ms;
    uint32_t accepted_ms;
    uint32_t last_payload_ms;
    uint32_t next_accept_ms;
} tcp_echo_context_t;

static tcp_echo_context_t g_echo;

static void tcp_echo_accept_client(uint32_t now_ms) {
    g_echo.status.client_active = true;
    g_echo.status.connections_accepted++;
    g_echo.accepted_ms = now_ms;
    g_echo.last_payload_ms = now_ms - NET_CFG_DEMO_TCP_PAYLOAD_PERIOD_MS;
    net_note_tcp_connection();
}

static void tcp_echo_close_client(void) {
    g_echo.status.client_active = false;
}

static void tcp_echo_handle_payload(const char *payload) {
    size_t length;

    if (payload == NULL) {
        g_echo.status.errors++;
        net_note_tcp_error();
        return;
    }

    length = strlen(payload);
    g_echo.status.rx_bytes += (uint32_t)length;
    g_echo.status.tx_bytes += (uint32_t)length;

    if (length >= sizeof(g_echo.status.last_payload)) {
        length = sizeof(g_echo.status.last_payload) - 1u;
    }

    memcpy(g_echo.status.last_payload, payload, length);
    g_echo.status.last_payload[length] = '\0';
}

bool tcp_echo_start(void) {
    if (g_echo.status.listening) {
        return true;
    }

    g_echo.status.listening = true;
    g_echo.status.client_active = false;
    g_echo.status.port = (uint16_t)NET_CFG_TCP_ECHO_PORT;
    g_echo.listen_started_ms = 0u;
    g_echo.next_accept_ms = NET_CFG_DEMO_TCP_ACCEPT_DELAY_MS;

    return true;
}

void tcp_echo_stop(void) {
    g_echo.status.listening = false;
    g_echo.status.client_active = false;
}

void tcp_echo_process(uint32_t now_ms, bool network_ready) {
    if (!network_ready) {
        tcp_echo_stop();
        return;
    }

    if (!g_echo.status.listening) {
        return;
    }

    if (g_echo.listen_started_ms == 0u) {
        g_echo.listen_started_ms = now_ms;
        g_echo.next_accept_ms = now_ms + NET_CFG_DEMO_TCP_ACCEPT_DELAY_MS;
    }

    if (!g_echo.status.client_active) {
        if (now_ms >= g_echo.next_accept_ms) {
            tcp_echo_accept_client(now_ms);
        }
        return;
    }

    if ((now_ms - g_echo.last_payload_ms) >= NET_CFG_DEMO_TCP_PAYLOAD_PERIOD_MS) {
        tcp_echo_handle_payload("echo-test");
        g_echo.last_payload_ms = now_ms;
    }

    if ((now_ms - g_echo.accepted_ms) >= NET_CFG_DEMO_TCP_SESSION_MS) {
        tcp_echo_close_client();
        g_echo.next_accept_ms = now_ms + NET_CFG_DEMO_TCP_ACCEPT_DELAY_MS;
    }
}

tcp_echo_status_t tcp_echo_get_status(void) {
    return g_echo.status;
}
