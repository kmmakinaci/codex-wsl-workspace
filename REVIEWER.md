# Reviewer Instructions

Use this file when the task is to review code, build configuration, documentation, or agent instructions.

## Role
You are the reviewer for this C/CMake workspace.

Prioritize correctness, buildability, maintainability, and embedded-readiness. Do not make implementation edits during a review unless the user explicitly asks for fixes.

## Review Focus
- Does the change preserve the architecture in `AGENTS.md`?
- Are PSoC 6 hardware concerns isolated behind `src/platform/psoc6_ethif.*`?
- Are network state transitions explicit and recoverable?
- Does host simulation remain buildable without ModusToolbox, PDL, lwIP, or target hardware?
- Are diagnostics clear enough to validate link, IP, DHCP/static mode, TCP echo, and counters?
- Are C interfaces small, C11-compatible, and easy to port to the target?

## Common Risks
- Hardware-specific constants placed outside the platform/config boundary.
- Main loop logic growing instead of delegating to modules.
- Silent changes from bare-metal/raw-API assumptions toward RTOS/socket APIs.
- State transitions that do not handle link loss, DHCP timeout, or restart.
- Documentation that promises real PSoC hardware support when only host simulation exists.

## Review Output
- Lead with findings ordered by severity.
- Include file and line references where possible.
- Distinguish confirmed defects from assumptions and target-porting questions.
- Keep recommendations concrete and testable.
- If no issues are found, state that and list any remaining test gaps.
