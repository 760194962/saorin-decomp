"""What tools/lift.py and the port need to know of LVNSX.EXE besides its code: writes <dir>/program.h (addresses),
<dir>/imports.h (import table) and <dir>/roots.txt (functions reached by address).  Use the unpatched exe: the
_inmm music patch changes names in the import table, nothing else.
  python3 tools/lvnsx_setup.py <exe> <dir>"""
import struct, sys
import pefile
from capstone import CS_ARCH_X86, CS_MODE_32, Cs
from capstone.x86 import X86_OP_IMM

exe, out = sys.argv[1:3]
pe = pefile.PE(exe)
base = pe.OPTIONAL_HEADER.ImageBase
im = pe.get_memory_mapped_image()
text = pe.sections[0]
lo, hi = base + text.VirtualAddress, base + text.VirtualAddress + text.Misc_VirtualSize
entry = base + pe.OPTIONAL_HEADER.AddressOfEntryPoint
slots = [(i.address, i.name.decode()) for d in pe.DIRECTORY_ENTRY_IMPORT for i in d.imports]

# a function's address is a constant in an instruction that is no jump or call, or a value in the data; addresses
# in the code that no instruction holds belong to jump tables
relocs = {r.rva + base for b in pe.DIRECTORY_ENTRY_BASERELOC for r in b.entries if r.type == 3}
roots = {entry}
for r in relocs:
    v = struct.unpack_from("<I", im, r - base)[0]
    if lo <= v < hi and not lo <= r < hi:
        roots.add(v)
md = Cs(CS_ARCH_X86, CS_MODE_32)
md.detail = True
md.skipdata = True
for i in md.disasm(im[lo - base:hi - base], lo):
    if i.id and i.mnemonic in ("push", "mov") and any(a in relocs for a in range(i.address + 1, i.address + i.size - 3)):
        o = i.operands[-1]
        if o.type == X86_OP_IMM and lo <= o.imm & 0xffffffff < hi:
            roots.add(o.imm & 0xffffffff)

open(out + "/roots.txt", "w").write(" ".join("%x" % r for r in sorted(roots)) + "\n")
open(out + "/imports.h", "w").write("/* The import table of LVNSX.EXE: X(address, function) */\n"
                                    + "".join("X(0x%xu, %s)\n" % s for s in slots))
open(out + "/program.h", "w").write("/* Addresses in LVNSX.EXE, written by tools/lvnsx_setup.py */\n"
    "#define RC_IAT_LO 0x%xu\n#define RC_IAT_HI 0x%xu\n#define RC_ENTRY 0x%xu\n#define RC_IMG_SIZE 0x%xu\n"
    % (min(slots)[0], max(slots)[0] + 4, entry, pe.OPTIONAL_HEADER.SizeOfImage))
