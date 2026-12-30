"""Search for the last registers of a function. One compile holds many variants of it, each with its own order
of locals, number of unused declarations and choice among the  @{a@|b@}  alternatives (as in vary.py); the order
of the file's own externs is shuffled from compile to compile. Tests hundreds of variants a second.
  python3 tools/hunt.py --vc MSVC400 --exe SIZUKU.EXE match/x.c function [-t seconds] [-o best.c]
An exact match is confirmed on its own and written to -o: the file's head and this one function."""
import argparse,os,re,sys,random,time,tempfile,contextlib,io,difflib,multiprocessing
sys.path.insert(0,os.path.dirname(os.path.abspath(__file__)))
import match
from vary import split,name,ALT
import capstone
MD=capstone.Cs(capstone.CS_ARCH_X86,capstone.CS_MODE_32)
def dis(code,va,mask=True):
    o=[]
    for i in MD.disasm(code,va):
        s=i.mnemonic+' '+i.op_str
        o.append(re.sub(r'^(j\w+|call) 0x\w+$',r'\1',s) if mask and i.mnemonic[0]=='j' else s)
    return o
def shape(l):return [re.sub(r'\b(e?[abcd]x|[abcd][lh]|e?[sd]i|e?bp)\b','R',re.sub(r'esp \+ 0x\w+','esp+N',x)) for x in l]
def parse(f,fn):
    head,bl=split(open(f,encoding='utf-8').read())
    b=[x for x in bl if name(x)==fn][0]
    b=b[:b.index('\n}')+3]
    keep,move=[],[]
    for l in head.split('\n'):
        if re.match(r'extern int ctx_',l):continue
        (move if re.match(r'(extern )?[A-Za-z_][\w ]*[ *]+\**\w+.*;\s*(/\*.*\*/)?$',l) and not re.match(r'typedef|struct|#',l) and '{' not in l else keep).append(l)
    a=b.index('\n{\n')+3;e=b.find('\n\n',a)
    if e<0 or re.search(r'[=(]|^\s*(return|if|for)\b',ALT.sub('',b[a:e]),re.M):e=a
    decl=[]
    for l in re.sub(r'/\*.*?\*/','',b[a:e],flags=re.S).split('\n'):
        for d in l.split(';'):
            d=d.strip()
            if not d:continue
            m=re.match(r'((?:const |unsigned |static |volatile )*(?:\w+|@\{.*?@\}))\s*(.*)$',d)
            decl+=['%s %s;'%(m[1],x.strip()) for x in m[2].split(',')]
    return keep,move,b[:a],decl,b[e:]
def render(P,v,suffix='',base=0):
    keep,move,sig,decl,body=P
    order,pads,lead,ch=v;it=iter(ch)
    s=''
    if lead:s+='extern int '+','.join('p%s_%d'%(suffix,k) for k in range(lead))+';\n'
    n=[0]
    def pad(k):
        n[0]+=k;return '' if not k else '    extern int '+','.join('q%s_%d'%(suffix,n[0]-j) for j in range(k))+';\n'
    t=ALT.sub(lambda m:m[1].split('@|')[next(it)],sig)
    fn=re.search(r'(\w+)\(',t.split('\n',1)[1])[1]
    if suffix:t=re.sub(r'\b%s\('%fn,fn+suffix+'(',t)
    dc=[ALT.sub(lambda m:m[1].split('@|')[next(it)],d) for d in decl]
    s+=t+''.join(pad(p)+'    '+dc[i]+'\n' for i,p in zip(order,pads))
    return s+ALT.sub(lambda m:m[1].split('@|')[next(it)],body)
def head(P,perm):   # perm: order of the externs, then one choice for each alternative in the head
    n=len(P[1]);t='\n'.join(P[0])+'\n'+'\n'.join(P[1]);it=iter(perm[n:])
    t=ALT.sub(lambda m:m[1].split('@|')[next(it)],t).split('\n');k=len(t)-n
    return '\n'.join(t[:k])+'\n'+'\n'.join(t[k+i] for i in perm[:n])+'\n\n'
