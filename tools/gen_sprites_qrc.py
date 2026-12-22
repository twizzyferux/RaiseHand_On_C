# -*- coding: utf-8 -*-
import os

root = os.path.join(os.path.dirname(__file__), "..", "..", "raisehand-sprites", "png")
styles = [
    "duo-light",
    "duo-dark",
    "duo-white",
    "mono-gray-light",
    "mono-gray-dark",
    "mono-violet-light",
    "mono-violet-dark",
]
out = os.path.join(os.path.dirname(__file__), "..", "sprites.qrc")
lines = ["<RCC>", '    <qresource prefix="/">']
n = 0
for style in styles:
    folder = os.path.join(root, style, "128")
    for name in sorted(os.listdir(folder)):
        if not name.endswith(".png"):
            continue
        src = "../raisehand-sprites/png/%s/128/%s" % (style, name)
        alias = "sprites/%s/%s" % (style, name)
        lines.append('        <file alias="%s">%s</file>' % (alias, src))
        n += 1
lines += ["    </qresource>", "</RCC>", ""]
with open(out, "w", encoding="utf-8", newline="\n") as f:
    f.write("\n".join(lines))
print("entries", n)
