"""Settle near misses. In a source file write alternatives as  @{a@|b@|c@}  ; every combination is
compiled, each with 0..N unused declarations ahead of the function (what the compiler has seen
before changes its register choice). The first exact match is written back; without one the
closest version is kept and reported.
  python3 tools/vary.py --vc MSVC400 --exe SIZUKU.EXE [--ctx 40] [--max 3000] match/x.c [function ...]"""
import argparse,os,re,sys,random,itertools,tempfile,contextlib,io,difflib
from concurrent.futures import ThreadPoolExecutor
sys.path.insert(0,os.path.dirname(os.path.abspath(__file__)))
import match
P=argparse.ArgumentParser();P.add_argument('--vc',required=True);P.add_argument('--exe',required=True)
P.add_argument('--ctx',type=int,default=24);P.add_argument('--max',type=int,default=1500);P.add_argument('--flags');P.add_argument('file');P.add_argument('names',nargs='*')
ALT=re.compile(r'@\{(.*?)@\}',re.S)
def split(text):
    i=[m.start() for m in re.finditer(r'^// FUNCTION ',text,re.M)]+[len(text)]
    return text[:i[0]],[text[a:b] for a,b in zip(i,i[1:])]
def name(b): return re.search(r'// FUNCTION 0x[0-9A-F]+[^\n]*\n(?:static |extern )?[^\n(]*?(\w+)\(',b)[1]
def pick(b,c):
    it=iter(c);return ALT.sub(lambda m:m[1].split('@|')[next(it)],b)
def ctx(b,n):
    if not n:return b
    h,r=b.split('\n',1);return h.replace('// FUNCTION','extern int '+','.join('ctx_%s_%d'%(name(b),k) for k in range(n))+';\n// FUNCTION')+'\n'+r
def first(t): return ALT.sub(lambda m:m[1].split('@|')[0],t)
def main():
    a=P.parse_args();exe=match.Exe(a.exe);src=open(a.file,encoding='utf-8').read();head,bl=split(src)
    for k,b in enumerate(bl):
        n=name(b)
        if a.names and n not in a.names:continue
        g=[len(m[1].split('@|')) for m in ALT.finditer(b)];combos=list(itertools.product(*map(range,g)))
        random.seed(1);random.shuffle(combos)
        def one(j):
            c,x=j;body=ctx(pick(b,c),x);td=tempfile.mkdtemp();p=td+'/v.c'
            t=head+first(''.join(bl[:k]))+body   # the real code ahead of it: that is what the compiler has seen
            for q in bl[k+1:]: # keep addresses of the neighbours
                t='// SYMBOL %s %s\n'%(re.search(r'0x[0-9A-F]+',q)[0],name(q))+t if q is not b else t
            for f in os.listdir(os.path.dirname(a.file)):
                if f.endswith('.h'):open(td+'/'+f,'w').write(open(os.path.join(os.path.dirname(a.file),f)).read())
            open(p,'w').write(t);codes={}
            o=io.StringIO();good,_,_=match.run([p],a.vc,exe,a.flags,quiet=True,codes=codes)
            if n not in codes:return (-1,j,body)
            if n in good:return (1e9,j,body)
            code,va=codes[n];orig=exe.rd(va,len(code)+8)
            m=lambda c:[re.sub(r'^(j\w+|call) .*',r'\1',l) for l in match.disasm(c,va)]   # jump distances shift with any change
            return (difflib.SequenceMatcher(None,m(code),m(orig[:len(code)]),False).ratio(),j,body)
        # contexts first on every combination, few at a time
        jobs=[(c,x) for x in range(a.ctx+1) for c in combos][:a.max];best=(-2,None,b)
        with ThreadPoolExecutor(4) as ex:
            for i in range(0,len(jobs),16):
                for r in ex.map(one,jobs[i:i+16]):
                    if r[0]>best[0]:best=r
                if best[0]>=1e9:break
        print('%-22s %-5s combos %d tried %d %s'%(n,'OK' if best[0]>=1e9 else '%.0f%%'%(100*best[0]),len(combos),min(i+16,len(jobs)),best[1]),flush=True)
        if 0<=best[0]<1e9:      # what is left in the closest version
            codes={};td=tempfile.mkdtemp()
            for f in os.listdir(os.path.dirname(a.file)):
                if f.endswith('.h'):open(td+'/'+f,'w').write(open(os.path.join(os.path.dirname(a.file),f)).read())
            open(td+'/v.c','w').write(head+first(''.join(bl[:k]))+best[2]);match.run([td+'/v.c'],a.vc,exe,a.flags,quiet=True,codes=codes)
            code,va=codes[n];print('\n'.join('      '+l for l in list(difflib.unified_diff(match.disasm(exe.rd(va,len(code)),va),match.disasm(code,va),lineterm='',n=1))[2:46]))
        if best[0]>=1e9 or not g: 
            if best[0]>=1e9: bl[k]=best[2]
        elif best[0]<0: print('   does not compile')
        cur=open(a.file,encoding='utf-8').read()
    open(a.file,'w',encoding='utf-8').write(head+''.join(bl))
if __name__=='__main__':main()
