#!/usr/bin/env python3
"""Put the names of symbols/names.txt into the sources.

  python3 tools/rename.py [--dry]

Every symbol the sources call by address (sub_40a7f9, g_45aab0) or by an older name (known from the
// SYMBOL and // FUNCTION lines) gets the name the table has for its address; files of src/auto and src/near
are renamed too.  Run tools/match.py afterwards: names move the compiler's symbols in its memory, see
tools/order.py.
"""
import glob, os, re, sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))


def table():
    """address -> name, and the sections as [(file, [addresses])]"""
    names, files = {}, []
    for l in open(os.path.join(ROOT, "symbols", "names.txt"), encoding="utf-8"):
        if l[0] == "[":
            files.append((l[1 : l.index("]")], []))
        m = re.match(r"([0-9A-F]{6}) (\w+)$", l)
        if m:
            names[int(m[1], 16)] = m[2]
            files[-1][1].append(int(m[1], 16))
    if len(set(names.values())) != len(names):
        sys.exit("a name stands twice in symbols/names.txt")
    return names, files


if __name__ == "__main__":
    names, _ = table()
    src = {f: open(f, encoding="utf-8").read() for d in ("match", "src/auto", "src/near") for f in glob.glob(os.path.join(ROOT, d, "*.c"))}
    old = {}
    for t in src.values():
        for m in re.finditer(r"// SYMBOL 0x(\w+) (\w+)", t):
            old[m[2]] = int(m[1], 16)
        for m in re.finditer(r"// FUNCTION 0x(\w+)\n[^\n(]*?(\w+)\(", t):
            old[m[2]] = int(m[1], 16)
        for n, a in re.findall(r"\b((?:sub|g)_([0-9a-f]{6}))\b", t):
            old[n] = int(a, 16)
    new = {n: names[a] for n, a in old.items() if names.get(a, n) != n}
    print(len(new), "names to change;", sum(a not in names for a in old.values()), "symbols without an entry")
    for f, t in src.items():
        r = re.sub(r"\b[A-Za-z_]\w*\b", lambda m: new.get(m[0], m[0]), t)
        g = f
        m = re.match(r"([0-9A-F]{6})_\w+\.c$", os.path.basename(f))
        if m and int(m[1], 16) in names:
            g = os.path.join(os.path.dirname(f), "%s_%s.c" % (m[1], names[int(m[1], 16)]))
        if "--dry" in sys.argv:
            continue
        if g != f:
            os.rename(f, g)
        if r != t or g != f:
            open(g, "w", encoding="utf-8").write(r)
