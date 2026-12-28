#!/usr/bin/env python3
"""Join the one-function drafts of src/auto into the original source files: match/<section>.c.

  python3 tools/merge.py [--out DIR] [--rm] section...      (sections of symbols/names.txt; "all" for every one)

Declarations of the same global that disagree are unified (an array wins over a scalar, unsigned over signed).
Since operand order depends on where symbols lie in the compiler's memory (tools/order.py), functions that
stop matching get up to 19 extra declarations in front.  A function that still differs is reported and stays
in src/auto.  Needs WIBO, MSVC410 and SAORIN_EXE in the environment; --rm deletes the drafts that went in.
"""
import concurrent.futures, contextlib, glob, io, os, random, re, sys, tempfile
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import draft, match, order, rename

EXE, VC, ROOT = os.environ.get("SAORIN_EXE"), os.environ.get("MSVC410"), rename.ROOT
IDENT = r"\b%s\b"


class Func:
    def __init__(self, addr, name, head, body, path):
        self.addr, self.name, self.body, self.path = addr, name, body, path
        self.pads, self.notes, self.incs, self.syms, self.protos, self.globs = 0, [], [], [], {}, {}
        for l in head.split("\n"):
            code = re.sub(r"\s*//.*", "", l).strip()
            if l.startswith("// SYMBOL"):
                self.syms.append(l)
            elif l.startswith("//"):
                self.notes.append(l)
            elif l.startswith("#"):
                self.incs.append(l)
            elif re.match(r"extern int pad0", code):
                self.pads = code.count("pad")
            elif code.startswith("extern"):
                kind, rest = re.match(r"extern ((?:unsigned|signed)(?: (?:char|short|int))?\b|\w+)\s*(.*);$", code).groups()
                for d in rest.split(","):
                    n = re.search(r"\w+", d)[0]
                    self.globs[n] = [kind, "*" in d, (re.search(r"\[.*", d) or [""])[0]]
            elif code:
                m = re.search(r"(\w+)\(", code)
                if m:
                    self.protos[m[1]] = code
                else:
                    self.notes.append(l)
        words = set(re.findall(r"\w+", body))
        self.globs = {n: d for n, d in self.globs.items() if n in words}
        self.protos = {n: d for n, d in self.protos.items() if n in words}


def functions(path):
    t = open(path, encoding="utf-8").read()
    p = re.split(r"(?m)^(?=// FUNCTION 0x)", t)
    out = []
    for b in p[1:]:
        m = re.match(r"// FUNCTION 0x(\w+)\n[^\n(]*?(\w+)\(", b)
        e = re.search(r"(?m)^\}\n?", b).end()
        out.append(Func(int(m[1], 16), m[2], p[0], b[:e], path))
    return out


def unify(fs):
    """one declaration for each global; the functions that saw it otherwise are rewritten"""
    decl = {}
    for f in fs:
        for n, d in f.globs.items():
            c = decl.setdefault(n, list(d))
            if d[2] and not c[2]:
                c[1:] = d[1:]
            if d[0] != c[0] and not d[1] and not c[1]:
                c[0] = max(c[0], d[0], key=lambda k: (k not in ("int", "char", "unsigned"), k.startswith("unsigned"), k == "int"))
            if c[1] and not d[1]:
                c[:] = d
    for f in fs:
        for n, d in f.globs.items():
            c = decl[n]
            if c[2] and not d[2]:
                f.body = re.sub(r"&" + IDENT % n, n, f.body)
                f.body = re.sub(IDENT % n + r"(?!\[)", n + "[0]", f.body).replace("(int)%s[0] +" % n, "(int)%s +" % n) if not re.search(r"\(int\)%s\b" % n, f.body) else re.sub(r"(?<!\(int\))" + IDENT % n + r"(?!\[)", n + "[0]", f.body)
            if d[1] and not c[1]:
                f.body = re.sub(IDENT % n, "((%s *)%s)" % (d[0], n), f.body)
            elif d[0] == "unsigned" and c[0] == "int" and not c[2]:
                f.body = re.sub(IDENT % n, "((unsigned)%s)" % n, f.body)
    return decl


