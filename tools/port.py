#!/usr/bin/env python3
"""Turn the sources of match/ and src/near/ into C that runs on a 64-bit machine.

  python3 tools/port.py <output directory>            (needs pycparser; not the exe, not the old compiler)

The decompiled sources keep pointers in ints and build Windows structures from neighbouring locals, so they only
mean something on the 32-bit machine they were compiled for.  The output is the same program on an emulated
32-bit memory (port/guest.h): every load and store through a pointer becomes RD/WR, globals are their addresses in
the exe's data section, and in functions that take the address of a local the locals lie on the emulated stack
where Visual C++ put them (see frame()).  Inline assembly becomes C on local variables named after the registers.

Writes one .c for each source, game.h (prototypes, addresses) and calls.c (strings, functions called by address).
"""
import collections, glob, os, re, sys
from pycparser import c_ast, c_parser

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))

MACROS = dict(MCI_OPEN=0x803, MCI_CLOSE=0x804, MCI_PLAY=0x806, MCI_STOP=0x808, MCI_SET=0x80D, MCI_NOTIFY=1,
              MCI_SET_DOOR_OPEN=0x100, MCI_SET_DOOR_CLOSED=0x200, GMEM_MOVEABLE=2, GMEM_ZEROINIT=0x40,
              GMEM_DDESHARE=0x2000, OF_READ=0, OF_WRITE=1, OF_READWRITE=2, OF_DELETE=0x200, OF_CREATE=0x1000,
              OF_EXIST=0x4000, HFILE_ERROR=-1, SEEK_SET=0, SEEK_CUR=1, SEEK_END=2, BI_RGB=0, VK_SHIFT=16, NULL=0, TRUE=1, FALSE=0)
PRELUDE = """
typedef unsigned long DWORD; typedef unsigned int UINT; typedef unsigned short WORD; typedef unsigned char BYTE;
typedef long LONG; typedef int BOOL; typedef int HFILE; typedef unsigned int MCIDEVICEID;
typedef unsigned int HGLOBAL, HWND, HDC, HGDIOBJ, HFONT, HMENU, HANDLE;
typedef struct { BYTE cBytes, fFixedDisk; WORD nErrCode, Reserved1, Reserved2; char szPathName[128]; } OFSTRUCT;
typedef struct { DWORD dwCallback, dwFrom, dwTo; } MCI_PLAY_PARMS;
typedef struct { DWORD dwCallback, dwTimeFormat, dwAudio; } MCI_SET_PARMS;
typedef struct { WORD bfType; DWORD bfSize; WORD bfReserved1, bfReserved2; DWORD bfOffBits; } BITMAPFILEHEADER;
typedef struct { DWORD biSize; LONG biWidth, biHeight; WORD biPlanes, biBitCount; DWORD biCompression, biSizeImage;
  LONG biXPelsPerMeter, biYPelsPerMeter; DWORD biClrUsed, biClrImportant; } BITMAPINFOHEADER;
"""
PACK2 = {"BITMAPFILEHEADER"}
VARARGS = {"str_printf"}        # reads its arguments by address: they are passed on the emulated stack


class Err(Exception):
    pass


# ---- types: ("int", size, signed), ("ptr", t), ("arr", t, n), ("struct", name), ("void",)
INT, UNS = ("int", 4, True), ("int", 4, False)
CHAR = ("int", 1, True)
STRUCTS, TYPEDEFS = {}, {}


def size(t):
    if t[0] == "int":
        return t[1]
    if t[0] == "ptr":
        return 4
    if t[0] == "arr":
        return t[2] * size(t[1])
    if t[0] == "struct":
        return STRUCTS[t[1]][0]
    raise Err("size of %s" % (t,))


def ctype(t):
    if t[0] == "int":
        return ("int%d_t" if t[2] else "uint%d_t") % (t[1] * 8)
    return "void" if t[0] == "void" else "uint32_t"


def promote(t):
    return UNS if t[0] != "int" else INT if t[1] < 4 else t


def typ(n):
    if isinstance(n, (c_ast.Decl, c_ast.Typename, c_ast.Typedef)):
        return typ(n.type)
    if isinstance(n, c_ast.TypeDecl):
        return typ(n.type)
    if isinstance(n, c_ast.PtrDecl):
        return ("ptr", typ(n.type))
    if isinstance(n, c_ast.ArrayDecl):
        return ("arr", typ(n.type), int(n.dim.value, 0) if n.dim else 0)
    if isinstance(n, c_ast.FuncDecl):
        return ("void",)
    if isinstance(n, c_ast.IdentifierType):
        w = n.names
        if w[0] in TYPEDEFS:
            return TYPEDEFS[w[0]]
        if "void" in w:
            return ("void",)
        s = 1 if "char" in w else 2 if "short" in w else 4
        return ("int", s, "unsigned" not in w)
    raise Err("type %s" % n)


# ---- reading a source
def decode(lit):
    out = bytearray()
    for part in re.findall(r'"((?:\\.|[^"\\])*)"', lit):
        i = 0
        while i < len(part):
            c = part[i]
            if c != "\\":
                out += c.encode("cp932")
                i += 1
                continue
            m = re.match(r"\\x([0-9a-fA-F]+)|\\([0-7]{1,3})|\\(.)", part[i:])
            if m[1]:
                out.append(int(m[1], 16) & 255)
            elif m[2]:
                out.append(int(m[2], 8))
            else:
                out.append(ord({"n": "\n", "r": "\r", "t": "\t", "0": "\0"}.get(m[3], m[3])))
            i += m.end()
    return bytes(out) + b"\0"


