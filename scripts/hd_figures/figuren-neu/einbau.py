"""einbau.py AUSGABE NAME...: setzt plan_NAME.py (Bilder in aus/NAME) in die Formenbibliothek vorher-shapes.bin ein"""
import sys,importlib; sys.path[:0]=['../figuren-glatt','../restgrafik']
from filter import *
import mische
A=mische.lies(open('vorher-shapes.bin','rb').read()); LINK={int(z,16) for z in open('../link-neu/link-keys.txt').read().split()}; N=dict(A); I={e['px']:e for e in FORMEN}; da={}; gem=0
for name in sys.argv[2:]:
    for b,tx,ty,n,m,bd,sx,sy,bw in importlib.import_module('plan_'+name).PLAN:
        d=open(f'aus/{name}/{bd}','rb').read(); W=bw*4
        for y in range(m):
            for x in range(n):
                k=BOEGEN[b][2][(ty+y)*16+tx+x]; e=I.get(k)
                if not any(k): continue
                if not e: print('unbekannt',name,b,tx+x,ty+y); continue
                if e['key'] in LINK: print('gehoert Link',name,b,tx+x,ty+y); continue
                if k in da:
                    if da[k][0]!=name: print('SCHON VON',da[k],'belegt:',name,b,tx+x,ty+y)
                    gem+=1; continue
                da[k]=(name,b,tx+x,ty+y); T=[]
                for v in range(32):
                    for u in range(32): i=(((y+sy)*32+v)*W+(x+sx)*32+u)*5; T.append(tuple(d[i:i+5]))
                for q,v in eintraege(e,T).items():
                    if q in A: N[q]=v
print('Kacheln',len(da),'doppelt genutzt',gem,'Fehler',pruefe(N)); d=mische.p.pack(N); open(sys.argv[1],'wb').write(d); print(len(d),'Byte')
