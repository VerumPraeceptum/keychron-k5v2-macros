# Writing macros

Your macros go in `firmware/keymap/my_macros.c`. There are four slots, `[0]` to `[3]`, which are Macro 1 to Macro 4 in the editor.

A macro that types something:

```c
static void sign_off(macro_ctx_t *ctx) {
    SEND_STRING("Thanks,\nSam");
}
```

Then put it in a slot:

```c
[2] = {
    .name     = "Sign off",
    .mode     = MACRO_TAP,
    .on_press = sign_off,
},
```

Delete the function that slot used before (`type_text` here). The build fails with `defined but not used` if you leave it in.

Build, flash, then bind Macro 3 to a key in the editor.

Don't put passwords in `SEND_STRING`. Anyone with the source or the `.bin` can read them. It also assumes your PC is set to a US keyboard layout, so some symbols come out wrong on others.

## Modes

| Mode | What it does |
|---|---|
| `MACRO_TAP` | Runs `on_press` once per press |
| `MACRO_TOGGLE` | Press to start, press again to stop |
| `MACRO_HOLD` | Runs while you hold the key |

Toggle and hold macros call `on_press` when they start, `on_tick` over and over, and `on_stop` when they end. You can leave out any you don't need.

`on_tick` returns how many milliseconds to wait before the next call. Return 0 to stop the macro. `ctx->ticks` counts the calls so far.

```c
static uint32_t jump(macro_ctx_t *ctx) {
    tap_code(KC_SPC);
    return macro_param(ctx, 0);
}
```

```c
[3] = {
    .name           = "Jump",
    .mode           = MACRO_HOLD,
    .on_tick        = jump,
    .r = 0, .g = 120, .b = 255,
    .default_params = {500},
    .param_names    = {"Delay (ms)"},
},
```

`.r`, `.g` and `.b` set the colour the key pulses while the macro runs.

Keep names to 20 characters and setting names to 25, or the editor cuts them off.

## Settings

Each macro gets four numbers from 0 to 65535 that you can change in the editor without reflashing. Read them with `macro_param(ctx, 0)` to `macro_param(ctx, 3)`. Only the ones you name in `.param_names` show up.

The keyboard keeps saved settings and colours when you reflash, so `.default_params` and the colour only apply after a wipe. If you swap the macro in a slot, set its numbers and colour in the editor and save.

## Useful calls

| Call | What it does |
|---|---|
| `tap_code(KC_A)` | Press and release a key |
| `tap_code16(LCTL(KC_C))` | Press a combo, here Ctrl+C |
| `register_code(KC_A)`, `unregister_code(KC_A)` | Hold and let go |
| `SEND_STRING("text")` | Type text |
| `wait_ms(50)` | Pause. The keyboard ignores keys meanwhile, so keep it short |
| `macro_mouse_move(dx, dy)` | Move the pointer, -127 to 127 each way |
| `macro_mouse_click(0)` | Click: 0 left, 1 right, 2 middle |

Key names are at <https://docs.qmk.fm/keycodes>.

The two longer macros, the infinity jiggler and the auto-clicker, are in `firmware/keymap/examples/`. The jiggler works over Bluetooth, but the keyboard can still go to sleep on battery.
