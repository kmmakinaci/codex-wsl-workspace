#!/bin/bash
set -e

if ! command -v codex >/dev/null 2>&1; then
  echo "Error: Official Codex CLI is not installed in WSL. Install it and retry."
  exit 1
fi

codex "$@"
