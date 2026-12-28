"""Disassembly of SAORIN.EXE with the names from symbols/, match/ and src/auto/ filled in.
  python3 tools/asm.py --exe SAORIN.EXE --todo             functions nobody has written yet: address, size
  python3 tools/asm.py --exe SAORIN.EXE 408620 40D9B0 ...  disassemble these
  python3 tools/asm.py --exe SAORIN.EXE --todo 120 260     disassemble unwritten functions of 120-260 bytes
Needs: pip install capstone pefile"""
import sys,re,struct,glob,os,csv,argparse
import pefile
from capstone import Cs,CS_ARCH_X86,CS_MODE_32
ROOT=os.path.dirname(os.path.dirname(os.path.abspath(__file__)))

def names():
    """(address -> name, addresses that already have source)"""
    N,done={},set()
    for l in open(ROOT+'/symbols/crt.txt'):
        a,n=l.split()[:2];N[int(a,16)]=n;done.add(int(a,16))
    for f in glob.glob(ROOT+'/symbols/*.csv'):
        for r in csv.reader(open(f,encoding='utf-8')):
            if r and r[0].startswith('0x'):N[int(r[0],16)]=r[1]
    for f in glob.glob(ROOT+'/src/auto/*.c')+glob.glob(ROOT+'/match/*.c'):
        t=open(f,encoding='utf-8').read()
        for a,n in re.findall(r'// SYMBOL (0x[0-9A-F]+) (\w+)',t):N[int(a,16)]=n
        for a,n in re.findall(r'// FUNCTION (0x[0-9A-F]+)[^\n]*\n[^\n(]*?(\w+)\(',t):N[int(a,16)]=n;done.add(int(a,16))
    return N,done

def load(e):
    pe=pefile.PE(e);im=pe.get_memory_mapped_image();B=pe.OPTIONAL_HEADER.ImageBase;s=pe.sections[0]
    c=im[s.VirtualAddress:s.VirtualAddress+s.Misc_VirtualSize];cb=B+s.VirtualAddress
    imp={i.address:i.name.decode() if i.name else '#%d'%i.ordinal for x in pe.DIRECTORY_ENTRY_IMPORT for i in x.imports}
    # a debug build: every function opens the same way and the files follow each other
    st=[cb+m.start() for m in re.finditer(rb'\x55\x8b\xec(?:\x83\xec.|\x81\xec....)?\x53\x56\x57',c,re.S)]
    F={}
    for a,z in zip(st,st[1:]+[cb+len(c)]):
        # code in between that opens differently (WinMain-style frames, runtime) ends at its padding
        while c[z-cb-1]==0xcc and z>a+1:z-=1
        F[a]=z
    # calls go through a table of jumps: give each entry the address behind it
    T={};a=0
    while c[a]!=0xe9:a+=1
    while c[a]==0xe9:T[cb+a]=cb+a+5+struct.unpack_from('<i',c,a+1)[0];a+=5
    return im,B,c,cb,imp,F,T

def dis(E,a,N):
    im,B,c,cb,imp,F,T=E;out=[]
    for i in Cs(CS_ARCH_X86,CS_MODE_32).disasm(c[a-cb:F[a]-cb],a):
        t=i.op_str
        for h in set(re.findall(r'0x[0-9a-f]{6}\b',t)):
            v=int(h,16)
            if v in T:v=T[v];t=t.replace(h,"%#x"%v);h="%#x"%v
            if v in imp:t=t.replace(h,imp[v])
            elif v in N:t=t.replace(h,N[v])
            elif i.mnemonic in('push','mov') and 0x13000<=v-B<0x1d000:
                q=im[v-B:v-B+40].split(b'\0')[0]
                if len(q)>3 and all(32<=k<127 or k>0x80 for k in q):t+=' ;"'+q.decode('cp932','replace')+'"'
        out.append('%x %s %s'%(i.address,i.mnemonic,t.replace('dword ptr ','').replace('word ptr','w').replace('byte ptr','b')))
    return out

if __name__=='__main__':
    p=argparse.ArgumentParser(description=__doc__,formatter_class=argparse.RawDescriptionHelpFormatter)
    p.add_argument('--exe',default=os.environ.get('SAORIN_EXE'));p.add_argument('--todo',action='store_true');p.add_argument('args',nargs='*')
    a=p.parse_args()
    if not a.exe:p.error('need --exe (or SAORIN_EXE)')
    E=load(a.exe);N,done=names();F=E[5]
    if a.todo:
        T=[(x,z-x) for x,z in sorted(F.items()) if x not in done and x<0x42acd0]
        if not a.args:
            for x,n in T:print('%06X %5d %s'%(x,n,N.get(x,'')))
            print(len(T),'functions',sum(n for _,n in T),'bytes');sys.exit()
        lo,hi=map(int,a.args);A=[x for x,n in T if lo<=n<=hi]
    else:A=[int(x,16) for x in a.args]
    for x in A:print('## %06X %s %d bytes'%(x,N.get(x,''),F[x]-x));print('\n'.join(dis(E,x,N)))
