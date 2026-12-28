"""gleich.py : Gegenstaende, die das Spiel beim Anfassen von Kachel auf Figur umschaltet (Busch, Steine, Schild, Grabstein, Krug, Schiebeblock ...),
bekommen fuer beide Zustaende dieselbe Zeichnung.
  gleich.py figuren          Lichtwelt und Dungeon: die Kachel wird zur Figur (../figuren-neu/aus/gleich/, plan_gleich.py); braucht ../haus/aus/t.bin
  gleich.py kacheln FIGUREN  alle Oberweltkacheln der Gegenstaende aus der fertigen Figurenbibliothek malen (Boden bleibt)
Ausgangsbilder der Kacheln kommen aus dem Stand VOR (git), damit wiederholte Laeufe dasselbe ergeben."""
import sys,subprocess
import gleich_tafel as T
from gleich_tafel import *
VOR='a5a38c2'; ZIEL=H.parent/'figuren-neu/aus/gleich'; KP='app/src/main/assets/hd-pack/tiles/'
def bild(n):
    p=KP+('darkworld/' if n.startswith('dw') else 'overworld/')+n+'.png'
    r=subprocess.run(['git','-C',str(R_),'show',f'{VOR}:./{p}'],capture_output=True,check=True).stdout
    d=subprocess.run(['ffmpeg','-v','error','-i','-','-f','rawvideo','-pix_fmt','rgb24','-'],input=r,capture_output=True,check=True).stdout; return [tuple(d[i:i+3]) for i in range(0,len(d),3)]