def text(sec, fs, decl, pads):
    out = []
    top, pads = pads[0], pads[1:]
    incs = []
    for f in fs:
        incs += [i for i in f.incs if i not in incs]
    out += incs + [""] if incs else []
    if top:
        out += [order.pads(top) + "; " + NOTE, ""]
    defined = {f.name: f for f in fs}
    syms = sorted({s for f in fs for s in f.syms if s.split()[3] not in KNOWN and s.split()[3] not in defined})
    out += syms + [""] if syms else []
    protos = {}
    for f in fs:
        for n, p in f.protos.items():
            if n not in protos or len(p) > len(protos[n]):
                protos[n] = p
    seen, early = set(), set()
    for f in fs:                                     # only what is called before its definition needs a line
        early |= {n for n in re.findall(r"\b(\w+)\b", f.body) if n in defined and n not in seen and n != f.name}
        seen.add(f.name)
    lines = []
    for n in sorted(protos, key=lambda n: (n in defined, n)):
        if n in defined:
            if n not in early:
                continue
            m = re.search(r"\n([^\n]*?\b%s\(.*?\))\s*\{" % n, defined[n].body, re.S)
            lines.append(re.sub(r"\s+", " ", m[1]) + ";")
        else:
            lines.append(protos[n])
    out += lines + [""] if lines else []
    for n, (kind, ptr, arr) in decl.items():
        out.append("extern %s %s%s%s;" % (kind, "*" if ptr else "", n, arr))
    if decl:
        out.append("")
    k0 = top
    for f, k in zip(fs, pads):
        if k:
            out.append("extern int " + ", ".join("pad%d" % i for i in range(k0, k0 + k)) + "; " + NOTE)
            k0 += k
        out += f.notes
        out.append(f.body)
    return re.sub(r"\n{3,}", "\n\n", "\n".join(out)).strip() + "\n"


NOTE = "    // moves the symbols that follow in the compiler's memory"
KNOWN = set()
SHORT = {}      # g_45aab0 -> its name now


def rename_all(n, d):
    return d.get(n, n)


def check(job):
    """names of the functions that match, and the compiler's or the comparison's words"""
    t, only = job
    with tempfile.TemporaryDirectory() as d:
        p = os.path.join(d, "m.c")
        open(p, "w", encoding="utf-8").write(t)
        o = io.StringIO()
        with contextlib.redirect_stdout(o):
            match.run([p], VC, match.Exe(EXE), None, None)
    o = o.getvalue()
    return set(re.findall(r"  OK +0x\w+ (\w+)", o)), o


def split_locals(body):
    i = body.index("{\n") + 2
    j = i + re.match(r"(    (int|unsigned|short|char)[^\n=]*;\n)*", body[i:]).end()
    return body[:i], body[i:j].splitlines(), body[j:]


def ranks(before, f, pads):
    """name -> place in the compiler's order at this point of the file, for the ints the function uses"""
    top, loc, rest = split_locals(f.body)
    names = [n for n, d in f.decl.items() if d[0] in ("int", "unsigned") and not d[1] and not d[2] and n in f.globs]
    names += re.findall(r"^\s*(?:int|unsigned) (\w+);", "\n".join(loc), re.M)
    names += re.findall(r"(?:int|unsigned) (a\d+)", top)
    body = "".join("%s=%d;" % (v, 1000 + i) for i, v in enumerate(names))
    body += "".join("if(%s==%s)%s=7;" % (a, b, names[0]) for i, a in enumerate(names) for b in names[:i])
    code = order.compiled(before + (order.pads(pads) + ";\n" if pads else "") + top + "\n".join(loc) + body + "}", f.name)
    where, first = {}, {}
    for l in code:
        m = re.match(r"mov \[(.*)\], (0x[0-9a-f]+)$", l)
        if m and int(m[2], 16) >= 1000:
            where[m[1]] = names[int(m[2], 16) - 1000]
        m = re.match(r"mov eax, \[(.*)\]$", l)
        if m:
            n = where.get(m[1])
            first[n] = first.get(n, 0) + 1
    return {v: -first.get(v, 0) for v in names}


