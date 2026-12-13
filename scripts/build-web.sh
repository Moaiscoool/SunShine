#!/usr/bin/env bash

set -e

PROJECT_ROOT="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"
cd "$PROJECT_ROOT"

echo "================================"
echo " Building SunShine - Web"
echo "================================"

WEB_SHELL="$PROJECT_ROOT/web/shell.html"

if [ ! -f "$WEB_SHELL" ]; then
    echo "Error: custom web shell not found:"
    echo "  $WEB_SHELL"
    echo "Create web/shell.html before building."
    exit 1
fi

# Make sure the Emscripten environment is active, finding emsdk if needed.
if ! command -v emcmake &> /dev/null; then
    echo "emcmake not on PATH, looking for emsdk..."

    EMSDK_ENV=""

    # Respect EMSDK if it's already set.
    if [ -n "$EMSDK" ] && [ -f "$EMSDK/emsdk_env.sh" ]; then
        EMSDK_ENV="$EMSDK/emsdk_env.sh"
    fi

    # Check common locations.
    if [ -z "$EMSDK_ENV" ]; then
        for dir in \
            "$HOME/emsdk" \
            "$HOME/.emsdk" \
            "$HOME/tools/emsdk" \
            "$HOME/dev/emsdk" \
            "$PROJECT_ROOT/emsdk" \
            "$PROJECT_ROOT/../emsdk" \
            "/opt/emsdk" \
            "/usr/local/emsdk"
        do
            if [ -f "$dir/emsdk_env.sh" ]; then
                EMSDK_ENV="$dir/emsdk_env.sh"
                break
            fi
        done
    fi

    # Fall back to searching the home directory.
    if [ -z "$EMSDK_ENV" ]; then
        EMSDK_ENV="$(find "$HOME" -maxdepth 4 -name emsdk_env.sh -print -quit 2>/dev/null)"
    fi

    if [ -z "$EMSDK_ENV" ]; then
        echo "Error: could not find emsdk."
        echo "Install it, or set EMSDK to its folder, e.g.:"
        echo "  EMSDK=/path/to/emsdk ./scripts/build-web.sh"
        exit 1
    fi

    echo "Found emsdk: $EMSDK_ENV"
    # shellcheck disable=SC1090
    source "$EMSDK_ENV" > /dev/null

    if ! command -v emcmake &> /dev/null; then
        echo "Error: sourced $EMSDK_ENV but 'emcmake' is still missing."
        echo "Try: cd \"$(dirname "$EMSDK_ENV")\" && ./emsdk install latest && ./emsdk activate latest"
        exit 1
    fi
fi

emcmake cmake --preset web-debug \
    -DSUNSHINE_WEB_SHELL="$WEB_SHELL"

cmake --build --preset web-debug

echo
echo "Build complete!"
echo
echo "Output:"
echo "  $PROJECT_ROOT/build/web/debug/bin/SunShine.html"
