// SPDX-License-Identifier: GPL-2.0-or-later
#include "perkey.h"
#include "macro_engine.h"
#include "via.h"
#include "eeconfig.h"
#include <string.h>
#include "lib/lib8tion/lib8tion.h"
#include "host.h"
#include "gpio.h"
#include <hal.h>
#ifdef LK_WIRELESS_ENABLE
#    include "transport.h"
#    include "wireless.h"
#endif
#ifdef PROTOCOL_CHIBIOS
extern host_driver_t chibios_driver;
#endif

#define PERKEY_MAGIC 0xD5

typedef struct PACKED {
    uint8_t  magic;
    uint8_t  flags;
    uint8_t  colors[RGB_MATRIX_LED_COUNT][3];
    uint16_t macro_params[MACRO_COUNT][MACRO_PARAM_COUNT];
    uint16_t magic2;
    uint8_t  macro_on_color[MACRO_COUNT][3];
    uint8_t  macro_on_style[MACRO_COUNT];
} perkey_config_t;

#define PERKEY_MAGIC2 0x4C4B

_Static_assert(sizeof(perkey_config_t) <= EECONFIG_USER_DATA_SIZE, "raise EECONFIG_USER_DATA_SIZE in config.h");
_Static_assert(RGB_MATRIX_CUSTOM_PERKEY_SAVED == 23, "via/k5v2_via.json lists the per-key effect as 23");
_Static_assert(MACRO_1 == QK_KB_0 + 15, "VIA JSON customKeycodes assume Macro 1 is the 16th Keychron keycode");

static union {
    perkey_config_t c;
    uint8_t         raw[EECONFIG_USER_DATA_SIZE];
} store;
#define config (store.c)

#define PERKEY_FLAG_LINEAR 0x01

static const uint8_t gamma22[256] = {
      0,   1,   1,   1,   1,   1,   1,   1,   1,   1,   1,   1,   1,   1,   1,   1,
      1,   1,   1,   1,   1,   1,   1,   1,   1,   2,   2,   2,   2,   2,   2,   2,
      3,   3,   3,   3,   3,   4,   4,   4,   4,   5,   5,   5,   5,   6,   6,   6,
      6,   7,   7,   7,   8,   8,   8,   9,   9,   9,  10,  10,  11,  11,  11,  12,
     12,  13,  13,  13,  14,  14,  15,  15,  16,  16,  17,  17,  18,  18,  19,  19,
     20,  20,  21,  22,  22,  23,  23,  24,  25,  25,  26,  26,  27,  28,  28,  29,
     30,  30,  31,  32,  33,  33,  34,  35,  35,  36,  37,  38,  39,  39,  40,  41,
     42,  43,  43,  44,  45,  46,  47,  48,  49,  49,  50,  51,  52,  53,  54,  55,
     56,  57,  58,  59,  60,  61,  62,  63,  64,  65,  66,  67,  68,  69,  70,  71,
     73,  74,  75,  76,  77,  78,  79,  81,  82,  83,  84,  85,  87,  88,  89,  90,
     91,  93,  94,  95,  97,  98,  99, 100, 102, 103, 105, 106, 107, 109, 110, 111,
    113, 114, 116, 117, 119, 120, 121, 123, 124, 126, 127, 129, 130, 132, 133, 135,
    137, 138, 140, 141, 143, 145, 146, 148, 149, 151, 153, 154, 156, 158, 159, 161,
    163, 165, 166, 168, 170, 172, 173, 175, 177, 179, 181, 182, 184, 186, 188, 190,
    192, 194, 196, 197, 199, 201, 203, 205, 207, 209, 211, 213, 215, 217, 219, 221,
    223, 225, 227, 229, 231, 234, 236, 238, 240, 242, 244, 246, 248, 251, 253, 255
};

static inline uint8_t correct(uint8_t v) {
    return (config.flags & PERKEY_FLAG_LINEAR) ? v : gamma22[v];
}

static void perkey_defaults_v2(void) {
    config.magic2 = PERKEY_MAGIC2;
    for (uint8_t m = 0; m < MACRO_COUNT; m++) {
        const macro_def_t *def      = &user_macros[m];
        memcpy(config.macro_params[m], def->default_params, sizeof(config.macro_params[m]));
        config.macro_on_color[m][0] = def->r;
        config.macro_on_color[m][1] = def->g;
        config.macro_on_color[m][2] = def->b;
        config.macro_on_style[m]    = (def->r | def->g | def->b) ? MACRO_STYLE_PULSE : MACRO_STYLE_NONE;
    }
}

