"""stand.py ZIEL.bin : kennzeichnet stehende Gegenstaende (Statue, Feuerschale, Truhe ...) und die Mauern und Bodenleisten, die hinter ihnen weitergehen.
Texel mit Deckung 253 = steht (kHdShapeGround_Stands), Texel 513 = Leiste waagrecht (Row), Texel 514 = senkrecht (Column). Mehrfach anwendbar."""
import importlib
from haus import *
DINGE={'fass','bo_ritter','bo_kessel','bo_kalt','di_fackelaus','di_truhe','di_truheauf','fackel','fackelb','fackelc','kalt','schale','schaleb','schalec','truhe','truheauf','d14_goetze'}
PLAENE=('plan_moebel1','plan_boeden_neu','plan_dinge','plan_kueche_feuer','plan_moebel2','plan_dungeon14')
WAAGRECHT='3391486e2833d15f 2d73df44fa003a11 157b64ec9429a71e 2db3d555986fd6cf d71a6205d70055e9 6014f9d8c557d6f8 47a502ee2797dfe2 48bf035e09512ff4'
SENKRECHT='13e18cd09a03985f bf0bec4a16523027 27af7b42a1d659b4 ee4d46257ee3172f 89e33a82ada0d6f1'
def dinge():
    K=set()
    for p in PLAENE:
        for n,raum,eb,x0,y0 in importlib.import_module(p).PLAN:
            if n not in DINGE: continue
            w,h,_=bild(n); r=phase(*raum) if isinstance(raum,tuple) else RAEUME[raum]; L=r.bg1 if eb==1 else r.bg2
            for ty in range(h):
                for tx in range(w):
                    k=r.kachel((eb[ty][tx] if isinstance(eb,(list,tuple)) else L[(y0+ty)*64+x0+tx])&1023)
                    if any(k): K.add(fnv(kanon(k)[0]))
    return K
def setze(D):
    K=dinge(); W={int(k,16) for k in WAAGRECHT.split()}; V={int(k,16) for k in SENKRECHT.split()}; n=0
    for k,v in D.items():
        e=bytearray(v)
        for i in range(3,4096,4):
            if e[i]==253: e[i]=252
        if k in K and any(128<c<254 for c in e[3::4]):
            i=next((i for i in range(10,1024) if e[i*4+3]==255 and i not in(512,513,514)),None) or max(range(10,1024),key=lambda i:e[i*4+3] if e[i*4+3]<254 else 0)
            e[i*4+3]=253; n+=1
        for m,o in((W,513),(V,514)):
            if k in m: assert e[o*4+3] in(254,255),hex(k); e[o*4+3]=254
        D[k]=bytes(e)
    return n
if __name__=='__main__':
    f=sys.argv[1]; D=mische.lies(open(f,'rb').read()); print(setze(D),'stehende Kacheln'); d=mische.p.pack(D); assert mische.lies(d)==D; open(f,'wb').write(d)
