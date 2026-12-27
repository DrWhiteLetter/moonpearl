"""teile.py TYP...: Posen einer Figurensorte (hex) mit Haeufigkeit. Eintrag x/y:bogen.tx.ty[hv]*g = 16er-Teil (ohne *g 8er-Teil) an x/y, aus Bogen ab Kachel tx,ty; h/v gespiegelt; :rN Farbreihe. Vorderste Teile zuerst."""
import sys,glob,collections,pickle,os; sys.path[:0]=['../figuren-uebersicht','../figuren-glatt']
from filter import *
import bild
S=os.environ.get('HD_TMP','/tmp/hd_figures')+'/fz/'
I={e['px']:e for e in FORMEN}; TIEF={hochpx(k):k for k in I if I[k]['key_hoch']}
def ort(p):
    e=I.get(p) or I.get(TIEF.get(p)); return e and (e['bogen'],e['tx'],e['ty'])
def schl(r):
    b=bild.rahmen(r[6]); return tuple((x-b[0],y-b[1],fl&0xc0)+(ort(p) or ('?',0,0)) for x,y,fl,p in bild.teile(r[6]) if any(p)) if b else None
def _lies(f):
    A=collections.defaultdict(dict)
    for t,V in bild.lese(f).items():
        if t<1000:
            for r in V:
                k=schl(r)
                if k: q=A[t].setdefault((t,)+k,[r,0]); q[1]+=1
    return dict(A)
def posen(typen):
    P={}
    for t in typen:
        f='cache/%03x.pkl'%t
        if os.path.exists(f): P.update(pickle.load(open(f,'rb')))
    return P
if __name__=='__main__':
    if sys.argv[1:]==['cache']:
        from multiprocessing import Pool
        A=collections.defaultdict(dict)
        with Pool(6) as p:
            for R in p.imap_unordered(_lies,sorted(set(glob.glob(S+'?*_*.bin')+glob.glob(S+'n*.bin')+[S+'f.bin',S+'k3.bin']))):
                for t,Q in R.items():
                    for k,(r,n) in Q.items(): q=A[t].setdefault(k,[r,0]); q[1]+=n
        for t,Q in A.items(): pickle.dump({k:v for k,v in sorted(Q.items(),key=lambda e:-e[1][1])[:260]},open('cache/%03x.pkl'%t,'wb'))
        print(len(A)); sys.exit()
    P=posen([int(a,16) for a in sys.argv[1:]]); K=collections.Counter()
    for k,(r,n) in P.items():
        b=bild.rahmen(r[6]); z=[]
        for q in r[6]:
            T=list(bild.teile([q])); G=[(x-b[0],y-b[1],fl,p) for x,y,fl,p in T]
            if not any(any(p) for *_,p in G): continue
            x0=min(g[0] for g in G); y0=min(g[1] for g in G); fl=G[0][2]; o=[ort(p) for *_,p in G if any(p) and ort(p)]
            if len(T)==4:
                # Bogenplatz der oberen linken Kachel in Bogenrichtung
                e=[(g,ort(g[3])) for g in G if any(g[3]) and ort(g[3])]
                if not e: z.append('%d/%d:?'%(x0,y0)); continue
                g,oo=e[-1]; dx=(g[0]-x0)//8; dy=(g[1]-y0)//8; dx=1-dx if fl&64 else dx; dy=1-dy if fl&128 else dy; z.append('%d/%d:%s.%d.%d%s*g:r%d'%(x0,y0,oo[0][3:],oo[1]-dx,oo[2]-dy,('h' if fl&64 else '')+('v' if fl&128 else ''),fl>>1&7))
            elif o: z.append('%d/%d:%s.%d.%d%s:r%d'%(x0,y0,o[0][0][3:],o[0][1],o[0][2],('h' if fl&64 else '')+('v' if fl&128 else ''),fl>>1&7))
        K[' '.join(z)]+=n
    for k,n in K.most_common(90): print(n,k)