def solve(job):
    """the function with its locals moved to where the exe has them, for one number of pads"""
    before, f, k, edges = job
    top, loc, rest = split_locals(f.body)
    try:
        rk = ranks(before, f, k)
    except Exception as e:
        return 99, k, str(e)
    names = [re.search(r"(\w+)(\[\d*\])*;", l)[1] for l in loc]
    free = [n for n, l in zip(names, loc) if re.match(r"\s*(int|unsigned) \w+;", l)]
    edges = [e for e in edges if e[0] in rk and e[1] in rk]
    at = {n: i for i, n in enumerate(names)}
    place = {at[n]: rk[n] for n in free}
    bucket = [(a, b) for i, a in enumerate(names) for b in names[i + 1 :] if len(a) == len(b) == 1 and (ord(a) ^ ord(b)) & 15 == 0]
    rnd = random.Random(k)

    def cost():
        r = lambda n: place[at[n]] if n in at else rk[n]
        return sum(r(a) >= r(b) for a, b in edges) + 3 * sum(at[a] > at[b] for a, b in bucket)
    c = cost()
    best = c, dict(at)
    for n in range(9000):
        if not best[0] or len(free) < 2:
            break
        a, b = rnd.sample(free, 2)
        at[a], at[b] = at[b], at[a]
        new = cost()
        if new <= c or rnd.random() < 2.7 ** ((c - new) * 3 * (1 + n / 2000)):
            c = new
            if c < best[0]:
                best = c, dict(at)
        else:
            at[a], at[b] = at[b], at[a]
    return best[0], k, top + "".join(loc[names.index(n)] + "\n" for n in sorted(names, key=best[1].get)) + rest


def order_globals(sec, fs, decl, x):
    """the globals moved so that every pair the exe compares or adds comes out right, by the measured order"""
    edges = set()
    for f in fs:
        d = draft.Draft(x, f.addr)
        d.run()
        edges |= {tuple(SHORT.get(e, e) for e in p) for p in d.order}
    edges = [e for e in edges if e[0] in decl and e[1] in decl]
    names = list(decl)
    used = sorted({n for e in edges for n in e if not decl[n][2]}, key=names.index)
    if len(used) < 2:
        return decl
    probe = Func(0, "zz", "", "int zz(void)\n{\n    int q;\n\n}\n", "")
    probe.decl, probe.globs = decl, {n: 1 for n in used}
    before = text(sec, fs, decl, [0] * (len(fs) + 1))
    rk = ranks(before[: before.index("// FUNCTION")] + "\n", probe, 0)
    at = {n: i for i, n in enumerate(names)}
    place = {at[n]: rk[n] for n in used}
    edges = [e for e in edges if e[0] in rk and e[1] in rk]
    rnd = random.Random(1)
    cost = lambda: sum(place[at[a]] >= place[at[b]] for a, b in edges)
    c = cost()
    best = c, dict(at)
    for n in range(20000):
        if not best[0]:
            break
        a, b = rnd.sample(used, 2)
        at[a], at[b] = at[b], at[a]
        new = cost()
        if new <= c or rnd.random() < 2.7 ** ((c - new) * 3 * (1 + n / 3000)):
            c = new
            if c < best[0]:
                best = c, dict(at)
        else:
            at[a], at[b] = at[b], at[a]
    return {n: decl[n] for n in sorted(names, key=best[1].get)}


def merge(sec, addrs, have, pool):
    fs = [have[a] for a in addrs if a in have]
    decl = unify(fs)
    keep = [f.body for f in fs]
    best = None
    first = []
    for _ in range(4):
        for f, b in zip(fs, keep):
            f.body = b
        # the globals of the functions that failed go first, in the order they had in the draft
        decl = dict([(n, decl[n]) for f in first for n in f.globs] + list(decl.items()))
        if first:
            decl = order_globals(sec, fs, decl, draft.Exe(EXE, VC))
        r = attempt(sec, fs, decl, pool)
        if best is None or len(r[1]) < len(best[1]):
            best = r
        new = [f for f in fs if f.name in r[1] and f not in first]
        if not r[1] or not new:
            break
        first = new + first
    return best


