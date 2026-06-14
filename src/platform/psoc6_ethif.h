#ifndef PSOC6_ETHIF_H
#define PSOC6_ETHIF_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

typedef enum {
    PSOC6_ETHIF_OK = 0,
    PSOC6_ETHIF_ERROR
} psoc6_ethif_result_t;

typedef struct {
    bool rx_ready;
    bool tx_complete;
    bool link_changed;
} psoc6_ethif_events_t;

typedef struct {
    uint32_t rx_packets;
    uint32_t tx_packets;
    uint32_t dropped_packets;
} psoc6_ethif_counters_t;

typedef struct {
    bool initialized;
    bool link_up;
    bool rx_pending;
    uint8_t mac[6];
    uint32_t last_rx_ms;
    psoc6_ethif_counters_t counters;
} psoc6_ethif_t;

psoc6_ethif_result_t psoc6_ethif_init(psoc6_ethif_t *ethif, const uint8_t mac[6]);
void psoc6_ethif_process(psoc6_ethif_t *ethif, uint32_t now_ms, psoc6_ethif_events_t *events);
bool psoc6_ethif_link_is_up(const psoc6_ethif_t *ethif);
bool psoc6_ethif_receive(psoc6_ethif_t *ethif, uint8_t *buffer, size_t *length);
psoc6_ethif_result_t psoc6_ethif_transmit(psoc6_ethif_t *ethif, const uint8_t *packet, size_t length);
void psoc6_ethif_get_counters(const psoc6_ethif_t *ethif, psoc6_ethif_counters_t *counters);

#endif
