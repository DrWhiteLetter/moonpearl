"""Einheitlicher Glaettungsfilter fuer die vorhandenen Figurenkacheln: der Kern aus figuren-d, auf alle Boegen angewandt. Zeichnet nichts neu."""
import sys,importlib.util
from pathlib import Path
HIER=Path(__file__).resolve().parent; FIG=HIER.parent/'figuren'
sys.path[:0]=[str(FIG/'werkzeug')]; sys.dont_write_bytecode=True
_s=importlib.util.spec_from_file_location('filter_d',FIG/'figuren-d/zeichne.py'); D=importlib.util.module_from_spec(_s); _s.loader.exec_module(D)
from figuren import *
# Fundorte fuer alle Gegnerboegen statt nur fuer figuren-d
D.ORTE.clear()
for n in BOEGEN:
    if n=='link': continue
    for t,k in enumerate(BOEGEN[n][2]):
        if any(k): D.ORTE.setdefault(k,[]).append((n,t%16,t//16))
import ctypes,subprocess,os
def _lib():
    so=HIER/'kern.dylib'; c=HIER/'kern.c'
    if not so.exists() or so.stat().st_mtime<c.stat().st_mtime:
        t=HIER/('kern%d.dylib'%os.getpid()); subprocess.check_call(['cc','-O3','-shared','-o',str(t),str(c)]); os.replace(t,so)
    return ctypes.CDLL(str(so))
D._L=_lib()
def glatt(e): return D.hd(e,hand=False)
