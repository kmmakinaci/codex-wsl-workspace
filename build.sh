#!/bin/bash
set -e

build_dir=build
mkdir -p "${build_dir}"
cmake -S . -B "${build_dir}" "$@"
cmake --build "${build_dir}"

echo "Build complete. Run './run-c.sh' to execute the sample binary."
