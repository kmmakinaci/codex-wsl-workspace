#include "psoc6_ethif.h"

#include "net_config.h"

#include <string.h>

/*
 * Host-buildable backend for this workspace. In a ModusToolbox target project,
 * keep this public interface and replace these bodies with PDL EMAC/PHY setup,
 * DMA descriptor handling, cache maintenance, and ISR event capture.
 */

psoc6_ethif_result_t psoc6_ethif_init(psoc6_ethif_t *ethif, const uint8_t mac[6]) {
    if ((ethif == NULL) || (mac == NULL)) {
        return PSOC6_ETHIF_ERROR;
    }

    memset(ethif, 0, sizeof(*ethif));
    memcpy(ethif->mac, mac, sizeof(ethif->mac));
    ethif->initialized = true;

    return PSOC6_ETHIF_OK;
}

void psoc6_ethif_process(psoc6_ethif_t *ethif, uint32_t now_ms, psoc6_ethif_events_t *events) {
    if (events != NULL) {
        memset(events, 0, sizeof(*events));
    }

    if ((ethif == NULL) || !ethif->initialized) {
        return;
    }

    if (!ethif->link_up && (now_ms >= NET_CFG_DEMO_LINK_UP_MS)) {
        ethif->link_up = true;
        if (events != NULL) {
            events->link_changed = true;
        }
    }

    if (ethif->link_up &&
        !ethif->rx_pending &&
        ((now_ms - ethif->last_rx_ms) >= NET_CFG_DEMO_RX_PERIOD_MS)) {
        ethif->rx_pending = true;
        ethif->last_rx_ms = now_ms;
        if (events != NULL) {
            events->rx_ready = true;
        }
    }
}

bool psoc6_ethif_link_is_up(const psoc6_ethif_t *ethif) {
    return (ethif != NULL) && ethif->initialized && ethif->link_up;
}

bool psoc6_ethif_receive(psoc6_ethif_t *ethif, uint8_t *buffer, size_t *length) {
    static const uint8_t frame[] = {
        0xFFu, 0xFFu, 0xFFu, 0xFFu, 0xFFu, 0xFFu,
        0x02u, 0x00u, 0x5Eu, 0x10u, 0x00u, 0x01u,
        0x08u, 0x00u,
        'd', 'e', 'm', 'o', '-', 'f', 'r', 'a', 'm', 'e'
    };

    if ((ethif == NULL) || (length == NULL) || !ethif->rx_pending) {
        return false;
    }

    if ((buffer == NULL) || (*length < sizeof(frame))) {
        ethif->rx_pending = false;
        ethif->counters.dropped_packets++;
        *length = 0u;
        return false;
    }

    memcpy(buffer, frame, sizeof(frame));
    *length = sizeof(frame);
    ethif->rx_pending = false;
    ethif->counters.rx_packets++;

    return true;
}

psoc6_ethif_result_t psoc6_ethif_transmit(psoc6_ethif_t *ethif, const uint8_t *packet, size_t length) {
    if ((ethif == NULL) || !ethif->initialized || !ethif->link_up || (packet == NULL) || (length == 0u)) {
        if ((ethif != NULL) && ethif->initialized) {
            ethif->counters.dropped_packets++;
        }
        return PSOC6_ETHIF_ERROR;
    }

    ethif->counters.tx_packets++;
    return PSOC6_ETHIF_OK;
}

void psoc6_ethif_get_counters(const psoc6_ethif_t *ethif, psoc6_ethif_counters_t *counters) {
    if (counters == NULL) {
        return;
    }

    if (ethif == NULL) {
        memset(counters, 0, sizeof(*counters));
        return;
    }

    *counters = ethif->counters;
}
