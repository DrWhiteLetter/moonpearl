"""Alle Figurenkacheln. BOEGEN: dict name -> (breite, hoehe in Kacheln, liste von 64-Byte-Kacheln). Namen: 'spr000'..'spr102' (16x4), 'link' (16x56).
FORMEN: Liste dict(px, bogen, tx, ty, rand 12x12, hoch(bool), key, key_hoch, n, pal) - je Inhalt einmal. Bogen 'extra' = nur im Spiel gesehen.
Farbindizes: Gegnerboegen 1..7, im VRAM je nach Bogen auch als 9..15 ('hoch'); gezeichnet wird 1..7, packen() erzeugt beide Fassungen. link/extra: 1..15."""
import os,sys,struct,pickle
from pathlib import Path
_H=Path(__file__).resolve().parent; _M=_H.parents[3]; sys.path.insert(0,str(_M/'scripts')); sys.dont_write_bytecode=True
import hd_export_assets as _h
def fnv(k):
    h=0xcbf29ce484222325
    for b in k: h=((h^b)*0x100000001b3)&0xffffffffffffffff
    return h
def hochpx(k): return bytes(c+8 if c else 0 for c in k)
def _boegen():
    A=_h.ZeldaAssets.from_file(_M.parent/'zelda3_assets.dat'); B={}
    for i in range(103):
        d=A.get_spr_sheet_raw(i); B['spr%03d'%i]=(16,4,[bytes(_h.decode_tile_3bpp(d,t*24)) for t in range(64)])
    d=A.get_bytes(_h.ASSET_LINK_GRAPHICS); B['link']=(16,56,[bytes(_h.decode_tile_4bpp(d,t*32)) for t in range(len(d)//32)])
    return B
BOEGEN=_boegen()
_OBJ=_H/'obj.pickle'
def _rand(w,h,T,tx,ty):
    def px(x,y): return T[(y>>3)*w+(x>>3)][(y&7)*8+(x&7)] if 0<=x<w*8 and 0<=y<h*8 else 0
    r=[]; X0,Y0=tx*8,ty*8; bx,by=X0&~15,Y0&~15
    for y in range(-2,10):
        for x in range(-2,10):
            X,Y=X0+x,Y0+y; v=px(X,Y)
            if not(bx<=X<bx+16 and by<=Y<by+16):  # ausserhalb des 16er-Blocks nur, wenn die Figur dort weitergeht
                cx,cy=min(bx+15,max(bx,X)),min(by+15,max(by,Y)); nx,ny=(bx-1 if X<bx else bx+16 if X>bx+15 else X),(by-1 if Y<by else by+16 if Y>by+15 else Y)
                if not(px(cx,cy) and px(nx,ny)): v=0
            r.append(v)
    return r
def _saeubern(k,spiel,bogen):
    "Nachbarpunkt aus dem Spiel nur behalten, wenn die Figur dort wirklich weitergeht (eigener Randpunkt gesetzt) oder der Bogen dasselbe zeigt"
    r=[]
    for y in range(12):
        for x in range(12):
            v=spiel[y*12+x]; X,Y=x-2,y-2
            if not(0<=X<8 and 0<=Y<8):
                b=bogen[y*12+x] if bogen else 0
                if not k[min(7,max(0,Y))*8+min(7,max(0,X))]: v=b if b else 0
                elif not v: v=b
            else: v=k[Y*8+X]
            r.append(v)
    return r
def _formen():
    F={}; O=pickle.load(open(_OBJ,'rb')) if _OBJ.exists() else {}
    for name,(w,h,T) in BOEGEN.items():
        for t,k in enumerate(T):
            if not any(k) or k in F: continue
            F[k]=dict(px=k,bogen=name,tx=t%w,ty=t//w,rand=_rand(w,h,T,t%w,t//w),key=fnv(k),key_hoch=None if name=='link' else fnv(hochpx(k)),n=0,pal={})
    hoch={hochpx(k):k for k in F if F[k]['key_hoch']}
    for k,o in O.items():
        if not any(k): continue
        b=k if k in F else hoch.get(k); d=8 if b is not k and b is not None and k not in F else 0
        if b is None:
            F[k]=dict(px=k,bogen='extra',tx=0,ty=0,rand=_saeubern(k,o['rand'],None),key=fnv(k),key_hoch=None,n=o['n'],pal=dict(o['pal'])); continue
        e=F[b]
        if o['n']>e['n']: e['rand']=_saeubern(b,[(c-d if 0<c-d<8 or not e['key_hoch'] else 0) if c else 0 for c in o['rand']],e['rand'])
        e['n']+=o['n']
        for p,c in o['pal'].items(): e['pal'].setdefault(p+(8 if d else 0),c)  # Reihe 0..7 = Farben 1..7, 8..15 = Farben 9..15 derselben Reihe
    return list(F.values())
FORMEN=_formen()
def lies(f):
    d=open(f,'rb').read(); assert len(d)%4104==0; return {struct.unpack_from('<Q',d,i)[0]:d[i+8:i+4104] for i in range(0,len(d),4104)}
def schreib(f,D): open(f,'wb').write(b''.join(struct.pack('<Q',k)+D[k] for k in sorted(D)))
def rgba(T): return b''.join(bytes((a|b<<4,m,s,al)) if al else b'\0\0\0\0' for a,b,m,s,al in T)
def eintraege(e,T):
    "T = 1024 Tupel (A,B,mix,shade,deckung) -> {key: 4096 Byte}, bei Gegnerboegen auch die hohe Fassung"
    D={e['key']:rgba(T)}
    if e['key_hoch']: D[e['key_hoch']]=rgba([(a+8,b+8,m,s,al) for a,b,m,s,al in T])
    return D
def pruefe(D):
    n=0
    for k,v in D.items():
        for i in range(0,4096,4):
            if v[i+3] and (not v[i]&15 or not v[i]>>4): n+=1; print('Index 0',hex(k),i//4); break
            if not v[i+3] and any(v[i:i+3]): n+=1; print('Rest',hex(k),i//4); break
    return n
