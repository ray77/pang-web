#!/usr/bin/env bash
# Build Pang for the browser. RECONSTRUCTED 2026-07-30 - the original emcc line
# was never written down (src.zip carried only the desktop Makefile). Derived
# from the surviving working directory: romdisk/ is the asset folder the code
# loads from, the game drives itself via emscripten_set_main_loop (no ASYNCIFY).
set -euo pipefail
HERE="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
command -v emcc >/dev/null || source "${EMSDK:-$HOME/Developer/emsdk}/emsdk_env.sh" >/dev/null 2>&1
mkdir -p "$HERE/build-web"
emcc "$HERE"/*.c -w -O2 \
    -sUSE_SDL=2 -sUSE_SDL_MIXER=2 -sUSE_SDL_IMAGE=2 -sSDL2_IMAGE_FORMATS='["png"]' \
    -sUSE_SDL_GFX=2 -sALLOW_MEMORY_GROWTH=1 \
    --preload-file "$HERE/romdisk"@romdisk \
    -o "$HERE/build-web/pang.js"
ls -la "$HERE/build-web"/pang.js "$HERE/build-web"/pang.wasm "$HERE/build-web"/pang.data | awk '{printf "  %9d  %s\n", $5, $9}'
