"""What decides one detail of a function? Compiles random variants (the same ones as hunt.py) for a while and groups
them by an expression over the disassembly, with the alternatives  @{a@|b@}  that make each outcome more likely.
A detail that never comes out right is a matter of how the source is written, one that sometimes does is left to hunt.py.
  python3 tools/spread.py --vc MSVC400 --exe SIZUKU.EXE match/x.c function "reg(r'cmp (\\w+), 0x24')" [-t seconds]
In the expression L is the list of instructions, reg(pattern) the first group of the first instruction that matches.
"favoured" lists (alternative, choice), x how much more often than chance; alternatives count from the start of the function."""
import argparse,collections,random,re,time,multiprocessing
import hunt

def go(a):
    seed,vc,exe,f,fn,ex=a
    if not getattr(hunt,'G',None):hunt.init(vc,exe,f,fn,None)
    r=random.Random(seed);P=hunt.G[5];n=len(P[3]);perm=list(range(len(P[1])));r.shuffle(perm)
    alts=[len(m[1].split('@|')) for m in hunt.ALT.finditer(P[2]+''.join(P[3])+P[4])]
    perm+=[r.randrange(len(m[1].split('@|'))) for m in hunt.ALT.finditer('\n'.join(P[0])+'\n'.join(P[1]))]
    vs=[]
    for _ in range(16):
        o=list(range(n));r.shuffle(o)
        vs.append((tuple(o),tuple(r.choice([0,0,1,2,5]) for _ in o),r.randrange(33),tuple(r.randrange(x) for x in alts)))
    _,c,_=hunt.comp(hunt.head(P,perm)+'\n'.join(hunt.render(P,v,'__%d'%k) for k,v in enumerate(vs)))
    R=[]
    for k,v in enumerate(vs):
        x=c.get('%s__%d'%(fn,k))
        if not x:continue
        L=hunt.dis(x[0],hunt.G[6])
        def reg(p):
            for l in L:
                m=re.match(p,l)
                if m:return m[1] if m.groups() else l
        R.append((eval(ex,{'L':L,'reg':reg,'re':re}),hunt.score(x[0]),v[3]))
    return R

if __name__=='__main__':
    p=argparse.ArgumentParser(description=__doc__,formatter_class=argparse.RawDescriptionHelpFormatter)
    p.add_argument('--vc',required=True);p.add_argument('--exe',required=True);p.add_argument('-t',type=float,default=20)
    p.add_argument('file');p.add_argument('function');p.add_argument('expr');a=p.parse_args()
    t0=time.time();R=[]
    with multiprocessing.Pool() as q:
        for o in q.imap_unordered(go,((s,a.vc,a.exe,a.file,a.function,a.expr) for s in range(10**5))):
            R+=o
            if time.time()-t0>a.t:q.terminate();break
    G=collections.defaultdict(list);A=collections.Counter((i,x) for _,_,v in R for i,x in enumerate(v))
    for k,s,v in R:G[k].append((s,v))
    print(len(R),'variants')
    for k,L in sorted(G.items(),key=lambda x:-len(x[1]))[:20]:
        C=collections.Counter((i,x) for _,v in L for i,x in enumerate(v));f=len(L)/len(R)
        print('%6d  best %.3f  %s\n        favoured %s'%(len(L),max(L)[0],k,[(c,'x%.1f'%(n/A[c]/f)) for c,n in C.most_common() if n/A[c]>1.5*f][:8]))
