#!/usr/bin/env python3
"""Draft C for the functions of SAORIN.EXE that nobody has written yet, and keep what matches.

  python3 tools/draft.py --exe SAORIN.EXE 417CD4 ...          print the drafts
  python3 tools/draft.py --exe SAORIN.EXE --vc <MSVC410> --keep [--best DIR] [addresses]
        draft all of them (or these), compile, and write those that match byte for byte to src/auto/;
        the closest version of the others goes to DIR (then try tools/order.py on it)

The exe is a /Od build: every statement is compiled by itself, so the code reads back in order.  Expressions
are rebuilt by running the registers symbolically, statements from the shape of the jumps.  Where the same
instructions could come from several spellings (a * 2 or a << 1, int or unsigned, b + a or a + b) the place is
a "site": the variants near a difference are compiled until none gets closer.  Only the compiler's verdict
counts.  Names are addresses (sub_40a7f9, g_45aab0) and types are what the instructions show; giving them
meaning is the work that remains (move the function to match/ then).
Code that no C statement explains (loop, push/pop, registers kept between statements) becomes __asm.

Places of the locals: the compiler puts names in 16 buckets and lays the buckets out in order from ebp down,
the later declared first within one.  A one-letter name's bucket is its character code & 15.
"""
import argparse, collections, concurrent.futures, copy, difflib, glob, os, re, struct, sys, time
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import asm, match
from capstone import Cs, CS_ARCH_X86, CS_MODE_32
from capstone.x86 import X86_OP_IMM, X86_OP_MEM, X86_OP_REG

ROOT = asm.ROOT
AUTO = os.path.join(ROOT, "src", "auto")
TY = {(4, 1): "int", (4, 0): "unsigned", (2, 1): "short", (2, 0): "unsigned short", (1, 1): "char", (1, 0): "unsigned char"}
FULL = {"al": "eax", "ah": "eax", "ax": "eax", "bl": "ebx", "bx": "ebx", "cl": "ecx", "cx": "ecx", "dl": "edx", "dx": "edx"}
NEG = {"==": "!=", "!=": "==", "<": ">=", ">=": "<", ">": "<=", "<=": ">"}
JCC = {"je": ("==", 1), "jne": ("!=", 1), "jl": ("<", 1), "jge": (">=", 1), "jg": (">", 1), "jle": ("<=", 1),
       "jb": ("<", 0), "jae": (">=", 0), "ja": (">", 0), "jbe": ("<=", 0), "js": ("s<", 1), "jns": ("s>=", 1)}


class Fail(Exception):
    def __init__(self, text, at=None):
        super().__init__(text)
        self.at = at


class E:
    """An expression: text, precedence (higher binds tighter), what it is."""
    def __init__(s, t, p=20, **k):
        s.t, s.p = t, p
        s.used, s.call, s.mem, s.size, s.signed, s.val, s.mul, s.kind, s.sym, s.neg = False, False, None, 4, 1, None, None, None, None, None
        s.op = s.last = s.raw = s.born = None
        s.minus = s.half = s.halfof = s.less = None
        s.__dict__.update(k)

    def at(s, p):
        return s.t if s.p >= p else "(" + s.t + ")"


def num(v, size=4):
    v &= (1 << 8 * size) - 1
    if v >> (8 * size - 1):
        v -= 1 << 8 * size
    t = str(v) if -1000 < v < 1000 or size < 4 else ("%d" % v if -100000 < v < 100000 else "%#x" % (v & 0xFFFFFFFF))
    return E(t, 20 if v >= 0 or t.startswith("0x") else 15, val=v)


def neg(c):
    """The opposite of a condition (text, precedence, parts)."""
    k = c[0]
    if k == "cmp":
        return ("cmp", c[1], NEG[c[2]], c[3])
    if k == "and":
        return ("or", neg(c[1]), neg(c[2]))
    return ("and", neg(c[1]), neg(c[2]))


def ctext(c, p=0):
    if c[0] == "cmp":
        a, op, b = c[1:]
        if b is None:
            t, q = (a.t, a.p) if op == "!=" else ("!" + a.at(15), 15)
        else:
            t, q = a.at(11) + " " + op + " " + b.at(11), 10
    else:
        q = 5 if c[0] == "and" else 4
        t = ctext(c[1], q) + (" && " if c[0] == "and" else " || ") + ctext(c[2], q + 1)
    return "(" + t + ")" if q < p else t


class Exe:
    def __init__(self, path, vc=None):
        self.raw = asm.load(path)
        self.names, self.done = asm.names()
        im, B, c, cb, imp, F, T = self.raw
        self.md = Cs(CS_ARCH_X86, CS_MODE_32)
        self.md.detail = True
        self.F = F
        self.nargs = {}
        for lib in glob.glob(os.path.join(vc, "lib", "*.LIB")) + glob.glob(os.path.join(vc, "lib", "*.lib")) if vc else []:
            for n, k in re.findall(rb"__imp__(\w+)@(\d+)", open(lib, "rb").read()):
                self.nargs[n.decode()] = int(k) // 4
        self.pop = {}

    def func(self, a):
        im, B, c, cb, imp, F, T = self.raw
        z = F.get(a)
        if z is None:
            raise Fail("no function")
        out, pc = [], a
        while pc < z:
            for i in self.md.disasm(c[pc - cb : z - cb], pc):
                out.append(i)
                pc = i.address + i.size
                if i.mnemonic == "ret" and len(out) > 1 and out[-2].mnemonic in ("leave", "pop"):
                    return out
                if i.mnemonic == "jmp" and i.operands[0].type == X86_OP_MEM and i.operands[0].mem.index:
                    pc = self.table(out)[0]
                    break
            else:
                break
        return out

    def table(self, out):
        """After jmp [reg*4 + table]: (end of the tables, the targets by index)."""
        im, B = self.raw[:2]
        i, w = out[-1], out[-8:]
        tab = i.operands[0].mem.disp
        n = [z for z in w if z.mnemonic == "cmp" and z.operands[1].type == X86_OP_IMM]
        two = [z.operands[1].mem.disp for z in w if z.mnemonic == "mov" and z.operands[0].size == 1 and z.operands[1].type == X86_OP_MEM]
        if not n:
            raise Fail("table")
        n = n[-1].operands[1].imm + 1
        k = [im[two[-1] - B + v] for v in range(n)] if two else range(n)
        t = [struct.unpack_from("<I", im, tab - B + 4 * v)[0] for v in k]
        return (two[-1] if two else tab) + (n if two else 4 * n), t

    def stdcall(self, a):
        if a not in self.pop:
            try:
                r = self.func(a)[-1]
                self.pop[a] = r.operands[0].imm // 4 if r.mnemonic == "ret" and r.operands else None
            except Fail:
                self.pop[a] = None
        return self.pop[a]

    def string(self, v):
        im, B = self.raw[:2]
        if not 0x13000 + 0x420000 <= v < 0x456000 or im[v - B - 1 : v - B] not in (b"\0",):
            return None
        q = im[v - B : v - B + 300].split(b"\0")[0]
        if len(q) < 2:
            return None
        try:
            s = q.decode("cp932")
        except UnicodeDecodeError:
            return None
        if not all(ch >= " " or ch in "\r\n\t" for ch in s) or (len(q) < 4 and not s.isalnum() and "%" not in s):
            return None
        # bytes over 0x7f as escapes: the source file stays plain
        t, esc = "", False
        for b in q:
            if b in (0x22, 0x5C):
                t += "\\" + chr(b); esc = False
            elif 32 <= b < 127:
                t += ('" "' if esc and chr(b) in "0123456789abcdefABCDEF" else "") + chr(b); esc = False
            else:
                t += {10: "\\n", 13: "\\r", 9: "\\t"}.get(b) or "\\x%02x" % b
                esc = b not in (9, 10, 13)
        return '"' + t + '"', (s if any(ord(ch) > 127 for ch in s) else None)


LETTERS = "pabcdefghijklmno"


