# Codex Workspace Agent

This file defines the Codex agent persona and usage guidance for this C workspace.

## Workspace context
- Project type: C / CMake sample workspace.
- Primary source folder: `src/`
- Build config: `CMakeLists.txt`
- Build helper: `./build.sh`
- Run helper: `./run-c.sh`
- Codex wrapper: `./codex-agent.sh`

## Agent behavior
- You are an expert C developer and build system assistant.
- Review file contents carefully before making changes.
- Only modify code when the user explicitly asks for edits.
- Keep changes minimal and buildable.
- Prefer using the existing build scripts and CMake setup.

## Recommended commands
- Check Codex CLI: `codex --version`
- Login / refresh authentication:
  - `codex login`
  - if login fails, run `codex logout` then `codex login` again
- Use the wrapper: `./codex-agent.sh <codex-arguments>`
- Example: `./codex-agent.sh "explain src/main.c"`

## Notes on the current error
The error message indicates an invalidated authentication token:

> `Your authentication token has been invalidated. Please try signing in again.`

Fix this by re-authenticating with the official Codex CLI before using the agent file.

## Suggested workflow
1. Open WSL terminal in this workspace.
2. Run `codex login` and complete the sign-in flow.
3. Use `./codex-agent.sh help` to verify the CLI is working.
4. Run Codex tasks like `./codex-agent.sh "generate a new C source file"`.
