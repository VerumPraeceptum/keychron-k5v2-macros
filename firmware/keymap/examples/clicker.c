// SPDX-License-Identifier: GPL-2.0-or-later
uint32_t clicker_tick(macro_ctx_t *ctx) {
    uint16_t cps = macro_param(ctx, 0);
    if (cps == 0) cps = 1;
    macro_mouse_click((uint8_t)MIN(macro_param(ctx, 1), 2));
    return 1000 / cps;
}

#define AUTO_CLICKER                                                     \
    {                                                                    \
        .name           = "Auto-clicker",                                \
        .mode           = MACRO_TOGGLE,                                  \
        .on_tick        = clicker_tick,                                  \
        .r = 255, .g = 60, .b = 0,                                       \
        .default_params = {10, 0},                                       \
        .param_names    = {"Clicks per second", "Button (0 L, 1 R, 2 M)"}, \
    }
