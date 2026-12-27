# effekte1_rand.py : Deckung am Aussenrand des Gesamtbilds, wo das Original dort leer ist (Kante: Punkte mit Deckung, * = staerker als 40 %)
import sys,importlib
sys.path[:0]=['.','../figuren-glatt'];sys.path.append('../restgrafik')
import teile
from filter import *
for g in 'abcd':
    n=0
    for b,tx,ty,w,h,bd,*_ in importlib.import_module('plan_effekte1'+g).PLAN:
        d=open('aus/effekte1%s/%s'%(g,bd),'rb').read();W=w*32;H=h*32
        o=lambda x,y:BOEGEN[b][2][(ty+y//8)*16+tx+x//8][y%8*8+x%8]
        a=lambda x,y:d[(y*W+x)*5+4]
        R=[]
        for nm,L,ori,neu in (('links',h*8,lambda i:o(0,i),lambda j:a(0,j)),('rechts',h*8,lambda i:o(w*8-1,i),lambda j:a(W-1,j)),('oben',w*8,lambda i:o(i,0),lambda j:a(j,0)),('unten',w*8,lambda i:o(i,h*8-1),lambda j:a(j,H-1))):
            s=''.join(('.' if (m:=max(neu(i*4+k) for k in range(4)))<50 else '+' if m<102 else '*') if not ori(i) else ('o' if max(neu(i*4+k) for k in range(4))>50 else '_') for i in range(L))
            if '*' in s or ('-v' in sys.argv and '+' in s): R.append('%s %s'%(nm,s))
        if R: n+=1;print(g,bd,' | '.join(R))
    print('==',g,n)
# mit -h: Sperrstrecken fuer effekte1_rand.h (Randpunkte, an denen das Original leer ist, w=0, oder nur mit Aussenfarbe endet, w=.6)
if '-h' in sys.argv:
    AUS=dict(b='f6 d0 d2 d4 d12 d14 h0 h32 h4 h5 h6 i3 i7',c='f0 f2 f4 f8 f10 f12 b11 c03 c6 k0 p8 l6 l8 j15',d='A0 K2 P103 F3 F2')
    Z=[]
    for g in AUS:
        for b,tx,ty,w,h,bd,*_ in importlib.import_module('plan_effekte1'+g).PLAN:
            if bd not in AUS[g].split(): continue
            o=lambda x,y:BOEGEN[b][2][(ty+y//8)*16+tx+x//8][y%8*8+x%8]
            au={3} if b=='spr003' else {2}
            for s,L,f in (('l',h*8,lambda i:o(0,i)),('r',h*8,lambda i:o(w*8-1,i)),('o',w*8,lambda i:o(i,0)),('u',w*8,lambda i:o(i,h*8-1))):
                v=[f(i) for i in range(L)];t=[None]*L;i=0
                while i<L:
                    j=i
                    while j<L and bool(v[j])==bool(v[i]): j+=1
                    c=0. if not v[i] else (.6 if set(v[i:j])<=au else None)
                    for k in range(i,j): t[k]=c
                    i=j
                i=0
                while i<L:
                    j=i
                    while j<L and t[j]==t[i]: j+=1
                    if t[i] is not None: Z.append('{"%s%s",\'%s\',%d,%d,%.1ff}'%(g,bd,s,i,j-1,t[i]))
                    i=j
    open('effekte1_rand.h','w').write('// erzeugt von effekte1_rand.py -h : Randstrecken, an denen ein Bild vor dem Kachelrand auslaufen muss (Seite, von, bis, Zugabe)\n#pragma once\nstruct Sperre{const char*n;char s;int a,b;float w;};\nstatic const Sperre SPERREN[]={\n'+',\n'.join(Z)+'};\n')
