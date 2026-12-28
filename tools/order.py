#!/usr/bin/env python3
"""Put the declarations of a draft in the order that makes operands come out as in SAORIN.EXE.

  python3 tools/order.py draft.c ...        rewrites the files (one function each, as tools/draft.py makes them)

In a < b or a + b the compiler loads first whichever symbol sits lower (compare) or higher (add, and, or, *)
in its own memory, whatever the source says.  Symbols get their memory in the order of declaration, but the
memory starts over about every 17 symbols and has places out of line, so the order cannot be predicted.
This measures it - same declarations, a body that compares everything with everything - and then moves the int
variables around until every pair the exe shows is satisfied, trying 0-19 extra declarations in front.
Needs WIBO, MSVC410 and SAORIN_EXE in the environment.
"""
import collections, concurrent.futures, os, random, re, struct, subprocess, sys, tempfile
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import draft, match

EXE, VC = os.environ.get("SAORIN_EXE"), os.environ.get("MSVC410")
NOTE = ";     // moves the symbols that follow in the compiler's memory\n"


def split(t):
    """address, head, globals, first line of the function, locals, rest"""
    a = int(re.search(r"// FUNCTION 0x(\w+)", t)[1], 16)
    h, b = re.sub(r"extern int pad0[^\n]*\n", "", t).split("// FUNCTION", 1)
    g = [l for l in h.split("\n") if l.startswith("extern")]
    h = "\n".join(l for l in h.split("\n") if not l.startswith("extern"))
    i = b.index("{\n") + 2
    j = i + re.match(r"(    (int|unsigned|short|char)[^\n=]*;\n)*", b[i:]).end()
    return a, h, g, "// FUNCTION" + b[:i], b[i:j].splitlines(), b[j:]


def pads(k):
    return "extern int " + ", ".join("pad%d" % i for i in range(k)) if k else ""


def join(p, g, loc, k):
    return p[1].rstrip() + "\n" + (pads(k) + NOTE if k else "") + "\n".join(g) + "\n\n" + p[3] + "".join(l + "\n" for l in loc) + p[5]


def compiled(src, name=None):
    """Instructions of the only function (or the one called name), globals told apart by a made-up address."""
    with tempfile.TemporaryDirectory() as d:
        c, o = os.path.join(d, "t.c"), os.path.join(d, "t.obj")
        open(c, "w").write(src)
        r = subprocess.run([*match.WIBO, match.cl_path(VC), "/nologo", "/c", "/w", "/Od", "/Fo" + match.win(o), match.win(c)],
                           cwd=d, env=dict(os.environ, INCLUDE=match.win(match.inc_path(VC))), capture_output=True, text=True)
        if r.returncode:
            raise RuntimeError(r.stdout[:300])
        syms, secs = match.parse_obj(open(o, "rb").read())
        code, rel, _ = next(s for s in secs if b"\x55\x8b\xec" in s[0])
        if name:
            at0 = next(v for n, v, sec, _, _ in syms.values() if sec > 0 and re.fullmatch(r"_%s(@\d+)?" % name, n))
            code, rel = code[at0:], [(a - at0, s, k) for a, s, k in rel if a >= at0]
    code = bytearray(code)
    for at, sym, kind in rel:
        if kind == 6:
            struct.pack_into("<I", code, at, struct.unpack_from("<I", code, at)[0] + 0x5000000 + sym * 0x1000)
    md = draft.Cs(draft.CS_ARCH_X86, draft.CS_MODE_32)
    return [i.mnemonic + " " + i.op_str.replace("dword ptr ", "") for i in md.disasm(bytes(code), 0)]


def ranks(p, k):
    """name -> place in the compiler's order, for the int variables"""
    names = re.findall(r"^\s*(?:extern )?(?:int|unsigned) (\w+);", "\n".join(p[2] + p[4]), re.M)
    names += re.findall(r"(?:int|unsigned) (a\d+)", p[3])
    body = "".join("%s=%d;" % (v, 1000 + i) for i, v in enumerate(names))
    body += "".join("if(%s==%s)%s=7;" % (a, b, names[0]) for i, a in enumerate(names) for b in names[:i])
    head = "#include <windows.h>\n" if "#include <windows.h>" in p[1] else ""
    code = compiled(head + (pads(k) + ";\n" if k else "") + re.sub(r"#include <windows.h>", "", p[1]) + "\n" + "\n".join(p[2]) + "\n" + p[3] + "\n".join(p[4]) + body + "}")
    where, first = {}, collections.Counter()
    for l in code:
        m = re.match(r"mov \[(.*)\], (0x[0-9a-f]+)$", l)
        if m and int(m[2], 16) >= 1000:
            where[m[1]] = names[int(m[2], 16) - 1000]
        m = re.match(r"mov eax, \[(.*)\]$", l)
        if m:
            first[where.get(m[1])] += 1
    return {v: -first[v] for v in names}


def solve(job):
    path, k, edges = job
    p = split(open(path, encoding="utf-8").read())
    rnd, rk = random.Random(k), ranks(p, k)
    G, decl = len(p[2]), p[2] + p[4]
    names = [re.search(r"(\w+)(\[\d*\])?;", l)[1] for l in decl]
    free = [n for n, l in zip(names, decl) if re.match(r"\s*(extern )?(int|unsigned) \w+;", l)]
    at = {n: i for i, n in enumerate(names)}
    place = {at[n]: rk[n] for n in free}
    edges = [e for e in edges if e[0] in rk and e[1] in rk]
    bucket = [(a, b) for i, a in enumerate(names) for b in names[i + 1 :] if i >= G and len(a) == len(b) == 1 and (ord(a) ^ ord(b)) & 15 == 0]

    def cost():
        r = lambda n: place[at[n]] if n in at else rk[n]
        return sum(r(a) >= r(b) for a, b in edges) + 3 * sum(at[a] > at[b] for a, b in bucket)
    c = cost()
    best = c, dict(at)
    for n in range(9000):
        if not best[0] or len(free) < 2:
            break
        a, b = rnd.sample(free, 2)
        if (at[a] < G) != (at[b] < G):
            continue
        at[a], at[b] = at[b], at[a]
        new = cost()
        if new <= c or rnd.random() < 2.7 ** ((c - new) * 3 * (1 + n / 2000)):
            c = new
            if c < best[0]:
                best = c, dict(at)
        else:
            at[a], at[b] = at[b], at[a]
    order = [decl[names.index(n)] for n in sorted(names, key=best[1].get)]
    return best[0], k, join(p, order[:G], order[G:], k)


if __name__ == "__main__":
    if len(sys.argv) < 2 or not EXE or not VC:
        sys.exit(__doc__)
    x, ex = draft.Exe(EXE, VC), match.Exe(EXE)
    with concurrent.futures.ProcessPoolExecutor() as pool:
        for path in sys.argv[1:]:
            a = split(open(path, encoding="utf-8").read())[0]
            d = draft.Draft(x, a)
            d.run()
            r = sorted(pool.map(solve, [(path, k, set(d.order)) for k in range(20)]))
            best = None
            for c, k, t in r[:8]:
                ok, bad, _, msg = draft.check(ex, x, VC, a, t)
                if best is None or ok or len(bad) < best[0]:
                    best = 0 if ok else len(bad) or 1, t
                if ok:
                    break
            open(path, "w", encoding="utf-8").write(best[1])
            print("%06X %s" % (a, "matches" if not best[0] else "%d instructions differ %s" % (best[0], msg)), flush=True)
