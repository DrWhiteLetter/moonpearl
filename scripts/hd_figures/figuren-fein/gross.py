"""gross.py ORDNER aus.png namen...: Einzelbilder doppelt gross nebeneinander"""
import sys,os; sys.path[:0]=['../figuren-uebersicht']; import bild,struct,zlib
def lade(f): D=open(f,'rb').read(); W,H=struct.unpack_from('>II',D,16); i=D.index(b'IDAT'); n=struct.unpack_from('>I',D,i-4)[0]; r=zlib.decompress(D[i+4:i+4+n]); return W,H,[tuple(r[y*(W*3+1)+1+x*3:y*(W*3+1)+4+x*3]) for y in range(H) for x in range(W)]
X=[lade('%s/%s/%s.png'%(sys.argv[1],a[0],a[1:])) for a in sys.argv[3:]]; W=sum(x[0]*2+16 for x in X); H=max(x[1] for x in X)*2; O=[(118,150,92)]*(W*H); p=8
for w,h,B in X:
    for y in range(h*2):
        for x in range(w*2): O[(H-h*2+y)*W+p+x]=B[y//2*w+x//2]
    p+=w*2+16
bild.png(sys.argv[2],W,H,O)
