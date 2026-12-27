"""Wendet den Filter je 16er-Block auf die Boegen 9..39 an. Alte Fassung bleibt bei: von Hand nachgezogenen Bloecken, Einzelkacheln, Schrift,
und wo die neue an Kachelkanten mehr Spruenge hat. Ausgabe hd.bin (gesamter Figurenbestand) und wahl.txt."""
import collections
from multiprocessing import Pool
from filter import *
_s=importlib.util.spec_from_file_location('hand_b',FIG/'figuren-b/hand.py'); H=importlib.util.module_from_spec(_s); _s.loader.exec_module(H)
B=['spr%03d'%i for i in range(9,40)]; I={e['px']:e for e in FORMEN}
G=lies(str(FIG/'gesamt/hd.bin'))
def alt(e): d=G[e['key']]; return [(d[i]&15,d[i]>>4,d[i+1],d[i+2],d[i+3]) for i in range(0,4096,4)]
# im Bildvergleich schlechter: Rippen laufen zusammen, reine Schattenformen werden wellig
ALT={('spr031',x,0) for x in range(3,8)}|{('spr031',2,1),('spr031',6,1)}|{('spr019',x,0) for x in range(3)}|{('spr032',x,y) for x in(6,7) for y in(0,1)}|{('spr032',5,1)}
def block(e): return e['bogen'],e['tx']//2,e['ty']//2
def hand(b):
    n,bx,by=b; X,Y=bx*16,by*16
    for t,f,x,y,a,c,r,x2,y2,w0,w1 in H.HAND.get(n,[]):
        P=[(x-a,y-c),(x+a,y+c)] if t==0 else [(x,y),(x2,y2)]+([(a,c)] if t==2 else [])
        if min(p[0] for p in P)<X+16 and max(p[0] for p in P)>X and min(p[1] for p in P)<Y+16 and max(p[1] for p in P)>Y: return True
    return b in H.GRUND or b in H.EINZEL
def f(i): e=FORMEN[i]; return e['key'],glatt(e)
def farbe(P,t):
    a,b,m,s,al=t; return [(P[a][i]+(P[b][i]-P[a][i])*m/255)*s/128*al/255 for i in range(3)]+[al]
def kanten(n):
    T=BOEGEN[n][2]
    for t in range(64):
        for d in(1,16):
            u=t+d
            if u>63 or (d==1 and t%16==15) or T[t] not in I or T[u] not in I: continue
            yield I[T[t]],I[T[u]],T[t],T[u],d,(t%16//2,t//32)==(u%16//2,u//32)
def sprung(p,q,A,C,d,innen):
    P=D.palette(I[p]) or D.palette(I[q]); n=0
    if not P: return 0
    for i in range(32):
        u,v=(p[(i>>2)*8+7],q[(i>>2)*8]) if d==1 else (p[56+(i>>2)],q[i>>2])
        if u!=v or not innen and not u: continue
        a,c=(A[i*32+31],C[i*32]) if d==1 else (A[992+i],C[i]); n+=max(abs(x-y) for x,y in zip(farbe(P,a),farbe(P,c)))>90
    return n
if __name__=='__main__':
    L=[i for i,e in enumerate(FORMEN) if e['bogen'] in B]
    with Pool(6) as p: N=dict(p.imap_unordered(f,L,32))
    A={k:alt(e) for e in FORMEN for k in[e['key']] if e['bogen'] in B}
    bl=collections.defaultdict(list)
    for i in L: bl[block(FORMEN[i])].append(FORMEN[i])
    grund={b:'hand' for b in bl if hand(b)}; grund.update({b:'bild' for b in bl if b in ALT})
    def nimm(e): return N[e['key']] if e['key'] in N and block(e) not in grund else A.get(e['key']) or alt(e)
    while True:
        vor=collections.Counter(); nach=collections.Counter()
        for n in B:
            for e,g,p,q,d,innen in kanten(n):
                a=sprung(p,q,A.get(e['key']) or alt(e),A.get(g['key']) or alt(g),d,innen); c=sprung(p,q,nimm(e),nimm(g),d,innen)
                for b in {block(e),block(g)}: vor[b]+=a; nach[b]+=c
        schlecht=[b for b in bl if b not in grund and nach[b]>vor[b]+6]
        print('Bloecke',len(bl),'alt',len(grund),'Spruenge vorher',sum(vor.values()),'nachher',sum(nach.values()),'zurueck',len(schlecht))
        if not schlecht: break
        for b in schlecht: grund[b]='naht'
    neu=dict(G); n=0
    for i in L:
        e=FORMEN[i]
        if block(e) in grund: continue
        neu.update(eintraege(e,N[e['key']])); n+=1
    # wie bisher: Deckung nur in der aeussersten Texelreihe entfernen
    for k in neu:
        if neu[k] is G[k]: continue
        v=neu[k]; w=bytearray(v); a=lambda x,y: v[(y*32+x)*4+3]
        for i in range(32):
            for p,q in(((i,0),(i,1)),((i,31),(i,30)),((0,i),(1,i)),((31,i),(30,i))):
                if a(*p) and a(*q)<16: o=(p[1]*32+p[0])*4; w[o:o+4]=bytes(4)
        neu[k]=bytes(w)
    assert neu.keys()==G.keys()
    schreib(str(HIER/'hd.bin'),neu); open(HIER/'wahl.txt','w').write('\n'.join(f'{b[0]} {b[1]} {b[2]} {grund.get(b,"neu")}' for b in sorted(bl)))
    print('neu',n,'Formen von',len(L),'; geaenderte Eintraege',sum(neu[k]!=G[k] for k in G),'von',len(G),'Fehler',pruefe(neu))
