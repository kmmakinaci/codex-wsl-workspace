# Workspace Agent Instructions

This file is the authoritative workspace context for agents working in this repository.

## Project Context
- Project type: C / CMake workspace.
- Current app: host-buildable skeleton for a PSoC 6 bare-metal Ethernet middleware.
- Target architecture: PDL EMAC/PHY integration plus lwIP `NO_SYS=1` raw API.
- Host behavior: `src/platform/psoc6_ethif.c` simulates Ethernet events so the project builds and runs without ModusToolbox, PDL, lwIP, or hardware.
- Primary source tree: `src/`.
- Build config: `CMakeLists.txt`, `CMakePresets.json`.
- Helpers: `./build.sh`, `./run-c.sh`, `./clean.sh`.
- Codex wrapper: `./codex-agent.sh`.
- VS Code config: `.vscode/`.

## Source Map
- `src/main.c`: finite bare-metal style loop for host verification.
- `src/net/`: network config, status types, and network manager state machine.
- `src/platform/`: PSoC 6 Ethernet interface boundary; replace host simulation here for target hardware.
- `src/app/`: v1 TCP echo/test application model.
- `src/diag/`: diagnostic logging and counters.

## Role Files
- `IMPLEMENTER.md`: use for implementation and refactoring tasks.
- `TESTER.md`: use for build, run, and validation tasks.
- `REVIEWER.md`: use for review and quality tasks.
- `ROLE_NOTES.md`: short summary of the role-file layout.

## Agent Behavior
- Review relevant files before editing.
- Modify code only when the user asks for edits.
- Keep changes minimal, buildable, and aligned with the existing C/CMake layout.
- Preserve host buildability unless the user explicitly asks to convert this into a target-only ModusToolbox project.
- Do not replace the `psoc6_ethif` boundary with direct hardware calls outside `src/platform/`.
- Do not invent board pins, PHY part numbers, or lwIP configuration values that are not provided by the user or repository.
- If changing behavior, update diagnostics or README notes when needed so the sample remains understandable.

## Recommended Commands
- Check CLI: `codex --version`.
- Refresh auth if needed: `codex login`.
- Build: `./build.sh`.
- Run host demo: `./run-c.sh`.
- Clean generated build files: `./clean.sh`.
- Optional direct CMake path: `cmake --preset default` then `cmake --build --preset default`.

## Validation Baseline
After implementation changes, prefer this minimum validation:

1. `./build.sh`
2. `./run-c.sh`
3. `git diff --check`

Expected host run behavior:
- boot banner prints the PSoC 6 Ethernet middleware demo
- network reaches `IP_READY`
- TCP echo model starts on port `5000`
- summary counters print without errors
