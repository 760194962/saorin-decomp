#!/usr/bin/env python3
"""Link LVNSX.EXE again with the LINK.EXE of Visual C++ 4.1 and compare it with the original.

  py lvnsx/tools/build.py --vc <MSVC410> --exe <LVNSX.EXE> [--out FILE] [--keep DIR]

The code comes from match/, the data from data.c and the strings in match/, the resources from app.rc and images.txt,
the C library and the import table from the libraries of the compiler. Three things are read from the original while
it runs and are not kept here: where each string and each variable stands (functions and tables: the FUNCTION and
GLOBAL lines), the time of the build, and the order and the numbers of the imports. So the file is for comparing only."""
import argparse, glob, os, re, struct, subprocess, sys, tempfile
from concurrent.futures import ThreadPoolExecutor

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from match import DEFAULT_FLAGS, ROOT, WIBO, Exe, demangle, inc_path, load_symbols, parse_obj, sub, win

TEXT, TEXT_END = 0x401000, 0x410C80         # the game's own code
DATA, DATA_END = 0x414020, 0x415F14         # its data; behind that comes the C library's
BSS, BSS_END = 0x416518, 0x416578           # variables without a value that belong to one file
COMMON, COMMON_END = 0x416680, 0x41C920     # those that all files share
GONE = 22                                   # addresses in functions that the linker dropped, see main()
LIBS = "kernel32 user32 gdi32 winspool comdlg32 advapi32 shell32 ole32 oleaut32 uuid odbc32 odbccp32 winmm".split()


def tool(vc, name, args, cwd):
    env = dict(os.environ, INCLUDE=win(inc_path(vc)), LIB=win(sub(vc, "lib")),
               PATH=sub(vc, "bin") + os.pathsep + os.environ["PATH"])
    r = subprocess.run([*WIBO, sub(vc, "bin", name), *args], cwd=cwd, env=env, capture_output=True, text=True, errors="replace")
    if r.returncode:
        sys.exit("%s: %s" % (name, (r.stdout + r.stderr)[-4000:]))
    return r.stdout


def coff(secs, syms, rels=()):
    """an object file; secs: (name, bytes or size, flags), syms: (name, value, section), rels: (place in the first section, symbol)"""
    head = body = names = table = b""
    at = 20 + 40 * len(secs)
    for name, d, flags in secs:
        raw = d if isinstance(d, bytes) else b""
        mine = rels if not head else ()
        head += struct.pack("<8s6I2HI", name, 0, 0, len(raw) if raw else d, at + len(body) if raw else 0,
                            at + len(body) + len(raw) if mine else 0, 0, len(mine), 0, flags)
        body += raw + b"".join(struct.pack("<IIH", o, i, 6) for o, i in mine)
    for name, val, sec in syms:
        b = name.encode()
        table += b.ljust(8, b"\0") if len(b) <= 8 else struct.pack("<II", 0, 4 + len(names))
        names += b + b"\0" if len(b) > 8 else b""
        table += struct.pack("<IhHBB", val, sec, 0, 2, 0)
    return (struct.pack("<HHIIIHH", 0x14C, len(secs), 0, at + len(body), len(syms), 0, 0) + head + body + table +
            struct.pack("<I", 4 + len(names)) + names)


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


def sources():
    """{file: [(address, name)]}"""
    out = {}
    for p in sorted(glob.glob(os.path.join(ROOT, "match", "*.c"))):
        out[p] = [(int(a, 16), n) for a, n in
                  re.findall(r"// FUNCTION (0x[0-9A-F]+)[^\n]*\n[^\n(]*?(\w+)\(", open(p, encoding="utf-8").read())]
    return out


