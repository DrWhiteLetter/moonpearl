"""boss2_schau.py aus.png GRUPPE [orig] [Z] [n,n..]: Bossposen aus den Tabellen des Spiels, direkt aus den Bildern der Plaene boss2*"""
import sys,re,importlib,glob
sys.path[:0]=['../figuren-uebersicht','../figuren-glatt']
from filter import *
import bild
S=open('../../../external/zelda3/src/sprite_main.c').read()
def tab(n): return [int(x,0) for x in re.findall(r'-?0x[0-9a-fA-F]+|-?\d+',re.search(n+r'\[\d*\] = \{(.*?)\};',S,re.S)[1])]
def dmd(n): v=tab(n); return [v[i:i+4] for i in range(0,len(v),4)]
R4=[0,(255,255,255),(222,98,98),(180,98,41),(246,164,106),(41,41,41),(180,148,255),(82,115,205)]
R5=[0,(255,255,255),(164,164,180),(189,49,16),(238,98,65),(41,41,41),(197,164,41),(139,98,8)]
R6=[0,(255,255,255),(57,82,139),(139,98,8),(197,164,41),(41,41,41),(139,205,164),(82,139,172)]
BR=[0,(255,255,255),(148,49,24),(222,90,0),(255,172,41),(41,41,41),(238,131,106),(180,65,57)]
BW=[0,(255,255,255),(74,74,180),(222,90,32),(255,172,65),(41,41,41),(172,172,255),(123,115,238)]
KH=[0,(255,255,255),(230,139,180),(115,156,197),(164,205,255),(0,0,0),(255,205,255),(246,164,222)]
VI=[0,(255,255,255),(49,90,49),(230,98,24),(222,172,0),(41,41,41),(82,197,148),(65,139,90)]
TR=[0,(255,255,255),(82,82,98),(123,139,148),(123,197,172),(41,41,41),(123,238,172),(82,57,98)]
TF=[0,(255,255,255),(164,0,41),(0,213,24),(255,197,65),(41,41,41),(238,139,32),(213,57,41)]
TE=[0,(255,255,255),(74,82,213),(98,189,197),(164,255,222),(41,41,41),(139,213,255),(123,148,255)]
def ganon():
    X,Y,C,F,C2,F2=[tab('kGanon_Draw_'+n) for n in('X','Y','Char','Flags','Char2','Flags2')]; B=lambda c:({0:'033',1:'065',2:'069',3:'051'}[c>>6],c&15,(c&63)>>4); T=dmd('kTrident_Dmd'); O=[1,1,1,1,1,1,15,1,4,4,4,4,4,4,4,15,15]; L=[]
    G=[(0,1,0),(0,0,0),(0,2,0),(1,1,0),(2,1,3),(3,1,0),(4,1,0),(5,1,1),(6,1,0),(7,1,6),(8,1,0),(8,0,0),(8,2,0),(9,1,0),(10,1,2),(11,1,0),(12,1,0),(13,1,0),(14,1,0),(16,1,0),(15,1,0)]
    for g,h,tr in G:
        P=[]
        if tr:
            j=0 if g<8 else 1
            for x,y,c,s in T[tr*5-5:tr*5]: P.append((x+[24,-16][j],y+4,*B(c&255),s or 1,c>>8&0xc0,R4))
        for i in range(12):
            j=g*12+i; c,f=C[j],F[j]
            if O[g]<15 and i-O[g] in(0,1): q=h*2+(6 if g>7 else 0)+i-O[g]; c,f=C2[q],f&0x3f|F2[q]
            P.append((X[j],Y[j],*B(c),2,f&0xc0,R6 if f&15==12 else R5))
        L.append(P)
    return L
def blind():
    D=dmd('kBlind_Dmd'); H=tab('kBlindHead_Draw_Char'); HF=tab('kBlindHead_Draw_Flags'); L=[]
    for g in(0,1,2,3,4,5,6,7,8,9,10,11,12,14):
        L.append([(x,y,'059',c&15,(c>>4&15)-8,2,c>>8&0xc0,BR if c>>8&15==10 else BW) for x,y,c,s in D[g*7:g*7+7]])
    return L
