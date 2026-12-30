"""Compile C files and find each function's bytes (relocations masked) in an exe."""
import os,re,struct,subprocess,tempfile
import pefile
from concurrent.futures import ThreadPoolExecutor
from match import WIBO,cl_path,inc_path,win

def funcs(b):
    if len(b)<20 or b[:2]!=b'\x4c\x01':return
    m,ns,ts,ps,nsym,oh,ch=struct.unpack('<HHIIIHH',b[:20]);st=b[ps+18*nsym:]
    secs=[]
    for k in range(ns):
        o=20+oh+40*k;nm=b[o:o+8].rstrip(b'\0');vs,va,sz,pr,prl,_,nr,_,fl=struct.unpack('<IIIIIIHHI',b[o+8:o+40])
        code=bytearray(b[pr:pr+sz]);mask=bytearray(b'\1'*sz)
        for r in range(nr):
            a,si,t=struct.unpack('<IIH',b[prl+10*r:prl+10*r+10])
            for q in range(4):
                if a+q<sz:mask[a+q]=0
        secs.append((fl,code,mask))
    i=0;S=[]
    while i<nsym:
        e=b[ps+18*i:ps+18*i+18];v,sec,ty,cl,aux=struct.unpack('<IhHBB',e[8:18])
        n=e[:8].rstrip(b'\0').decode('latin1') if e[:4]!=b'\0'*4 else st[struct.unpack('<I',e[4:8])[0]:].split(b'\0')[0].decode('latin1')
        if sec>0 and cl in(2,3) and secs[sec-1][0]&0x20 and not n.startswith(('.','$')): S.append((sec,v,n))
        i+=1+aux
    for sec in {s[0] for s in S}:
        L=sorted((v,n) for s,v,n in S if s==sec);pts=sorted({v for v,_ in L});f,c,m=secs[sec-1]
        for a,z in zip(pts,pts[1:]+[len(c)]):
            cc,mm=c[a:z],m[a:z]
            while cc and cc[-1] in(0x90,0xcc):cc.pop();mm.pop()
            if len(cc)>=12 and sum(mm)>=10: yield [n for v,n in L if v==a][0],bytes(cc),bytes(mm)

def code(e):
    pe=pefile.PE(e);s=pe.sections[0];return s.get_data()[:s.Misc_VirtualSize],pe.OPTIONAL_HEADER.ImageBase+s.VirtualAddress
def find(c,cc,mm):
    best=max(re.finditer(rb'\x01+',mm),key=lambda m:m.end()-m.start());an=cc[best.start():best.end()];r=[]
    if len(an)<3:return r
    p=c.find(an)
    while p>=0:
        q=p-best.start()
        if q>=0 and q%16==0 and all(not y or x==z for x,y,z in zip(cc,mm,c[q:q+len(cc)])) and q+len(cc)<=len(c) and (c[q+len(cc):q+len(cc)+1] in(b'\x90',b'\xcc',b'') or (q+len(cc))%16==0): r.append(q)
        p=c.find(an,p+1)
    return r

def comp(path,vc,flags):
    o=tempfile.mkdtemp()+'/o.obj'
    r=subprocess.run([*WIBO,cl_path(vc),'/nologo','/c','/w',*flags,'/Fo'+win(o),win(path)],env=dict(os.environ,INCLUDE=win(inc_path(vc))),capture_output=True,text=True,errors='replace')
    if not os.path.exists(o):
        print(path,r.stdout[-300:]);return path,[]
    return path,list(funcs(open(o,'rb').read()))

def scan(files,vc,exe,flags=('/O2','/Gy')):
    c,b=code(exe);H={}
    with ThreadPoolExecutor(os.cpu_count()) as ex:
        for p,f in ex.map(lambda s:comp(s,vc,flags),files):
            for n,cc,mm in f:
                for q in find(c,cc,mm):H[b+q]=(n,len(cc),os.path.basename(p))
    return H