def contents(exe, raw, texts):
    """The game's data, as data.c and the strings of the functions give it, the pointers
    in it (place, target), the sizes of the variables, and notes."""
    t = open(os.path.join(ROOT, "data.c"), encoding="utf-8").read()
    at = {n: int(a, 16) for a, n in re.findall(r"// GLOBAL (0x[0-9A-F]+)\n[^=;\n]*?(\w+)\)?(?:\([^)]*\))?(?:\[\w*\])*(?: =|;)", t)}
    at.update(g_state=0x4193C0)
    out, used, notes = bytearray(DATA_END - DATA), bytearray(DATA_END - DATA), []

    def put(va, d, what):
        o = va - DATA
        if any(u and x != y for u, x, y in zip(used[o:], out[o:], d)):
            notes.append("%s at %#x runs into another" % (what, va))
        out[o:o + len(d)], used[o:o + len(d)] = d, b"\1" * len(d)
    syms, secs = parse_obj(raw)
    pointers, sizes, texts = [], {}, dict(texts)
    for sn, val, sec, _, _ in syms.values():
        va = at.get(sn[1:])
        if va is None:
            continue
        if sec == 0:
            sizes[va] = val                                 # a common variable: its size stands there
            continue
        body, rels, _ = secs[sec - 1]
        d = bytearray(body[val:min([s[1] for s in syms.values() if s[2] == sec and s[1] > val] + [len(body)])])
        for rva, si, _ in rels:
            if not val <= rva < val + len(d):
                continue
            tn, tval, tsec = syms[si][:3]
            add = struct.unpack_from("<i", d, rva - val)[0]
            to = at.get(tn[1:])
            if to is None:                                  # a string: it must stand where the original's pointer goes
                text = secs[tsec - 1][0][tval:]
                text = text[:text.index(b"\0") + 1]
                to = struct.unpack("<i", exe.rd(va + rva - val, 4))[0] - add
                if not DATA <= to < DATA_END:
                    notes.append("%s: the string %r is elsewhere" % (sn, text))
                    continue
                texts[to] = text
            struct.pack_into("<i", d, rva - val, to + add)
            pointers.append((va + rva - val, to + add))
        put(va, d.rstrip(b"\0"), sn)
    for va, d in texts.items():
        put(va, d, "a string")
    return out, pointers, sizes, notes


def images(td):
    """images.txt as icon.ico and cursor.cur: a digit is one of the 16 colours of Windows, a dot lets through.
    A line of the mask is filled up to 4 bytes; what the makers' program left in those stands behind the points."""
    colours = [(0, 0, 0), (128, 0, 0), (0, 128, 0), (128, 128, 0), (0, 0, 128), (128, 0, 128), (0, 128, 128), (192, 192, 192),
               (128, 128, 128), (255, 0, 0), (0, 255, 0), (255, 255, 0), (0, 0, 255), (255, 0, 255), (0, 255, 255), (255, 255, 255)]
    files = {}
    for m in re.finditer(r"^(icon|cursor)(?: hot (\d+) (\d+))?\n((?:[0-9a-f.]+(?: [0-9a-f]+)?(?:\n|$))+)",
                         open(os.path.join(ROOT, "images.txt")).read(), re.M):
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


def offset(exe, va):
    return next(ro + va - exe.base - rva for _, rva, rs, ro in exe.secs if 0 <= va - exe.base - rva < rs)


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
    at, size = struct.unpack_from("<II", b, struct.unpack_from("<I", b, 60)[0] + 160)      # .reloc: every address in the file
    k = offset(new, new.base + at)
    end = k + size
    while k < end:
        page, n = struct.unpack_from("<II", b, k)
        for i in range(8, n, 2):
            e = struct.unpack_from("<H", b, k + i)[0]
            if e >> 12 == 3:
                o = offset(new, new.base + page + (e & 0xFFF))
                v = struct.unpack_from("<I", b, o)[0]
                struct.pack_into("<I", b, o, moved.get(v, v))
        k += n
    return True


def times(b, new, exe):
    """the time of the build, in the header and in every directory of the resources"""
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


