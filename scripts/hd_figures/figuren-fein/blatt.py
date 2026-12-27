"""blatt.py ORDNER neue-shapes.bin: Uebersichtsseite mit neuen Formen (FORMEN) nach ORDNER/x neu malen"""
import sys,os,pickle; sys.path[:0]=['../figuren-uebersicht']; import bild
F=sys.argv[1]; Z=sys.argv[2]
from multiprocessing import Pool
def f(a): d,(t,n),v=a; W,H,B=bild.malen(v); os.makedirs(Z+'/'+d,exist_ok=True); bild.png('%s/%s/%03x_%x.png'%(Z,d,t,n),W,H,B)
if __name__=='__main__':
    import re; s=open('../figuren-uebersicht/seite.py').read(); w=set(re.findall(r"([pqnmhk])([0-9a-f]+)_([0-9a-f]+) ",s)); L=[]
    for d in 'pqnmhk':
        for (t,n),v in pickle.load(open(F+'/'+d+'/wahl.pkl','rb')).items():
            if (d,'%03x'%t,'%x'%n) in w: L.append((d,(t,n),v))
    with Pool(6) as p: p.map(f,L)
    print(len(L))