static void perkey_defaults(void) {
    memset(&store, 0, sizeof(store));
    config.magic = PERKEY_MAGIC;
    for (uint8_t i = 0; i < RGB_MATRIX_LED_COUNT; i++) {
        config.colors[i][0] = 255;
        config.colors[i][1] = 255;
        config.colors[i][2] = 255;
    }
    for (uint8_t m = 0; m < MACRO_COUNT; m++) {
        memcpy(config.macro_params[m], user_macros[m].default_params, sizeof(config.macro_params[m]));
    }
    perkey_defaults_v2();
}

static void perkey_save(void) {
    eeconfig_update_user_datablock(store.raw);
}

uint8_t perkey_mode_id(void) {
    return RGB_MATRIX_CUSTOM_PERKEY_SAVED;
}

void perkey_init(void) {
    eeconfig_read_user_datablock(store.raw);
    if (config.magic != PERKEY_MAGIC) {
        perkey_defaults();
        perkey_save();
        rgb_matrix_mode(RGB_MATRIX_CUSTOM_PERKEY_SAVED);
    } else if (config.magic2 != PERKEY_MAGIC2) {
        perkey_defaults_v2();
        perkey_save();
    }
}

void perkey_led_color(uint8_t led, uint8_t *r, uint8_t *g, uint8_t *b) {
    const uint8_t *c = config.colors[led];
    *r               = correct(c[0]);
    *g               = correct(c[1]);
    *b               = correct(c[2]);
}

bool perkey_macro_indicator(uint8_t macro, uint8_t *r, uint8_t *g, uint8_t *b) {
    if (macro >= MACRO_COUNT) return false;
    uint8_t style = config.macro_on_style[macro];
    if (style == MACRO_STYLE_NONE) return false;
    uint8_t level = rgb_matrix_get_val();
    if (style == MACRO_STYLE_PULSE) level = scale8(level, 120 + scale8(sin8(timer_read() / 6), 135));
    const uint8_t *c = config.macro_on_color[macro];
    *r               = scale8(correct(c[0]), level);
    *g               = scale8(correct(c[1]), level);
    *b               = scale8(correct(c[2]), level);
    return true;
}

uint16_t perkey_get_macro_param(uint8_t macro, uint8_t param) {
    if (macro >= MACRO_COUNT || param >= MACRO_PARAM_COUNT) return 0;
    return config.macro_params[macro][param];
}

enum {
    pk_leds       = 0x01,
    pk_mode       = 0x02,
    pk_param      = 0x03,
    pk_macro      = 0x04,
    pk_info       = 0x05,
    pk_fill       = 0x06,
    pk_brightness = 0x07,
    pk_macro_info = 0x08,
    pk_options    = 0x09,
    pk_macro_look = 0x0A,
    pk_param_name = 0x0B,
    pk_diag       = 0x0C,
};

#define PAYLOAD_MAX(len) ((len) > 3 ? (len) - 3 : 0)

static bool perkey_set(uint8_t id, uint8_t *p, uint8_t len) {
    switch (id) {
        case pk_leds: {
            uint8_t start = p[0], count = p[1];
            if (count * 3 + 2 > len || start + count > RGB_MATRIX_LED_COUNT) return false;
            memcpy(config.colors[start], &p[2], count * 3);
            return true;
        }
        case pk_mode:
            if (p[0]) {
                if (!rgb_matrix_is_enabled()) rgb_matrix_enable();
                if (rgb_matrix_get_mode() != RGB_MATRIX_CUSTOM_PERKEY_SAVED) rgb_matrix_mode(RGB_MATRIX_CUSTOM_PERKEY_SAVED);
            }
            return true;
        case pk_param:
            if (p[0] >= MACRO_COUNT || p[1] >= MACRO_PARAM_COUNT) return false;
            config.macro_params[p[0]][p[1]] = p[2] | (p[3] << 8);
            return true;
        case pk_macro:
            if (p[0] >= MACRO_COUNT) return false;
            if (p[1]) {
                macro_start(p[0]);
            } else {
                macro_stop(p[0]);
            }
            return true;
        case pk_fill:
            for (uint8_t i = 0; i < RGB_MATRIX_LED_COUNT; i++) memcpy(config.colors[i], p, 3);
            return true;
        case pk_options:
            config.flags = p[0];
            return true;
        case pk_macro_look:
            if (p[0] >= MACRO_COUNT || p[4] > MACRO_STYLE_NONE) return false;
            memcpy(config.macro_on_color[p[0]], &p[1], 3);
            config.macro_on_style[p[0]] = p[4];
            return true;
        case pk_brightness:
            rgb_matrix_sethsv(rgb_matrix_get_hue(), rgb_matrix_get_sat(), p[0]);
            return true;
    }
    return false;
}

