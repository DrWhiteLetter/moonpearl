"""obj.bin/vram.bin des Renderers -> werkzeug/obj.pickle"""
import struct,pickle,os
H=os.path.dirname(os.path.abspath(__file__)); d=open(H+'/../renderer/obj.bin','rb').read(); O={}
for i in range(0,len(d),520):
    k,n,mod,gr=struct.unpack_from('<QIII',d,i); px=d[i+20:i+84]
    if mod>>31 or not any(px): continue
    z=struct.unpack_from('<8I',d,i+232); f=struct.unpack_from('<128H',d,i+264); P={}
    for r in sorted(range(8),key=lambda r:-z[r]):
        if z[r]: P[r]=[tuple(((c>>(5*j))&31)*255//31 for j in range(3)) for c in f[r*16:r*16+16]]
    O[px]=dict(n=n,rand=list(d[i+88:i+232]),pal=P,groesse=gr,mod=mod)
v=open(H+'/../renderer/vram.bin','rb').read(); m=0
for i in range(0,len(v),76):
    px=v[i+12:i+76]
    if any(px) and px not in O:
        O[px]=dict(n=0,rand=[px[min(7,max(0,y))*8+min(7,max(0,x))] if 0<=x<8 and 0<=y<8 else 0 for y in range(-2,10) for x in range(-2,10)],pal={}); m+=1
pickle.dump(O,open(H+'/obj.pickle','wb')); print(len(O)-m,'gezeigt',m,'nur geladen')
