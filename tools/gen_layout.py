import json
import pathlib
import re
import sys

LABELS = (
    "Esc F1 F2 F3 F4 F5 F6 F7 F8 F9 F10 F11 F12 PrtSc Cortana Light F13 F14 F15 F16 "
    "` 1 2 3 4 5 6 7 8 9 0 - = Bksp Ins Home PgUp Num / * - "
    "Tab Q W E R T Y U I O P [ ] \\ Del End PgDn 7 8 9 + "
    "Caps A S D F G H J K L ; ' Enter 4 5 6 "
    "Shift Z X C V B N M , . / Shift ↑ 1 2 3 Enter "
    "Ctrl Win Alt Space Alt Win Fn Ctrl ← ↓ → 0 ."
).split(" ")


def main(kb_dir: str) -> None:
    kb = pathlib.Path(kb_dir)
    layout = json.loads((kb / "info.json").read_text())["layouts"]["LAYOUT_108_ansi"]["layout"]
    rgb_c = (kb / "ansi" / "rgb" / "rgb.c").read_text()

    block = rgb_c.split("// Key Matrix to LED Index", 1)[1].split("// LED Index to Physical Position", 1)[0]
    rows = re.findall(r"\{([^{}]*)\}", block)
    matrix = [[None if t.strip() == "__" else int(t) for t in r.split(",") if t.strip()] for r in rows]

    assert len(layout) == len(LABELS) == 108, (len(layout), len(LABELS))
    keys = []
    for k, label in zip(layout, LABELS):
        r, c = k["matrix"]
        keys.append({
            "label": label,
            "x": k["x"], "y": k["y"], "w": k.get("w", 1), "h": k.get("h", 1),
            "row": r, "col": c,
            "led": matrix[r][c],
        })
    leds = sorted(k["led"] for k in keys)
    assert leds == list(range(108)), "every LED should map to exactly one key"
    out = pathlib.Path(__file__).resolve().parent.parent / "editor" / "index.html"
    html = out.read_text(encoding="utf-8")
    script = "window.K5_LAYOUT = " + json.dumps(keys, ensure_ascii=False) + ";"
    html, n = re.subn(r'<script id="k5-layout">.*?</script>',
                      lambda m: '<script id="k5-layout">\n' + script + '\n</script>', html, count=1, flags=re.S)
    if n != 1:
        raise SystemExit('editor/index.html has no <script id="k5-layout"> block')
    out.write_text(html, encoding="utf-8", newline="\n")
    print(f"updated layout in {out} ({len(keys)} keys)")


if __name__ == "__main__":
    main(sys.argv[1])
