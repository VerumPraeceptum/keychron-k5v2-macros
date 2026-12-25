// SPDX-License-Identifier: GPL-2.0-or-later
#include "macro_engine.h"
#include "examples/infinity.c"
#include "examples/clicker.c"

static void type_text(macro_ctx_t *ctx) {
    SEND_STRING("Hello from my K5!");
}

static void snip(macro_ctx_t *ctx) {
    tap_code16(LGUI(LSFT(KC_S)));
}

const macro_def_t user_macros[MACRO_COUNT] = {
    [0] = INFINITY_JIGGLER,
    [1] = AUTO_CLICKER,
    [2] = {
        .name     = "Type text",
        .mode     = MACRO_TAP,
        .on_press = type_text,
    },
    [3] = {
        .name     = "Snip (Win+Shift+S)",
        .mode     = MACRO_TAP,
        .on_press = snip,
    },
};