def init(vc,ex,f,fn,flags):
    global G;exe=match.Exe(ex);P=parse(f,fn);va=int(re.search(r'FUNCTION (0x\w+)',P[2])[1],16);G=(vc,exe,f,fn,flags,P,va,{})
def comp(text):
    vc,exe,f,fn,flags,P,va,C=G
    with tempfile.TemporaryDirectory() as td:
        d=os.path.dirname(f)
        for h in os.listdir(d):
            if h.endswith('.h'):open(td+'/'+h,'w').write(open(os.path.join(d,h)).read())
        open(td+'/v.c','w',encoding='utf-8').write(text);codes={};o=io.StringIO()
        with contextlib.redirect_stdout(o):good,_,_=match.run([td+'/v.c'],vc,exe,flags,quiet=True,codes=codes)
    return good,codes,o.getvalue()
def score(code):
    vc,exe,f,fn,flags,P,va,C=G
    if code in C:return C[code]
    n=len(code)
    a=C.setdefault('orig',None)
    if a is None:
        w=[int(x,16) for x in re.findall(r'^0x[0-9A-Fa-f]{6}',open(os.path.join(match.ROOT,'symbols','functions.csv')).read(),re.M)]
        w+=[x for x in match.load_symbols().values() if x%16==0]
        end=min(x for x in w if x>va and x not in (0x407960,0x40C970,0x40E4E0) and x<0x412000)
        a=dis(exe.rd(va,max(16,end-va)).rstrip(b'\x90\xcc'),va);C['orig']=a
    b=dis(code,va);A=a[:len(b)+12]
    s=difflib.SequenceMatcher(None,b,A,False);m=sum(x.size for x in s.get_matching_blocks())
    k=difflib.SequenceMatcher(None,shape(b),shape(A),False);q=sum(x.size for x in k.get_matching_blocks())
    r=(m+q)/(2.0*len(b))-abs(len(b)-len(a))*0.0003
    C[code]=r;return r
def job(a):
    perm,vs=a;P=G[5];fn=G[3]
    text=head(P,perm)+'\n'.join(render(P,v,'__%d'%k) for k,v in enumerate(vs))
    good,codes,o=comp(text)
    r=[]
    for k,v in enumerate(vs):
        n='%s__%d'%(fn,k)
        if n in good:r.append((9,perm,v))
        elif n in codes:r.append((score(codes[n][0]),perm,v))
    return r,(o if not codes else '')
def alone(a):
    perm,v,add=a;P=G[5];w=(v[0],v[1],add,v[3]);t=head(P,perm)+render(P,w)
    good,codes,o=comp(t);fn=G[3]
    return (9 if fn in good else score(codes[fn][0]) if fn in codes else -1),t,(codes.get(fn) or (b'',0))[0]
