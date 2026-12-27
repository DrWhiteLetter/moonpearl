"""Licht der Gegner und Personen von oben statt von oben links: gespiegelte Kacheln passen dann zu ungespiegelten.
Aendert nur den Helligkeitswert vorhandener Kacheln (Boegen 9..93, 100..102). hd.bin -> hd-licht.bin"""
from multiprocessing import Pool
import inspect
from filter import *
q=inspect.getsource(D.woelbung); n=q.replace("*.5*.6+","*0.+").replace("*.5*.8","*.5"); assert n!=q and n.count("*0.+")==1
exec(compile(n,'licht','exec'),D.__dict__)
LINK=lies(str(HIER.parent/'link-neu/hd.bin')); G=lies(str(HIER/'hd.bin'))
B={'spr%03d'%i for i in [*range(9,94),*range(100,103)]}-set(D.FLACH)
def f(i):
    e=FORMEN[i]; v=G[e['key']]
    if e['key'] in LINK or all(v[j+2]==128 for j in range(0,4096,4) if v[j+3]): return {}
    P=D.palette(e); dk=bytes((1 if c and D.hell(P[c])<62 else 0) if P else c in(5,13) for c in range(16)); e['_dunkel']=dk
    s=D.woelbung(e,D.umfeld(e)); T=[]
    for j in range(1024):
        ab,m,_,al=v[j*4:j*4+4]; a,b=ab&15,ab>>4; w=s[j]
        if not al: T.append((0,0,0,0,0)); continue
        if dk[a]: w=128+(w-128)*m//255 if not dk[b] else 128
        elif P and D.hell(P[a])>225: w=max(w,120)
        T.append((a,b,m,w,al))
    return eintraege(e,T)
if __name__=='__main__':
    N=dict(G)
    with Pool(6) as p:
        for d in p.imap_unordered(f,[i for i,e in enumerate(FORMEN) if e['bogen'] in B],32): N.update(d)
    assert N.keys()==G.keys() and all(N[k][i::4]==G[k][i::4] for k in G for i in(0,1,3))
    schreib(str(HIER/'hd-licht.bin'),N); print('geaendert',sum(N[k]!=G[k] for k in G),'von',len(G),'Fehler',pruefe(N))
