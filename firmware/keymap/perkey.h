// SPDX-License-Identifier: GPL-2.0-or-later
#pragma once

#include QMK_KEYBOARD_H

#define PERKEY_PROTOCOL_VERSION 1

void     perkey_init(void);
uint8_t  perkey_mode_id(void);
void     perkey_led_color(uint8_t led, uint8_t *r, uint8_t *g, uint8_t *b);
uint16_t perkey_get_macro_param(uint8_t macro, uint8_t param);
bool     perkey_macro_indicator(uint8_t macro, uint8_t *r, uint8_t *g, uint8_t *b);