def main():
    ap=argparse.ArgumentParser();ap.add_argument('--vc',required=True);ap.add_argument('--exe',required=True)
    ap.add_argument('file');ap.add_argument('fn');ap.add_argument('-t',type=float,default=50);ap.add_argument('-n',type=int,default=48)
    ap.add_argument('-j',type=int,default=4);ap.add_argument('-o');ap.add_argument('--seed',type=int,default=1);ap.add_argument('--flags')
    ap.add_argument('--fixed',action='store_true',help='keep the order of the file\'s externs')
    ap.add_argument('--show',type=int,default=60)
    a=ap.parse_args();random.seed(a.seed);P=parse(a.file,a.fn);init(a.vc,a.exe,a.file,a.fn,a.flags)
    alts=[len(m[1].split('@|')) for m in ALT.finditer(P[2]+''.join(P[3])+P[4])];ha=[len(m[1].split('@|')) for m in ALT.finditer('\n'.join(P[0])+'\n'.join(P[1]))];nd=len(P[3]);T=time.time();best=[];tried=0;hit=[]
    def rnd():
        o=list(range(nd));random.shuffle(o)
        return (tuple(o),tuple(random.choice([0,0,0,1,2,5]) for _ in o),random.randrange(32),tuple(random.randrange(n) for n in alts))
    def mut(v):
        o,p,l,c=map(list,(v[0],v[1],[v[2]],v[3]))
        for _ in range(random.choice([1,1,2,3])):
            k=random.random()
            if k<.35 and alts:i=random.randrange(len(alts));c[i]=random.randrange(alts[i])
            elif k<.65 and nd>1:i,j=random.sample(range(nd),2);o[i],o[j]=o[j],o[i]
            elif k<.85 and nd:p[random.randrange(nd)]=random.randrange(8)
            else:l[0]=random.randrange(32)
        return tuple(o),tuple(p),l[0],tuple(c)
    def tasks():
        first=True
        while True:
            perm=list(range(len(P[1])))
            if best and random.random()<.6:
                perm=list(random.choice(best)[1])
            elif not a.fixed and not first:random.shuffle(perm)
            if len(perm)==len(P[1]):perm+=[0 if first else random.randrange(n) for n in ha]
            elif ha and random.random()<.5:k=random.randrange(len(ha));perm[len(P[1])+k]=random.randrange(ha[k])
            vs=[mut(random.choice(best)[2]) if best and random.random()<.65 else rnd() for _ in range(a.n)]
            if first:vs[0]=(tuple(range(nd)),(0,)*nd,0,(0,)*len(alts));first=False
            yield perm,vs
    with multiprocessing.Pool(a.j,init,(a.vc,a.exe,a.file,a.fn,a.flags)) as pool:
        g=tasks();run=[pool.apply_async(job,(next(g),)) for _ in range(a.j+1)]
        while time.time()-T<a.t:
            r,o=run.pop(0).get()
            if o and not tried:print(o[:1500]);return
            tried+=len(r);best=sorted(best+r,key=lambda x:-x[0])
            seen=set();best=[x for x in best if not (x[2] in seen or seen.add(x[2]))][:12]
            if best and best[0][0]>=9:
                hit=[x for x in best if x[0]>=9]
                ok=None
                for x in hit[:3]:
                    for q in pool.imap_unordered(alone,[(x[1],x[2],k) for k in range(160)],4):
                        if q[0]>=9:ok=q;break
                    if ok:break
                if ok:
                    print('%-20s OK   tried %d in %.0f s  choices %s'%(a.fn,tried,time.time()-T,x[2][3]),x[1][len(P[1]):])
                    if a.o:open(a.o,'w',encoding='utf-8').write(ok[1])
                    pool.terminate();return
                print('%s: matches only among the variants'%a.fn);best=best[len(hit):]
            run.append(pool.apply_async(job,(next(g),)))
        q=max(pool.map(alone,[(best[0][1],best[0][2],k) for k in range(32)],4),key=lambda x:x[0])
        pool.terminate()
    print('%-20s %.3f (alone %.3f) tried %d  choices %s'%(a.fn,best[0][0],q[0],tried,best[0][2][3]),best[0][1][len(P[1]):])
    print('   others:',' '.join('%.3f:%s'%(x[0],''.join(map(str,x[2][3]))+'/'+''.join(map(str,x[1][len(P[1]):]))) for x in best[1:8]))
    if a.o:open(a.o,'w',encoding='utf-8').write(q[1])
    va=G[6];A=G[7].get('orig')or(score(q[2]),G[7]['orig'])[1];B=dis(q[2],va)
    L=[l for l in difflib.unified_diff(A[:len(B)+12],B,lineterm='',n=1)][2:]
    print('\n'.join('   '+l for l in L[:a.show]))
if __name__=='__main__':main()
