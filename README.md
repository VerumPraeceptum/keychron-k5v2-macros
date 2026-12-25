# Keychron K5 Version 2 macro firmware

Custom firmware for the K5 Version 2 with four macros you write in C, per-key colours and a browser editor. It's all stored on the keyboard, so it works the same on any PC.

This is only for the **K5 Version 2, ANSI layout, RGB backlight**. Don't flash it on the ISO, JIS or white-backlight versions, the K5 Pro, the K5 Max or the original K5.

The first flash wipes the settings saved on your keyboard, including VIA keymaps.

## Quick start

1. Get `keychron_k5_version_2_ansi_rgb_k5macro.bin` from Releases, or [build it](docs/building.md).
2. Flash it using [docs/flashing.md](docs/flashing.md).
3. Open `editor/index.html` in Chrome or Edge and click Connect keyboard.

F13 is now Macro 1, which moves the pointer in an infinity loop until you press it again. The other three macros (auto-clicker, type text, Win+Shift+S) aren't on a key yet. Put them on one in the editor's Keymap tab.

Fn+Esc puts the keyboard in flashing mode. Unplug it to get out. The other keys do what they did before.

## Write your own macros

Fork the repo, edit [my_macros.c](firmware/keymap/my_macros.c), and GitHub builds the firmware for you. [docs/macros.md](docs/macros.md) covers how macros work and [docs/building.md](docs/building.md) covers the build.

## Editor

Lighting changes and macro settings show up straight away, but you have to click Save to keyboard to keep them. Key bindings save as you make them.

If your per-key colours disappear, the keyboard is on another effect. The editor shows a button to switch back, or press the Light key until you reach the last effect.

If the browser won't connect from a local file, run this in the repo folder and open http://localhost:8000:

```
python -m http.server 8000 --directory editor
```

VIA still works too. Turn on Show Design tab in its settings and load `via/k5v2_via.json` there.

OpenRGB can't control this build.

## Credits

Built on [QMK](https://github.com/qmk/qmk_firmware), Keychron's fork of it, and [megadjc's branch](https://gitlab.com/megadjc/wls_2025q1_openrgb_qmk) with K5 Version 2 support. `keymap.c` and the VIA file started as Keychron's.

GPL-2.0-or-later, see [LICENSE](LICENSE). This isn't an official Keychron project, and you flash it at your own risk.
