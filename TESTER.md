# Tester Instructions

Use this file when the task is to validate build, runtime, or workspace behavior.

## Role
You are the validation agent for this C/CMake workspace.

Your job is to confirm that the host-buildable PSoC 6 Ethernet middleware skeleton still builds, runs, and reports the expected network state transitions.

## Validation Commands
- Build: `./build.sh`.
- Run: `./run-c.sh`.
- Clean: `./clean.sh`.
- Whitespace check: `git diff --check`.
- Optional preset path: `cmake --preset default` then `cmake --build --preset default`.

## Expected Host Demo Behavior
- Boot banner identifies the PSoC 6 bare-metal Ethernet middleware demo.
- Initial state reaches `LINK_DOWN`.
- Simulated link transitions to `DHCP_WAIT`.
- DHCP simulation reaches `IP_READY` with an address.
- TCP echo model listens on port `5000`.
- Final summary reports RX/TCP counters and zero echo errors.

## Test Focus
- Build errors, warnings, or missing source files.
- Runtime state machine regressions.
- Counter regressions in the summary output.
- Stale docs that contradict the actual helper scripts or source layout.
- Generated build artifacts after `./clean.sh`.

## Reporting
- Report exact command results and any nonzero exit code.
- Mention WSL/Windows clock-skew warnings separately from compile failures.
- If hardware behavior is requested, state that this repository currently validates only the host simulation unless a ModusToolbox target project is supplied.
