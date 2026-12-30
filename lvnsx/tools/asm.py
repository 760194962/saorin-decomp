"""Disassembly of LVNSX.EXE with the names from symbols/ and match/ filled in.
  python3 tools/asm.py --exe LVNSX.EXE --todo             functions nobody has written yet: address, size
  python3 tools/asm.py --exe LVNSX.EXE 408620 40D9B0 ...  disassemble these
  python3 tools/asm.py --exe LVNSX.EXE --todo 120 260     disassemble unwritten functions of 120-260 bytes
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
    for f in glob.glob(ROOT+'/match/*.c'):
        t=open(f,encoding='utf-8').read()
        for a,n in re.findall(r'// SYMBOL (0x[0-9A-F]+) (\w+)',t):N[int(a,16)]=n
        for a,n in re.findall(r'// FUNCTION (0x[0-9A-F]+)[^\n]*\n[^\n(]*?(\w+)\(',t):N[int(a,16)]=n;done.add(int(a,16))
    return N,done

def load(e):
    pe=pefile.PE(e);im=pe.get_memory_mapped_image();B=pe.OPTIONAL_HEADER.ImageBase;s=pe.sections[0]
    c=im[s.VirtualAddress:s.VirtualAddress+s.Misc_VirtualSize];cb=B+s.VirtualAddress
    imp={i.address:i.name.decode() if i.name else '#%d'%i.ordinal for x in pe.DIRECTORY_ENTRY_IMPORT for i in x.imports}
    calls={cb+m.start()+5+int.from_bytes(c[m.start()+1:m.start()+5],'little',signed=True) for m in re.finditer(rb'\xe8',c)}
    st={cb,B+pe.OPTIONAL_HEADER.AddressOfEntryPoint}|{t for t in calls if cb<=t<cb+len(c) and t%16==0}
    st|={cb+i for i in range(16,len(c),16) if c[i-1] in(0x90,0xcc,0xc3) and c[i] not in(0x90,0xcc)}
    ptr={x for x in st if im.find(struct.pack('<I',x))>=0}
    L=sorted(st);F={};k=0
    while k<len(L):
        a=L[k];j=k+1   # starts that are only aligned loops belong to the function before
        while j<len(L) and L[j] not in calls and L[j] not in ptr and c[L[j]-cb-1]!=0xcc:j+=1
        z=L[j] if j<len(L) else cb+len(c)
        while c[z-cb-1] in(0xcc,0x90) and z>a+1:z-=1
        F[a]=z;k=j
    return im,B,c,cb,imp,F

def dis(E,a,N):
    im,B,c,cb,imp,F=E;out=[]
    for i in Cs(CS_ARCH_X86,CS_MODE_32).disasm(c[a-cb:F[a]-cb],a):
        t=i.op_str
        for h in set(re.findall(r'0x[0-9a-f]{6}\b',t)):
            v=int(h,16)
            if v in imp:t=t.replace(h,imp[v])
            elif v in N:t=t.replace(h,N[v])
            elif i.mnemonic in('push','mov') and 0x13000<=v-B<0x1d000:
                q=im[v-B:v-B+40].split(b'\0')[0]
                if len(q)>3 and all(32<=k<127 or k>0x80 for k in q):t+=' ;"'+q.decode('cp932','replace')+'"'
        out.append('%x %s %s'%(i.address,i.mnemonic,t.replace('dword ptr ','').replace('word ptr','w').replace('byte ptr','b')))
    return out

if __name__=='__main__':
    p=argparse.ArgumentParser(description=__doc__,formatter_class=argparse.RawDescriptionHelpFormatter)
    p.add_argument('--exe',default=os.environ.get('LVNSX_EXE'));p.add_argument('--todo',action='store_true');p.add_argument('args',nargs='*')
    a=p.parse_args()
    if not a.exe:p.error('need --exe (or LVNSX_EXE)')
    E=load(a.exe);N,done=names();F=E[5]
    if a.todo:
        T=[(x,z-x) for x,z in sorted(F.items()) if x not in done and x<0x410c80]
        if not a.args:
            for x,n in T:print('%06X %5d %s'%(x,n,N.get(x,'')))
            print(len(T),'functions',sum(n for _,n in T),'bytes');sys.exit()
        lo,hi=map(int,a.args);A=[x for x,n in T if lo<=n<=hi]
    else:A=[int(x,16) for x in a.args]
    for x in A:print('## %06X %s %d bytes'%(x,N.get(x,''),F[x]-x));print('\n'.join(dis(E,x,N)))
