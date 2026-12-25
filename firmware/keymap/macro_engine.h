// SPDX-License-Identifier: GPL-2.0-or-later
#pragma once

#include QMK_KEYBOARD_H
#include "keychron_common.h"

#define MACRO_COUNT 4
#define MACRO_PARAM_COUNT 4
#define MACRO_NAME_MAX 20

enum macro_keycodes {
    MACRO_1 = NEW_SAFE_RANGE,
    MACRO_2,
    MACRO_3,
    MACRO_4,
};
#define MC_1 MACRO_1
#define MC_2 MACRO_2
#define MC_3 MACRO_3
#define MC_4 MACRO_4

typedef enum {
    MACRO_TAP = 0,
    MACRO_TOGGLE,
    MACRO_HOLD,
} macro_mode_t;

typedef enum {
    MACRO_STYLE_SOLID = 0,
    MACRO_STYLE_PULSE,
    MACRO_STYLE_NONE,
} macro_style_t;

typedef struct {
    uint8_t  index;
    bool     active;
    uint32_t ticks;
    uint8_t  phase;
} macro_ctx_t;

typedef struct {
    const char  *name;
    macro_mode_t mode;
    void (*on_press)(macro_ctx_t *ctx);
    uint32_t (*on_tick)(macro_ctx_t *ctx);
    void (*on_stop)(macro_ctx_t *ctx);
    uint8_t  r, g, b;
    uint16_t default_params[MACRO_PARAM_COUNT];
    const char *param_names[MACRO_PARAM_COUNT];
} macro_def_t;

extern const macro_def_t user_macros[MACRO_COUNT];

uint16_t macro_param(const macro_ctx_t *ctx, uint8_t param);

void macro_mouse_move(int8_t dx, int8_t dy);

void macro_mouse_click(uint8_t button);

void macro_start(uint8_t index);
void macro_stop(uint8_t index);
bool macro_is_active(uint8_t index);

bool process_record_macros(uint16_t keycode, keyrecord_t *record);
void macros_task(void);
bool macros_indicators(uint8_t led_min, uint8_t led_max);
