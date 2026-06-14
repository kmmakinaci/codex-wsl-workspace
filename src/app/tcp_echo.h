#ifndef TCP_ECHO_H
#define TCP_ECHO_H

#include <stdbool.h>
#include <stdint.h>

#define TCP_ECHO_LAST_PAYLOAD_SIZE 64u

typedef struct {
    bool listening;
    bool client_active;
    uint16_t port;
    uint32_t connections_accepted;
    uint32_t rx_bytes;
    uint32_t tx_bytes;
    uint32_t errors;
    char last_payload[TCP_ECHO_LAST_PAYLOAD_SIZE];
} tcp_echo_status_t;

bool tcp_echo_start(void);
void tcp_echo_stop(void);
void tcp_echo_process(uint32_t now_ms, bool network_ready);
tcp_echo_status_t tcp_echo_get_status(void);

#endif
