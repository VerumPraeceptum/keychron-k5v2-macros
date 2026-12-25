# Flashing

You need Windows and [QMK Toolbox](https://github.com/qmk/qmk_toolbox/releases). Open Toolbox once so it installs its drivers and flashing tools.

1. Close the editor, VIA and OpenRGB.
2. Set the switch on the back of the keyboard to Cable and plug it in.
3. Open the `.bin` in QMK Toolbox. If you have the repo, you can run `flash.ps1` instead.
4. Put the keyboard in flashing mode:
   - Coming from other firmware, unplug it, hold Esc, plug it back in and let go. This wipes its saved settings.
   - If it already has this firmware, press Fn+Esc. Your colours and keymap stay.
5. Click Flash in Toolbox. `flash.ps1` starts by itself.
6. Wait until it says it's done, then unplug the keyboard and plug it back in.

Don't unplug it while it's writing.

After the first flash every key is white.

To use a `.bin` from somewhere else, run `.\flash.ps1 -Bin path\to\file.bin`.

## Going back to the default keymap

Flash the file ending in `via.bin` from the same release or build. Hold Esc while plugging in so the old settings get wiped.

## The keyboard is dead after a flash

This happens if a flash gets interrupted. You can still recover it:

1. Run `flash.ps1` so it's waiting.
2. Unplug the cable, slide the switch to Off and wait 10 seconds.
3. Take off the spacebar keycap and hold the reset button under it.
4. Keep holding it, plug the cable in and slide the switch to Cable.
5. Let go after 3 seconds. The flash should start.

## Keys stop typing but the editor still connects

Restart Windows. Some remapping apps install a driver called Interception, which stops working after about 10 keyboard connections. Each flash uses up a few.
