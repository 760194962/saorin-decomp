#!/usr/bin/env python3
"""Link SAORIN.EXE again with the LINK.EXE of Visual C++ 4.1 and compare it with the original.

match/*.c, link/data.c and link/app.rc go in; the linker runs as the makers ran it (incremental, with debugging
information), so it lays the file out as theirs: a table of jumps before the code, room behind every source file.
Read from the original, because the sources cannot tell: which place the linker gave each string and each variable
that belongs to one file or to all; the order of the jumps and of the imports; the times and the name of the .pdb.

  py tools/build.py --vc <MSVC410> --exe <SAORIN.EXE> [--out FILE] [--keep DIR]
"""
import argparse, glob, os, re, struct, subprocess, sys, tempfile
from concurrent.futures import ThreadPoolExecutor

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from match import DEFAULT_FLAGS, ROOT, WIBO, Exe, cl_path, demangle, inc_path, parse_obj, sub, win

CRT = 0x42A820                              # behind the game's code: what comes from the libraries
DATA, DATA_END = 0x439A30, 0x453C58         # the game's data; behind it the C library's
BSS = 0x454A70                              # variables without a value that belong to one file
COMMON, COMMON_END = 0x4596F4, 0x45D200     # those that all files share
SHARED = 0x3158                             # so much of them is the game's; the linker puts the C library's in between
LIBS = "kernel32 user32 gdi32 winspool comdlg32 advapi32 shell32 ole32 oleaut32 uuid odbc32 odbccp32 winmm".split()


def tool(vc, name, args, cwd):
    env = dict(os.environ, INCLUDE=win(inc_path(vc)), LIB=win(sub(vc, "lib")),
               PATH=sub(vc, "bin") + os.pathsep + os.environ["PATH"])
    r = subprocess.run([*WIBO, sub(vc, "bin", name), *args], cwd=cwd, env=env, capture_output=True, text=True, errors="replace")
    if r.returncode:
        sys.exit("%s: %s" % (name, (r.stdout + r.stderr)[-4000:]))
    return r.stdout


def coff(secs, syms, rels=()):
    """an object file; secs: (name, bytes or size, flags), syms: (name, value, section, type),
    rels: (place in the first section, symbol)"""
    head = body = names = table = b""
    at = 20 + 40 * len(secs)
    for name, d, flags in secs:
        raw = d if isinstance(d, bytes) else b""
        mine = rels if not head else ()
        head += struct.pack("<8s6I2HI", name, 0, 0, len(raw) if raw else d, at + len(body) if raw else 0,
                            at + len(body) + len(raw) if mine else 0, 0, len(mine), 0, flags)
        body += raw + b"".join(struct.pack("<IIH", o, i, 6) for o, i in mine)
    for name, val, sec, typ in syms:
        b = name.encode()
        table += b.ljust(8, b"\0") if len(b) <= 8 else struct.pack("<II", 0, 4 + len(names))
        names += b + b"\0" if len(b) > 8 else b""
        table += struct.pack("<IhHBB", val, sec, typ, 2, 0)
    return (struct.pack("<HHIIIHH", 0x14C, len(secs), 0, at + len(body), len(syms), 0, 0) + head + body + table +
            struct.pack("<I", 4 + len(names)) + names)


def offset(exe, va):
    return next(ro + va - exe.base - rva for _, rva, rs, ro in exe.secs if 0 <= va - exe.base - rva < rs)


