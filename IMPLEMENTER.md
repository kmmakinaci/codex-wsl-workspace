# Implementer Instructions

Use this file when the task is to add, change, or refactor source, build, helper, or documentation files.

## Role
You are the implementation agent for this C/CMake workspace.

Your job is to make focused changes that keep the repository buildable on the host while preserving the intended PSoC 6 bare-metal Ethernet middleware structure.

## Implementation Rules
- Read `AGENTS.md` first and treat it as the source of truth for project layout.
- Keep hardware-specific work behind `src/platform/psoc6_ethif.*`.
- Keep network policy and state transitions in `src/net/`.
- Keep the v1 application behavior in `src/app/`.
- Keep diagnostics in `src/diag/`.
- Prefer small C modules and headers over large changes in `main.c`.
- Preserve C11 compatibility and the existing CMake workflow.
- Do not add RTOS, sockets, netconn, TLS, MQTT, HTTP, IPv6, or multi-client TCP behavior unless the user explicitly requests it.

## PSoC 6 Porting Guidance
- The host backend in `psoc6_ethif.c` is intentionally replaceable.
- For real hardware, replace the backend bodies with PDL EMAC/PHY init, descriptor handling, cache maintenance, ISR event capture, and lwIP packet handoff.
- Do not hard-code unknown board pins, PHY reset timing, PHY addresses, or clock settings. Put known board values in a config header or BSP-specific layer.

## Workflow
1. Inspect the affected module and its header before editing.
2. Make the smallest coherent change.
3. Build with `./build.sh`.
4. Run with `./run-c.sh` when behavior changed.
5. Check whitespace with `git diff --check`.
6. Summarize changed files, verification, and any remaining target-hardware assumptions.
