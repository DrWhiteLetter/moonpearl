"""mische.py: uebernimmt front.bin und front-obj.bin in die beiden Bibliotheken, wiederholbar."""
import os,sys,struct,zlib
H=os.path.dirname(os.path.abspath(__file__)); R=H+'/../../..'; sys.path.insert(0,R+'/scripts')
import hd_pack_shapes as p
def lies(d):
    n,t=struct.unpack_from('<II',d,8); o=16; K=struct.unpack_from(f'<{n}Q',d,o); o+=8*n; F=struct.unpack_from(f'<{n}H',d,o); o+=2*n
    O=struct.unpack_from(f'<{t+1}I',d,o); o+=4*(t+1); T=[zlib.decompress(d[o+O[i]:o+O[i+1]],-15) for i in range(t)]; D={}
    for k,f in zip(K,F):
        v=T[f&32767]
        if f>>15: v=bytes(a+0x88 if c else 0 for a,c in zip(v[:1024],v[3072:]))+v[1024:]
        D[k]=b''.join(bytes(v[i+1024*j] for j in range(4)) for i in range(1024))
    return D
def misch(ziel,neu,ersetzen):
    Z=R+'/app/src/main/assets/hd-pack/'+ziel; A=lies(open(Z,'rb').read()); N=p.read_records(__import__('pathlib').Path(H+'/'+neu)); D={**A,**N} if ersetzen else {**N,**A}
    d=p.pack(D); assert lies(d)==D; open(Z,'wb').write(d); print(ziel,len(A),'->',len(D),'Formen',len(d),'Byte')
if __name__=='__main__':
    misch('tiles/rooms/shapes.bin','front.bin',True); misch('sprites/shapes.bin','front-obj.bin',False)
