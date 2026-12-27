"""Alle Pakete -> ../gesamt/hd.bin (spaetere ueberschreiben fruehere); Aufruf mit Bogennamen erzeugt Bilder in ../gesamt/"""
import sys,os; sys.path.insert(0,os.path.dirname(os.path.abspath(__file__)))
from figuren import *; import vorschau
R=os.path.dirname(os.path.abspath(__file__))+'/../'; O=R+'gesamt/'; os.makedirs(O,exist_ok=True); D={}
for p in('grundpaket/hd.bin','figuren-a/hd.bin','figuren-b/hd.bin','figuren-c/hd.bin','figuren-d/hd.bin','figuren-d/geteilt.bin','../link-neu/hd.bin'):
    d=lies(R+p); print(p,len(d),'neu',len(d.keys()-D.keys())); D.update(d)
def saum(D):
    "Deckung nur in der aeussersten Texelreihe (naechste Reihe an dieser Stelle leer) ergibt duenne Linien ohne Nachbarkachel: entfernen"
    n=0
    for k,v in D.items():
        w=bytearray(v); a=lambda x,y: v[(y*32+x)*4+3]
        for i in range(32):
            for p,q in(((i,0),(i,1)),((i,31),(i,30)),((0,i),(1,i)),((31,i),(30,i))):
                if a(*p) and a(*q)<16: o=(p[1]*32+p[0])*4; w[o:o+4]=bytes(4); n+=1
        D[k]=bytes(w)
    return n
print('Saumpunkte entfernt',saum(D))
if len(sys.argv)<2: schreib(O+'hd.bin',D); print(len(D),'Fehler',pruefe(D))
def holen(e): d=D[e['key']]; return [(d[i]&15,d[i]>>4,d[i+1],d[i+2],d[i+3]) for i in range(0,4096,4)]
for n in sys.argv[1:]: vorschau.bogen(n,O+n+'.png',holen,z1=8 if n=='link' else None)