static bool perkey_get(uint8_t id, uint8_t *p, uint8_t len) {
    switch (id) {
        case pk_leds: {
            uint8_t start = p[0], count = p[1];
            if (count * 3 + 2 > len || start + count > RGB_MATRIX_LED_COUNT) return false;
            memcpy(&p[2], config.colors[start], count * 3);
            return true;
        }
        case pk_mode:
            p[0] = rgb_matrix_get_mode() == RGB_MATRIX_CUSTOM_PERKEY_SAVED;
            p[1] = rgb_matrix_is_enabled();
            p[2] = rgb_matrix_get_val();
            return true;
        case pk_param: {
            uint16_t v = perkey_get_macro_param(p[0], p[1]);
            p[2]       = v & 0xFF;
            p[3]       = v >> 8;
            return true;
        }
        case pk_macro:
            p[1] = macro_is_active(p[0]);
            return true;
        case pk_info:
            p[0] = PERKEY_PROTOCOL_VERSION;
            p[1] = RGB_MATRIX_LED_COUNT;
            p[2] = MACRO_COUNT;
            p[3] = MACRO_PARAM_COUNT;
            return true;
        case pk_options:
            p[0] = config.flags;
            return true;
        case pk_macro_look:
            if (p[0] >= MACRO_COUNT) return false;
            memcpy(&p[1], config.macro_on_color[p[0]], 3);
            p[4] = config.macro_on_style[p[0]];
            return true;
        case pk_param_name: {
            if (p[0] >= MACRO_COUNT || p[1] >= MACRO_PARAM_COUNT || len < 4) return false;
            const char *name = user_macros[p[0]].param_names[p[1]];
            memset(&p[2], 0, len - 2);
            if (name) strncpy((char *)&p[2], name, len - 3);
            return true;
        }
        case pk_diag:
            memset(p, 0xEE, 6);
#ifdef LK_WIRELESS_ENABLE
            p[0] = get_transport();
            p[1] = gpio_read_pin(BT_MODE_SELECT_PIN);
            p[2] = gpio_read_pin(USB_POWER_SENSE_PIN);
            p[5] = wireless_get_state();
#endif
            p[3] = USBD1.state;
#ifdef PROTOCOL_CHIBIOS
            p[4] = host_get_driver() == &chibios_driver;
#endif
            return true;
        case pk_brightness:
            p[0] = rgb_matrix_get_val();
            return true;
        case pk_macro_info: {
            if (p[0] >= MACRO_COUNT || len < 4) return false;
            const macro_def_t *def = &user_macros[p[0]];
            p[1]                   = def->mode;
            memset(&p[2], 0, len - 2);
            if (def->name) strncpy((char *)&p[2], def->name, MIN((uint8_t)MACRO_NAME_MAX, len - 3));
            return true;
        }
    }
    return false;
}

void via_custom_value_command_kb(uint8_t *data, uint8_t length) {
    uint8_t *command_id = &data[0];
    uint8_t  channel_id = data[1];
    uint8_t  value_id   = data[2];
    uint8_t *payload    = &data[3];
    uint8_t  plen       = PAYLOAD_MAX(length);
    bool     ok         = false;

    if (channel_id == id_custom_channel) {
        switch (*command_id) {
            case id_custom_set_value:
                ok = perkey_set(value_id, payload, plen);
                break;
            case id_custom_get_value:
                ok = perkey_get(value_id, payload, plen);
                break;
            case id_custom_save:
                perkey_save();
                ok = true;
                break;
        }
    }
    if (!ok) *command_id = id_unhandled;
}
