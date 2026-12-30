"""Moves the  // SYMBOL 0xADDR name  lines of match/*.c into symbols/functions.csv and symbols/globals.csv
(one name for an address, for every file).   python3 tools/symbols.py"""
import re, glob, os, csv
ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
rows = {}
for k in ("functions", "globals"):
    p = "%s/symbols/%s.csv" % (ROOT, k)
    if os.path.exists(p):
        for r in csv.reader(open(p, encoding="utf-8")):
            if r and r[0].startswith("0x"): rows[int(r[0], 16)] = [r[1], r[2] if len(r) > 2 else ""]
for f in sorted(glob.glob(ROOT + "/match/*.c")):
    t = open(f, encoding="utf-8").read()
    for a, n in re.findall(r"// SYMBOL (0x[0-9A-F]+) (\w+)", t):
        a = int(a, 16)
        if a in rows and rows[a][0] != n: print("%s: %#x is %s, here %s" % (os.path.basename(f), a, rows[a][0], n))
        rows.setdefault(a, [n, ""])
    u = re.sub(r"(?m)^// SYMBOL 0x[0-9A-F]+ \w+\n", "", t)
    u = re.sub(r"\n{3,}", "\n\n", u)
    if u != t: open(f, "w", encoding="utf-8", newline="\n").write(u)
names = {}
for a, (n, _) in rows.items():
    if n in names: print("%s is at %#x and %#x" % (n, names[n], a))
    names[n] = a
for k, sel in (("functions", lambda a: a < 0x413000), ("globals", lambda a: a >= 0x413000)):
    w = csv.writer(open("%s/symbols/%s.csv" % (ROOT, k), "w", encoding="utf-8", newline="\n"), lineterminator="\n")
    w.writerow(["address", "name", "notes"])
    for a in sorted(rows):
        if sel(a): w.writerow(["0x%06X" % a, rows[a][0], rows[a][1]])
