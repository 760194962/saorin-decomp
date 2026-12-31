# keys.py <folder> : writes the keys files for compare.sh.
#   route1, route2  the first, the second item of every choice      random1..4  any item
#   fuzz1..8        clicks of both buttons anywhere, arrows, OK, cancel, the port's menu (switches, save, load)
#   call_*          functions the scenarios hardly or never use, called while the text waits (end 330000)
import os, random, sys
os.makedirs(sys.argv[1], exist_ok=True); os.chdir(sys.argv[1])
def out(name, o): open(name + '.txt', 'w', newline='\n').write(','.join(o))
for name, n in (('route1', 1), ('route2', 2)):
    o, t = [], 40000
    while t < 900000:
        for vk in ['28'] * n + ['d'] * 7: o.append('%d:%s:80' % (t, vk)); t += 300
    out(name, o)
for s in range(1, 5):
    R = random.Random(100 + s); o, t = [], 40000
    while t < 1300000:
        for vk in ['28'] * R.choice([0, 0, 1, 1, 2, 3]) + ['d'] * R.randrange(1, 5): o.append('%d:%s:80' % (t, vk)); t += 200
    out('random%d' % s, o)
def fuzz(seed, end):
    global t
    R = random.Random(seed); o = []; t = 34000
    def k(vk): o.append('%d:%s:80'%(t,vk))
    def sc(c): o.append('%d:k:%d:60'%(t,c))
    def pt(): return R.choice([(260+R.randrange(60),200+R.randrange(140)),(R.randrange(640),R.randrange(400)),(R.randrange(16,300),R.randrange(10,390))])
    while t<end:
        x=R.random()
        if x<.55: k('d')
        elif x<.63: k('28')
        elif x<.68: k('26')
        elif x<.72: k('1b')
        elif x<.77: o.append('%d:r:%d:%d'%((t,)+pt()))
        elif x<.90: a=pt(); o.append('%d:v:%d:%d'%((t,)+a)); t+=120; o.append('%d:t:%d:%d'%((t,)+a))
        elif x<.93: o.append('%d:v:%d:%d'%((t,)+pt()))
        elif x<.95:                     # a value of the port's settings: music, sounds, the scaling
            n=R.choice([0,1,6]); sc(58); t+=200
            for _ in range(n): sc(81); t+=200
            sc(80); t+=200; sc(58)
        elif x<.97:                     # save or load, slot 1, 2; yes
            n=R.choice([5,5,4]); sc(58); t+=200
            for _ in range(n): sc(82); t+=200
            sc(40); t+=200
            if R.random()<.5: sc(81); t+=200
            sc(40); t+=200; sc(40); t+=200
            if n==5: sc(58); t+=200
        else: t+=R.randrange(3000)
        t+=R.choice([150,250,400,900])
    return o
for s in range(1, 9): out('fuzz%d' % s, fuzz(s, 500000))
def head():
    o=['40000:28:80']; t=40300
    while t<62000: o.append('%d:d:80'%t); t+=300
    return o,66000
def w(name,cs,step=400,tail=1):
    o,t=head()
    for c in cs: o.append('%d:%s'%(t,c)); t+=step
    if tail:
        t+=2000
        for i in range(40): o.append('%d:d:80'%t); t+=400
    out(name, o)
OUT,IN=0x40EE70,0x406080
w('call_trans1',['c:%x:%x'%(f,n) for n in range(0,11) for f in (OUT,IN)])
w('call_trans2',['c:%x:%x'%(f,n) for n in range(11,21) for f in (OUT,IN)])
mid=[]
for f,ks in ((0x402840,[0]),(0x402860,range(4)),(0x402940,[0]),(0x402aa0,range(4)),(0x402c30,[0]),(0x402e90,[0]),(0x403000,range(4))):
    for k in ks: mid+=['c:%x:0'%OUT,'c:%x:%x'%(f,k)]
w('call_half',mid)
fx=[]
for f in (1,0):
    for n in (1,2,3,4,5,6,0): fx+=['c:40a6e0:%x:%x'%(n,f)]
fx+=['c:%x'%f for f in (0x40c580,)]+['c:401b80','c:401270:1','c:401ba0','c:4011b0:1','c:%x:0'%IN]
w('call_effects',fx)
o,t=head(); o.append('%d:c:409f70:4'%t)     # the credits, and a key at their end
for i in range(30): t+=9000; o.append('%d:d:80'%t)
o.append('%d:c:40b050'%t)
out('call_credits', o)

o,t=head(); o+=['%d:w:4192c0:0'%t,'%d:c:40b050'%(t+100)]   # to the end of the track that plays
t+=200000
for i in range(40): o.append('%d:d:80'%(t+i*500))
out('call_cd_wait', o)

o,t=head()                                  # text_cmd: 1 = text_show, 2 = text_show_wave; message 1 (0 has a glyph that is not in the font)
for kind in (1,2):
    for a,b in ((0,0),(1,1),(3,2)):
        for i,v in enumerate((kind,1,a,b)): o.append('%d:w:%x:%x'%(t,0x419478+i,v))
        o.append('%d:c:408660:419478'%(t+100))
        for i in range(30): o.append('%d:d:80'%(t+2000+i*500))
        t+=17500
out('call_text', o)
w('call_fill',['c:%x:%x'%(0x40a480,n) for n in (0,15,3)]+['c:%x:1'%0x4011b0,'c:401b80','c:401270:2','c:401ba0'])

