# effekte1_ketten.py aus.png [spalten] : alle Stossstellen der Bebenblitze (aus ancilla.c) und beide Platzbilder des Oktoballons, Original | neu
import sys,os,re
exec(open('effekte1_naht.py').read().split('V=lambda')[0])
C=open('../../../external/zelda3/src/ancilla.c').read()
def feld(n): return re.search(re.escape(n)+r'\[\] = \{(.*?)\};',C,re.S)[1]
def items(n): return [tuple(int(v,0) for v in t) for t in re.findall(r'\{(-?\d+), (-?\d+), (0x\w+)\}',feld(n))]
def pos(n): return [int(v) for v in re.findall(r'\d+',feld(n))]
CH=[0x40,0x42,0x44,0x46,0x48,0x4a,0x4c,0x4e,0x60,0x62,0x64,0x66,0x68,0x6a,0x63]
NM=lambda f:(('q%d'%(CH[f&15]-0x40)) if CH[f&15]<0x50 else ('r%d'%(CH[f&15]-0x60)))
PA={}
for a,b in (('kQuakeItems','kQuakeItemPos'),('kQuakeItems2','kQuakeItemPos2')):
    I2=items(a);P2=pos(b)
    for s,e in zip(P2,P2[1:]):
        L=I2[s:e]
        for i in range(len(L)):
            for j in range(i+1,len(L)):
                d=[(L[j][k]-L[i][k]+128)%256-128 for k in (0,1)]
                if max(map(abs,d))<17 and 14 not in (L[i][2]&15,L[j][2]&15): PA.setdefault((L[i][2]&0xcf,L[j][2]&0xcf,*d),0)
fl=lambda f:('h' if f&64 else '')+('v' if f&128 else '')
S=[]
for (a,b,x,y) in sorted(PA):
    mx,my=min(0,x),min(0,y);S.append(('%s%s %s%s %d,%d'%(NM(a),fl(a),NM(b),fl(b),x,y),[(NM(b),x-mx,y-my,fl(b)),(NM(a),-mx,-my,fl(a))]))
for o in (4,8): S.append(('ballon%d'%o,[('p6',0,0,''),('p6',2*o,0,'h'),('p6',0,2*o,'v'),('p6',2*o,2*o,'hv')]))
if __name__=='__main__':
    N=int(sys.argv[2]) if len(sys.argv)>2 else 7;Z=2;cw=33*4*2+10;rh=33*4+8;W=N*cw;H=rh*((len(S)+N-1)//N);B={}
    for k,(t,L) in enumerate(S):
        print(k//N,k%N,t)
        for r in (1,0):
            ox=k%N*cw+(0 if r else 33*4+2);oy=k//N*rh
            for y in range(132):
                for x in range(132): B[ox+x,oy+y]=(60,110,70)
            for n,X,Y,f in L:
                g,a,b=hol(n,r)
                for y in range(b):
                    for x in range(a):
                        c=g(a-1-x if 'h' in f else x,b-1-y if 'v' in f else y)
                        if c: q=(ox+X*4+x,oy+Y*4+y);h=B[q];B[q]=tuple(int(h[i]+(c[0][i]-h[i])*c[1]) for i in range(3))
    bild.png(sys.argv[1],W*Z,H*Z,[B.get((x//Z,y//Z),(30,30,30)) for y in range(H*Z) for x in range(W*Z)])
