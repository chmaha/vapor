#!/usr/bin/env python3
"""Photographs the real vapor program for the website, the README and the manual: docs/img/screen.png.
Linux only. Needs pyte, bubblewrap and Firefox: python3 tools/screens.py build/vapor Vapor7.irdata Vapor480.irdata"""
import html
import os
import pty
import select
import shutil
import signal
import subprocess
import sys
import tempfile
import time
from pathlib import Path

import pyte

ROOT = Path(__file__).resolve().parent.parent
COLUMNS, ROWS = 88, 60
COLOURS = {"default": "#d3dfe4", "cyan": "#9fd0e0", "green": "#9fd6ae", "red": "#e59a8f"}


class Screen(pyte.Screen):
    def select_graphic_rendition(self, *codes, **kw):
        super().select_graphic_rendition(*codes, **kw)
        if 2 in codes:
            self.cursor.attrs = self.cursor.attrs._replace(italics=True)


def record(program, data, answers, until):
    with tempfile.TemporaryDirectory() as box:
        shutil.copy(program, f"{box}/vapor")
        for d in data:
            shutil.copy(d, f"{box}/{Path(d).name}")
        pid, fd = pty.fork()
        if pid == 0:
            os.environ["TERM"] = "xterm-256color"
            os.execvp("bwrap", ["bwrap", "--ro-bind", "/usr", "/usr", "--symlink", "usr/lib", "/lib", "--symlink", "usr/lib64", "/lib64", "--proc", "/proc", "--dev", "/dev",
                                "--bind", box, "/home/you/Vapor", "--chdir", "/home/you/Vapor", "--die-with-parent", "./vapor", "--jobs", "3"])
        screen = Screen(COLUMNS, ROWS)
        stream, todo, kept = pyte.ByteStream(screen), list(answers), {}
        stream.feed(b"$ ./vapor\r\n")
        begin = time.time()
        while time.time() - begin < 240:
            if select.select([fd], [], [], .3)[0]:
                try:
                    stream.feed(os.read(fd, 65536))
                except OSError:
                    break
            lines = [x.rstrip() for x in screen.display]
            text = "\n".join(lines).rstrip()
            for name, test in until.items():
                if name not in kept and test(text):
                    kept[name] = picture(screen, lines)
            if len(kept) == len(until):
                os.kill(pid, signal.SIGTERM)
                break
            if todo and text.endswith(todo[0][0]):
                os.write(fd, (todo.pop(0)[1] + "\n").encode())
        os.close(fd)
        os.waitpid(pid, 0)
        return kept


def picture(screen, lines):
    last = max(i for i, x in enumerate(lines) if x)
    out = []
    for y in range(last + 1):
        row = ""
        for x in range(len(lines[y])):
            c = screen.buffer[y][x]
            style = f"color:{COLOURS.get(c.fg, COLOURS['default'])}" + (";font-weight:600;color:#fff" if c.bold else "") + (";opacity:.55" if c.italics else "")
            row += f'<span style="{style}">{html.escape(c.data)}</span>'
        out.append(row)
    return out


def save(rows, name):
    with tempfile.TemporaryDirectory() as tmp:
        page = Path(tmp) / "page.html"
        page.write_text(f"""<!doctype html><meta charset="utf-8"><style>html{{zoom:2}}body{{margin:0;background:#0d1317;width:860px}}
header{{height:38px;background:#1a272e;color:#8ea3ad;font:13px "Fira Sans",sans-serif;display:flex;align-items:center;justify-content:center;position:relative}}
header i{{position:absolute;left:16px;width:11px;height:11px;border-radius:50%;background:#3c525d;box-shadow:19px 0 #3c525d,38px 0 #3c525d}}
pre{{margin:0;padding:18px 22px 22px;font:14.5px/21px "DejaVu Sans Mono",monospace;color:#d3dfe4}}</style><header><i></i>vapor</header><pre>{chr(10).join(rows)}</pre>""")
        height = 38 + 40 + 21 * len(rows)
        out = ROOT / f"docs/img/{name}.png"
        subprocess.run(["firefox", "--headless", "--no-remote", "--profile", tmp, f"--window-size=1720,{2 * height}", "--screenshot", str(out), page.as_uri()],
                       check=True, timeout=60, stdout=subprocess.DEVNULL, stderr=subprocess.DEVNULL)
        print(out)


if __name__ == "__main__":
    answers = [("Number [0]:", "1"), ("Number [1]:", "2"), ("program's name [0]:", "hall"), ("Folder to write to [Vapor]:", ""), ("Start? [Y/n]", "")]
    kept = record(sys.argv[1], sys.argv[2:], answers, {
        "screen": lambda t: any(f"  {p}%  " in t for p in range(55, 75)) and "about" in t.rsplit("Time", 1)[-1]})
    for name, rows in kept.items():
        save(rows, name)
