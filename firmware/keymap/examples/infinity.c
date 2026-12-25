// SPDX-License-Identifier: GPL-2.0-or-later
#include "lib/lib8tion/lib8tion.h"

#define INFINITY_STEP_MS 10

static uint32_t inf_angle;
static int16_t  inf_x, inf_y;

static void move_by(int16_t dx, int16_t dy) {
    while (dx || dy) {
        int8_t sx = (int8_t)MAX(-127, MIN(127, dx)), sy = (int8_t)MAX(-127, MIN(127, dy));
        macro_mouse_move(sx, sy);
        dx -= sx, dy -= sy;
    }
}

void infinity_start(macro_ctx_t *ctx) {
    inf_angle = 0;
    inf_x = inf_y = 0;
}

uint32_t infinity_tick(macro_ctx_t *ctx) {
    int32_t  width   = MAX(macro_param(ctx, 0), 2);
    int32_t  height  = macro_param(ctx, 2) ? macro_param(ctx, 2) : width / 2;
    uint32_t loop_ms = MAX(macro_param(ctx, 1), 200);

    inf_angle += ((uint32_t)65536 << 8) * INFINITY_STEP_MS / loop_ms;
    uint16_t t = inf_angle >> 8;

    int16_t tx = (int16_t)((int32_t)sin16(t) * (width / 2) / 32767);
    int16_t ty = (int16_t)((int32_t)sin16((uint16_t)(t * 2)) * (height / 2) / 32767);
    move_by(tx - inf_x, ty - inf_y);
    inf_x = tx, inf_y = ty;
    return INFINITY_STEP_MS;
}

void infinity_stop(macro_ctx_t *ctx) {
    move_by(-inf_x, -inf_y);
    inf_x = inf_y = 0;
}

#define INFINITY_JIGGLER                                                          \
    {                                                                             \
        .name           = "Infinity jiggler",                                     \
        .mode           = MACRO_TOGGLE,                                           \
        .on_press       = infinity_start,                                         \
        .on_tick        = infinity_tick,                                          \
        .on_stop        = infinity_stop,                                          \
        .r = 0, .g = 255, .b = 80,                                                \
        .default_params = {300, 2000, 0},                                         \
        .param_names    = {"Width (px)", "Loop time (ms)", "Height (px, 0 = auto)"}, \
    }
