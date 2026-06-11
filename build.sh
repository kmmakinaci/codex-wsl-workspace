#!/bin/bash
set -e

mkdir -p build
cmake -S . -B build
cmake --build build

echo "Build complete. Run './run-c.sh' or './run-cpp.sh' to execute the sample binaries."