def khold():
    D=dmd('kKholdstare_Dmd'); L=[]
    for n,g in enumerate((0,1,2,3,0,1)):
        c,f,x,y=((0x8c,0,0,8),(0xaa,0x40,4,4),(0xac,0,-8,0),(0xac,0x40,8,0),(0xaa,0,-4,4),(0x8c,0x80,0,-8))[n]
        L.append([(x,y,'060',c&15,(c>>4)-8,2,f,KH)]+[(x,y,'060',c&15,(c>>4)-8,2,0,KH) for x,y,c,s in D[g*4:g*4+4]])
    L.append([(0,0,'060',8,0,2,0,KH),(20,0,'060',10,0,2,0,KH),(40,0,'060',14,0,2,0,KH)]); return L
def vitre():
    D=dmd('kVitreous_Dmd'); L=[[(x,y,'061',c&15,(c>>4&15)-12,2,c>>8&0xc0,VI) for x,y,c,s in D[g*4:g*4+4]] for g in range(5)]
    return L+[[(0,0,'061',6,0,2,0,VI),(20,0,'061',6,2,2,0,VI)]]
def trin():
    D=dmd('kTrinexx_Draw1_Dmd'); B=lambda c:({0:'064',3:'063'}[c>>6],c&15,(c&63)>>4); L=[]
    for g in range(9): L.append([(x,y,*B(c&255),2,c>>8&0xc0,TR) for x,y,c,s in D[g*4:g*4+4]])
    X,Y,C=[tab('kTrinexx_Draw_'+n) for n in('X','Y','Char')]
    for g in(1,3,6): L.append([(*p[:2],*p[2:]) for p in L[0]]+[(X[g*5+i],-Y[g*5+i]-24,*B(C[i]),2,0,TR) for i in range(5)]+[(s*28,y-8,*B(c),2,f,TR) for s,f in((-1,0),(1,64)) for y,c in((0,12),(16,0x2a))])
    for pal in(TF,TE): L.append([(sx,sy+d,*B(c),2,f,pal) for d in(0,) for sx,sy,c,f in((-8,-8,4,64),(8,-8,4,0),(-8,8,0x24,64),(8,8,0x24,0),(0,6,10,0))]+[(3+i*2,-10-i*9,*B(8),2,0,pal) for i in range(3)])
    return L
R2=[0,(255,255,255),(74,82,213),(98,189,197),(164,255,222),(41,41,41),(139,213,255),(123,148,255)]
RG=[0,(255,255,255),(32,115,90),(123,180,205),(172,246,255),(41,41,41),(131,213,189),(82,164,139)]
RP=[0,(156,156,156),(32,57,106),(148,74,8),(197,123,24),(0,0,0),(189,49,8),(49,115,139)]
RF=[0,(255,255,255),(205,49,16),(57,131,57),(82,180,148),(41,41,41),(255,205,32),(255,115,49)]
SW=[0,(255,222,106),(74,57,172),(255,148,41),(180,0,32),(24,16,90),(197,197,213),(123,123,197)]
def b26(c): c&=0x3f; return '026',c&15,c>>4
def phantom():
    D=dmd('kPhantomGanon_Dmd'); return [[(x,y,*b26(c),2,c>>8&0xc0,RP) for x,y,c,s in D[g*8:g*8+8]] for g in(0,1)]
def fmaus():
    D=dmd('kGanonBat_Dmd'); return [[(x,y,*b26(c),2,c>>8&0xc0,R2) for x,y,c,s in D[g*2:g*2+2]] for g in(0,1,2)]
def flucht():
    D=dmd('kRetreatBat_Dmds'); return [[(x,y,*b26(c),s or 1,c>>8&0xc0,RG) for x,y,c,s in D[a:b]] for a,b in((0,1),(1,2),(2,3),(3,4),(4,6),(6,8),(8,10),(10,12),(12,14),(14,18))]
