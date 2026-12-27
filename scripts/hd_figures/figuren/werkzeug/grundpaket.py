"""Grundpaket aller Formen -> ../grundpaket/hd.bin (4 Prozesse)"""
import os,sys; sys.path.insert(0,os.path.dirname(os.path.abspath(__file__)))
from multiprocessing import Pool
from figuren import *; import grund
def f(i): return eintraege(FORMEN[i],grund.hd(FORMEN[i]))
if __name__=='__main__':
    D={}
    with Pool(4) as p:
        for d in p.imap_unordered(f,range(len(FORMEN)),64): D.update(d)
    o=os.path.dirname(os.path.abspath(__file__))+'/../grundpaket'; os.makedirs(o,exist_ok=True); schreib(o+'/hd.bin',D); print(len(D),'Eintraege, Fehler',pruefe(D))
