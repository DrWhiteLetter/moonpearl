"""rest2_alt.py [BOGEN...]: Kacheln, die in keinem Plan aus zusammen.sh stehen und nicht Link gehoeren. #=alt, L=Link, .=leer, -=neu, ?=unbekannt"""
import sys,re,importlib,subprocess; sys.path[:0]=['../figuren-glatt','../restgrafik']
from filter import *
LINK={int(z,16) for z in open('../link-neu/link-keys.txt').read().split()}; I={e['px']:e for e in FORMEN}
Z=[z for z in open('zusammen.sh') if 'einbau.py "$1"' in z][0]; N=subprocess.run(['zsh','-c','echo '+Z.split('"$1"')[1]],capture_output=True,text=True).stdout.split()
NEU={BOEGEN[b][2][(ty+y)*16+tx+x] for n in N for b,tx,ty,w,h,*_ in importlib.import_module('plan_'+n).PLAN for y in range(h) for x in range(w)}
def art(k):
    if not any(k): return '.'
    e=I.get(k)
    return '?' if not e else 'L' if e['key'] in LINK else '-' if k in NEU else '#'
if __name__=='__main__':
    for b in ['spr'+a for a in sys.argv[1:]] or sorted(BOEGEN):
        T=BOEGEN[b][2]; Q=[''.join(art(k) for k in T[i:i+16]) for i in range(0,len(T),16)]
        if sys.argv[1:] or '#' in ''.join(Q): print(b,sum(q.count('#') for q in Q),' '.join(Q))