def relocs(exe):
    """every place in the file that holds an address"""
    at, size = struct.unpack_from("<II", exe.b, struct.unpack_from("<I", exe.b, 60)[0] + 160)
    k, out = offset(exe, exe.base + at), []
    end = k + size
    while k < end:
        page, n = struct.unpack_from("<II", exe.b, k)
        if not n:
            break
        out += [exe.base + page + (e & 0xFFF) for e in struct.unpack_from("<%dH" % ((n - 8) // 2), exe.b, k + 8) if e >> 12 == 3]
        k += n
    return out


def sources():
    """{file: [(address, name)]}"""
    out = {}
    for p in sorted(glob.glob(os.path.join(ROOT, "match", "*.c"))):
        out[p] = [(int(a, 16), n) for a, n in
                  re.findall(r"// FUNCTION (0x[0-9A-F]+)[^\n]*\n[^\n(]*?(\w+)\(", open(p, encoding="utf-8").read())]
    return out


def imports(exe):
    """{dll: [(address of the number and the name, the name, its slot in the first table, in the second)]}"""
    at, out = exe.base + struct.unpack_from("<I", exe.b, struct.unpack_from("<I", exe.b, 60)[0] + 128)[0], {}
    word = lambda va: struct.unpack("<I", exe.rd(va, 4))[0]
    while word(at + 12):
        l, k = out.setdefault(exe.rd(exe.base + word(at + 12), 32).split(b"\0")[0].decode(), []), 0
        while word(exe.base + word(at) + k):
            v = word(exe.base + word(at) + k)
            l.append((v, exe.rd(exe.base + v + 2, 64).split(b"\0")[0].decode(), exe.base + word(at) + k, exe.base + word(at + 16) + k))
            k += 4
        at += 20
    return out


def images(td):
    """images.txt as icon.ico and cursor.cur: a digit is one of the 16 colours of Windows, a dot lets through.
    A line of the mask is filled up to 4 bytes; what the makers' program left in those stands behind the points."""
    colours = [(0, 0, 0), (128, 0, 0), (0, 128, 0), (128, 128, 0), (0, 0, 128), (128, 0, 128), (0, 128, 128), (192, 192, 192),
               (128, 128, 128), (255, 0, 0), (0, 255, 0), (255, 255, 0), (0, 0, 255), (255, 0, 255), (0, 255, 255), (255, 255, 255)]
    files = {}
    for m in re.finditer(r"^(icon|cursor)(?: hot (\d+) (\d+))?\n((?:[0-9a-f.]+(?: [0-9a-f]+)?(?:\n|$))+)",
                         open(os.path.join(ROOT, "link", "images.txt")).read(), re.M):
        rows, mono = [(l + " ").split(" ")[:2] for l in m[4].split("\n") if l][::-1], m[1] == "cursor"   # the lowest line comes first
        n, bits = len(rows), 1 if mono else 4
        base = 2 if mono else 16
        d = b"".join(int(r.replace(".", "0"), base).to_bytes(n * bits // 8, "big") for r, _ in rows)
        mask = b"".join(int("".join("01"[c == "."] for c in r), 2).to_bytes(n // 8, "big") + bytes.fromhex(x).ljust(4 - n // 8, b"\0") for r, x in rows)
        pal = [(0, 0, 0), (255, 255, 255)] if mono else colours
        image = (struct.pack("<IiiHHIIiiII", 40, n, 2 * n, 1, bits, 0, len(d), 0, 0, 0, 0) +
                 b"".join(bytes((b, g, r, 0)) for r, g, b in pal) + d + mask)
        files.setdefault(m[1], []).append((n, int(m[2] or 1), int(m[3] or bits), image))
    for name, l in files.items():
        head, body = struct.pack("<HHH", 0, 2 if name == "cursor" else 1, len(l)), b""
        for n, x, y, image in l:
            head += struct.pack("<BBBBHHII", n, n, 2 if name == "cursor" else 16, 0, x, y, len(image), 6 + 16 * len(l) + len(body))
            body += image
        open(os.path.join(td, name + (".cur" if name == "cursor" else ".ico")), "wb").write(head + body)


def rearrange(b, new, exe):
    """The linker sorts the slots of the imports by a rule that leaves the order open where two are equal, and the
    user32.lib and gdi32.lib of the original counted more functions than ours. So the slots change places here, and
    the code with them, and the numbers are the original's. False if the functions themselves are not the same."""
    want, have, moved = imports(exe), imports(new), {}
    if {d: sorted(x[1] for x in l) for d, l in want.items()} != {d: sorted(x[1] for x in l) for d, l in have.items()}:
        return False
    for d in want:
        where = {n: (v, slot) for v, n, _, slot in have[d]}
        for (wv, n, _, _), (_, _, one, two) in zip(want[d], have[d]):
            v, slot = where[n]
            moved[slot] = two
            struct.pack_into("<2s", b, offset(new, new.base + v), exe.rd(exe.base + wv, 2))
            struct.pack_into("<I", b, offset(new, one), v)
            struct.pack_into("<I", b, offset(new, two), v)
    for va in relocs(new):
        o = offset(new, va)
        v = struct.unpack_from("<I", b, o)[0]
        struct.pack_into("<I", b, o, moved.get(v, v))
    return True


PDB, AGE = "A:\\NAMA\\saorin\\saorin.pdb", 5       # the makers' file of debugging information, and how often it was written


def times(b, new, exe):
    """The time of the build in the header, and that of the first link in the debugging information and the
    resources. The name of the .pdb file goes in as the makers had it; the file ends behind it."""
    p, q = struct.unpack_from("<I", b, 60)[0], struct.unpack_from("<I", exe.b, 60)[0]
    b[p + 8:p + 12] = exe.b[q + 8:q + 12]
    top, old = (offset(e, e.base + struct.unpack_from("<I", e.b, x + 136)[0]) for e, x in ((new, p), (exe, q)))
    dirs = [0]
    for at in dirs:
        b[top + at + 4:top + at + 8] = exe.b[old + at + 4:old + at + 8]
        for i in range(sum(struct.unpack_from("<HH", b, top + at + 12))):
            v = struct.unpack_from("<I", b, top + at + 20 + 8 * i)[0]
            if v >> 31:
                dirs.append(v & 0x7FFFFFFF)
    (at, size), (was, _) = (struct.unpack_from("<II", e.b, x + 168) for e, x in ((new, p), (exe, q)))
    stamp = exe.rd(exe.base + was + 4, 4)
    for k in range(0, size, 28):
        o = offset(new, new.base + at + k)
        b[o + 4:o + 8] = stamp
        kind, n, _, ptr = struct.unpack_from("<4I", b, o + 12)
        if kind == 2:
            d = b"NB10" + bytes(4) + stamp + struct.pack("<I", AGE) + PDB.encode() + b"\0"
            struct.pack_into("<I", b, o + 16, len(d))
            del b[ptr:]
            b += d
            b += bytes(-len(b) % 512)


def plain(text):
    """data.c for the compiler: what is not ASCII in a string becomes \\x.., so that it reads the same on any Windows"""
    out, k, inside = [], 0, False
    while k < len(text):
        c = text[k]
        if inside and c == "\\":
            out.append(text[k:k + 2])
            k += 2
            continue
        if c == '"':
            inside = not inside
        if ord(c) < 128:
            out.append(c)
        elif inside:
            out.append("".join("\\x%02x" % x for x in c.encode("cp932")))
            if k + 1 < len(text) and text[k + 1] in "0123456789abcdefABCDEF":
                out.append('" "')
        else:
            out.append("?")
        k += 1
    return "".join(out)


def contents(exe, text, raw, texts, thunk):
    """The game's data, as data.c and the strings of the functions give it: the bytes, the addresses in them
    {place: target}, the pieces [(start, end)] with and without a value, and notes."""
    at = {n: int(a, 16) for a, n in re.findall(r"// GLOBAL (0x[0-9A-F]+)\n[^=;\n]*?(\w+)(?:\[\d*\])*(?: =|;)", text)}
    marks = sorted(int(a, 16) for a in re.findall(r"// PIECE (0x[0-9A-F]+)", text))
    out, used, notes = bytearray(DATA_END - DATA), bytearray(DATA_END - DATA), []

    def put(va, d, what):
        o = va - DATA
        if not 0 <= o <= len(out) - len(d):
            notes.append("%s at %#x is outside the data" % (what, va))
        elif any(u and x != y for u, x, y in zip(used[o:], out[o:], d)):
            notes.append("%s at %#x runs into another" % (what, va))
        else:
            out[o:o + len(d)], used[o:o + len(d)] = d, b"\1" * len(d)
    syms, secs = parse_obj(raw)
    pointers, ends, texts = {}, {}, dict(texts)
    for sn, val, sec, _, _ in syms.values():
        va = at.get(sn[1:])
        if va is None:
            continue
        if sec == 0:
            ends[va] = va + val                             # no value: its size stands there
            continue
        body, rels, _ = secs[sec - 1]
        d = bytearray(body[val:min([s[1] for s in syms.values() if s[2] == sec and s[1] > val] + [len(body)])])
        for rva, si, _ in rels:
            if not val <= rva < val + len(d):
                continue
            tn, tval, tsec = syms[si][:3]
            add = struct.unpack_from("<i", d, rva - val)[0]
            if tn[1:] in at:
                to = at[tn[1:]] + add
            elif tn in thunk:
                to = thunk[tn]
            else:                                           # a string: it must stand where the original's pointer goes
                body2 = secs[tsec - 1][0][tval:] if tsec > 0 else b""
                string = body2[:body2.index(b"\0") + 1] if b"\0" in body2 else None
                to = struct.unpack("<i", exe.rd(va + rva - val, 4))[0] - add
                if string is None or not DATA <= to < DATA_END:
                    notes.append("%s: %s is not known" % (sn, tn))
                    continue
                texts[to] = string
            struct.pack_into("<i", d, rva - val, to)
            pointers[va + rva - val] = to
        ends[va] = va + len(d.rstrip(b"\0"))
        put(va, d.rstrip(b"\0"), sn)
    for va, d in texts.items():
        put(va, d, "a string")
    pieces = []
    for lo, hi in zip(marks, marks[1:] + [COMMON]):
        if lo < DATA_END:                                   # as long as it must be for the next to stand where it does
            hi = min(hi, DATA_END)
            least = len(out[lo - DATA:hi - DATA].rstrip(b"\0"))
            size = next((n for n in range(least, hi - lo + 1) if (lo + n + n // 5 + 3) & ~3 == hi), None)
            if size is None:
                notes.append("the piece at %#x cannot end so that the next begins at %#x" % (lo, hi))
                size = least
            pieces.append((lo, lo + size))
        else:
            end = max(e for va, e in ends.items() if lo <= va < hi)
            if hi < COMMON and (end + (end - lo) // 5 + 3) & ~3 != hi:
                notes.append("the piece at %#x has %#x bytes, and the next begins at %#x" % (lo, end - lo, hi))
            pieces.append((lo, end))
    return out, pointers, pieces, notes


def rework(exe, raw, funcs, place, texts, shared):
    """The names in one object as the link needs them. Where a variable or a string stands is read off the
    original's code: the functions are byte for byte the same, so the same place in both means the same thing.
    Returns the object, where its code begins, the places of its calls, and notes."""
    b, (syms, secs), notes = bytearray(raw), parse_obj(raw), []
    symoff, nsym = struct.unpack_from("<II", raw, 8)
    code = {s[2] for s in syms.values() if s[3] == 0x20 and s[2] > 0}
    at = {demangle(s[0])[1]: (s[2], s[1]) for s in syms.values() if s[3] == 0x20 and s[2] > 0}
    where, calls = {}, []
    start = {va - at[name][1] for va, name in funcs}
    if len(code) != 1 or len(start) != 1:
        notes.append("its functions are not in one piece")
    start = min(start)
    for k in code:
        calls += [start + rva for rva, _, typ in secs[k - 1][1] if typ == 0x14]
    for va, name in funcs:
        sec, off = at[name]
        body, rels, _ = secs[sec - 1]
        end = min([o for s, o in at.values() if s == sec and o > off] + [len(body)])
        for rva, si, typ in rels:
            sn, val, ssec, styp, _ = syms[si]
            if off <= rva < end and ssec not in code and styp != 0x20 and demangle(sn)[0] != "imp":
                if typ != 6:
                    notes.append("%s: a relative address of %s" % (name, sn))
                    continue
                where.setdefault(si, set()).add(struct.unpack("<i", exe.rd(va + rva - off, 4))[0] - struct.unpack_from("<i", body, rva)[0])
    table = b[symoff:symoff + 18 * nsym]
    rest = b[symoff + 18 * nsym:]
    del b[symoff:]
    for si, to in sorted(where.items()):
        sn, val, sec, typ, _ = syms[si]
        if len(to) > 1:
            notes.append("%s stands at %s" % (sn, " ".join("%#x" % v for v in to)))
            continue
        va, = to
        if not (DATA <= va < DATA_END or BSS <= va < COMMON_END):
            notes.append("%s at %#x is none of the game's" % (sn, va))
            continue
        place.add(va)
        new = b"_d%X" % va
        if va >= COMMON:                                    # one name for all of them, and the distance from it
            new = b"_shared\0"
            for k in code:
                body, rels, _ = secs[k - 1]
                for rva in (r[0] for r in rels if r[1] == si):
                    shared[start + rva] = va + struct.unpack_from("<i", body, rva)[0]
        elif sec > 0:
            d = secs[sec - 1][0][val:]
            texts[va] = d[:min([s[1] - val for s in syms.values() if s[2] == sec and s[1] > val] + [len(d)])]
        table[18 * si:18 * si + 8] = new
        table[18 * si + 8:18 * si + 18] = struct.pack("<IhHBB", 0, 0, 0, 2, table[18 * si + 17])
    for k in range(len(secs)):                              # its data goes; the linker is to leave the section out
        o = 20 + 40 * k
        if k + 1 not in code and raw[o:o + 5] in (b".data", b".bss\0", b".rdat"):
            struct.pack_into("<III", b, o + 16, 0, 0, 0)
            struct.pack_into("<HHI", b, o + 32, 0, 0, struct.unpack_from("<I", raw, o + 36)[0] & ~0x1000 | 0x800)
    struct.pack_into("<I", b, 8, len(b))
    return bytes(b + table + rest), start, calls, notes


def rethunk(b, new, exe, calls):
    """The table of jumps that an incremental link puts before the code stands in the order of a table of the
    linker that goes by the names, and the makers' names are not known. So the jumps change places here, and
    everything that goes through them. False if the functions are not where the original has them."""
    if set(new.thunks) != set(exe.thunks):
        return False
    moved = {new.thunks[f]: t for f, t in exe.thunks.items()}
    for f, t in exe.thunks.items():
        struct.pack_into("<Bi", b, offset(new, t), 0xE9, f - t - 5)
    for va in relocs(new):
        o = offset(new, va)
        v = struct.unpack_from("<I", b, o)[0]
        struct.pack_into("<I", b, o, moved.get(v, v))
    lo, hi = min(moved), max(moved)
    k, end = offset(new, CRT), offset(new, new.base + new.secs[0][1] + new.secs[0][0])
    while k < end - 4:                                      # the C library calls WinMain
        if b[k] in (0xE8, 0xE9) and lo <= new.va(k) + 5 + struct.unpack_from("<i", b, k + 1)[0] <= hi:
            calls = calls + [new.va(k) + 1]
            k += 4
        k += 1
    for va in calls:
        o = offset(new, va)
        to = va + 4 + struct.unpack_from("<i", b, o)[0]
        if to in moved:
            struct.pack_into("<i", b, o, moved[to] - va - 4)
    return True


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("--vc", default=os.environ.get("MSVC410"), required="MSVC410" not in os.environ)
    ap.add_argument("--exe", default=os.environ.get("SAORIN_EXE"), required="SAORIN_EXE" not in os.environ)
    ap.add_argument("--out")
    ap.add_argument("--keep")
    a = ap.parse_args()
    exe, vc = Exe(a.exe), os.path.abspath(a.vc)
    temp = None if a.keep else tempfile.TemporaryDirectory()
    td = os.path.abspath(a.keep) if a.keep else temp.name
    os.makedirs(td, exist_ok=True)
    files = sources()
    order = sorted(files, key=lambda p: min(files[p]))

    def cc(p):
        flags = re.search(r"^// FLAGS (.+)$", open(p, encoding="utf-8").read(), re.M)
        o = os.path.join(td, os.path.basename(p)[:-2] + ".obj")
        tool(vc, "cl.exe", ["/nologo", "/c", "/w", *(flags[1] if flags else DEFAULT_FLAGS).split(), "/Fo" + win(o), win(p)], td)
        return open(o, "rb").read()
    with ThreadPoolExecutor(8) as ex:
        objs = dict(zip(order, ex.map(cc, order)))
    place, texts, link, calls, real, shared = set(), {}, [], [], {}, {}
    for p in order:
        real.update({va: s[0] for s in parse_obj(objs[p])[0].values() if s[3] == 0x20 and s[2] > 0
                     for va, n in files[p] if demangle(s[0])[1] == n})
        raw, start, c, notes = rework(exe, objs[p], files[p], place, texts, shared)
        name = os.path.basename(p)[:-2] + ".obj"
        open(os.path.join(td, name), "wb").write(raw)
        link.append(name)
        calls += c
        for n in notes:
            print(name, n)
    back = {t: f for f, t in exe.thunks.items()}
    text = plain(open(os.path.join(ROOT, "link", "data.c"), encoding="utf-8").read())
    open(os.path.join(td, "data.c"), "w").write(text)
    tool(vc, "cl.exe", ["/nologo", "/c", "/w", "/Fodata.obj", "data.c"], td)
    image, sites, chunks, notes = contents(exe, text, open(os.path.join(td, "data.obj"), "rb").read(), texts,
                                           {n: exe.thunks[va] for va, n in real.items() if va in exe.thunks})
    for n in notes:
        print("data.c:", n)
    place |= {to for to in sites.values() if DATA <= to < COMMON}
    pieces = []
    for k, (lo, hi) in enumerate(chunks):
        bss = lo >= BSS
        if not bss:
            d, size = image[lo - DATA:hi - DATA], hi - lo
        syms, rels, index = [("_shared", 0, 0, 0)], [], {}
        for va, to in sorted(sites.items()):
            if not bss and lo <= va < lo + size:
                if to in back:
                    name, add = real[back[to]], 0
                elif to >= COMMON:
                    name, add = "_shared", 0
                    shared[va] = to
                elif to in place:
                    name, add = "_d%X" % to, 0
                else:
                    print("the address at %#x goes to %#x" % (va, to))
                    continue
                if name not in index:
                    index[name] = len(syms)
                    syms.append((name, 0, 0, 0x20 if to in back else 0))
                struct.pack_into("<I", d, va - lo, add)
                rels.append((va - lo, index[name]))
        for va in sorted(place):
            if lo <= va < hi:
                if "_d%X" % va in index:
                    syms[index["_d%X" % va]] = ("_d%X" % va, va - lo, 1, 0)
                else:
                    syms.append(("_d%X" % va, va - lo, 1, 0))
        name = "d%02d_.obj" % k
        open(os.path.join(td, name), "wb").write(coff(
            [(b".bss", hi - lo, 0xC0300080)] if bss else [(b".data", bytes(d), 0xC0300040)], syms, rels))
        pieces.append(name)
    open(os.path.join(td, "shared_.obj"), "wb").write(coff([(b".bss", 0, 0xC0300080)], [("_shared", SHARED, 0, 0)]))
    pieces.append("shared_.obj")
    images(td)
    open(os.path.join(td, "app.rc"), "wb").write(open(os.path.join(ROOT, "link", "app.rc"), encoding="utf-8").read().encode("cp932"))
    tool(vc, "rc.exe", ["/c932", "/foapp.res", "app.rc"], td)
    out = os.path.join(td, "saorin.exe")
    for n in ("saorin.exe", "saorin.ilk", "saorin.pdb"):
        if os.path.exists(os.path.join(td, n)):
            os.remove(os.path.join(td, n))
    open(os.path.join(td, "link.rsp"), "w").write("\n".join(
        ["/nologo", "/subsystem:windows", "/incremental:yes", "/debug", "/pdb:saorin.pdb", "/machine:I386", "/nodefaultlib:libc",
         "/out:saorin.exe", *pieces, *link, "app.res", *(l + ".lib" for l in LIBS), "libcd.lib"]))
    print(tool(vc, "link.exe", ["@link.rsp"], td)[-3000:])
    b, o = bytearray(open(out, "rb").read()), exe.b
    if not rethunk(b, Exe(out), exe, calls):
        print("the functions are not where the original has them")
    new = Exe(out)
    for va, to in shared.items():
        struct.pack_into("<I", b, offset(new, va), to)
    lo, hi = min(struct.unpack("<I", new.rd(va, 4))[0] for va in shared), new.base + new.secs[2][1] + new.secs[2][0]
    lib = 0
    for va in relocs(new):                                  # the C library's own
        if va not in shared and lo <= struct.unpack("<I", new.rd(va, 4))[0] < hi:
            b[offset(new, va):offset(new, va) + 4] = exe.rd(va, 4)
            lib += 1
    print("%d addresses of shared variables of the C library are the original's" % lib)
    if not rearrange(b, new, exe):
        print("the imports are not those of the original")
    times(b, new, exe)
    open(out, "wb").write(b)
    if a.out:
        open(a.out, "wb").write(b)
    new, q = Exe(out), struct.unpack_from("<I", o, 60)[0]
    for k, x in enumerate(exe.secs):
        y = new.secs[k] if k < len(new.secs) else (0, 0, 0, 0)
        d, e = o[x[3]:x[3] + x[2]], b[y[3]:y[3] + y[2]]
        diff = [i for i in range(max(len(d), len(e))) if d[i:i + 1] != e[i:i + 1]]
        print("%-7s original %s ours %s: %d bytes differ%s" % (
            o[q + 24 + 224 + 40 * k:][:8].rstrip(b"\0").decode(), [hex(v) for v in x], [hex(v) for v in y], len(diff),
            ", the first at %#x" % (exe.base + x[1] + diff[0]) if diff else ""))
    print("header: %d bytes differ" % sum(u != v for u, v in zip(o[:0x400], b[:0x400])))
    same = bytes(b) == o
    print("identical" if same else "%d of %d bytes differ" % (sum(u != v for u, v in zip(o, b)) + abs(len(o) - len(b)), len(o)))
    return not same


if __name__ == "__main__":
    sys.exit(main())