def attempt(sec, fs, decl, pool):
    for f in fs:
        f.decl = decl
    x = draft.Exe(EXE, VC)
    pads = [0] * (len(fs) + 1)       # the first stands above the prototypes
    left = []
    ok, o = check((text(sec, fs, decl, pads), None))
    if not ok and "diff" not in o:
        return fs, left, text(sec, fs, decl, pads), o
    if len(ok) < len(fs):
        tries = [[k] + pads[1:] for k in range(34)]
        ok, pads = max(((k, p) for p, (k, _) in zip(tries, pool.map(check, [(text(sec, fs, decl, p), None) for p in tries]))),
                       key=lambda z: len(z[0]))
    for i, f in enumerate(fs, 1):
        if f.name in ok:
            continue
        tries = [pads[:i] + [k] + pads[i + 1 :] for k in range(1, 20)]
        best = None
        tries += [pads[:i] + [k] + pads[i + 1 :] for k in range(20, 60, 3)]
        for part in (tries[:19], tries[19:]):
            for p, (k, o2) in zip(part, pool.map(check, [(text(sec, fs, decl, p), f.name) for p in part])):
                if f.name in k and (best is None or len(k) > len(best[1])):
                    best = p, k
            if best:
                break
        if best:
            pads, ok = best
            continue
        # pads alone are not enough: the locals have to move too
        d = draft.Draft(x, f.addr)
        d.run()
        edges = {tuple(rename_all(e, SHORT) for e in p) for p in d.order}
        whole = text(sec, fs, decl, pads)
        before = whole[: whole.index("// FUNCTION 0x%06X" % f.addr)]
        keep = f.body
        cand = sorted(pool.map(solve, [(before, f, k, edges) for k in range(40)]), key=lambda c: c[:2])[:16]
        jobs = []
        for c, k, b in cand:
            if c == 99:
                break
            f.body = b
            jobs.append((text(sec, fs, decl, pads[:i] + [k] + pads[i + 1 :]), k, b))
        f.body = keep
        for (t, k, b), (good, o2) in zip(jobs, pool.map(check, [(j[0], f.name) for j in jobs])):
            if f.name in good:
                f.body, pads, ok = b, pads[:i] + [k] + pads[i + 1 :], good
                break
        else:
            left.append(f.name)
    t = text(sec, fs, decl, pads)
    ok, o = check((t, None))
    return fs, [f.name for f in fs if f.name not in ok], t, o


if __name__ == "__main__":
    a = sys.argv[1:]
    out = os.path.join(ROOT, "match")
    if "--out" in a:
        out = a[a.index("--out") + 1]
        del a[a.index("--out") : a.index("--out") + 2]
    rm = "--rm" in a
    a = [x for x in a if x != "--rm"]
    if not a or not EXE or not VC:
        sys.exit(__doc__)
    names, files = rename.table()
    KNOWN |= set(names.values())
    SHORT.update({"g_%06x" % a: n for a, n in names.items()})
    have = {}
    for p in sorted(glob.glob(os.path.join(ROOT, "src/auto/*.c"))) + sorted(glob.glob(os.path.join(ROOT, "match/*.c"))):
        for f in functions(p):
            have[f.addr] = f
    with concurrent.futures.ProcessPoolExecutor() as pool:
        for sec, addrs in files:
            if sec not in a and a != ["all"]:
                continue
            addrs = [x for x in addrs if x in have]
            if not addrs:
                continue
            fs, bad, t, o = merge(sec, addrs, have, pool)
            print("%-14s %2d functions, %s" % (sec, len(fs), "all match" if not bad and "OK" in o else "differ: " + " ".join(bad) if "OK" in o else o[:600]), flush=True)
            open(os.path.join(out, sec + ".c"), "w", encoding="utf-8").write(t)
            if rm and not bad and "OK" in o:
                for f in fs:
                    if "src/auto" in f.path and os.path.exists(f.path):
                        os.remove(f.path)
