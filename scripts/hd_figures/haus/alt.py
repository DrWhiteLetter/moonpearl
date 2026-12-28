"""alt.py PACK.bin RAUM... : welche Kacheln eines Raums (alle drei Animationsphasen) noch das Bild aus aus/vorher.bin haben"""
from haus import *
A=mische.lies(open(H/'aus/vorher.bin','rb').read()); B=mische.lies(open(sys.argv[1],'rb').read())
for r in sys.argv[2:]:
    d={}
    for ph in range(3):
        R=phase(int(r,16),ph)
        for L in(R.bg1,R.bg2):
            for i,w in enumerate(L):
                k=R.kachel(w&1023)
                if any(k):
                    q=fnv(kanon(k)[0])
                    if q not in B: d.setdefault(f'{w&1023:03x}FEHLT',(ph,i%64,i//64))
                    elif sum(a!=b for a,b in zip(A[q],B[q]))<=8: d.setdefault(f'{w&1023:03x}',(ph,i%64,i//64))
    d.pop('015',0); d.pop('1ef',0); print(r,d)
