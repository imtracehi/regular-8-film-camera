#!/bin/sh
# Fetches the RP2040's boot ROM from the rp2040js project.
set -e
cd "$(dirname "$0")"
curl -fsSL -o bootrom.mjs https://raw.githubusercontent.com/wokwi/rp2040js/main/demo/bootrom.ts
echo "Saved bootrom.mjs"
