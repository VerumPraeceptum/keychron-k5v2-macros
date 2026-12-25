#!/usr/bin/env bash
set -euo pipefail

repo=$(cd "$(dirname "$0")" && pwd)
qmk=${QMK_DIR:-/qmk}
url=https://gitlab.com/megadjc/wls_2025q1_openrgb_qmk.git
commit=2a9255300aedc21140731e9b117a004c8b85caf4
board=keychron/k5_version_2/ansi/rgb

if [ "$(git -C "$qmk" rev-parse --verify -q HEAD 2>/dev/null || true)" != "$commit" ]; then
    git init -q "$qmk"
    git -C "$qmk" fetch --depth 1 "$url" "$commit"
    git -C "$qmk" checkout -q -f FETCH_HEAD
fi
git -C "$qmk" submodule update --init --depth 1 lib/chibios lib/chibios-contrib lib/lufa lib/printf

keymap=$qmk/keyboards/$board/keymaps/k5macro
rm -rf "$keymap"
cp -r "$repo/firmware/keymap" "$keymap"

mkdir -p "$repo/out"
for name in "${@:-k5macro}"; do
    make -C "$qmk" "$board:$name" SKIP_VERSION=yes SKIP_GIT=yes -j"$(nproc)"
    cp "$qmk/keychron_k5_version_2_ansi_rgb_$name.bin" "$repo/out/"
done
