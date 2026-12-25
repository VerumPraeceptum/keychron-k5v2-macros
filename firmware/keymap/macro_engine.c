// SPDX-License-Identifier: GPL-2.0-or-later
#include "macro_engine.h"
#include "perkey.h"

typedef struct {
    macro_ctx_t ctx;
    uint32_t    next_tick;
    uint8_t     led;
} macro_state_t;

static macro_state_t states[MACRO_COUNT] = {
    [0 ... MACRO_COUNT - 1] = {.led = NO_LED},
};

static uint8_t find_macro_led(uint8_t index) {
    uint16_t keycode   = MACRO_1 + index;
    uint8_t  layers[2] = {get_highest_layer(layer_state | default_layer_state), get_highest_layer(default_layer_state)};
    for (uint8_t l = 0; l < 2; l++) {
        for (uint8_t row = 0; row < MATRIX_ROWS; row++) {
            for (uint8_t col = 0; col < MATRIX_COLS; col++) {
                if (keymap_key_to_keycode(layers[l], (keypos_t){.row = row, .col = col}) == keycode) {
                    return g_led_config.matrix_co[row][col];
                }
            }
        }
    }
    return NO_LED;
}

uint16_t macro_param(const macro_ctx_t *ctx, uint8_t param) {
    return perkey_get_macro_param(ctx->index, param);
}

void macro_mouse_move(int8_t dx, int8_t dy) {
#ifdef MOUSEKEY_ENABLE
    report_mouse_t report = mousekey_get_report();
    report.x              = dx;
    report.y              = dy;
    report.v              = 0;
    report.h              = 0;
    host_mouse_send(&report);
#endif
}

void macro_mouse_click(uint8_t button) {
#ifdef MOUSEKEY_ENABLE
    report_mouse_t report = {0};
    report.buttons        = 1 << button;
    host_mouse_send(&report);
    wait_ms(5);
    report.buttons = 0;
    host_mouse_send(&report);
#endif
}

bool macro_is_active(uint8_t index) {
    return index < MACRO_COUNT && states[index].ctx.active;
}

void macro_start(uint8_t index) {
    if (index >= MACRO_COUNT || states[index].ctx.active) return;
    const macro_def_t *def = &user_macros[index];
    macro_state_t     *st  = &states[index];

    st->ctx.index  = index;
    st->ctx.ticks  = 0;
    st->ctx.phase  = 0;
    st->ctx.active = (def->mode != MACRO_TAP);

    if (st->led == NO_LED && def->mode != MACRO_TAP) st->led = find_macro_led(index);
    if (def->on_press) def->on_press(&st->ctx);
    st->next_tick = timer_read32();
}

void macro_stop(uint8_t index) {
    if (index >= MACRO_COUNT || !states[index].ctx.active) return;
    states[index].ctx.active = false;
    if (user_macros[index].on_stop) user_macros[index].on_stop(&states[index].ctx);
    states[index].led = NO_LED;
}

static uint8_t led_for_record(keyrecord_t *record) {
    uint8_t row = record->event.key.row, col = record->event.key.col;
    if (row < MATRIX_ROWS && col < MATRIX_COLS) return g_led_config.matrix_co[row][col];
    return NO_LED;
}

bool process_record_macros(uint16_t keycode, keyrecord_t *record) {
    if (keycode < MACRO_1 || keycode > MACRO_4) return true;
    uint8_t            index = keycode - MACRO_1;
    const macro_def_t *def   = &user_macros[index];

    if (record->event.pressed) {
        if (!states[index].ctx.active) states[index].led = led_for_record(record);
        switch (def->mode) {
            case MACRO_TAP:
            case MACRO_HOLD:
                macro_start(index);
                break;
            case MACRO_TOGGLE:
                if (states[index].ctx.active) {
                    macro_stop(index);
                } else {
                    macro_start(index);
                }
                break;
        }
    } else if (def->mode == MACRO_HOLD) {
        macro_stop(index);
    }
    return false;
}

void macros_task(void) {
    for (uint8_t i = 0; i < MACRO_COUNT; i++) {
        macro_state_t *st = &states[i];
        if (!st->ctx.active || !user_macros[i].on_tick) continue;
        if ((int32_t)(timer_read32() - st->next_tick) < 0) continue;

        uint32_t delay = user_macros[i].on_tick(&st->ctx);
        st->ctx.ticks++;
        if (delay == 0) {
            macro_stop(i);
        } else {
            st->next_tick = timer_read32() + delay;
        }
    }
}

bool macros_indicators(uint8_t led_min, uint8_t led_max) {
#ifdef RGB_MATRIX_ENABLE
    for (uint8_t i = 0; i < MACRO_COUNT; i++) {
        uint8_t led = states[i].led, r, g, b;
        if (!states[i].ctx.active || led == NO_LED || led < led_min || led >= led_max) continue;
        if (perkey_macro_indicator(i, &r, &g, &b)) rgb_matrix_set_color(led, r, g, b);
    }
#endif
    return false;
}
