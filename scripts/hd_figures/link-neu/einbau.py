"""einbau.py: geaenderte Kacheln aus hd.bin in sprites/shapes.bin uebernehmen (nach bauen.py; alle anderen Figuren bleiben).
Punkte nur in der aeussersten Reihe einer Kachel fallen weg wie in ../figuren/werkzeug/zusammen.py: sonst duenne Linien."""
import os,sys
H=os.path.dirname(os.path.abspath(__file__)); sys.path[:0]=[H+'/../restgrafik',H+'/../figuren/werkzeug',H+'/../../']
import mische, figuren as f, hd_pack_shapes as pk
Z=H+'/../../../app/src/main/assets/hd-pack/sprites/shapes.bin'
def saum(v):
    w=bytearray(v); a=lambda x,y: v[(y*32+x)*4+3]
    for i in range(32):
        for p,q in(((i,0),(i,1)),((i,31),(i,30)),((0,i),(1,i)),((31,i),(30,i))):
            if a(*p) and a(*q)<16: o=(p[1]*32+p[0])*4; w[o:o+4]=bytes(4)
    return bytes(w)
A=mische.lies(open(Z,'rb').read()); N={k:saum(v) for k,v in f.lies(sys.argv[1] if len(sys.argv)>1 else H+'/hd.bin').items()}
g=[k for k in N if A[k]!=N[k]]; A.update(N); d=pk.pack(A); assert mische.lies(d)==A; open(Z,'wb').write(d); print(len(g),'Kacheln geaendert,',len(d),'Byte')