R_=H.parents[2]
def form(b,tx,ty,n,m): return [BOEGEN[b][2][(ty+y//8)*16+tx+x//8][(y%8)*8+x%8]!=0 for y in range(m*8) for x in range(n*8)]
def maske(b,tx,ty,n,m,q=None,weit=0):
    "Umriss der Figur in 4x, geglaettet; mit Bild q: um weit erweitert, dann der Boden bis zur dunklen Kontur abgezogen -> 0..1"
    w,h=n*8,m*8; f=form(b,tx,ty,n,m); vier=(b,tx) in VIERTEL
    def g(x,y):
        if vier: x,y=min(x,2*w-1-x),min(y,2*h-1-y)   # Viertel: rechts und unten gespiegelt weiter
        return f[y*w+x] if 0<=x<w and 0<=y<h else 0
    W,HH=w*4,h*4; r=5; S=W+16; roh=[g(x//4,y//4) for y in range(-8,HH+8) for x in range(-8,W+8)]
    K=[(i,j) for i in range(-r,r+1) for j in range(-r,r+1) if i*i+j*j<=r*r]
    O=[min(1,max(0,(sum(roh[(y+8+j)*S+x+8+i] for i,j in K)/len(K)-.5)*r*1.6+.5+weit)) for y in range(HH) for x in range(W)]
    if q:
        hell=lambda i:sum(q[i])>215; rand=[i for i in range(W*HH) if O[i]<=.02 or ((i%W in(0,W-1) and not(vier and i%W) or i//W in(0,HH-1) and not(vier and i//W)) and hell(i) and not g(i%W//4,i//W//4))]; tief={i:0 for i in rand}
        for i in rand:
            if O[i]>.02: O[i]=0
        while rand:
            i=rand.pop(0)
            if tief[i]>=9: continue
            for j in (i-1,i+1,i-W,i+W):
                if 0<=j<W*HH and abs(j%W-i%W)<2 and j not in tief and hell(j): tief[j]=tief[i]+1; O[j]=0; rand.append(j)
        P=O[:]; O=[(P[i]*4+sum(P[j] if 0<=j<W*HH and abs(j%W-i%W)<2 else P[i] for j in(i-1,i+1,i-W,i+W)))/8 if P[i]>0 else 0 for i in range(W*HH)]
    return O
VIERTEL={('spr001',10),('spr011',10)}
def dfels():
    "Grosser Fels der Dunkelwelt: Krone mit Zacken auf achteckigem Sockel; Viertel, Mitte unten rechts; Licht rundum gleich, weil das Spiel es spiegelt"
    from math import atan2,cos,hypot,pi,floor
    def hs(x,y): v=(x*374761393+y*668265263)&0xffffffff; v=((v^v>>13)*1274126177)&0xffffffff; return ((v^v>>16)&255)/255
    def no(x,y,s):
        x/=s;y/=s;i,j=floor(x),floor(y);u,v=x-i,y-j;u*=u*(3-2*u);v*=v*(3-2*v); return (hs(i,j)*(1-u)+hs(i+1,j)*u)*(1-v)+(hs(i,j+1)*(1-u)+hs(i+1,j+1)*u)*v
    st=lambda a,b,x:(lambda t:t*t*(3-2*t))(min(1,max(0,(x-a)/(b-a))))
    def hoehe(x,y):
        t=atan2(y,x); R=max(x,y,(x+y)*.73)+2.2*(no(x+90,y+40,9)-.5); z=5.2*abs(cos(4*t))**.6*(.7+.5*no(x+7,y+3,15)); k=44+z
        h=30*(1-st(k-3,k+4,R))+13*(1-st(56,62.5,R))+2.5*(no(x,y,5)-.5)+1.2*(no(x+50,y,2.4)-.5)
        h-=6*(1-st(27,33,R+.6*z))                                        # eingesenkte Mitte
        for cx,cy,r,d in ((9,9,5.5,5),(0,21,4.2,4.5),(21,0,4.2,4.5),(20,20,4.6,-5),(9,24,2.4,-3.5),(24,9,2.4,-3.5)):
            e=hypot(x-cx,y-cy); h+=d*(1-st(r*.35,r,e))
        riss=min(abs(t-.41+.05*no(x,y,6)),abs(t-1.13-.05*no(x,y,6)))*R
        return h-(3.2*(1-st(0,1.3,riss)) if 33<R else 0),R
    o=bytearray(); ramp=((1,1,.8),(1,2,1),(2,7,1),(7,6,1),(6,6,1.12))
    H_=[[hoehe(63.5-x,63.5-y) for x in range(-3,67)] for y in range(-3,67)]
    for y in range(64):
        for x in range(64):
            h,R=H_[y+3][x+3]; al=1-st(60.4,61.6,R)
            N=[H_[y+3+j][x+3+i][0] for i in range(-3,4) for j in range(-3,4)]; hoehl=h-sum(N)/49   # Kanten hell, Kehlen dunkel
            kante=1-st(58.2,60.2,R); w=(.85+h*.048+hoehl*.23+.35*(no(x,y,3)-.5))*kante; w=min(3.99,max(0,w)); i=int(w); f=w-i; A,B,s1=ramp[i][0],ramp[i][1],1
            o+=bytes((A,B,round(f*255),round(128*(.9+.1*min(1,w))),round(al*255))) if al>.02 else bytes(5)
    return bytes(o)
def fit(q,P,erl):
    "Farbe -> (A,B,Anteil B,Helligkeit) mit den erlaubten Farbnummern"
    best=None
    for i,a in enumerate(erl):
        for b in erl[i:]:
            A,B=P[a],P[b]; aa=sum(x*x for x in A); bb=sum(x*x for x in B); ab=sum(x*y for x,y in zip(A,B)); at=sum(x*y for x,y in zip(A,q)); bt=sum(x*y for x,y in zip(B,q)); D=aa*bb-ab*ab
            if a==b or D<1: u,v=at/max(aa,1),0
            else: u,v=(at*bb-bt*ab)/D,(bt*aa-at*ab)/D
            if u<0: u,v=0,bt/max(bb,1)
            if v<0: u,v=at/max(aa,1),0
            s=min(1.99,u+v); m=v/(u+v) if u+v>0 else 0; e=sum((s*((1-m)*x+m*y)-z)**2 for x,y,z in zip(A,B,q))+18*abs(s-1)**2*(4 if s>1 else 1)
            if best is None or e<best[0]: best=(e,a,b,round(m*255),min(255,round(s*128)))
    return best[1:]
# Name: (Bogen,tx,ty,n,m, Farbreihe, erlaubte Farben, Kacheln untereinander)
LICHT={'busch':('spr001',6,0,2,2,6,(1,3,4),['ow_bush']),'stein':('spr001',4,0,2,2,6,(1,2,6,7),['ow_m16_0527']),'schild':('spr001',2,0,2,2,6,(1,5),['ow_m16_0257']),
 'fels':('spr001',10,0,2,2,6,(1,2,6,7),['ow_m16_0877']),'grab':('spr014',8,0,2,3,'grab',(1,5,6,7),['ow_m16_0908','ow_m16_0910'])}
def grabfarben():
    t=open(R_/'external/zelda3/src/load_gfx.c').read(); import re; v=[int(x) for x in re.findall(r'-?\d+',re.search(r'kOwSprPalInfo\[40\] = \{(.*?)\};',t,re.S).group(1))]
    i={v[_A.get_bytes(162)[s*64+0x14]*2+1] for s in range(3)}; a=_A.get_uint16_array(X.ASSET_PALETTE_SPRITE_AUX1); L=[[X.bgr555_to_rgb(c)[:3] for c in a[k*7:k*7+7]] for k in sorted(i)]; print('Grabstein',sorted(i),L); return [(0,0,0)]+L[0]
_A=T._A; X=T.X
def farben(z): return grabfarben() if z=='grab' else MISC(z)
def figuren():
    ZIEL.mkdir(parents=True,exist_ok=True)
    for name,(b,tx,ty,n,m,z,erl,K) in LICHT.items():
        P=farben(z); q=sum((bild(k) for k in K),[])[:64*m*32]; a=maske(b,tx,ty,n,m,q,0 if name=='grab' else .9); o=bytearray()
        for c,al in zip(q,a): o+=bytes((*fit(c,P,erl),round(al*255))) if al>.02 else bytes(5)
        (ZIEL/name).write_bytes(o)
    (ZIEL/'dfels').write_bytes(dfels())
    import haus; from haus import kanon,fnv
    D=mische.lies(open(H/'aus/t.bin','rb').read())
    def raum(nr,W,um,name):
        r=haus.RAEUME[nr]; o=bytearray(len(W)*32*len(W[0])*32*5); B=len(W[0])*32
        for y,zl in enumerate(W):
            for x,u in enumerate(zl):
                c,f=kanon(r.kachel(u&1023)); t=D[fnv(c)]; f^=u>>14&3
                for i in range(1024):
                    X2=31-i%32 if f&1 else i%32; Y2=31-i//32 if f&2 else i//32; s=t[(Y2*32+X2)*4:][:4]; j=((y*32+i//32)*B+x*32+i%32)*5; o[j:j+5]=bytes((um[s[0]&15],um[s[0]>>4],s[1],s[2],255))
        (ZIEL/name).write_bytes(o); return o
    raum(0x4a,[[0xde3,0xde4],[0xdf3,0xdf4]],{**{i:0 for i in range(16)},1:1,2:2,3:7,4:6,5:5,6:4,7:3},'quader')
    o=raum(0x80,[[0x922,0x923],[0x932,0x933]],{i:i for i in range(16)},'block')
    for k,g in (('block1',12),('block2',10),('block3',6)):   # faellt in die Grube: derselbe Block, kleiner
        N=bytearray(64*64*5); g*=4; v=(64-g)//2
        for y in range(g):
            for x in range(g): j=((y*64//g)*64+x*64//g)*5; z=((y+v)*64+x+v)*5; N[z:z+5]=o[j:j+5]
        (ZIEL/k).write_bytes(N)
# Kachel -> (Bogen,tx,ty, Farbreihe, Viertel oder None)
def liste():
    L={}
    V=((571,877,0),(572,878,1),(573,884,2),(574,885,3))
    for pre,b,h,d in (('ow','spr001',6,7),('dw','spr011',8,9),('dw_berg','spr011',8,9)):
        f=lambda i:'ow_bush' if (pre,i)==('ow',54) else f'{pre}_m16_{i:04d}'
        L[f(54)]=(b,6,0,h,None); L[f(1834)]=(b,6,0,d,None); L[f(527)]=(b,4,0,h,None); L[f(569)]=(b,4,0,d,None); L[f(257)]=(b,2,0,h,None)
        for s,l,q in V: L[f(s)]=(b,10,0,d,q); L[f(l)]=(b,10,0,h,q)
    L['ow_m16_21834']=('spr001',6,0,7,None)
    for i,q in ((908,0),(909,1)): L[f'ow_m16_{i:04d}']=('spr014',8,0,'grab',q)
    for i,q in ((910,0),(911,1)): L[f'ow_m16_{i:04d}']=('spr014',8,2,'grab',q)
    return {k:v for k,v in L.items() if (R_/KP/('darkworld' if k.startswith('dw') else 'overworld')/(k+'.png')).exists()}
def boden(q,a):
    "unter der Figur: naechster Bodenpunkt ausserhalb"
    o=list(q); quelle={i:i for i in range(4096) if a[i]<=0}; R=list(quelle)
    for i in R:   # waechst mit
        x,y=i%64,i//64
        for j,ok in ((i-1,x>0),(i+1,x<63),(i-64,y>0),(i+64,y<63)):
            if ok and j not in quelle: quelle[j]=quelle[i]; o[j]=q[quelle[i]]; R.append(j)
    return o
def eine(a):
    k,(b,tx,ty,z,v),schreibe=a; D=LIBR
    P=farben(z); A_=AUSSEN; T.AUSSEN[(b,99)]=P; m=1 if ty==2 else 2; w,h,f=sprite(D,b,tx,ty,2,m,99); f=f+[(0,0,0,0)]*(4096-len(f))
    vor=bild(k); ground=bild({'ow_m16_0569':'ow_m16_0527','ow_m16_0571':'ow_m16_0877','ow_m16_0572':'ow_m16_0878','ow_m16_0573':'ow_m16_0884','ow_m16_0574':'ow_m16_0885'}.get(k,k))
    sp=lambda L:[L[(63-i//64 if v and v&2 else i//64)*64+(63-i%64 if v and v&1 else i%64)] for i in range(4096)]
    f=sp(f); a=sp(maske(b,tx,ty,2,m)+[0]*(4096-2048*m)); fa=[max(p[3]/255,q) for p,q in zip(f,a)]
    # Umrissring mitnehmen: der alte Gegenstand darf nirgends hervorsehen
    ring=5 if k[:2]=='dw' or k in('ow_m16_0569',) else 2; ra=[max(fa[Y*64+X_] for Y in range(max(0,y-ring),min(64,y+ring+1)) for X_ in range(max(0,x-ring),min(64,x+ring+1))) for y in range(64) for x in range(64)]
    if b=='spr014': g=ground
    else: g=boden(ground,ra)
    o=[tuple(round(c*p[3]/255+d*(1-p[3]/255)) for c,d in zip(p,q)) for p,q in zip(f,g)]
    if schreibe: subprocess.run(['ffmpeg','-v','error','-y','-f','rawvideo','-pix_fmt','rgb24','-s','64x64','-i','-','-pix_fmt','rgba',str(R_/KP/('darkworld' if k.startswith('dw') else 'overworld')/(k+'.png'))],input=bytes(sum(o,())),check=True)
    return k,o
def lade(lib): global LIBR; LIBR=mische.lies(open(lib,'rb').read())
def kacheln(lib,schreibe=True):
    from multiprocessing import Pool
    with Pool(5,lade,(lib,)) as p: return dict(p.map(eine,[(k,v,schreibe) for k,v in liste().items()]))
if __name__=='__main__':
    if sys.argv[1]=='figuren': figuren()
    else: print(len(kacheln(sys.argv[2])),'Kacheln')
