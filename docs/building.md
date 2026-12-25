# Building

## On GitHub

1. Fork the repo. Open the Actions tab and turn workflows on.
2. Edit `firmware/keymap/my_macros.c` on GitHub and commit.
3. Open the finished Build firmware run in Actions and download `firmware` at the bottom.

The zip has two files. `keychron_k5_version_2_ansi_rgb_k5macro.bin` is yours. The one ending in `via.bin` is Keychron's default keymap, for going back.

If the run fails, open the build step and look for the first line with `error:`. It names the file and line.

Pushing a tag that starts with `v` also puts both files in a release. To host the editor from your fork, set Pages to GitHub Actions in the repo settings, then run Publish editor from the Actions tab.

## On your PC

You need Docker Desktop running.

```powershell
.\build.ps1
```

The first build downloads the QMK source and takes a while. The `.bin` ends up in `out`. Run `.\build.ps1 k5macro via` to build the default keymap too.

If PowerShell says running scripts is disabled, use `powershell -ExecutionPolicy Bypass -File build.ps1`. The same goes for `flash.ps1`.

On Linux or macOS:

```sh
docker run --rm -v "$PWD:/repo" -v k5macro-qmk:/qmk ghcr.io/qmk/qmk_cli:latest bash /repo/build.sh
```

The QMK commit is pinned in `build.sh`. If you change it, rerun `tools/gen_keycodes.py` with the path to the QMK source so the editor uses the same keycodes.