class Strings:
    def __init__(self):
        self.at, self.data = {}, bytearray()

    def add(self, b):
        if b not in self.at:
            self.at[b] = len(self.data)
            self.data += b + b"\0" * (-len(b) % 4)
        return self.at[b]


def without_a_mouse(text):
    """The five screens to choose on take the choice away when the mouse is on none of it (= 10000), and look at
    the mouse first with variables nothing has set.  A player with a controller has no mouse: there the choice
    stays.  Only the port has this; match/ is as the exe is."""
    def patch(m):
        x, y, var = m.group(3), m.group(5), m.group("var")
        return ("%sif (!PointerInUse()) {\n %s = -1;\n if (%s == 10000) { %s = 0; }\n } else if (%s != %s || %s != %s) {%s"
                % (m.group(1), seen(m), var, var, m.group(2), x, m.group(4), y, m.group(6)))
    def seen(m):    # which of the two compared is the one remembered: it is assigned next
        return re.search(r"\{\s*(\w) = ", m.group(0)).group(1)
    rx = re.compile(r"( +)if \((\w) != (\w) \|\| (\w) != (\w)\) \{(\s*\w = \w;\s*\w = \w;.*?(?P<var>\w) = 10000;)", re.S)
    m = rx.search(text)
    if not m:
        return text
    loop = text.rindex("    while (1) {", 0, m.start())
    return text[:loop] + "    %s = -1;\n" % seen(m) + text[loop:m.start()] + patch(m) + text[m.end():]


def port_only(path, text):
    """What only the port does in a file (match/ is as the exe is)."""
    def put(old, new):
        nonlocal text
        if text.count(old) != 1:
            raise Err("%s: %r is not there once" % (path, old))
        text = text.replace(old, new)
    name = os.path.basename(path)
    if name == "leaf_logo.c":     # only the port: the finished logo waits for the end of its tune, where the exe waits 1 s and stops it
        put("leaf_logo_wait((int)&g, 1000);", "b = LogoWait();\n        leaf_logo_wait((int)&g, b);")
    elif name == "gallery.c":     # the music room asks for another CD: while it is open the tracks come from there
        put("    g_cd_mode = 1;\n", "    g_cd_mode = 1;\n    OtherCd(1);\n")
        put("    g_cd_mode = 0;\n", "    cd_stop(g_hwnd);\n    OtherCd(0);\n    g_cd_mode = 0;\n")
    return without_a_mouse(text)


def load(path, strings, asm):
    """the parsed file; strings become STR(n), assembly blocks ASM(n)"""
    t = open(path, encoding="utf-8").read()
    t = port_only(path, t)
    addr = {m[2]: int(m[1], 16) for m in re.finditer(r"// FUNCTION 0x(\w+)\n[^\n(]*?(\w+)\(", t)}
    t = re.sub(r'("(?:\\.|[^"\\])*")|//[^\n]*', lambda m: m[1] or "", t)

    def lit(m):
        return "STR(%d)" % strings.add(decode(m[0]))

    t = re.sub(r'"(?:\\.|[^"\\])*"(?:\s*"(?:\\.|[^"\\])*")*', lit, t)

    def block(m):
        asm.append([l.strip() for l in m[1].split("\n") if l.strip()])
        return "ASM(%d);" % (len(asm) - 1)

    t = re.sub(r"__asm\s*\{(.*?)\n\s*\}", block, t, flags=re.S)
    t = re.sub(r"^#include.*$", "", t, flags=re.M).replace("__stdcall", "")
    t = re.sub(r"\b(%s)\b" % "|".join(MACROS), lambda m: "(%d)" % MACROS[m[1]], t)
    t = re.sub(r"\bmciSendCommand\b", "mciSendCommandA", t)
    return c_parser.CParser().parse(PRELUDE + t, path), addr


# ---- where Visual C++ 4.1 put the locals
def frame(names):
    """[(name, size)] in the order of declaration -> name: offset from the top of the frame (ebp), and the size.
    The compiler keeps them in 16 buckets by the name's hash (one letter: its code & 15), the last declared first."""
    order = sorted(range(len(names)), key=lambda i: ((ord(names[i][0]) if len(names[i][0]) == 1 else 0) & 15, -i))
    at, top = {}, 0
    for i in order:
        top += (names[i][1] + 3) & ~3
        at[names[i][0]] = -top
    return at, top


class Finder(c_ast.NodeVisitor):
    def __init__(self):
        self.decls, self.addr, self.calls, self.asm = [], set(), [], []

    def visit_Decl(self, n):
        if not isinstance(n.type, c_ast.FuncDecl):
            self.decls.append(n)
        self.generic_visit(n)

    def visit_UnaryOp(self, n):
        if n.op == "&":
            e = n.expr
            while isinstance(e, (c_ast.StructRef, c_ast.ArrayRef)):
                e = e.name
            if isinstance(e, c_ast.ID):
                self.addr.add(e.name)
        self.generic_visit(n)

    def visit_FuncCall(self, n):
        if n.name.name == "ASM":
            self.asm.append(int(n.args.exprs[0].value))
        self.calls.append(n)
        self.generic_visit(n)


