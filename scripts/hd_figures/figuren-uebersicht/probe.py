"""probe.py ordner anzahl dateien...: je Sorte die verschiedenen Bilder, Name typ_n.png, dazu liste.txt (Herkunft)"""
import sys,os,bild,pickle
from collections import defaultdict
d=sys.argv[1]; N=int(sys.argv[2]); T=defaultdict(list); os.makedirs(d,exist_ok=True)
for f in sys.argv[3:]:
    for t,v in bild.lese(f).items(): T[t]+=v
A={}
for t,V in sorted(T.items()):
    S={}
    for v in V:
        r=bild.rahmen(v[6])
        if not r: continue
        x0,y0,_,_=r; k=tuple((q[0][0]-x0,q[0][1]-y0,q[0][2],b''.join(q[1])) for q in v[6]); S.setdefault(k,[0,v]); S[k][0]+=1
    E=sorted(S.values(),key=lambda e:-e[0]); E=E[:N//2]+E[N//2::max(1,(len(E)-N//2)//(N-N//2))][:N-N//2]
    for n,(c,v) in enumerate(E):
        W,H,B=bild.malen(v)
        if W>900 or H>900: continue
        A[t,n]=v; bild.png('%s/%03x_%x.png'%(d,t,n),W,H,B)
pickle.dump(A,open(d+'/wahl.pkl','wb')); print(len(T),len(A),'fehlende Formen',len(bild.fehlt))