def rework(exe, raw, funcs, place, texts):
    """The names in one object as the link needs them. Where a variable or a string stands is read off the
    original's code: the functions are byte for byte the same, so the same place in both means the same thing."""
    b, (syms, secs), notes = bytearray(raw), parse_obj(raw), []
    symoff, nsym = struct.unpack_from("<II", raw, 8)
    code = {s[2] for s in syms.values() if s[3] == 0x20 and s[2] > 0}
    at = {demangle(s[0])[1]: (s[2], s[1]) for s in syms.values() if s[3] == 0x20 and s[2] > 0}
    where = {}
    for va, name in funcs:
        sec, off = at[name]
        body, rels, _ = secs[sec - 1]
        end = min([o for s, o in at.values() if s == sec and o > off] + [len(body)])
        for rva, si, typ in rels:
            if off <= rva < end and syms[si][2] != sec:
                v = struct.unpack("<i", exe.rd(va + rva - off, 4))[0] - struct.unpack_from("<i", body, rva)[0]
                where.setdefault(si, set()).add(v + (va + rva - off + 4 if typ == 0x14 else 0))
    table, names = b[symoff:symoff + 18 * nsym], b[symoff + 18 * nsym + 4:]
    del b[symoff:]
    byva = {va: n for l in sources().values() for va, n in l}
    for si, to in sorted(where.items()):
        sn, val, sec, typ, _ = syms[si]
        if demangle(sn)[0] == "imp" or len(to) > 1:
            if len(to) > 1:
                notes.append("%s stands at %s" % (sn, " ".join("%#x" % v for v in to)))
            continue
        va, = to
        if TEXT <= va < TEXT_END:
            new = place["code"].get(va)
        elif va >= DATA:
            new = "_d%X" % va
            if COMMON <= va < COMMON_END:                   # one name for all of them, and the distance from it
                new = "_shared"
                for k, (_, rels, _) in enumerate(secs):
                    ptr = struct.unpack_from("<I", raw, 20 + 40 * k + 20)[0]
                    for rva in (r[0] for r in rels if r[1] == si):
                        struct.pack_into("<i", b, ptr + rva, struct.unpack_from("<i", raw, ptr + rva)[0] + va - COMMON)
            place["data"].add(va)
            if sec > 0:
                d = secs[sec - 1][0][val:]
                texts[va] = d[:min([s[1] - val for s in syms.values() if s[2] == sec and s[1] > val] + [len(d)])]
        else:
            continue                                        # the C library
        if new is None:
            notes.append("%s: nothing at %#x" % (sn, va))
        elif new != sn:
            names += new.encode() + b"\0"
            table[18 * si:18 * si + 8] = struct.pack("<II", 0, len(names) + 3 - len(new))
        if sec > 0 and sec not in code:
            table[18 * si + 8:18 * si + 18] = struct.pack("<IhHBB", 0, 0, 0, 2, table[18 * si + 17])
        elif sec == 0:
            struct.pack_into("<I", table, 18 * si + 8, 0)   # no common variable: they are laid out below
    for k, (d, _, _) in enumerate(secs):                    # its data goes; the linker is to leave the section out
        o = 20 + 40 * k
        if k + 1 not in code and raw[o:o + 5] in (b".data", b".bss\0", b".rdat"):
            struct.pack_into("<III", b, o + 16, 0, 0, 0)
            struct.pack_into("<HHI", b, o + 32, 0, 0, struct.unpack_from("<I", raw, o + 36)[0] & ~0x1000 | 0x800)
    struct.pack_into("<I", b, 8, len(b))
    return bytes(b + table + struct.pack("<I", len(names) + 4) + names), notes


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("--vc", default=os.environ.get("MSVC410"), required="MSVC410" not in os.environ)
    ap.add_argument("--exe", default=os.environ.get("LVNSX_EXE"), required="LVNSX_EXE" not in os.environ)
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
    place, texts = {"code": {}, "data": set()}, {}
    for p in order:
        real = {demangle(s[0])[1]: s[0] for s in parse_obj(objs[p])[0].values() if s[3] == 0x20 and s[2] > 0}
        place["code"].update((va, real[n]) for va, n in files[p])
    link = []
    for p in order:
        raw, notes = rework(exe, objs[p], files[p], place, texts)
        name = os.path.basename(p)[:-2] + ".obj"
        open(os.path.join(td, name), "wb").write(raw)
        link.append(name)
        for n in notes:
            print(name, n)
    source = os.path.join(td, "data.c")
    text = open(os.path.join(ROOT, "data.c"), encoding="utf-8").read().replace("match/state.h", "state.h")
    open(source, "wb").write(text.encode("cp932"))
    tool(vc, "cl.exe", ["/nologo", "/c", "/W3", "/I" + win(os.path.join(ROOT, "match")), "/Fodata.obj", "data.c"], td)
    data, pointers, sizes, notes = contents(exe, open(os.path.join(td, "data.obj"), "rb").read(), texts)
    for n in notes:
        print("data.c:", n)
    for va, end in zip(sorted(sizes), sorted(sizes)[1:] + [COMMON_END]):
        if va + sizes[va] > end:
            print("data.c: the variable at %#x is larger than its place" % va)
    # "shared" has no section, but a size: that makes it a common variable, and those stand behind the C library's
    syms, rels = [("_shared", COMMON_END - COMMON, 0), ("_data", 0, 1)], []
    for va, to in pointers:                                 # each as a distance from one of these two
        k = to < COMMON
        struct.pack_into("<i", data, va - DATA, to - (DATA if k else COMMON))
        rels.append((va - DATA, int(k)))
    for va in sorted(place["data"]):
        if DATA <= va < DATA_END:
            syms.append(("_d%X" % va, va - DATA, 1))
        elif BSS <= va < BSS_END:
            syms.append(("_d%X" % va, va - BSS, 2))
        elif not COMMON <= va < COMMON_END:
            print("%#x is none of the game's" % va)
    open(os.path.join(td, "data_.obj"), "wb").write(coff(
        [(b".data", bytes(data), 0xC0300040), (b".bss", BSS_END - BSS, 0xC0300080)], syms, rels))
    images(td)
    open(os.path.join(td, "app.rc"), "wb").write(open(os.path.join(ROOT, "app.rc"), encoding="utf-8").read().encode("cp932"))
    tool(vc, "rc.exe", ["/c932", "/foapp.res", "app.rc"], td)
    open(os.path.join(td, "order.txt"), "w").write("".join(n[1:] + "\n" for _, n in sorted(place["code"].items())))
    # The names of the imports stand in the order in which the linker first met them. The original's files were
    # cut otherwise than ours, so an object that only names them comes first and gives that order.
    full = {}
    for l in LIBS:
        for m in re.finditer(rb"__imp__(\w+?)(@\d+)?\0", open(sub(vc, "lib", l + ".lib"), "rb").read()):
            full.setdefault(m[1].decode(), m[0][:-1].decode())
    used = set(re.findall(rb"__imp__(\w+?)@\d+\0", b"".join(open(os.path.join(td, n), "rb").read() for n in link)))
    first = [n for _, n in sorted((x[0], x[1]) for l in imports(exe).values() for x in l) if n.encode() in used]
    open(os.path.join(td, "order_.obj"), "wb").write(coff([(b".bss", 0, 0xC0300080)], [(full[n], 0, 0) for n in first]))
    # The length that the header gives for .reloc is 44 more than what is in it: the linker counts 2 bytes for every
    # address in the code before it drops the functions that nobody calls. So the makers had some, with 22 addresses
    # in them. Nothing else of them is left; this one only has the same number.
    open(os.path.join(td, "gone_.c"), "w").write("extern volatile int data;\nvoid gone(void)\n{\n" + "    data;\n" * GONE + "}\n")
    tool(vc, "cl.exe", ["/nologo", "/c", "/w", "/O2", "/Gy", "gone_.c"], td)
    out = os.path.join(td, "lvnsx_.exe")
    open(os.path.join(td, "link.rsp"), "w").write("\n".join(
        ["/nologo", "/subsystem:windows", "/incremental:no", "/machine:I386", "/map:out.map", "/order:@order.txt", "/out:lvnsx_.exe",
         "order_.obj", *link, "data_.obj", "gone_.obj", "app.res", *(l + ".lib" for l in LIBS)]))
    print(tool(vc, "link.exe", ["@link.rsp"], td)[-3000:])
    b, o = bytearray(open(out, "rb").read()), exe.b
    if not rearrange(b, Exe(out), exe):
        print("the imports are not those of the original")
    times(b, Exe(out), exe)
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