def impure(n):
    if isinstance(n, c_ast.FuncCall):
        return n.name.name != "STR"
    if isinstance(n, c_ast.Assignment) or isinstance(n, c_ast.UnaryOp) and ("++" in n.op or "--" in n.op):
        return True
    return any(impure(c) for _, c in n.children())


class Program:
    def __init__(self):
        self.strings, self.asm, self.addr, self.sig, self.by_value, self.files = Strings(), [], {}, {}, set(), []
        self.names = {}
        for l in open(os.path.join(ROOT, "symbols", "names.txt"), encoding="utf-8"):
            m = re.match(r"([0-9A-F]{6}) (\w+)$", l)
            if m:
                self.names[m[2]] = int(m[1], 16)
        self.api = {m[1]: int(m[2]) for m in re.finditer(r"X\((\w+), (\d+)\)", open(os.path.join(ROOT, "port", "api.h")).read())}
        self.report = collections.defaultdict(set)


class Function:
    def __init__(self, prog, globs, node):
        self.p, self.globs, self.node, self.name = prog, globs, node, node.decl.name
        self.params = prog.sig[self.name][1]
        f = Finder()
        f.visit(node.body)
        self.asm = [prog.asm[i] for i in f.asm]
        self.locals = [(d.name, typ(d)) for d in f.decls]
        self.types = dict(self.params + self.locals)
        if len(self.types) != len(self.params) + len(self.locals):
            raise Err("%s: a local is declared twice" % self.name)
        self.framed = bool(f.addr & set(self.types)) or any(t[0] in ("arr", "struct") for _, t in self.locals)
        self.varargs = self.name in VARARGS
        self.at, self.size = frame([(n, size(t)) for n, t in self.locals]) if self.framed else ({}, 0)
        self.below = 4 * len(self.params) if self.framed and not self.varargs else 0
        self.n = 0
        self.out = []

    def tmp(self):
        self.n += 1
        return "t%d" % self.n

    def fail(self, n, why):
        raise Err("%s: %s (%s)" % (self.name, why, getattr(n, "coord", "")))

    # ---- expressions: (C text, type)
    def rd(self, addr, t):
        if t[0] == "arr":
            return addr, ("ptr", t[1])
        if t[0] == "struct":
            return addr, t
        if t[0] == "int" and t[1] < 4:
            return "(%s)RD(%s, %d)" % (ctype(t), addr, t[1]), t
        return ("(int32_t)RD(%s, 4)" if t == INT else "RD(%s, 4)") % addr, t

    def lv(self, n):
        """("var", name, type) or ("mem", address, type)"""
        if isinstance(n, c_ast.ID):
            v = n.name
            if v in self.types:
                t = self.types[v]
                if self.varargs and v in dict(self.params):
                    return "mem", "(ap + %d)" % (4 * [x for x, _ in self.params].index(v)), t
                if self.framed:
                    o = self.at[v] if v in self.at else 4 * [x for x, _ in self.params].index(v)
                    return "mem", "(bp %s %d)" % ("-" if o < 0 else "+", abs(o)), t
                return "var", v, t
            if v in self.globs:
                return "mem", v, self.globs[v]
            self.fail(n, "unknown name " + v)
        if isinstance(n, c_ast.UnaryOp) and n.op == "*":
            a, t = self.ex(n.expr)
            if t[0] != "ptr":
                self.fail(n, "* of %s" % (t,))
            return "mem", a, t[1]
        if isinstance(n, c_ast.ArrayRef):
            a, t = self.ex(n.name)
            i, _ = self.ex(n.subscript)
            if t[0] != "ptr":
                self.fail(n, "[] of %s" % (t,))
            return "mem", self.plus(a, i, size(t[1])), t[1]
        if isinstance(n, c_ast.StructRef):
            if n.type == "->":
                a, t = self.ex(n.name)
                t = t[1]
            else:
                _, a, t = self.lv(n.name)
            o, f = STRUCTS[t[1]][1][n.field.name]
            return "mem", "(%s + %d)" % (a, o), f
        self.fail(n, "not an lvalue: %s" % type(n).__name__)

    def plus(self, a, i, s, op="+"):
        if re.fullmatch(r"\d+", i):
            v = int(i) * s
            return "(%s %s %d)" % (a, op, v) if v else a
        return "(%s %s %s)" % (a, op, "(uint32_t)(%s)" % i if s == 1 else "(uint32_t)(%s) * %d" % (i, s))

    def conv(self, e, t, to):
        if to[0] == "void":
            return "(void)(%s)" % e
        if t == to or t[0] != "int" and ctype(t) == ctype(to):
            return e
        return "(%s)(%s)" % (ctype(to), e)

    def store(self, lv, e):
        k, a, t = lv
        if k == "var":
            return "%s = %s" % (a, e)
        if t[0] not in ("int", "ptr"):
            raise Err("%s: assignment to %s" % (self.name, t))
        return "WR(%s, %d, %s)" % (a, size(t), e)

    def assign(self, n, value):
        """value: the result is used"""
        lv = self.lv(n.lvalue)
        r, rt = self.ex(n.rvalue)
        t = lv[2]
        if n.op != "=":
            old = lv[1] if lv[0] == "var" else self.rd(lv[1], t)[0]
            r, rt = self.binary(n, n.op[:-1], (old, t), (r, rt), False)
        r = self.conv(r, rt, t)
        if not value and not (lv[0] == "mem" and impure(n.rvalue)):
            return self.store(lv, r), t
        v = self.tmp()
        return "({ %s %s = %s; %s; %s; })" % (ctype(t), v, r, self.store(lv, v), v), t

    def step(self, n, value):
        lv = self.lv(n.expr)
        t = lv[2]
        d = size(t[1]) if t[0] == "ptr" else 1
        op = "+" if "++" in n.op else "-"
        if lv[0] == "var" and ctype(t) != "uint32_t":
            return (n.op.replace("p", lv[1]) if "p" in n.op else n.op + lv[1]) if value else lv[1] + op * 2, t
        old = lv[1] if lv[0] == "var" else self.rd(lv[1], t)[0]
        if not value:
            return self.store(lv, "%s %s %d" % (old, op, d)), t
        v = self.tmp()
        new = "(%s)(%s %s %d)" % (ctype(t), v, op, d)
        if n.op[0] == "p":
            return "({ %s %s = %s; %s; %s; })" % (ctype(t), v, old, self.store(lv, new), v), t
        return "({ %s %s = %s; %s = %s; %s; %s; })" % (ctype(t), v, old, v, new, self.store(lv, v), v), t

    def binary(self, n, op, l, r, ordered):
        (a, t), (b, u) = l, r
        if op in ("&&", "||"):
            return "(%s %s %s)" % (a, op, b), INT
        pre = ""
        if ordered:                                  # both sides do something: left first, as /Od does
            x, y = self.tmp(), self.tmp()
            pre = "%s %s = %s; %s %s = %s; " % (ctype(t), x, a, ctype(u), y, b)
            a, b = x, y
            self.p.report["two calls in one operation"].add(self.name)
        if op in ("==", "!=", "<", ">", "<=", ">="):
            e, rt = "%s %s %s" % (a, op, b), INT
        elif t[0] == "ptr" and u[0] == "ptr" and op == "-":
            e, rt = "(int32_t)(%s - %s) / %d" % (a, b, size(t[1])), INT
        elif t[0] == "ptr" and op in "+-":
            e, rt = self.plus(a, b, size(t[1]), op)[1:-1] if self.plus(a, b, size(t[1]), op) != a else a, t
        elif u[0] == "ptr" and op == "+":
            e, rt = self.plus(b, a, size(u[1]))[1:-1] if self.plus(b, a, size(u[1])) != b else b, u
        elif op in ("<<", ">>"):
            e, rt = "%s %s (%s & 31)" % (a, op, b) if not b.isdigit() else "%s %s %s" % (a, op, b), promote(t)
        else:
            e, rt = "%s %s %s" % (a, op, b), UNS if UNS in (promote(t), promote(u)) else INT
        return ("({ %s%s; })" % (pre, e) if pre else "(%s)" % e), rt

    def call(self, n, value):
        f = n.name.name
        args = n.args.exprs if n.args else []
        if f == "STR":
            return "STR(%s)" % args[0].value, ("ptr", CHAR)
        if f in self.p.api:
            want, rt = [INT] * self.p.api[f], INT
            if len(args) != len(want):
                self.fail(n, "%s takes %d arguments" % (f, len(want)))
        elif f in self.p.sig:
            rt, ps = self.p.sig[f][0], self.p.sig[f][1]
            want = [t for _, t in ps]
            if value and rt[0] != "void" and self.p.sig[f][2]:
                self.p.report["result used of a function that does not always return one"].add("%s <- %s" % (f, self.name))
        elif f == "strcmp":
            want, rt = [UNS, UNS], INT
        else:
            self.fail(n, "unknown function " + f)
        vals = []
        for i, a in enumerate(args):
            e, t = self.ex(a)
            vals.append(self.conv(e, t, ("int", 4, True) if f in VARARGS or i >= len(want) else want[i]))
        if f in VARARGS:
            v = [self.tmp() for _ in vals]
            pre = "".join("uint32_t %s = %s; " % (x, e) for x, e in list(zip(v, vals))[::-1])
            return "({ %s%ss_%s(esp); esp += %d; })" % (pre, "".join("PUSH(%s); " % x for x in v[::-1]), f, 4 * len(v)), INT
        if len(vals) != len(want):
            self.p.report["number of arguments differs"].add("%s <- %s" % (f, self.name))
        vals += ["0"] * (len(want) - len(vals))
        name = "s_" + f if f in self.p.sig or f == "strcmp" else f
        if len(args) > 1 and any(impure(a) for a in args):      # evaluated from the last to the first
            v, pre = [], ""
            for i in range(len(vals) - 1, -1, -1):
                if re.fullmatch(r"-?\d+|\(int32_t\)\(STR\(\d+\)\)", vals[i]):
                    v.insert(0, vals[i])
                    continue
                x = self.tmp()
                pre += "%s %s = %s; " % (ctype(want[i]) if i < len(want) else "int32_t", x, vals[i])
                v.insert(0, x)
            return "({ %s%s(%s); })" % (pre, name, ", ".join(v[: len(want)])), rt
        return "%s(%s)" % (name, ", ".join(vals[: len(want)])), rt

    def ex(self, n):
        if isinstance(n, c_ast.Constant):
            if n.type == "char":
                return str(decode('"%s"' % n.value[1:-1])[0]), INT
            v = int(re.sub("[uUlL]", "", n.value), 0)
            return ("%du" % v, UNS) if v > 0x7FFFFFFF or "u" in n.value.lower() else (str(v), INT)
        if isinstance(n, c_ast.ID) and n.name in self.p.sig and n.name not in self.types:
            self.p.by_value.add(n.name)
            return "FN_" + n.name, UNS
        if isinstance(n, (c_ast.ID, c_ast.ArrayRef, c_ast.StructRef)):
            k, a, t = self.lv(n)
            return (a, t) if k == "var" else self.rd(a, t)
        if isinstance(n, c_ast.UnaryOp):
            if n.op == "*":
                k, a, t = self.lv(n)
                return self.rd(a, t)
            if n.op == "&":
                if isinstance(n.expr, c_ast.ID) and n.expr.name in self.p.sig:
                    return self.ex(n.expr)
                k, a, t = self.lv(n.expr)
                if k == "var":
                    self.fail(n, "address of a variable outside the frame")
                return a, ("ptr", t)
            if n.op == "sizeof":
                return str(size(typ(n.expr) if isinstance(n.expr, c_ast.Typename) else self.types.get(n.expr.name) or self.globs[n.expr.name])), UNS
            if "++" in n.op or "--" in n.op:
                return self.step(n, True)
            e, t = self.ex(n.expr)
            return "%s%s" % (n.op, e if re.fullmatch(r"\w+|\(.*\)", e) else "(%s)" % e), INT if n.op == "!" else promote(t)
        if isinstance(n, c_ast.Assignment):
            return self.assign(n, True)
        if isinstance(n, c_ast.FuncCall):
            return self.call(n, True)
        if isinstance(n, c_ast.Cast):
            e, t = self.ex(n.expr)
            to = typ(n.to_type)
            return self.conv(e, t, to), to
        if isinstance(n, c_ast.TernaryOp):
            c, (a, t), (b, u) = self.ex(n.cond)[0], self.ex(n.iftrue), self.ex(n.iffalse)
            return "(%s ? %s : %s)" % (c, a, b), t if t[0] == "ptr" else UNS if UNS in (promote(t), promote(u)) else INT
        if isinstance(n, c_ast.BinaryOp):
            return self.binary(n, n.op, self.ex(n.left), self.ex(n.right), n.op not in ("&&", "||") and impure(n.left) and impure(n.right))
        if isinstance(n, c_ast.ExprList):
            r = [self.ex(e) for e in n.exprs]
            return "(%s)" % ", ".join(e for e, _ in r), r[-1][1]
        self.fail(n, "expression " + type(n).__name__)

    def effect(self, n):
        """an expression for what it does"""
        if isinstance(n, c_ast.Assignment):
            return self.assign(n, False)[0]
        if isinstance(n, c_ast.UnaryOp) and ("++" in n.op or "--" in n.op):
            return self.step(n, False)[0]
        if isinstance(n, c_ast.FuncCall):
            return self.call(n, False)[0]
        if isinstance(n, c_ast.ExprList):
            return ", ".join(self.effect(e) for e in n.exprs)
        return "(void)%s" % self.ex(n)[0]

    # ---- statements
    def put(self, d, s):
        self.out.append("    " * d + s)

    def body(self, n, d):
        for s in (n.block_items or []) if isinstance(n, c_ast.Compound) else [n]:
            self.st(s, d)

    def leave(self, e):
        pop = "esp += %d; " % (self.size + self.below) if self.framed else ""
        if not pop:
            return "return %s;" % e if e else "return;"
        return "{ %s r_ = %s; %sreturn r_; }" % (ctype(self.ret), e, pop) if e else "{ %sreturn; }" % pop

    def st(self, n, d):
        if isinstance(n, c_ast.Decl):
            if n.init:
                self.put(d, self.effect(c_ast.Assignment("=", c_ast.ID(n.name), n.init)) + ";")
        elif isinstance(n, c_ast.Compound):
            self.put(d, "{")
            self.body(n, d + 1)
            self.put(d, "}")
        elif isinstance(n, c_ast.If):
            self.put(d, "if (%s) {" % self.ex(n.cond)[0])
            self.body(n.iftrue, d + 1)
            if n.iffalse:
                self.put(d, "} else {")
                self.body(n.iffalse, d + 1)
            self.put(d, "}")
        elif isinstance(n, c_ast.While):
            self.put(d, "while (%s) {" % self.ex(n.cond)[0])
            self.body(n.stmt, d + 1)
            self.put(d, "}")
        elif isinstance(n, c_ast.DoWhile):
            self.put(d, "do {")
            self.body(n.stmt, d + 1)
            self.put(d, "} while (%s);" % self.ex(n.cond)[0])
        elif isinstance(n, c_ast.For):
            self.put(d, "for (%s; %s; %s) {" % (self.effect(n.init) if n.init else "", self.ex(n.cond)[0] if n.cond else "",
                                               self.effect(n.next) if n.next else ""))
            self.body(n.stmt, d + 1)
            self.put(d, "}")
        elif isinstance(n, c_ast.Switch):
            self.put(d, "switch (%s) {" % self.ex(n.cond)[0])
            self.body(n.stmt, d)
            self.put(d, "}")
        elif isinstance(n, (c_ast.Case, c_ast.Default)):
            self.put(d, "case %s:" % self.ex(n.expr)[0] if isinstance(n, c_ast.Case) else "default:")
            for s in n.stmts or []:
                self.st(s, d + 1)
            if not n.stmts or isinstance(n.stmts[-1], c_ast.EmptyStatement):
                self.put(d + 1, ";")
        elif isinstance(n, c_ast.Break):
            self.put(d, "break;")
        elif isinstance(n, c_ast.Continue):
            self.put(d, "continue;")
        elif isinstance(n, c_ast.Goto):
            self.put(d, "goto %s;" % n.name)
        elif isinstance(n, c_ast.Label):
            self.put(d, "%s: ;" % n.name)
            self.st(n.stmt, d)
        elif isinstance(n, c_ast.Return):
            if self.ret[0] == "void":
                self.put(d, self.leave(None))
            else:
                e, t = self.ex(n.expr) if n.expr else ("0", self.ret)
                self.put(d, self.leave(self.conv(e, t, self.ret)))
        elif isinstance(n, c_ast.EmptyStatement):
            self.put(d, ";")
        elif isinstance(n, c_ast.FuncCall) and n.name.name == "ASM":
            Asm(self, d).block(self.p.asm[int(n.args.exprs[0].value)])
        else:
            self.put(d, self.effect(n) + ";")

    def text(self):
        self.ret = self.p.sig[self.name][0]
        self.body(self.node.body, 1)
        o = ["/* 0x%06X */" % self.p.addr[self.name], proto(self.p, self.name) + "\n{"]
        if self.framed:
            o.append("    uint32_t bp = (esp -= %d) + %d;" % (self.size + self.below, self.size))
            if not self.varargs:
                o += ["    WR(bp + %d, 4, %s);" % (4 * i, n) for i, (n, _) in enumerate(self.params)]
        else:
            o += ["    %s %s = 0;" % (ctype(t), n) for n, t in self.locals]
        if self.asm:
            used = [r for r in ("eax", "ebx", "ecx", "edx", "esi", "edi") if any(r in w for l in self.asm for w in Asm.regs(l))]
            o.append("    uint32_t %s;" % ", ".join(r + " = 0" for r in used))
            o.append("    int32_t fa = 0, fb = 0;%s" % ("   uint32_t cf = 0;" if any(l.startswith("rcr") for b in self.asm for l in b) else ""))
            if any(re.match("push|pop", l) for b in self.asm for l in b):
                o.append("    uint32_t st[16]; int sp = 0;")
        o.append("")
        o += self.out
        if not (self.out and re.match(r"    (return|\{.*return)", self.out[-1])):
            o.append("    " + self.leave("0" if self.ret[0] != "void" else None))
        return "\n".join(o) + "\n}\n"


