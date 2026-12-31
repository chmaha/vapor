#!/usr/bin/env python3
"""Fills in the website, the manual and the banner: README.md, docs/*.src.html + docs/numbers.json + docs/js/programs.js.
Needs WeasyPrint for the PDF."""
import html
import json
import math
import random
import re
import subprocess
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
DOCS = ROOT / "docs"


def ridges(w, h, lines=40, points=130, css="ridges"):
    rnd, out = random.Random(7), []
    for i in range(lines):
        t = i / (lines - 1)
        row = [0.0] * points
        for step, weight in ((13, .55), (5.5, .5), (2.5, .38)):
            r = [rnd.random() for _ in range(int(points / step) + 3)]
            for x in range(points):
                a, u = divmod(x / step, 1)
                u = u * u * (3 - 2 * u)
                row[x] += weight * (r[int(a)] * (1 - u) + r[int(a) + 1] * u)
        p = []
        for x, v in enumerate(row):
            f = x / (points - 1)
            shape = math.sin(math.pi * min(1, f * .94 + .04)) ** .8 * (1 - .35 * f)
            y = h * (.4 + .62 * t ** 1.25) - h * .33 * shape * math.exp(-t * (2.1 + 4.6 * f)) * v ** 1.5
            p.append(f"{w / 2 + (f - .5) * w * (1 + .5 * t) * 1.06:.1f} {y:.1f}")
        s = 1 - t
        fill = f"rgb({13 + 25 * s:.0f},{19 + 35 * s:.0f},{23 + 41 * s:.0f})"
        line = f"rgb({40 + 190 * s:.0f},{55 + 187 * s:.0f},{63 + 183 * s:.0f})"
        out.append(f'<path d="M{"L".join(p)}L{w * 1.4:.0f} {h + 4}L{-w * .4:.0f} {h + 4}Z" fill="{fill}" stroke="{line}" stroke-width="{w / 1300:.2f}"/>')
    return f'<svg class="{css}" xmlns="http://www.w3.org/2000/svg" viewBox="0 0 {w} {h}" preserveAspectRatio="none">{"".join(out)}</svg>'


def main():
    n = json.loads((DOCS / "numbers.json").read_text())
    sets = {k: json.loads(v) for k, v in re.findall(r"window\.(\w+) = (.*);", (DOCS / "js/programs.js").read_text())}

    def listed(programs):
        banks = ""
        for bank, items in programs.items():
            rows = "".join(f"<li>{html.escape(re.sub(r'^[0-9]+ ', '', name))} <span>{t:.{2 if t < 0.095 else 1}f}</span></li>" for name, t in items)
            banks += f"<h3>{re.sub(r'([^ 0-9])([0-9])$', r'\1 \2', bank)}</h3><ul>{rows}</ul>"
        return banks

    programs = sets["VAPOR7"]
    west = next(name for name, _ in programs["Spaces1"] if name.endswith("West Church"))
    version = re.search(r"project\(vapor VERSION ([0-9.]+)", (ROOT / "CMakeLists.txt").read_text()).group(1)
    fill = {"VERSION": version, "BANKS": listed(programs), "LEXBANKS": listed(sets["VAPOR480"]), "BANKS960": listed(sets["VAPOR960"]), "BANKS6000": listed(sets["VAPOR6000"]), "BANKSVELVET": listed(sets["VAPORVELVET"]), "BANKSIMPOSSIBLE": listed(sets["VAPORIMPOSSIBLE"]), "BANKSHALLS": listed(sets["VAPORHALLS"]), "BANKSPLACES": listed(sets["VAPORPLACES"]), "WEST": west, "RIDGES": ridges(1000, 780), **{k: str(v) for k, v in n.items()}}

    def filled(path):
        s = path.read_text()
        for k, v in fill.items():
            s = s.replace(f"@{k}@", v)
        left = re.findall(r"@[A-Z0-9]+@", s)
        assert not left, (path, left)
        return s

    (DOCS / "index.html").write_text(filled(DOCS / "index.src.html"))
    readme = ROOT / "README.md"
    text = readme.read_text()
    for k, v in n.items():
        text = re.sub(rf"<!--{k}-->[0-9.]+<!---->", f"<!--{k}-->{v}<!---->", text)
    readme.write_text(text)
    page = DOCS / "manual/manual.html"
    page.write_text(filled(DOCS / "manual/manual.src.html"))
    subprocess.run(["weasyprint", "-q", str(page), str(DOCS / "Vapor-Manual.pdf")], check=True)
    page.unlink()
    (DOCS / "img/banner.html").write_text(f'''<!doctype html><meta charset="utf-8"><style>
@font-face {{ font-family: F; src: url(../fonts/FiraSans-SemiBold.woff2); }} @font-face {{ font-family: R; src: url(../fonts/FiraSans-Regular.woff2); }}
body {{ margin: 0; width: 1280px; height: 520px; overflow: hidden; position: relative; background: linear-gradient(#2b3f49, #1a272e 45%, #0d1317); color: #e6f1f5; }}
svg {{ position: absolute; left: 0; bottom: 0; width: 1280px; height: 390px; }} h1 {{ font: 108px/1 F; letter-spacing: -.025em; margin: 0; position: absolute; left: 64px; top: 44px; }}
p {{ font: 27px/1.4 R; margin: 0; position: absolute; right: 64px; top: 62px; width: 560px; color: #d3dfe4; }}</style>
{ridges(1280, 390, 34)}<h1>Vapor</h1><p>Reverb made from numbers: 857 true stereo impulse responses in eight sets, from Vapor7 to VaporPlaces</p>''')


if __name__ == "__main__":
    main()
