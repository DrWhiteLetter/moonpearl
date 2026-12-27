"""pruefen.py: Format, Vollstaendigkeit und Naehte an gemeinsamen Kachelkanten im 16er-Block (Paket gegen Grundfassung)."""
from kontakt import *
def farbe(v,o,P):
    a,b,m,s,al=v[o]&15,v[o]>>4,v[o+1],v[o+2],v[o+3]
    if not al: return (100,112,100)
    return tuple(100+(min(255,(P[a][i]+(P[b][i]-P[a][i])*m/255)*s/128)-100)*al/255 for i in range(3))
def naht(D):
    L=[]
    for n in MEINE[:-1]:
        T=BOEGEN[n][2]
        for t,k in enumerate(T):
            for dx,dy in((1,0),(0,1)):
                x,y=t%16,t//16
                if (x if dx else y)%2 or not any(k) or n in FLACH: continue
                q=T[t+dx+16*dy]
                if not any(q): continue
                e,f=_J[k],_J[q]
                if e["key"] not in D or f["key"] not in D: continue
                P=palette(e) or vorschau.ERSATZ; A,B=D[e['key']],D[f['key']]; w=0
                for i in range(32):
                    c=[farbe(v,((i*32+j) if dx else (j*32+i))*4,P) for v,j in((A,30),(A,31),(B,0),(B,1))]
                    d=[sum(abs(a-b) for a,b in zip(c[j],c[j+1])) for j in range(3)]; w+=max(0,d[1]-max(d[0],d[2])*1.3-12)
                L.append((w/32,min(e['n'],f['n']),n,x,y,'rechts' if dx else 'unten'))
    return L
_J={e['px']:e for e in FORMEN}
if __name__=='__main__':
    D=lies(str(HIER/'hd.bin')); F=[e for e in FORMEN if e['bogen'] in MEINE]
    soll={k for e in F for k in(e['key'],e['key_hoch']) if k}; print(len(D),'Eintraege, fehlend',len(soll-set(D)),'zuviel',len(set(D)-soll),'Formatfehler',pruefe(D))
    u=[]
    for e in F:   # Umriss: Deckung darf hoechstens 1 Originalpixel vom Original abweichen
        v=D[e['key']]; k=e['px']; g=e['rand']
        for p in range(64):
            x,y=p%8,p//8; nb=[g[(y+2+j)*12+x+2+i] for j in(-1,0,1) for i in(-1,0,1)]; m=sum(v[((y*4+j)*32+x*4+i)*4+3] for j in range(4) for i in range(4))/16
            if (all(nb) and m<200) or (not any(nb) and m>40): u.append((e['bogen'],e['tx'],e['ty']))
    print('Umriss abweichend:',len(set(u)),sorted(set(u))[:12])
    for name,X in(('Paket',{**D,**lies(str(HIER/'geteilt.bin'))}),('Grund',lies(str(HIER.parent/'grundpaket/hd.bin')))):
        L=sorted((l for l in naht(X) if l[1]>300),reverse=True); print(name,'Naehte: Mittel %.2f'%(sum(l[0] for l in L)/len(L)),'ueber 8:',sum(l[0]>8 for l in L),'von',len(L)); print(*L[:40],sep='\n')
