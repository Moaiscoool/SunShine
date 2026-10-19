#!/usr/bin/env bash

set -e

PROJECT_ROOT="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"
cd "$PROJECT_ROOT"

echo "================================"
echo " Building SunShine - Web"
echo "================================"

# Verify Emscripten environment is active
if ! command -v emcmake &> /dev/null; then
    echo "Error: 'emcmake' command not found."
    echo "Please source your emsdk environment first (e.g., source path/to/emsdk/emsdk_env.sh)."
    exit 1
fi

emcmake cmake --preset web-debug
cmake --build --preset web-debug

echo
echo "Build complete!"
echo
echo "Output:"
echo "  $PROJECT_ROOT/build/web/debug/bin/SunShine.html"