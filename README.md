# Codex C Workspace

This workspace is configured for Windows + WSL Ubuntu and is ready for C development using the official Codex CLI.

## What this environment is for

- Build and run C code inside WSL.
- Use the official `codex` CLI from WSL to generate, refactor, or inspect C source.
- Access the environment from VS Code with the WSL terminal profile.

## Quick start

1. Open this folder in VS Code.
2. Open `Terminal > New Terminal`.
3. Confirm the terminal is running in WSL Ubuntu.
4. Verify Codex is installed and logged in:

```bash
codex --version
```

If login is required, use the official Codex CLI login command:

```bash
codex login
```

or follow your provider’s authentication flow.

## Using the official Codex CLI

Run Codex directly from WSL:

```bash
codex help
```

Or use the wrapper script if you want a workspace-friendly shortcut:

```bash
./codex-agent.sh help
```

To run Codex against a prompt or task, call:

```bash
./codex-agent.sh <codex-arguments>
```

For example:

```bash
./codex-agent.sh "explain src/main.c"
```

## Build and run the sample C program

Build the sample project:

```bash
./build.sh
```

To build with a different configuration, pass CMake cache variables:

```bash
./build.sh -DCMAKE_BUILD_TYPE=Release
```

Run the sample binary:

```bash
./run-c.sh
```

Clean the generated build tree:

```bash
./clean.sh
```

The current sample implements a host-buildable skeleton for a PSoC 6 bare-metal
Ethernet middleware application:

- `net_manager` owns link/IP state, DHCP-first behavior, and static fallback.
- `psoc6_ethif` isolates the PSoC 6 PDL EMAC/PHY integration points.
- `tcp_echo` models the v1 single-client TCP echo service on port `5000`.
- `net_diag` prints boot, state, echo, and counter diagnostics.

In this WSL workspace, the Ethernet backend is simulated so the project remains
buildable without ModusToolbox, PDL, lwIP, or target hardware. For a real PSoC 6
project, replace the bodies in `src/platform/psoc6_ethif.c` with the PDL
EMAC/PHY implementation and connect `net_manager`/`tcp_echo` to lwIP `NO_SYS=1`
raw API callbacks.

## Recommended workflow

1. Open the workspace in VS Code using WSL.
2. Use `codex` to create or modify C source files.
3. Build with `./build.sh`.
4. Execute the sample binary with `./run-c.sh`.

Example sequence:

```bash
./codex-agent.sh "generate a simple C source file for a hello world program"
./build.sh
./run-c.sh
```

## Files in this workspace

- `CMakeLists.txt` - Build configuration for the C sample executable.
- `src/main.c` - C sample program.
- `codex-agent.sh` - Wrapper to invoke the official Codex CLI from WSL.
- `.vscode/extensions.json` - Recommended VS Code extensions for C and CMake.
- `.vscode/tasks.json` - VS Code tasks for building and running the sample binary.
- `build.sh` - Build helper script.
- `clean.sh` - Clean helper script for the generated build directory.
- `run-c.sh` - Run helper script for the sample binary.
- `CMakePresets.json` - Default CMake configure/build presets for this workspace.
- `.vscode/settings.json` - Editor settings for WSL, CMake, and C/C++ tooling.
- `.vscode/launch.json` - Debug launch configuration for the sample binary.
- `codex-wsl-workspace.code-workspace` - WSL terminal profile configuration.