class Draft:
    def __init__(self, exe, a, choice=None):
        self.x, self.a, self.opt = exe, a, ()
        self.choice, self.sites, self.cur = choice or {}, {}, 0
        self.ins = exe.func(a)
        self.at = {i.address: k for k, i in enumerate(self.ins)}
        self.globals, self.funcs, self.imports, self.notes = {}, {}, set(), []
        self.labels, self.gotos = set(), set()
        self.head()
        self.scan()

    def ch(self, kind, n=2, key=None):
        """A choice between n ways to write the same thing at this instruction."""
        k = key or (self.cur, kind)
        self.sites.setdefault(k, [n, set()])[1].add(self.cur)
        return self.choice.get(k, 0)

    def after(self, a, b):
        """The compiler treats a as the later one of two symbols."""
        a, b = [z if isinstance(z, str) or z is None else z.sym or z.mul and z.mul[0].sym for z in (a, b)]
        if a and b and a != b:
            self.order.append((b, a))

    # ---- the frame ----
    def head(self):
        I = self.ins
        k = 2
        if I[0].mnemonic != "push" or I[1].op_str != "ebp, esp":
            raise Fail("prologue")
        self.frame = 0
        if I[2].mnemonic == "sub" and I[2].op_str.startswith("esp"):
            self.frame = I[2].operands[1].imm
            k = 3
        if [i.op_str for i in I[k : k + 3]] != ["ebx", "esi", "edi"]:
            raise Fail("prologue")
        self.start = k + 3
        if [i.mnemonic for i in I[-5:]] != ["pop", "pop", "pop", "leave", "ret"]:
            raise Fail("epilogue")
        self.epi = I[-5].address
        self.end = len(I) - 5
        self.ret = I[-1].operands[0].imm if I[-1].operands else 0

    def scan(self):
        """What the code does with each local, argument and global."""
        L, G, A = collections.defaultdict(list), collections.defaultdict(list), collections.defaultdict(list)
        prev = None
        for i in self.ins[self.start : self.end]:
            for o in i.operands:
                if o.type != X86_OP_MEM:
                    continue
                m = o.mem
                b = i.reg_name(m.base) if m.base else None
                x = i.reg_name(m.index) if m.index else None
                size = 0 if i.mnemonic == "lea" else o.size
                if i.mnemonic == "test" and i.operands[1].type == X86_OP_IMM:
                    size = 4
                signed = 1
                if size in (1, 2) and i.mnemonic == "mov" and prev and prev.mnemonic == "xor" and i.operands[0].type == X86_OP_REG:
                    signed = 0
                if i.mnemonic == "movzx":
                    signed = 0
                rec = (size, signed, bool(x) or (b not in (None, "ebp")), m.scale)
                if b == "ebp":
                    (A if m.disp > 0 else L)[m.disp].append(rec)
                elif 0x430000 <= m.disp < 0x480000:
                    G[m.disp].append(rec)
            prev = i
        self.args = {}
        n = 0
        for d, r in A.items():
            k = (d & ~3)
            n = max(n, (k - 8) // 4 + 1)
        self.nargs = max(n, self.ret // 4)
        for k in range(self.nargs):
            r = A.get(8 + 4 * k, [])
            self.args[8 + 4 * k] = self.pick(r)
        # switch temporaries are the compiler's
        self.L = L
        self.G = {g: (self.pick(r), any(q[2] for q in r)) for g, r in G.items()}
        self.temps = set()

    @staticmethod
    def pick(r):
        r = [q for q in r if q[0]]
        if not r:
            return (4, 1)
        big = max(q[0] for q in r)
        s = [q[1] for q in r if q[0] == big]
        return (big, min(s) if big < 4 else 1)

    def layout(self):
        """offset -> (name, bytes, type, is array); declarations in order."""
        offs = sorted({d & ~3 for d in self.L if d not in self.temps}, reverse=True)
        lo = -self.frame
        cut = [t for t in self.temps]
        regions, top = [], 0
        for d in offs:
            regions.append((d, top))
            top = d
        floor = max([lo] + [t + 4 for t in cut if t + 4 <= top]) if cut else lo
        if top > floor:
            regions.append((floor, top))
        self.vars = {}
        n = len(regions)
        if n > 52:
            raise Fail("%d locals" % n)
        room = [len(z) for z in NAMES]
        cnt, left = [0] * 16, n
        if n <= 16:
            cnt = [1] * n + [0] * (16 - n)
            left = 0
        while left:
            for b in range(16):
                if left and cnt[b] < room[b]:
                    cnt[b] += 1
                    left -= 1
        slots = [(b, j) for b in range(16) for j in range(cnt[b])]
        decl = []
        self.bucket = []
        for (d, top), (b, j) in zip(regions, slots):
            nm = NAMES[b][j]
            r = self.L.get(d, [])
            size = top - d
            t = self.pick(r)
            arr = size > 4 or any(q[2] for q in r)
            esz = t[0] if size % t[0] == 0 else 1
            if arr and not [q for q in r if q[0]]:
                t = (1, 1) if size % 4 else (4, 1)
                esz = t[0]
            if size == 4 and t[0] == 4 and self.choice.get(("ty", nm)):
                t = (4, 0)
            self.vars[d] = (nm, size, (esz, t[1] if esz == t[0] else 1), arr)
            if j:
                self.bucket.append((nm, NAMES[b][j - 1]))      # the later declared comes first
            decl.append(d)
        self.decl = decl

    # ---- operands ----
    def gname(self, v):
        n = self.x.names.get(v) or "g_%06x" % v
        return n

    def place(self, base, size, signed, extra=None, cdisp=0):
        """An object of that size at (named object + constant + expression)."""
        name, (osz, osg), arr = base
        if osz == size == 4 and (not arr or extra is None or self.div(extra, 4)):
            if self.ch(0, 2, ("ty", name)):
                osg = 0
            signed = osg
        T = TY[size, signed]
        if extra is None and cdisp == 0:
            if not arr:
                if osz == size and osg == signed:
                    return E(name)
                return E("*(%s *)&%s" % (T, name), 15)
            if osz == size and osg == signed:
                return E(name + "[0]")
            return E("*(%s *)%s" % (T, name), 15)
        nm = name if arr else "&" + name
        if arr and osz == size and osg == signed and cdisp % size == 0:
            if extra is None:
                return E("%s[%d]" % (name, cdisp // size))
            d = self.div(extra, size)
            if d:
                k = cdisp // size
                return E("%s[%s%s]" % (name, d.at(12) if k else d.t, " + %d" % k if k > 0 else " - %d" % -k if k else ""))
        if arr and osz == 1:
            b = nm
        else:
            b = "(char *)" + nm
        t = b + (" + " + extra.at(13) if extra else "") + (" + %d" % cdisp if cdisp else "")
        if size == 1 and signed and (osz != 1 or osg == 1):
            return E("*(%s)" % t, 15)
        return E("*(%s *)(%s)" % (T, t), 15)

    def div(self, e, n):
        if n == 1:
            return e
        if e.mul and e.mul[1] % n == 0:
            return self.times(e.mul[0], e.mul[1] // n)
        return None

    def times(self, e, k):
        if k == 1:
            return e
        return E(e.at(13) + " * %d" % k, 13, mul=(e, k))

    def mem(self, i, o, signed=1, size=None):
        m = o.mem
        size = size or o.size
        b = i.reg_name(m.base) if m.base else None
        x = i.reg_name(m.index) if m.index else None
        disp = m.disp
        parts = []
        self.sym = None
        if b == "ebp" and m.disp in self.temps:
            return E("__switch")
        if b == "ebp":
            extra = self.scaled(self.reg(x), m.scale) if x else None
            if disp > 0:
                k = disp & ~3
                self.sym = "a%d" % ((k - 4) // 4)
                return self.place(("a%d" % ((k - 4) // 4), self.args[k], False), size, signed, extra, disp - k)
            v = self.vars.get(disp)
            k = disp
            while v is None:
                k -= 1
                if k < -self.frame - 4:
                    raise Fail("local %d" % disp)
                v = self.vars.get(k)
            self.sym = v[0]
            return self.place((v[0], v[2], v[3]), size, signed, extra, disp - k)
        if x and b:
            eb, ex = self.reg(b), self.scaled(self.reg(x), m.scale)
            if eb.mul and ex.mul and eb.mul[0].t == ex.mul[0].t and "norm" not in self.opt:
                extra = self.times(eb.mul[0], eb.mul[1] + ex.mul[1])
            elif ex.mul and ex.mul[0].t == eb.t:
                extra = self.times(eb, ex.mul[1] + 1)
            else:
                self.after(eb, ex)
                extra = E(eb.at(12) + " + " + ex.at(13), 12) if not self.ch("m") else E(ex.at(12) + " + " + eb.at(13), 12)
        elif x:
            extra = self.scaled(self.reg(x), m.scale)
        elif b:
            extra = self.reg(b)
        else:
            extra = None
        if 0x430000 <= disp < 0x480000:
            t, arr = self.G.get(disp, ((4, 1), False))
            nm = self.gname(disp)
            if self.choice.get(("ty", nm)) and t[0] == 4:
                t = (4, 0)
            self.globals[nm] = (disp, t, arr)
            self.sym = nm
            return self.place((nm, t, arr), size, signed, extra)
        if extra is None:
            raise Fail("absolute %#x" % disp)
        self.sym = self.reg(b).sym if b else None
        if size == 4 and self.ch("u"):
            signed = 0
        t = extra.at(12) + (" + %d" % disp if disp > 0 else " - %d" % -disp if disp else "")
        return E("*(%s *)" % TY[size, signed] + ("(" + t + ")" if disp or extra.p < 15 else t), 15)

    def scaled(self, e, k):
        if k == 1:
            return e
        if e.mul:
            return self.times(e.mul[0], e.mul[1] * k)
        return self.times(e, k)

    def reg(self, n, peek=False):
        n = FULL.get(n, n)
        e = self.r.get(n)
        if e is None:
            raise Fail("register %s has no value at %x" % (n, self.cur), self.cur)
        if not peek:
            e.used = True
        return e

    def imm(self, v, size=4):
        v32 = v & 0xFFFFFFFF
        im, B, c, cb, imp, F, T = self.x.raw
        if size == 4 and v32 in T:
            return E("(int)" + self.fname(T[v32]), 15, kind="func")
        if size == 4 and v32 in F and v32 > 0x401DC0:
            return E("(int)" + self.fname(v32), 15, kind="func")
        if size == 4 and 0x433000 <= v32 < 0x470000:
            s = self.x.string(v32)
            if s:
                if s[1]:
                    self.notes.append(s[1])
                return E(s[0], kind="str")
            nm = self.gname(v32)
            t, arr = self.G.get(v32, ((4, 1), False))
            self.globals.setdefault(nm, (v32, t, arr))
            return E("(int)" + nm if arr else "(int)&" + nm, 15, kind="addr")
        return num(v, size)

    def fname(self, a):
        n = self.x.names.get(a) or "sub_%06x" % a
        self.funcs[n] = a
        return n

    def val(self, i, o, signed=1):
        if o.type == X86_OP_IMM:
            return self.imm(o.imm, o.size)
        if o.type == X86_OP_MEM:
            e = self.mem(i, o, signed)
            return E(e.t, e.p, size=o.size, signed=signed, mem=e.t, sym=self.sym)
        return self.reg(i.reg_name(o.reg))

    # ---- statements ----
    def flush(self):
        for n in ("eax",):
            e = self.r.get(n)
            if e is not None and e.call and not e.used:
                e.used = True
                self.out.append(e.t + ";")

    def emit(self, t):
        if self.marks:          # near inline assembly: a register that no statement used was meant for it
            for n in ("ebx", "ecx", "edx", "esi", "edi"):
                e = self.r.get(n)
                if e is not None and not e.used and e.born and e.kind != "sign" and "%" not in e.t:
                    raise Fail("register %s is not used" % n, e.born)
        self.flush()
        self.out.append(t)
        self.mark = None

    def setreg(self, n, e):
        n = FULL.get(n, n)
        if n == "eax":
            self.flush()
        e.born = self.cur
        self.r[n] = e

    BIN = {"add": ("+", 12), "sub": ("-", 12), "and": ("&", 8), "or": ("|", 6), "xor": ("^", 7), "imul": ("*", 13),
           "shl": ("<<", 11), "sar": (">>", 11), "shr": (">>", 11)}

    def step(self, i):
        """One instruction that is not a jump."""
        self.cur = i.address
        m, O = i.mnemonic, i.operands
        I = self.ins
        k = self.at[i.address]
        nxt = I[k + 1]
        if m == "mov":
            d, s = O
            if d.type == X86_OP_REG:
                dn = i.reg_name(d.reg)
                if d.size < 4:
                    old = self.r.get(FULL.get(dn, dn))
                    zero = old is not None and old.val == 0 and not old.used
                    if s.type == X86_OP_MEM:
                        e = self.val(i, s, 0 if zero else self.sign(i, s))
                    else:
                        e = self.val(i, s)
                    if zero and s.type == X86_OP_REG:
                        self.r[FULL[dn]] = E("(%s)%s" % (TY[d.size, 0], e.at(15)), 15)
                    elif zero:
                        e.signed, e.zx = 0, 1
                        self.r[FULL[dn]] = e
                    else:
                        e.raw = d.size
                        self.setreg(dn, e)
                else:
                    e = self.val(i, s)
                    if s.type == X86_OP_REG:
                        self.r[dn] = copy.copy(e)
                        self.r[dn].call = False
                    else:
                        self.setreg(dn, e)
            else:
                e = self.val(i, s) if s.type != X86_OP_REG or s.size == 4 else self.low(self.reg(i.reg_name(s.reg)), s.size)
                self.emit("%s = %s;" % (self.mem(i, d, self.sign(i, d)).t, e.t))
        elif m == "movzx":
            s = O[1]
            e = self.val(i, s, 0) if s.type == X86_OP_MEM else self.reg(i.reg_name(s.reg))
            self.r[i.reg_name(O[0].reg)] = e if s.type == X86_OP_MEM else E("(%s)%s" % (TY[s.size, 0], e.at(15)), 15)
        elif m == "movsx":
            s = O[1]
            if s.type == X86_OP_MEM:
                self.setreg(i.reg_name(O[0].reg), self.val(i, s, 1))
            else:
                e = self.reg(i.reg_name(s.reg))
                self.r[i.reg_name(O[0].reg)] = E(e.t, e.p) if e.call and e.imp else E("(%s)%s" % (TY[s.size, 1], e.at(15)), 15)
        elif m == "lea":
            mm = O[1].mem
            b = i.reg_name(mm.base) if mm.base else None
            x = i.reg_name(mm.index) if mm.index else None
            if b == "ebp" or 0x430000 <= mm.disp < 0x480000:
                e = self.mem(i, O[1], 1, size=1)
                t = self.addr(i, O[1])
                self.setreg(i.reg_name(O[0].reg), t)
            elif b and x:
                eb, ex = self.reg(b), self.scaled(self.reg(x), mm.scale)
                rx = self.reg(x)
                self.after(eb, ex)
                if rx.half and mm.scale == 2 and eb.less and eb.less[1] == rx.half:
                    ex = rx
                    A, B = eb.less[0], ex.halfof
                    self.after(A, B)
                    e = [E("%s + (unsigned)%s / 2 * 2" % (A.at(12), B.at(15)), 12),
                         E("(int)((short *)%s + (unsigned)%s / 2)" % (A.at(15), B.at(15)), 15)][self.ch("h")]
                elif ex.mul and eb.mul and ex.mul[0].t == eb.mul[0].t:
                    e = self.times(eb.mul[0], eb.mul[1] + ex.mul[1])
                elif ex.mul and ex.mul[0].t == eb.t:
                    e = self.times(eb, ex.mul[1] + 1)
                elif ex.t == eb.t:
                    e = self.times(eb, 2)
                else:
                    e = E(eb.at(12) + " + " + ex.at(13), 12) if not self.ch("l") else E(ex.at(12) + " + " + eb.at(13), 12)
                if mm.disp and not (ex.mul and eb.mul) and self.ch("k"):
                    e = E("%s + (%s %s %d)" % (ex.at(12), eb.at(12), "-" if mm.disp < 0 else "+", abs(mm.disp)), 12)
                elif mm.disp:
                    e = E(e.at(12) + (" + %d" % mm.disp if mm.disp > 0 else " - %d" % -mm.disp), 12)
                self.setreg(i.reg_name(O[0].reg), e)
            else:
                e = self.scaled(self.reg(x), mm.scale) if x else self.reg(b)
                if x and mm.disp % mm.scale == 0 and not self.ch("k"):
                    d = mm.disp // mm.scale
                    self.setreg(i.reg_name(O[0].reg), self.times(E("%s %s %d" % (self.reg(x).at(12), "-" if d < 0 else "+", abs(d)), 12), mm.scale))
                    return
                self.setreg(i.reg_name(O[0].reg), E(e.at(12) + (" + %d" % mm.disp if mm.disp >= 0 else " - %d" % -mm.disp), 12))
        elif m == "push":
            e = self.val(i, O[0])
            self.stack.append(e)
        elif m == "call":
            self.call(i, O[0], nxt)
        elif m in ("inc", "dec"):
            op = "++" if m == "inc" else "--"
            if O[0].type == X86_OP_MEM:
                t = self.mem(i, O[0], self.sign(i, O[0]))
                for e in list(self.r.values()) + self.stack:
                    if e is not None and not e.used and e.mem == t.t:
                        e.t, e.p, e.mem = t.at(16) + op, 16, None
                        return
                if nxt.mnemonic in JCC:
                    self.flush()
                    self.flags = (E(op + t.at(15), 15), None)
                    return
                self.emit(t.at(16) + op + ";")
            else:
                n = i.reg_name(O[0].reg)
                e = self.reg(n)
                self.r[FULL.get(n, n)] = f = E(e.at(12) + (" + 1" if m == "inc" else " - 1"), 12)
                self.flags = (f, None)
        elif m in ("neg", "not"):
            op = "-" if m == "neg" else "~"
            if O[0].type == X86_OP_MEM:
                t = self.mem(i, O[0])
                self.emit("%s = %s%s;" % (t.t, op, t.at(15)))
            else:
                n = i.reg_name(O[0].reg)
                e = self.reg(n)
                self.r[n] = E(op + e.at(15), 15)
                if m == "neg" and e.neg:
                    self.r[n].minus = e.neg
        elif m == "cdq":
            self.r["edx"] = E("?", kind="sign")
            self.r["edx"].used = True
        elif m in ("idiv", "div"):
            a, b = self.reg("eax"), self.val(i, O[0])
            u = m == "div"
            at = ("(unsigned)" + a.at(15)) if u else a.at(13)
            self.r["eax"] = E("%s / %s" % (at, b.at(14)), 13)
            self.r["edx"] = E("%s %% %s" % (at, b.at(14)), 13)
        elif m == "imul" and len(O) == 3:
            e = self.val(i, O[1])
            self.setreg(i.reg_name(O[0].reg), E("%s * %s" % (e.at(13), self.val(i, O[2]).at(14)), 13, mul=(e, O[2].imm)))
        elif m in self.BIN:
            self.binary(i, m, O, nxt)
        elif m == "cmp":
            a, b = O
            ea = self.val(i, a, self.sign(i, a)) if a.type == X86_OP_MEM else self.val(i, a)
            eb = self.val(i, b, self.sign(i, b)) if b.type == X86_OP_MEM else self.val(i, b)
            if a.type == X86_OP_MEM and b.type == X86_OP_REG:
                self.after(ea.sym, eb.sym)
            if a.size == 1 and b.type == X86_OP_IMM and eb.val is not None and eb.val < 0 and not ea.signed:
                eb = E(str(b.imm & 255), val=b.imm & 255)
            self.flags = (ea, eb)
        elif m == "test":
            a, b = O
            if nxt.mnemonic not in JCC:
                pass
            if a.type == X86_OP_REG and b.type == X86_OP_REG and a.reg == b.reg:
                self.flags = (self.val(i, a), None)
            else:
                if a.type == X86_OP_MEM and a.size < 4:      # x & 4 tests just that byte of an int
                    ea = self.mem(i, a, 1, 4)
                    self.flags = (E("%s & %s" % (ea.at(9), num(b.imm & 255).t), 8), None)
                    return
                ea = self.val(i, a)
                self.flags = (E("%s & %s" % (ea.at(9), (num(b.imm & 255) if b.type == X86_OP_IMM and b.size == 1 else self.val(i, b)).at(9)), 8), None)
        elif m == "nop":
            pass
        else:
            raise Fail("%s %s at %x" % (m, i.op_str, i.address), i.address)

    def low(self, e, size):
        if e.size == size or e.val is not None or e.size < 4:
            return e
        return e

    def sign(self, i, o):
        """Signedness of the object as declared, so that no cast is needed."""
        if o.type != X86_OP_MEM or o.size == 4:
            return 1
        mm = o.mem
        b = i.reg_name(mm.base) if mm.base else None
        if b == "ebp" and mm.disp > 0:
            t = self.args.get(mm.disp & ~3, (4, 1))
        elif b == "ebp":
            v = self.vars.get(mm.disp)
            t = v[2] if v else (4, 1)
        else:
            t = self.G.get(mm.disp, ((4, 1), 0))[0]
        return t[1] if t[0] == o.size else 1

    def addr(self, i, o):
        mm = o.mem
        b = i.reg_name(mm.base) if mm.base else None
        x = i.reg_name(mm.index) if mm.index else None
        if b == "ebp":
            parts = [self.scaled(self.reg(x), mm.scale)] if x else []
            if mm.disp > 0:
                k = mm.disp & ~3
                nm, arr, off = "a%d" % ((k - 4) // 4), False, mm.disp - k
            else:
                k = mm.disp
                while k not in self.vars:
                    k -= 1
                    if k < -self.frame - 4:
                        raise Fail("local %d" % mm.disp)
                nm, arr, off = self.vars[k][0], self.vars[k][3], mm.disp - k
        else:
            parts = [self.reg(b)] if b else []
            parts += [self.scaled(self.reg(x), mm.scale)] if x else []
            t, arr = self.G.get(mm.disp, ((4, 1), False))
            nm, off = self.gname(mm.disp), 0
            self.globals.setdefault(nm, (mm.disp, t, arr))
        t = "(int)" + ("" if arr else "&") + nm
        if not parts and not off:
            return E(t, 15, kind="addr")
        for q in parts:
            t += " + " + q.at(13)
        if off:
            t += " + %d" % off
        return E(t, 12, kind="addr")

    def binary(self, i, m, O, nxt):
        op, p = self.BIN[m]
        d, s = O
        if d.type == X86_OP_REG and i.reg_name(d.reg) == "esp":
            raise Fail("esp")
        if d.type == X86_OP_MEM:
            t = self.mem(i, d, self.sign(i, d))
            e = self.val(i, s)
            if m == "shr":
                t = E("*(unsigned *)&" + t.t, 15)
            if m == "sub" and e.minus:
                e = e.minus
            txt = "%s %s= %s" % (t.t, op, e.t)
            if nxt.mnemonic in JCC:
                self.flush()
                self.flags = (E(txt, 1), None)
            else:
                self.emit(txt + ";")
            return
        n = i.reg_name(d.reg)
        if s.type == X86_OP_REG and s.reg == d.reg and m in ("xor", "sub"):
            self.setreg(n, E("0", val=0))
            return
        n = FULL.get(n, n)
        if s.type == X86_OP_REG and self.r.get("edx") is not None and self.r["edx"].kind == "sign" and i.reg_name(s.reg) == "edx" and n == "eax":
            # cdq; sub eax, edx; sar eax, 1            x / 2
            # cdq; xor; sub; and eax, n-1; xor; sub    x % n
            # cdq; xor; sub                            abs(x)
            K = self.at[i.address]
            w = self.ins[K : K + 5]
            q = [z.mnemonic for z in w]
            a = self.reg("eax")
            if q[:2] == ["sub", "sar"]:
                self.r["eax"] = E("%s / %d" % (a.at(13), 1 << w[1].operands[1].imm), 13); self.skip = 1
            elif q == ["xor", "sub", "and", "xor", "sub"]:
                self.r["eax"] = E("%s %% %d" % (a.at(13), w[2].operands[1].imm + 1), 13); self.skip = 4
            elif q[:2] == ["xor", "sub"]:
                self.r["eax"] = E("(%s > 0 ? %s : -%s)" % (a.at(11), a.at(4), a.at(15))); self.skip = 1
            else:
                raise Fail("sign idiom")
            self.r["edx"] = None
            self.flags = (self.r["eax"], None)
            return
        if m == "and" and s.type == X86_OP_REG is False:
            pass
        if s.type == X86_OP_IMM and m == "and" and self.r.get("edx") is not None and self.r["edx"].kind == "sign" and n == "edx":
            K = self.at[i.address]
            w = self.ins[K : K + 3]
            if [z.mnemonic for z in w] == ["and", "add", "sar"]:
                a = self.reg("eax")
                self.r["eax"] = E("%s / %d" % (a.at(13), 1 << w[2].operands[1].imm), 13)
                self.skip = 2
                self.r["edx"] = None
                self.flags = (self.r["eax"], None)
                return
            raise Fail("sign idiom")
        a = self.reg(n)
        b = self.val(i, s)
        if s.type == X86_OP_MEM and m in ("add", "and", "or", "xor", "imul"):
            self.after(a if a.sym or a.mul else a.last if a.op == m else None, b)
        if m == "sub" and a.val == 0:
            self.r[n] = E("0 - " + b.at(13), 12, neg=b)
            return
        # x / 2 * 2 of an unsigned: and r, ~1 times two less itself
        if m == "and" and b.val == -2:
            self.r[n] = E("%s & ~1" % a.at(9), 8, half=a.t, halfof=a)
            return
        if a.half and m == "add" and b.t == a.t:
            self.r[n] = E("?2half", 20, half=a.half, halfof=a.halfof, kind="2half")
            return
        if a.kind == "2half" and m == "sub" and b.half == a.half:
            self.r[n] = E("(unsigned)%s / 2 * 2" % a.halfof.at(15), 13)
            return
        if m == "sub" and b.half:
            self.r[n] = E("%s - %s" % (a.at(12), b.at(13)), 12, less=(a, b.half))
            return
        if m == "shl" and b.val is not None:
            e = self.scaled(a, 1 << b.val)
            if self.ch("s"):
                e = E("%s << %d" % (a.at(11), b.val), 11)
        elif m == "add" and a.t == b.t and s.type == X86_OP_REG:
            e = self.times(a, 2)
        elif m == "add" and b.mul and a.t == b.mul[0].t:
            e = self.times(a, b.mul[1] + 1)
        elif m == "add" and a.mul and b.t == a.mul[0].t:
            e = self.times(b, a.mul[1] + 1)
        elif m == "sub" and a.mul and b.t == a.mul[0].t:
            e = self.times(b, a.mul[1] - 1)
        elif m == "imul" and b.val is not None:
            e = E("%s * %d" % (a.at(13), b.val), 13, mul=(a, b.val))
        else:
            if b.val is not None and b.val < 0 and m in ("add", "sub"):
                op, b = {"+": "-", "-": "+"}[op], num(-b.val)
            if m == "shr":
                a = E("(unsigned)" + a.at(15), 15)
            if m in ("add", "and", "or", "xor", "imul") and s.type != X86_OP_IMM and self.ch("c"):
                a, b = b, a
            e = E("%s %s %s" % (a.at(p), op, b.at(p + 1)), p)
            e.op, e.last = m, b.sym or a.sym
        self.r[n] = e
        self.flags = (e, None)

    def call(self, i, o, nxt):
        im, B, c, cb, imp, F, T = self.x.raw
        n = None
        isimp = False
        if o.type == X86_OP_IMM:
            a = T.get(o.imm, o.imm)
            f = self.fname(a)
            n = self.x.stdcall(a) if a in F else None
        elif o.type == X86_OP_MEM and not o.mem.base and not o.mem.index and o.mem.disp in imp:
            f = imp[o.mem.disp]
            if f.startswith("#"):
                f = match.ORDINALS[int(f[1:])]
            self.imports.add(f)
            isimp = True
            n = self.x.nargs.get(f)
            if f.startswith("wsprintf"):
                n = None
        else:
            f = "((int (*)())%s)" % self.val(i, o).at(15)
            if nxt.mnemonic != "add" and self.stack:
                f = "((int (__stdcall *)())%s)" % self.val(i, o).at(15)
                n = len(self.stack)
        if n is None:
            n = 0
            if nxt.mnemonic == "add" and nxt.op_str.startswith("esp"):
                n = nxt.operands[1].imm // 4
                self.skip = 1
        if n > len(self.stack):
            raise Fail("%s wants %d arguments at %x" % (f, n, i.address))
        args = [self.stack.pop() for _ in range(n)]
        if not isimp and any(z.raw for z in args):
            old = self.protos.get(f, [None] * n)
            self.protos[f] = [z.raw or q for z, q in zip(args, old)]
        for r in ("eax", "ecx", "edx"):
            if r == "eax":
                self.flush()
            self.r[r] = None
        self.r["eax"] = E("%s(%s)" % (f, ", ".join(z.t for z in args)), call=True, imp=isimp)

    # ---- control flow ----
    def jt(self, i):
        return i.operands[0].imm if i.mnemonic[0] == "j" and i.operands and i.operands[0].type == X86_OP_IMM else None

    def cond(self, i):
        op, signed = JCC[i.mnemonic]
        a, b = self.flags
        if b is not None and b.val is None and self.ch("e"):
            a, b = b, a
            op = {"<": ">", ">": "<", "<=": ">=", ">=": "<="}.get(op, op)
        if op[0] == "s":
            return ("cmp", a, op[1:], E("0", val=0))
        if b is None:
            if op in ("==", "!="):
                return ("cmp", a, op, None)
            b = E("0", val=0)
        elif not signed and op not in ("==", "!="):
            if b.val is None and self.ch("ub"):
                b = E("(unsigned)" + b.at(15), 15)
            elif not (a.size < 4 and not a.signed) or self.ch("ua"):
                a = E("(unsigned)" + a.at(15), 15)
        if b is not None and b.val == 0 and b.kind is None and op in ("==", "!="):
            return ("cmp", a, op, None)
        return ("cmp", a, op, b)

    def snap(self):
        return dict(self.r), list(self.stack), [(e, e.used, e.t, e.p, e.mem) for e in list(self.r.values()) + self.stack if e is not None], len(self.out)

    def back(self, s):
        self.r, self.stack = dict(s[0]), list(s[1])
        for e, u, t, p, m in s[2]:
            e.used, e.t, e.p, e.mem = u, t, p, m
        del self.out[s[3] :]

    def chain(self, pc):
        """The conditional jump at pc and those that belong to the same condition:
        (condition for jumping, target, next pc)."""
        i = self.ins[self.at[pc]]
        blocks = [(self.cond(i), self.jt(i), pc + i.size, pc)]
        best, state = 1, self.snap()
        old = {id(e) for e in self.r.values()}
        q = pc + i.size
        starts = {}
        while True:
            # an expression and another jump?
            s0 = len(self.out)
            ok = True
            first = q
            while True:
                if q not in self.at or self.at[q] >= self.end:
                    ok = False
                    break
                i = self.ins[self.at[q]]
                if q != first and q in self.targets:
                    ok = False
                    break
                if i.mnemonic[0] == "j":
                    ok = i.mnemonic in JCC
                    break
                try:
                    self.skip = 0
                    self.step(i)
                except Fail:
                    ok = False
                    break
                k = self.at[q] + 1 + self.skip
                q = self.ins[k].address
                if len(self.out) != s0:
                    ok = False
                    break
            if not ok or any(e is not None and e.call and not e.used and id(e) not in old for e in self.r.values()):
                break
            T = [b[1] for b in blocks]
            if self.targets.get(first, 0) > T.count(first):
                break
            blocks.append((self.cond(i), self.jt(i), q + i.size, first))
            r = self.reduce(blocks)
            q += i.size
            if len(r) == 1:
                best, state = len(blocks), self.snap()
        self.back(state)
        return self.reduce(blocks[:best])[0][:3]

    @staticmethod
    def reduce(bl):
        bl = list(bl)
        again = True
        while again and len(bl) > 1:
            again = False
            for k in range(len(bl) - 2, -1, -1):
                (c1, t1, n1, s1), (c2, t2, n2, s2) = bl[k], bl[k + 1]
                inside = {b[1] for j, b in enumerate(bl) if j != k}
                if s2 in inside:
                    continue
                if t1 == t2:
                    m = (("or", c1, c2), t2, n2, s1)
                elif t1 == n2:
                    m = (("and", neg(c1), c2), t2, n2, s1)
                else:
                    continue
                bl[k : k + 2] = [m]
                again = True
                break
        return bl

    def block(self, pc, end, brk, cont, heads=()):
        """Statements of [pc, end)."""
        out0, self.out = self.out, []
        self.r = dict(self.r)
        stmt = pc
        first = pc
        while pc != end:
            if pc not in self.at or pc > end:
                raise Fail("ran past %x at %x" % (end, pc))
            clean = not self.stack
            if pc in self.asm:
                self.flush()
                self.out.append(("asm", self.asmtext(pc, self.asm[pc])))
                pc = stmt = self.asm[pc]
                self.fresh()
                continue
            if pc in self.gotos and clean:
                self.flush()
                self.out.append("L_%x: ;" % pc)
                self.labels.add(pc)
            i = self.ins[self.at[pc]]
            lp = self.loop(pc, end, heads) if clean and pc not in heads else None
            if lp:
                self.flush()
                pc = lp(brk, cont)
                stmt = pc
                continue
            if i.mnemonic in JCC:
                c, T, n = self.chain(pc)
                if T in heads and T in self.dohead and T == self.dohead[-1]:
                    self.flush()
                    self.docond = (c, stmt)
                    if n != end:
                        raise Fail("do at %x" % pc)
                    pc = n
                    break
                if T < n or T > end:
                    if T == self.epi or T == brk or T == cont or True:
                        # if (c) goto: this compiler would have jumped around a jump
                        raise Fail("jump out at %x" % pc)
                self.flush()
                pc = self.iff(c, n, T, end, brk, cont, heads)
                stmt = pc
                continue
            if i.mnemonic == "jmp":
                T = self.jt(i)
                n = pc + i.size
                if T is None:
                    raise Fail("table at %x" % pc)
                sw = self.switch(pc, T, end, cont, heads)
                if sw is not None:
                    pc = sw
                    continue
                if T == self.epi:
                    e = self.r.get("eax")
                    if e is not None and not e.used:
                        e.used = True
                        self.out.append("return %s;" % e.t)
                    else:
                        self.out.append("return;")
                elif T == brk:
                    self.emit("break;")
                elif T == cont:
                    self.emit("continue;")
                else:
                    self.gotos.add(T)
                    self.emit("goto L_%x;" % T)
                    self.wantgoto = True
                self.r["eax"] = None
                pc = n
                stmt = pc
                continue
            before = len(self.out)
            self.skip = 0
            self.step(i)
            pc = self.ins[self.at[pc] + 1 + self.skip].address
            if len(self.out) != before and self.r.get("eax") is not None and (self.r["eax"].used or not self.r["eax"].call):
                stmt = pc
        e = self.r.get("eax")
        res, self.out = self.out, out0
        return res

    def sub(self, *a):
        r = dict(self.r)
        for e in r.values():
            if e is not None and not e.call:
                pass
        res = self.block(*a)
        return res

    def iff(self, c, n, T, end, brk, cont, heads):
        r0 = dict(self.r)
        st = list(self.stack)
        k = self.at[T] - 1
        last = self.ins[k]
        E_ = self.jt(last) if last.mnemonic == "jmp" and last.address >= n else None
        els = E_ is not None and E_ > T and E_ <= end and E_ not in (brk, cont, self.epi)
        dead = self.ins[k - 1].mnemonic == "jmp" and last.address > n and last.address not in self.targets
        if E_ is not None and E_ == self.epi and T < end and dead:
            els, E_ = True, end             # the jump to the end of the if, sent on to where that goes
        elif E_ is not None and E_ in (cont, brk) and T < end and dead:
            els, E_ = True, end
        clean = {x: None for x in r0}
        clean = dict(r0)
        self.r = dict(r0)
        for e in self.r.values():
            if e is not None:
                e.used = True
        if els:
            a = self.block(n, last.address, brk, cont, heads)
            ea = self.r.get("eax")
            if a == [] and self.stack == st and ea is not None and not ea.used and not ea.call or \
               a == [] and ea is not None and not ea.used and ea.call and self.ins[self.at[last.address] - 1].mnemonic in ("call", "add") and self.ins[self.at[E_]].mnemonic in ("push", "mov", "test", "cmp", "add") and "eax" in self.ins[self.at[E_]].op_str:
                save = self.r
                self.r = dict(r0)
                b = self.block(T, E_, brk, cont, heads)
                eb = self.r.get("eax")
                if b == [] and eb is not None and not eb.used:
                    self.r = {"eax": E("%s ? %s : %s" % (ctext(neg(c), 4), ea.at(3), eb.at(3)), 3)}
                    return E_
                raise Fail("half a ?: at %x" % T)
            self.flushto(a)
            self.r = {x: None for x in r0}
            b = self.block(T, E_, brk, cont, heads)
            self.flushto(b)
            self.out.append(("if", ctext(neg(c)), a, b))
            pc = E_
        else:
            a = self.block(n, T, brk, cont, heads)
            self.flushto(a)
            self.out.append(("if", ctext(neg(c)), a, None))
            pc = T
        if self.stack != st:
            raise Fail("stack over a branch at %x" % n)
        self.r = {x: None for x in r0}
        return pc

    # ---- inline assembly ----
    def regions(self, marks):
        """Stretches of code around the addresses that no C statement explains: {start: end}."""
        I = self.ins
        lo, hi = self.start, self.end
        writes = lambda i: i.mnemonic[0] == "j" or i.mnemonic in ("call", "loop") or i.operands and i.operands[0].type == X86_OP_MEM and i.mnemonic not in ("cmp", "test", "push")
        jumps = [(k, i.operands[0].imm if i.mnemonic == "loop" else self.jt(i)) for k, i in enumerate(I) if self.jt(i) or i.mnemonic == "loop"]
        rs = []
        for m in marks:
            if m not in self.at or not lo <= self.at[m] < hi:
                raise Fail("asm outside")
            rs.append([self.at[m], self.at[m] + 1])
        while True:
            rs.sort()
            out = []
            for a, b in rs:
                if out and a <= out[-1][1]:
                    out[-1][1] = max(b, out[-1][1])
                else:
                    out.append([a, b])
            ok = True
            for r in out:
                a, b = r
                while a > lo and not writes(I[a - 1]) and I[a - 1].op_str[:3] != "esp" and not any(I[a].address == z and not a <= k < b for k, z in jumps):
                    a -= 1
                r[0] = a
                d = low = 0
                for i in I[a:b]:
                    d += {"push": 1, "pop": -1, "pushfd": 1, "popfd": -1, "pushf": 1, "popf": -1}.get(i.mnemonic, 0)
                    low = min(low, d)
                    j = i.operands[0].imm if i.mnemonic == "loop" else self.jt(i)
                    if j and j in self.at and j != self.epi and not a <= self.at[j] <= b:
                        r[0], r[1], ok = min(a, self.at[j]), max(b, self.at[j]), False
                if low < 0 and any(i.mnemonic == "push" for i in I[lo:a]):
                    r[0], ok = a - 1, False
                elif d > 0 and any(i.mnemonic == "pop" for i in I[b:hi]):
                    r[1], ok = b + 1, False
                for i in I[lo:hi]:
                    j = i.operands[0].imm if i.mnemonic == "loop" else self.jt(i)
                    k = self.at[i.address]
                    if j in self.at and a < self.at[j] < b and not a <= k < b:
                        r[0], r[1], ok = min(r[0], k), max(r[1], k + 1), False
            rs = out
            if ok:
                return {I[a].address: I[b].address for a, b in rs}

    def asmtext(self, a, b):
        I = self.ins[self.at[a] : self.at[b]]
        tg = {(i.operands[0].imm if i.mnemonic == "loop" else self.jt(i)) for i in I} - {None}
        o = []
        for i in I:
            if i.address in tg:
                o.append("A_%x:" % i.address)
            m, s = i.mnemonic, i.op_str
            self.cur = i.address
            if m[0] == "j" or m == "loop":
                s = ("short " if i.size == 2 and m != "loop" else "") + "A_%x" % i.operands[0].imm
                if i.operands[0].imm == self.epi:
                    raise Fail("asm leaves the function")
            elif re.search(r"(movs|stos|lods|cmps|scas)[bwd]$", m):
                s = ""
            elif m == "call":
                t = i.operands[0]
                im, B, c, cb, imp, F, T = self.x.raw
                if t.type == X86_OP_IMM:
                    s = self.fname(T.get(t.imm, t.imm))
                else:
                    raise Fail("call in asm")
            else:
                for q in i.operands:
                    if q.type == X86_OP_MEM:
                        mm = q.mem
                        r = [i.reg_name(z) for z in (mm.base, mm.index) if z]
                        if r and r[0] == "ebp" and mm.scale == 1:
                            k = mm.disp
                            if k > 0:
                                n = "a%d" % ((k - 4) // 4)
                                off = k & 3
                            else:
                                while k not in self.vars:
                                    k -= 1
                                    if k < -self.frame - 4:
                                        raise Fail("local")
                                n, off = self.vars[k][0], mm.disp - k
                            t = n + ("[%d]" % off if off else "") + ("[%s]" % r[1] if len(r) > 1 else "")
                        elif 0x430000 <= mm.disp < 0x480000:
                            n = self.gname(mm.disp)
                            ty, arr = self.G.get(mm.disp, ((4, 1), False))
                            self.globals.setdefault(n, (mm.disp, ty, arr))
                            x = "%s*%d" % (i.reg_name(mm.index), mm.scale) if mm.index else ""
                            t = n + ("[%s]" % " + ".join(z for z in (i.reg_name(mm.base) if mm.base else "", x) if z) if r else "")
                        else:
                            continue
                        s = re.sub(r"(ds:)?\[[^\]]*\]", lambda z: (z[1] or "") + t, s, count=1)
                    elif q.type == X86_OP_IMM and 0x433000 <= q.imm < 0x470000:
                        n = self.gname(q.imm)
                        ty, arr = self.G.get(q.imm, ((4, 1), False))
                        self.globals.setdefault(n, (q.imm, ty, arr))
                        s = s.replace(hex(q.imm), "offset " + n)
            o.append("    " + (m + " " + s).strip())
        if b in tg:
            o.append("A_%x:" % b)
        return o

    def flushto(self, l):
        o, self.out = self.out, l
        self.flush()
        self.out = o

    def loop(self, pc, end, heads):
        i = self.ins[self.at[pc]]
        T = self.jt(i) if i.mnemonic == "jmp" else None
        if T and T > pc:
            I = pc + i.size
            J = [j for j in self.backs.get(I, []) if T <= j < end and self.ins[self.at[j]].mnemonic == "jmp"]
            if J and I not in heads:
                J = max(J)
                return lambda b, c: self.for_(I, T, J, heads)
        J = [j for j in self.backs.get(pc, []) if j < end]
        if not J:
            return None
        J = max(J)
        if self.ins[self.at[J]].mnemonic == "jmp":
            return lambda b, c: self.while_(pc, J, heads)
        return lambda b, c: self.do_(pc, J, heads)

    def test_at(self, pc, X, J):
        """A loop's condition at pc that leaves for X: (text, pc of the body)."""
        o, self.out = self.out, []
        s = self.snap()
        q = pc
        try:
            while self.ins[self.at[q]].mnemonic[0] != "j":
                self.skip = 0
                self.step(self.ins[self.at[q]])
                q = self.ins[self.at[q] + 1 + self.skip].address
                if self.out or q in self.targets:
                    self.back(s)
                    return None
            if self.ins[self.at[q]].mnemonic in JCC:
                c, T, n = self.chain(q)
                if T == X:
                    return ctext(neg(c)), n
            self.back(s)
            return None
        except Fail:
            self.back(s)
            return None
        finally:
            self.out = o

    def fresh(self):
        self.r = {k: None for k in ("eax", "ebx", "ecx", "edx", "esi", "edi")}

    def for_(self, I, C, J, heads):
        X = J + self.ins[self.at[J]].size
        self.fresh()
        inc = self.block(I, C, None, None, heads + (I,))
        self.flushto(inc)
        self.fresh()
        t = self.test_at(C, X, J)
        cond, b = t if t else ("", C)
        self.fresh()
        body = self.block(b, J, X, I, heads + (I,))
        self.flushto(body)
        self.fresh()
        if any(not isinstance(z, str) or not z.endswith(";") or z.startswith(("return", "break", "goto", "continue")) for z in inc):
            raise Fail("for step at %x" % I)
        init = ""
        if self.out and isinstance(self.out[-1], str) and re.match(r"[^=(]*[^=<>!]=[^=]", self.out[-1]) and not self.out[-1].startswith(("return", "L_")):
            init = self.out.pop()[:-1]
        self.out.append(("for", "%s; %s; %s" % (init, cond, ", ".join(z[:-1] for z in inc)), body))
        return X

    def while_(self, pc, J, heads):
        X = J + self.ins[self.at[J]].size
        self.fresh()
        t = self.test_at(pc, X, J)
        cond, b = t if t else ("1", pc)
        self.fresh()
        body = self.block(b, J, X, pc, heads + (pc,))
        self.flushto(body)
        self.fresh()
        self.out.append(("while", cond, body))
        return X

    def do_(self, pc, J, heads):
        X = J + self.ins[self.at[J]].size
        cont = None
        for k in range(2):
            self.fresh()
            self.dohead.append(pc)
            save = set(self.gotos)
            try:
                body = self.block(pc, X, X, cont, heads + (pc,))
            finally:
                self.dohead.pop()
            c, at = self.docond
            if at == cont or k:
                break
            cont = at
            self.gotos = save
        self.fresh()
        self.out.append(("do", ctext(c), body))
        return X

    def switch(self, pc, D, end, cont, heads):
        """x = value (a temporary); jmp D; cases; D: compares and a table."""
        if D not in self.at or D <= pc or D > end or not self.out or not isinstance(self.out[-1], str):
            return None
        k0 = self.at[pc] - 1
        p = self.ins[k0]
        if p.mnemonic != "mov" or p.operands[0].type != X86_OP_MEM or p.reg_name(p.operands[0].mem.base or 0) != "ebp":
            return None
        tmp = p.operands[0].mem.disp
        mine = lambda i, n=0: len(i.operands) > n and i.operands[n].type == X86_OP_MEM and i.reg_name(i.operands[n].mem.base or 0) == "ebp" and i.operands[n].mem.disp == tmp and not i.operands[n].mem.index
        inside = lambda a: a in self.at and (mine(self.ins[self.at[a]]) and self.ins[self.at[a]].mnemonic in ("cmp", "sub", "dec") or self.ins[self.at[a]].mnemonic == "mov" and mine(self.ins[self.at[a]], 1))
        if not inside(D):
            return None
        const, ends = {0}, set()

        def go(v):
            """Where the value v ends up, and whether by its own je."""
            t, base, k, last = v, 0, self.at[D], None
            for _ in range(200):
                i = self.ins[k]
                m = i.mnemonic
                ends.add(i.address + i.size)
                if m in ("sub", "add") and mine(i) or m in ("dec", "inc") and mine(i):
                    d = i.operands[1].imm if m in ("sub", "add") else 1
                    if m in ("add", "inc"):
                        d = -d
                    t, base, last = t - d, base + d, 0
                    const.add(base)
                elif m == "cmp" and mine(i):
                    last = i.operands[1].imm
                    const.add(last + base)
                elif m in JCC:
                    u = lambda z: z & 0xFFFFFFFF
                    yes = {"je": t == last, "jne": t != last, "jl": t < last, "jle": t <= last, "jg": t > last, "jge": t >= last,
                           "jb": u(t) < u(last), "jbe": u(t) <= u(last), "ja": u(t) > u(last), "jae": u(t) >= u(last)}.get(m)
                    if yes is None:
                        raise Fail("switch at %x" % i.address)
                    if yes:
                        if not inside(self.jt(i)):
                            return self.jt(i), m == "je"
                        k = self.at[self.jt(i)]
                        continue
                elif m == "jmp" and self.jt(i):
                    if not inside(self.jt(i)):
                        return self.jt(i), False
                    k = self.at[self.jt(i)]
                    continue
                elif m == "jmp":
                    e, tab = self.x.table(self.ins[: k + 1])
                    ends.add(e)
                    const.update(range(base, base + len(tab)))
                    return tab[t], False
                elif not (m == "mov" and mine(i, 1) or m in ("xor", "mov")):
                    raise Fail("switch at %x: %s" % (i.address, m))
                k += 1
            raise Fail("switch at %x" % pc)

        default = go(1 << 30)[0]
        done, cases, own = set(), {}, []
        while True:
            more = {v + d for v in const for d in (-1, 0, 1)} - done
            if not more:
                break
            for v in sorted(more):
                cases[v] = go(v)
                done.add(v)
        X = max(ends)
        if go(-(1 << 30))[0] != default:
            raise Fail("switch at %x: no default" % pc)
        own = sorted(v for v, (t, je) in cases.items() if t == default and je)
        cases = {v: t for v, (t, je) in cases.items() if t != default}
        self.flush()
        st = self.out.pop()
        m = re.match(r".*? = (.*);$", st)
        self.temps.add(tmp)
        starts = collections.defaultdict(list)
        for v, t in sorted(cases.items()):
            starts[t].append("case %s:" % num(v).t)
        if default is not None and default != X:
            starts[default].append("default:")
        body = pc + self.ins[self.at[pc]].size
        # "case 1: break;" and "default: break;": a jump that nothing leads to
        last = self.ins[self.at[D] - 1]                         # always there, after whatever the last case ends with
        if last.mnemonic != "jmp" or self.jt(last) != X and self.jt(last) not in (self.jt(self.ins[self.at[X]]) if X in self.at else None, cont, self.epi):
            raise Fail("switch end at %x" % pc)
        stop = last.address
        idle = [i.address for q, i in zip(self.ins, self.ins[1:]) if body <= i.address < stop and i.mnemonic == "jmp" and q.mnemonic == "jmp"
                and self.jt(i) == self.jt(last) and i.address not in starts and i.address not in self.targets]
        if default == X:
            for q in idle:
                starts[q] = ["default:"] if q == idle[-1] and (not own or len(idle) > 1) else ["case %s:" % num(own.pop(0)).t] if own else []
                if not starts[q]:
                    del starts[q]
            if own and idle and idle[0] in starts:
                starts[idle[0]] += ["case %s:" % num(v).t for v in own]
        pts = sorted(starts)
        res = []
        if pts and pts[0] != body:
            raise Fail("switch body at %x" % pc)
        if any(t >= D for t in pts if t != X):
            raise Fail("switch case out of the body at %x" % pc)
        if X in starts:
            pts.remove(X)
        for t, z in zip(pts, pts[1:] + [stop]):
            self.fresh()
            b = self.block(t, z, self.jt(last), cont, heads)
            self.flushto(b)
            res.append((starts[t], b))
        if X in starts:
            res[-1][1].append("break;")
            res.append((starts[X], []))
        self.fresh()
        self.out.append(("switch", m[1], res))
        return X

    def run(self):
        """C source."""
        marks = {i.address for i in self.ins[self.start : self.end]
                 if i.mnemonic in ("loop", "cld", "std", "rcr", "pushfd", "popfd", "pushf", "popf", "pop", "xchg", "cli") or re.match(r"(rep\w* )?(movs|stos|lods|cmps|scas)[bwd]$", i.mnemonic)}
        self.marks = marks
        for attempt in range(120):
            self.asm = self.regions(marks) if marks else {}
            self.layout()
            self.fresh()
            self.stack, self.out, self.dohead, self.flags, self.skip = [], [], [], None, 0
            self.globals, self.funcs, self.imports, self.notes, self.order, self.sites, self.protos = {}, {}, set(), [], [], {}, {}
            before = set(self.temps), set(self.gotos)
            self.labels = set()
            self.targets = collections.Counter()
            self.backs = collections.defaultdict(list)
            inasm = {i.address for a, b in self.asm.items() for i in self.ins[self.at[a] : self.at[b]]}
            for i in self.ins:
                t = self.jt(i)
                if t and i.address not in inasm:
                    self.targets[t] += 1
                    if t <= i.address:
                        self.backs[t].append(i.address)
            try:
                r = self.block(self.ins[self.start].address, self.epi, None, None)
                self.flushto(r)
                if self.stack:
                    raise Fail("stack left")
            except Fail as e:
                if e.at is None or e.at in marks or e.at in inasm:
                    raise
                marks.add(e.at)
                continue
            if before == (self.temps, self.gotos):
                break
        if self.gotos - self.labels:
            raise Fail("no place for a label")
        return self.text(r)

    def sorted(self, names, edges):
        """names in the given order, changed as little as the pairs (earlier, later) ask."""
        after = collections.defaultdict(set)

        def reach(a, b):
            return a == b or any(reach(z, b) for z in after[a])

        for a, b in edges:
            if a in names and b in names and not reach(b, a):
                after[a].add(b)
        out, left = [], list(names)
        while left:
            for n in left:
                if not any(n in after[z] for z in left if z != n):
                    break
            out.append(n)
            left.remove(n)
        return out

    def text(self, r):
        o = []
        a = self.a
        for n in self.notes:
            o.append("// " + n.replace("\n", " ").replace("\r", ""))
        if self.imports:
            o.append("#include <windows.h>")
        if self.imports & {"mciSendCommandA", "sndPlaySoundA", "timeGetTime", "mciSendStringA", "waveOutOpen", "mciGetErrorStringA"} or any(z.startswith(("mci", "wave", "mmio", "time", "joy", "midi", "aux", "PlaySound", "snd")) for z in self.imports):
            o.append("#include <mmsystem.h>")
        if "InitCommonControls" in self.imports:
            o.append("#include <commctrl.h>")
        o.append("")
        me = self.x.names.get(a) or "sub_%06x" % a
        for n, v in sorted(self.funcs.items(), key=lambda z: z[1]):
            if v != a:
                o.append("// SYMBOL 0x%06X %s" % (v, n))
        for n, (v, t, arr) in sorted(self.globals.items(), key=lambda z: z[1][0]):
            o.append("// SYMBOL 0x%06X %s" % (v, n))
        o.append("")
        for n, v in sorted(self.funcs.items(), key=lambda z: z[1]):
            if v != a:
                p = self.x.stdcall(v) if v in self.x.F else None
                o.append("int %s%s(%s);" % ("__stdcall " if p else "", n, ", ".join({None: "int", 1: "char", 2: "short"}[z] for z in self.protos.get(n, []))))
        if self.choice.get(("pad", 0)):
            o.append("extern int %s;     // moves the symbols that follow in the compiler's memory" % ", ".join("pad%d" % z for z in range(self.choice["pad", 0])))
        for n in self.sorted([n for n, v in sorted(self.globals.items(), key=lambda z: z[1][0])], self.order):
            v, t, arr = self.globals[n]
            o.append("extern %s %s%s;" % (TY[t], n, "[]" if arr else ""))
        o.append("")
        ps = ", ".join("%s a%d" % (TY[(4, 0) if self.choice.get(("ty", "a%d" % (k + 1))) and self.args[8 + 4 * k][0] == 4 else self.args[8 + 4 * k]], k + 1) for k in range(self.nargs)) or "void"
        o.append("// FUNCTION 0x%06X" % a)
        o.append("int %s%s(%s)" % ("__stdcall " if self.ret else "", me, ps))
        o.append("{")
        byname = {self.vars[d][0]: self.vars[d] for d in self.decl}
        # Locals that must come before the arguments do so when the compiler's memory for symbols starts
        # over between the two, which the padding arranges: those go last.
        L, H, args = set(), set(), {"a%d" % (k + 1) for k in range(self.nargs)}
        for _ in range(len(byname) + 1):
            for p, q in self.order:
                if p in byname and q in args | L:
                    L.add(p)
                if q in byname and p in args | H:
                    H.add(q)
        H, L = H - L, L - H
        names = [self.vars[d][0] for d in self.decl]
        rank = lambda n: 0 if n in H else 2 if n in L else 1
        edges = self.bucket + [e for e in self.order if not (e[0] in L and e[1] not in L)]
        for nm in self.sorted(sorted(names, key=rank), edges):
            nm, size, t, arr = byname[nm]
            o.append("    %s %s%s;" % (TY[t], nm, "[%d]" % (size // t[0]) if arr else ""))
        if self.decl:
            o.append("")
        self.lines(r, 1, o)
        o.append("}")
        return "\n".join(o) + "\n"

    def lines(self, r, d, o):
        s = "    " * d
        for z in r:
            if isinstance(z, str):
                o.append((s if not z.startswith("L_") else "") + z)
            elif z[0] == "if":
                o.append(s + "if (%s) {" % z[1])
                self.lines(z[2], d + 1, o)
                e = z[3]
                while e is not None and len(e) == 1 and not isinstance(e[0], str) and e[0][0] == "if":
                    o.append(s + "} else if (%s) {" % e[0][1])
                    self.lines(e[0][2], d + 1, o)
                    e = e[0][3]
                if e is not None:
                    o.append(s + "} else {")
                    self.lines(e, d + 1, o)
                o.append(s + "}")
            elif z[0] in ("for", "while"):
                o.append(s + "%s (%s) {" % (z[0], z[1]))
                self.lines(z[2], d + 1, o)
                o.append(s + "}")
            elif z[0] == "asm":
                o.append(s + "__asm {")
                o += [s + "    " + q for q in z[1]]
                o.append(s + "}")
            elif z[0] == "do":
                o.append(s + "do {")
                self.lines(z[2], d + 1, o)
                o.append(s + "} while (%s);" % z[1])
            elif z[0] == "switch":
                o.append(s + "switch (%s) {" % z[1])
                for c, b in z[2]:
                    for q in c:
                        o.append(s + q)
                    self.lines(b or [";"], d + 1, o)
                o.append(s + "}")


# names by bucket, for functions with more than 16 locals
NAMES = [[z for z in (c, chr(ord(c) + 16), c.upper(), chr(ord(c) - 16)) if z.isalpha()] for c in LETTERS]


PADS = 18       # the order of symbols in memory repeats after about 17 more declarations


def score(codes, x, a, name):
    """(addresses of the instructions that differ, share that is the same)"""
    code, va = codes[name]
    im, B, c, cb, imp, F, T = x.raw

    def norm(b):
        return [(i.address, i.mnemonic + (" " + i.op_str if not (i.mnemonic[0] == "j" and i.operands and i.operands[0].type == X86_OP_IMM) else ""))
                for i in x.md.disasm(b, a)]
    A, C = norm(c[a - cb : F[a] - cb]), norm(code)
    s = difflib.SequenceMatcher(None, [q[1] for q in A], [q[1] for q in C], autojunk=False)
    bad = []
    for op, i, j, k, l in s.get_opcodes():
        if op != "equal":
            bad += [z[0] for z in A[i : max(j, i + 1)]]
    return bad, s.ratio()


def attempt(job):
    path, vc, a, tries, secs = job
    global X
    try:
        X
    except NameError:
        X = Exe(path, vc)
    ex = match.Exe(path)
    t0 = time.time()
    seen = {}

    def go(ch):
        d = Draft(X, a, ch)
        t = d.run()
        if t in seen:
            return seen[t] + (d,)
        ok, at, pct, msg = check(ex, X, vc, a, t)
        seen[t] = ok, at, pct, msg, t
        return ok, at, pct, msg, t, d

    try:
        best = go({})
    except Fail as e:
        return a, False, 0, None, str(e)
    except Exception as e:
        return a, False, 0, None, "%s: %s" % (type(e).__name__, e)
    ch, n = {}, 0
    out = lambda: n > tries or time.time() - t0 > secs
    more = lambda r: r[0] or r[2] > best[2]
    pads = False
    while not best[0] and not out():
        d, bad, old = best[5], best[1], best[2]
        if not pads:                # which stretch of memory the symbols fall in
            pads = True
            for v in range(1, PADS + 1):
                n += 1
                if out():
                    break
                r = go({**ch, ("pad", 0): v})
                if more(r):
                    best, ch = r, {**ch, ("pad", 0): v}
                if r[0]:
                    break
            continue
        near = []
        for k, (alts, ads) in d.sites.items():
            w = [min(abs(z - at) for at in bad) for z in ads] if bad else []
            if w and min(w) < 40:
                near.append((min(w), str(k), k, alts))
        near.sort(key=lambda z: z[:2])
        for _, _, k, alts in near:
            for v in range(alts):
                if v != ch.get(k, 0):
                    n += 1
                    if out() or best[0]:
                        break
                    try:
                        r = go({**ch, k: v})
                    except Exception:
                        continue
                    if more(r):
                        best, ch = r, {**ch, k: v}
        if best[2] == old:
            break
        pads = False
    bad = best[1]
    return a, best[0], int(100 * best[2]), best[4], best[3] if not bad else "%d differ from %x, %d tries. %s" % (len(bad), bad[0], n, best[3])


def check(ex, x, vc, a, text):
    import io, contextlib, tempfile
    with tempfile.TemporaryDirectory() as td:
        n = re.search(r"// FUNCTION \w+\n[^\n(]*?(\w+)\(", text)[1]
        p = os.path.join(td, "d.c")
        open(p, "w", encoding="utf-8").write(text)
        f, codes = io.StringIO(), {}
        with contextlib.redirect_stdout(f):
            good, total, by = match.run([p], vc, ex, None, codes=codes)
        s = f.getvalue()
        e = re.search(r"error [^\n]*", s)
        if e or n not in codes:
            return False, [], -1, e[0] if e else s[-100:]
        m = re.search(r"(unknown symbol|data differs).*", s)
        return (bool(good), *score(codes, x, a, n), m[0][:90] if m else "")


if __name__ == "__main__":
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("--vc", default=os.environ.get("MSVC410"))
    ap.add_argument("--exe", default=os.environ.get("SAORIN_EXE"))
    ap.add_argument("--keep", action="store_true")
    ap.add_argument("--tries", type=int, default=400, help="variants to compile for one function")
    ap.add_argument("--secs", type=float, default=60)
    ap.add_argument("--best", help="put the closest draft of those that do not match in this directory")
    ap.add_argument("addresses", nargs="*")
    a = ap.parse_args()
    if not a.exe or not a.vc:
        ap.error("need --exe and --vc (or SAORIN_EXE / MSVC410)")
    x = Exe(a.exe, a.vc)
    todo = [int(z, 16) for z in a.addresses] or [f for f in sorted(x.F) if f not in x.done and f < 0x42ACD0]
    if not a.keep:
        for f in todo:
            print(Draft(x, f).run())
        sys.exit()
    os.makedirs(AUTO, exist_ok=True)
    good = n = 0
    with concurrent.futures.ProcessPoolExecutor() as ex:
        for f, ok, pct, t, why in ex.map(attempt, [(a.exe, a.vc, f, a.tries, a.secs) for f in todo]):
            if ok:
                good += 1
                n += x.F[f] - f
                nm = re.search(r"// FUNCTION \w+\n[^\n(]*?(\w+)\(", t)[1]
                open(os.path.join(AUTO, "%06X_%s.c" % (f, nm)), "w", encoding="utf-8").write(t)
            else:
                if a.best and t:
                    open(os.path.join(a.best, "%06X.c" % f), "w", encoding="utf-8").write(t)
                print("%06X %5d  %3d%%  %s" % (f, x.F[f] - f, pct, why), flush=True)
    print("%d of %d drafts match, %d bytes" % (good, len(todo), n))
