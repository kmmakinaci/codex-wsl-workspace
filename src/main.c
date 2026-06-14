#include "net_config.h"
#include "net_diag.h"
#include "net_manager.h"
#include "tcp_echo.h"

#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>

int main(void) {
    net_state_t last_state = NET_STATE_INIT;
    bool last_echo_listening = false;

    net_diag_print_boot();

    if (!net_init()) {
        net_status_t status = net_get_status();
        net_diag_print_status(&status);
        return 1;
    }

    for (uint32_t now_ms = 0u; now_ms <= NET_CFG_DEMO_RUN_MS; now_ms += NET_CFG_MAIN_LOOP_TICK_MS) {
        net_status_t status;
        tcp_echo_status_t echo_status;

        net_process(now_ms);
        status = net_get_status();

        if (status.state != last_state) {
            net_diag_print_status(&status);
            last_state = status.state;
        }

        if (net_is_ready()) {
            (void)tcp_echo_start();
        } else {
            tcp_echo_stop();
        }

        tcp_echo_process(now_ms, net_is_ready());
        echo_status = tcp_echo_get_status();

        if (echo_status.listening != last_echo_listening) {
            net_diag_print_echo_status(&echo_status);
            last_echo_listening = echo_status.listening;
        }
    }

    {
        const net_counters_t counters = net_get_counters();
        const tcp_echo_status_t echo_status = tcp_echo_get_status();
        net_diag_print_echo_status(&echo_status);
        net_diag_print_summary(&counters, &echo_status);
    }

    tcp_echo_stop();
    return 0;
}