class Asm:
    """One __asm block; flags are kept as the two numbers last compared (fa, fb)."""
    R32 = ("eax", "ebx", "ecx", "edx", "esi", "edi")
    JCC = {"je": "==", "jz": "==", "jne": "!=", "jl": "<", "jle": "<=", "jg": ">", "jge": ">="}

    @staticmethod
    def regs(lines):
        m = {"a": "eax", "b": "ebx", "c": "ecx", "d": "edx"}
        for l in lines:
            w = re.findall(r"\w+", l)
            yield [m[x[0]] if re.fullmatch("[abcd][lhx]", x) else x for x in w] + \
                  (["edi", "eax"] if w[0][:4] == "stos" else ["esi", "edi"] if w[0][:4] == "movs" else ["ecx"] if w[0] == "loop" else [])

    def __init__(self, f, d):
        self.f, self.d = f, d

    def address(self, s):
        """inside [ ]"""
        out = []
        for w in re.findall(r"[-+]?[^-+]+", s.replace(" ", "")):
            sign = "-" if w[0] == "-" else "+"
            out.append(sign + re.sub(r"0x[0-9a-f]+|\d+", lambda m: str(int(m[0], 0)), w.lstrip("+-")))
        return re.sub(r"([-+*])", r" \1 ", "".join(out).lstrip("+")).strip()

    def op(self, s, n=0):
        """(size, C text of the value, function that makes the store)"""
        s = s.strip()
        m = re.match(r"(byte|word|dword) ptr (.*)", s)
        if m:
            n, s = {"byte": 1, "word": 2, "dword": 4}[m[1]], m[2]
        s = s.replace("ds:", "").strip()
        if s in self.R32:
            return 4, s, lambda v: "%s = %s" % (s, v)
        if re.fullmatch("[abcd][lhx]", s):
            r = "e%sx" % s[0]
            if s[1] == "l":
                return 1, "(uint8_t)" + r, lambda v: "%s = (%s & ~0xffu) | (uint8_t)(%s)" % (r, r, v)
            if s[1] == "h":
                return 1, "(uint8_t)(%s >> 8)" % r, lambda v: "%s = (%s & ~0xff00u) | (uint32_t)(uint8_t)(%s) << 8" % (r, r, v)
            return 2, "(uint16_t)" + r, lambda v: "%s = (%s & ~0xffffu) | (uint16_t)(%s)" % (r, r, v)
        if re.fullmatch(r"-?(0x[0-9a-f]+|\d+)", s):
            return 0, "%du" % (int(s, 0) & 0xFFFFFFFF), None
        m = re.match(r"offset (\w+)$", s)
        if m:
            return 4, m[1] + "u" * 0, None
        m = re.match(r"(\w*)\[(.*)\]$", s)
        if m:
            a = self.address(m[2])
            if m[1]:
                a = "%s + %s" % (self.f.lv(c_ast.ID(m[1]))[1], a)
            return n, "RD(%s, %d)" % (a, n), lambda v: "WR(%s, %d, %s)" % (a, n, v)
        k, a, t = self.f.lv(c_ast.ID(s))
        n = n or size(t)
        if k == "mem":
            return n, "RD(%s, %d)" % (a, n), lambda v: "WR(%s, %d, %s)" % (a, n, v)
        if n == 4:
            return 4, "(uint32_t)" + a, lambda v: "%s = %s" % (a, v)
        w = "uint%d_t" % (8 * n)
        return n, "(%s)%s" % (w, a), lambda v: "%s = (%s & ~%d) | (%s)(%s)" % (a, a, (1 << 8 * n) - 1, w, v)

    def flags(self, n, a, b="0"):
        c = "(int32_t)" if n in (0, 4) else "(int%d_t)" % (8 * n)
        return "fa = %s(%s); fb = %s;" % (c, a, "0" if b == "0" else "%s(%s)" % (c, b))

    def block(self, lines):
        put = lambda s: self.f.put(self.d, s)
        for l in lines:
            if l.endswith(":"):
                put(l + " ;")
                continue
            m, _, rest = l.partition(" ")
            a = [x.strip() for x in rest.split(",")] if rest else []
            if m == "mov":
                n, _, w = self.op(a[0])
                _, v, _ = self.op(a[1], n)
                put(w(v) + ";")
            elif m == "lea":
                put("%s = %s;" % (a[0], self.address(re.search(r"\[(.*)\]", a[1])[1])))
            elif m == "add" and a[0] == "esp":
                put("sp -= %d;" % (int(a[1], 0) // 4))
            elif m in ("add", "sub", "and", "or", "xor", "shl", "shr", "sar", "imul"):
                n, x, w = self.op(a[0])
                _, y, _ = self.op(a[1], n)
                if m == "xor" and a[0] == a[1] or m == "sub" and a[0] == a[1]:
                    e = "0"
                elif m == "sar":
                    e = "(int%d_t)%s >> (%s & 31)" % (8 * n, x, y)
                elif m in ("shl", "shr"):
                    e = "%s %s (%s & 31)" % (x if n == 4 else "(uint32_t)" + x, "<<" if m == "shl" else ">>", y)
                else:
                    e = "%s %s %s" % (x, {"add": "+", "sub": "-", "and": "&", "or": "|", "xor": "^", "imul": "*"}[m], y)
                e = re.sub(r"\((\d+)u & 31\)", r"\1", e)
                if m == "sub":
                    put(self.flags(n, x, y))
                    put(w(e) + ";")
                else:
                    if m == "add":
                        put("CARRY(%s, %s);" % (x, y))
                    put(w(e) + ";")
                    put(self.flags(n, x))
            elif m in ("inc", "dec", "neg"):
                n, x, w = self.op(a[0])
                put(w({"inc": x + " + 1", "dec": x + " - 1", "neg": "-" + x}[m]) + ";")
                put(self.flags(n, x))
            elif m == "rcr":
                n, x, w = self.op(a[0])
                assert a[1] == "1"
                put(w("%s >> 1 | cf << 31" % x) + ";")
            elif m == "cmp":
                n, x, _ = self.op(a[0])
                n2, y, _ = self.op(a[1], n)
                put(self.flags(n or n2, x, y))
            elif m == "test":
                n, x, _ = self.op(a[0])
                put(self.flags(n, "%s & %s" % (x, self.op(a[1], n)[1])))
            elif m == "jmp":
                put("goto %s;" % a[0].split()[-1])
            elif m in self.JCC:
                put("if (fa %s fb) goto %s;" % (self.JCC[m], a[0].split()[-1]))
            elif m == "ja":
                put("if ((uint32_t)fa > (uint32_t)fb) goto %s;" % a[0].split()[-1])
            elif m == "loop":
                put("if (--ecx) goto %s;" % a[0].split()[-1])
            elif m == "push":
                put("st[sp++] = %s;" % self.op(a[0], 4)[1])
            elif m == "pop":
                put(self.op(a[0], 4)[2]("st[--sp]") + ";")
            elif m in ("stosd", "stosb"):
                put("WR(edi, %d, eax); edi += %d;" % ((4, 4) if m[-1] == "d" else (1, 1)))
            elif m in ("movsd", "movsb"):
                n = 4 if m[-1] == "d" else 1
                put("WR(edi, %d, RD(esi, %d)); esi += %d; edi += %d;" % (n, n, n, n))
            elif m == "call":
                ps = self.f.p.sig[a[0]][1]
                put("s_%s(%s);" % (a[0], ", ".join("(%s)st[sp - %d]" % (ctype(t), i + 1) for i, (_, t) in enumerate(ps))))
            elif m not in ("pushf", "popf", "cld"):
                raise Err("%s: instruction %s" % (self.f.name, l))


def tidy(lines):
    """drop the flags and carries nothing reads before the next ones"""
    out = []
    for i, l in enumerate(lines):
        s = l.strip()
        if s.startswith(("fa = ", "CARRY(")):
            used = False
            for k in lines[i + 1 :]:
                k = k.strip()
                if s[0] == "f" and k.startswith("if (") and ("fa" in k) or s[0] == "C" and " cf " in k:
                    used = True
                elif s[0] == "f" and k.startswith("fa = ") or s[0] == "C" and k.startswith("CARRY("):
                    pass
                elif re.match(r"(goto|if \(--ecx|A_\w+:)", k):
                    used = s[0] == "f"
                else:
                    continue
                break
            if not used:
                continue
        out.append(l)
    return out


def proto(p, f):
    ret, ps, _ = p.sig[f]
    a = "uint32_t ap" if f in VARARGS else ", ".join("%s %s" % (ctype(t), n) for n, t in ps) or "void"
    return "%s s_%s(%s)" % (ctype(ret), f, a)


def returns(n):
    """does control ever fall out of the function without a value?"""
    def falls(s):
        if s is None:
            return True
        if isinstance(s, c_ast.Compound):
            return all(falls(x) for x in s.block_items or [])
        if isinstance(s, c_ast.Return):
            return s.expr is None
        if isinstance(s, c_ast.If):
            return falls(s.iftrue) or falls(s.iffalse)
        if isinstance(s, c_ast.While):
            return not (isinstance(s.cond, c_ast.Constant) and not breaks(s.stmt))
        return True

    def breaks(s):
        if isinstance(s, c_ast.Break):
            return True
        return any(breaks(c) for _, c in s.children() if not isinstance(c, (c_ast.While, c_ast.For, c_ast.Switch, c_ast.DoWhile)))

    def bare(s):
        return isinstance(s, c_ast.Return) and s.expr is None or any(bare(c) for _, c in s.children())
    return falls(n.body) or bare(n.body)


def main(out):
    p = Program()
    for path in sorted(glob.glob(os.path.join(ROOT, "match", "*.c"))) + sorted(glob.glob(os.path.join(ROOT, "src", "near", "*.c"))):
        ast, addr = load(path, p.strings, p.asm)
        p.addr.update(addr)
        globs = {}
        for n in ast.ext:
            if isinstance(n, c_ast.Typedef):
                TYPEDEFS[n.name] = ("struct", n.name) if isinstance(n.type.type, c_ast.Struct) else typ(n)
                if TYPEDEFS[n.name][0] == "struct":
                    o, fields = 0, {}
                    for d in n.type.type.decls:
                        t = typ(d)
                        al = min(size(t[1] if t[0] == "arr" else t), 2 if n.name in PACK2 else 4)
                        o = (o + al - 1) & -al
                        fields[d.name] = (o, t)
                        o += size(t)
                    STRUCTS[n.name] = (o, fields)
            elif isinstance(n, c_ast.Decl) and not isinstance(n.type, c_ast.FuncDecl):
                if n.name in p.names:
                    globs[n.name] = typ(n)
                elif not n.name.startswith("pad"):
                    raise Err("no address for " + n.name)
            elif isinstance(n, c_ast.FuncDef):
                a = n.decl.type.args
                ps = [(d.name, typ(d)) for d in (a.params if a else []) if d.name]
                p.sig[n.decl.name] = (typ(n.decl.type.type), ps, returns(n))
        p.files.append((os.path.basename(path), globs, [n for n in ast.ext if isinstance(n, c_ast.FuncDef)]))
    os.makedirs(out, exist_ok=True)
    errors = 0
    for name, globs, funcs in p.files:
        o = ["/* Written by tools/port.py from %s: change that, not this. */" % name, '#include "game.h"', ""]
        for n in funcs:
            try:
                f = Function(p, globs, n)
                t = f.text()
                o.append("\n".join(tidy(t.split("\n"))) if f.asm else t)
            except Err as e:
                print("error:", e)
                errors += 1
        open(os.path.join(out, re.sub(r"^[0-9A-F]{6}_", "near_", name)), "w").write("\n".join(o))
    h = ["/* Written by tools/port.py. */", "#ifndef GAME_H", "#define GAME_H", '#include "guest.h"', '#include "winapi.h"', ""]
    h += ["%s;" % proto(p, f) for f in p.sig] + [""]
    h += ["#define %s 0x%06Xu" % (n, a) for n, a in sorted(p.names.items(), key=lambda x: x[1]) if n not in p.sig] + [""]
    h += ["#define FN_%s 0x%06Xu" % (f, p.addr[f]) for f in sorted(p.by_value)] + ["", "#endif"]
    open(os.path.join(out, "game.h"), "w").write("\n".join(h) + "\n")
    c = ["/* Written by tools/port.py. */", '#include "game.h"', "", "/* the string constants of the sources (Shift JIS) */",
         "const uint32_t k_strings_size = %d;" % len(p.strings.data), "const uint8_t k_strings[%d] = {" % len(p.strings.data)]
    d = p.strings.data
    c += ["    " + ",".join(str(x) for x in d[i : i + 32]) + "," for i in range(0, len(d), 32)] + ["};", ""]
    c += ["/* a function called by its address: arguments on the emulated stack, above the return address; stdcall */",
          "int guest_call(uint32_t fn)\n{\n    switch (fn) {"]
    for f in sorted(p.by_value):
        ps = p.sig[f][1]
        c += ["    case FN_%s:" % f, "        eax = (uint32_t)s_%s(%s);" % (f, ", ".join("(%s)RD(esp + %d, 4)" % (ctype(t), 4 + 4 * i) for i, (_, t) in enumerate(ps))),
              "        esp += %d;" % (4 + 4 * len(ps)), "        return 1;"]
    c += ["    }\n    return 0;\n}"]
    open(os.path.join(out, "calls.c"), "w").write("\n".join(c) + "\n")
    for k, v in p.report.items():
        print("%s: %s" % (k, ", ".join(sorted(v))))
    print("%d functions, %d errors" % (sum(len(f[2]) for f in p.files), errors))
    return errors


if __name__ == "__main__":
    if len(sys.argv) != 2:
        sys.exit(__doc__)
    sys.exit(1 if main(sys.argv[1]) else 0)
