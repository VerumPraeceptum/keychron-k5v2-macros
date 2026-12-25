import json
import pathlib
import re
import sys


def main(qmk_root: str) -> None:
    text = (pathlib.Path(qmk_root) / "quantum" / "keycodes.h").read_text()
    values: dict[str, int] = {}
    aliases: list[tuple[str, str]] = []
    for name, rhs in re.findall(r"^\s+([A-Z][A-Z0-9_]*)\s*=\s*([^,/\n]+),", text, re.M):
        rhs = rhs.strip()
        if re.fullmatch(r"0x[0-9A-Fa-f]+", rhs):
            values[name] = int(rhs, 16)
        elif re.fullmatch(r"[A-Z][A-Z0-9_]*", rhs):
            aliases.append((name, rhs))
    for _ in range(4):
        for name, target in aliases:
            if target in values and name not in values:
                values[name] = values[target]

    out = pathlib.Path(__file__).resolve().parent.parent / "editor" / "index.html"
    html = out.read_text(encoding="utf-8")
    script = "window.QMK_KEYCODES = " + json.dumps(values, separators=(",", ":")) + ";"
    html, n = re.subn(r'<script id="k5-keycodes">.*?</script>',
                      lambda m: '<script id="k5-keycodes">\n' + script + '\n</script>', html, count=1, flags=re.S)
    if n != 1:
        raise SystemExit('editor/index.html has no <script id="k5-keycodes"> block')
    out.write_text(html, encoding="utf-8", newline="\n")
    print(f"embedded {len(values)} keycodes into {out}")


if __name__ == "__main__":
    main(sys.argv[1])