def feuer():
    L=[]
    for g,c in enumerate((0x88,0x88,0x8a,0x8c,0x68,0xaa,0xa8)):
        F=[0,0xc0,0x80,0x40][g*2:g*2+2] if g<2 else [0,0x40]; b='069' if c>>7 else '065'; L.append([(x,0,b,c&15,(c&63)>>4,2,f,RF) for x,f in zip((-8,8),F)])
    return L
def schwert():
    P=[]
    for x,y,c in zip([64,64,48,80,64,64,64,64,64,64],[16,32,40,40,48,64,80,96,112,128],[0,2,0x20,0x22,4,6,8,10,12,14]): P.append((x,y,'050',c&15,c>>4,2,0,SW))
    return [P]
def frosch(): return [[(0,0,'026',0,0,2,0,RG),(16,0,'026',2,0,2,0,RG)]]
GR=dict(phantom=phantom,fmaus=fmaus,flucht=flucht,feuer=feuer,schwert=schwert,frosch=frosch)
def main():
    a=sys.argv[1:]; orig='orig' in a; a=[x for x in a if x!='orig']; Z=int(a[2]) if len(a)>2 else 2; nur=[int(x) for x in a[3].split(',')] if len(a)>3 else None
    M={}
    if not orig:
        for f in sorted(glob.glob('plan_boss3*.py')):
            n=f[5:-3]
            for b,tx,ty,w,h,bd,sx,sy,bw in importlib.import_module('plan_'+n).PLAN:
                try: d=open(f'aus/{n}/{bd}','rb').read()
                except OSError: continue
                for y in range(h):
                    for x in range(w): M.setdefault((b[3:],tx+x,ty+y),(d,(sx+x)*32,(sy+y)*32,bw*4))
    L=[]
    for g in a[1].split(','): L+=GR[g]()
    if nur: L=[L[i] for i in nur]
    X=[]
    for P in L:
        x0=min(p[0] for p in P); y0=min(p[1] for p in P); W=(max(p[0]+8*p[5] for p in P)-x0)*4; H=(max(p[1]+8*p[5] for p in P)-y0)*4; B=[(118,150,92)]*(W*H)
        for x,y,b,tx,ty,s,fl,pal in reversed(P):
            for j in range(s):
                for i in range(s):
                    dx=s-1-i if fl&64 else i; dy=s-1-j if fl&128 else j; k=(b,tx+i,ty+j) if ty+j<4 else ({'033':'065','065':'069'}[b],tx+i,ty+j-4); ox=(x-x0+dx*8)*4; oy=(y-y0+dy*8)*4; m=M.get(k); T=BOEGEN['spr'+k[0]][2][k[2]*16+k[1]]
                    if not any(T): continue
                    for v in range(32):
                        for u in range(32):
                            su=31-u if fl&64 else u; sv=31-v if fl&128 else v; o=(oy+v)*W+ox+u
                            if not m:
                                c=T[(sv>>2)*8+(su>>2)]
                                if c: B[o]=pal[c&7]
                            else:
                                q=((m[2]+sv)*m[3]+m[1]+su)*5; c,e,mm,sh,al=m[0][q:q+5]
                                if al and pal[c&7] and pal[e&7]: C,E,G=pal[c&7],pal[e&7],B[o]; B[o]=tuple(int(G[z]+(min(255,(C[z]+(E[z]-C[z])*mm/255)*sh/128)-G[z])*al/255) for z in range(3))
        X.append((W,H,B))
    CW=max(x[0] for x in X)+12; CH=max(x[1] for x in X)+12; sp=max(1,min(len(X),2000//(CW*Z))); z=(len(X)+sp-1)//sp; W=sp*CW*Z; H=z*CH*Z; O=[(118,150,92)]*(W*H)
    for n,(w,h,B) in enumerate(X):
        for y in range(h*Z):
            o=(n//sp*CH*Z+y+6)*W+n%sp*CW*Z+6; r=B[y//Z*w:y//Z*w+w]; O[o:o+w*Z]=[c for c in r for _ in range(Z)]
    bild.png(a[0],W,H,O)
if __name__=='__main__': main()
