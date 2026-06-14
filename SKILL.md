# Workspace Skills

This file documents project-local skills and automation patterns useful to maintainers and agents.

## Project Skill: PSoC 6 Ethernet Middleware Skeleton
- Use when working on the C modules that model the PSoC 6 bare-metal Ethernet middleware.
- Preserve the layered structure: `platform` for EMAC/PHY boundary, `net` for state and config, `app` for TCP echo, `diag` for logging.
- Keep the host simulation buildable until a real ModusToolbox/PDL/lwIP target project is introduced.

## Agent Customization
- Use `AGENTS.md` for shared project context.
- Use `IMPLEMENTER.md`, `TESTER.md`, or `REVIEWER.md` for task-specific behavior.
- Keep instructions concise and tied to files, commands, and constraints that exist in this repository.

## Recommended Automation
- Build: `./build.sh`.
- Run: `./run-c.sh`.
- Clean: `./clean.sh`.
- Whitespace check: `git diff --check`.

## Maintenance Notes
- Update this file when adding new repeatable workflows, target-porting steps, or validation commands.
- Avoid documenting IDE or external skills that are not available from this workspace.
