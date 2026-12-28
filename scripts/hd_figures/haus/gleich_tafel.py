"""gleich_tafel.py ZIEL.png [FIGUREN.bin] : Gegenstaende, die das Spiel beim Anfassen von Kachel auf Figur umschaltet; oben liegend, darunter bewegt"""
import sys,subprocess,os
from pathlib import Path
import os as _o; H=Path(__file__).resolve().parent; os.chdir(H.parent/'figuren-neu'); sys.path[:0]=['../figuren-glatt','../restgrafik']
from filter import *
import mische
PACK=H.parents[2]/'app/src/main/assets/hd-pack'
I={}
FP={}
for e in FORMEN:
    I.setdefault(e['px'],e)
    for k,v in e['pal'].items(): FP.setdefault(e['bogen'],{}).setdefault(k,v)
sys.path.insert(0,str(H.parents[1])); import hd_export_assets as X
_A=X.ZeldaAssets.from_file(H.parents[3]/'zelda3_assets.dat'); _MS=_A.get_uint16_array(X.ASSET_PALETTE_MISC_SPRITE_INDOORS)
MISC=lambda n:[(0,0,0)]+[X.bgr555_to_rgb(c)[:3] for c in _MS[n*7:n*7+7]]
AUSSEN={('spr001',14):MISC(6),('spr001',8):MISC(7),('spr011',14):MISC(8),('spr011',8):MISC(9)}   # Palette_MiscSprite_Outdoors
def sprite(D,b,tx,ty,n,m,pal=None):
    "-> (B,H,Liste RGBA)"
    W=n*32; O=[(0,0,0,0)]*(W*m*32)
    for y in range(m):
        for x in range(n):
            k=BOEGEN[b][2][(ty+y)*16+tx+x]
            if not any(k): continue
            e=I[k]; p=AUSSEN.get((b,pal)) or e['pal'].get(pal) or FP[b][pal]; t=D[e['key']]
            for i in range(1024):
                a,mi,s,c=t[i*4:i*4+4]
                if c: q=[min(255,round((p[a&15][z]*(1-mi/255)+p[a>>4][z]*mi/255)*s/128)) for z in range(3)]; O[(y*32+i//32)*W+x*32+i%32]=(*q,c)
    return W,m*32,O
def png(f):
    d=subprocess.run(['ffmpeg','-v','error','-i',str(f),'-f','rawvideo','-pix_fmt','rgba','-'],capture_output=True,check=True).stdout; return 64,len(d)//256,[tuple(d[i:i+4]) for i in range(0,len(d),4)]
def viertel(a): # 32x32 aus vier gespiegelten 16x16
    w,h,o=a; return 2*w,2*h,[o[(y if y<h else 2*h-1-y)*w+(x if x<w else 2*w-1-x)] for y in range(2*h) for x in range(2*w)]
def reihe(L,nx):
    w,h=L[0][0],L[0][1]; n=len(L)//nx; return nx*w,n*h,[L[(y//h)*nx+x//w][2][(y%h)*w+x%w] for y in range(n*h) for x in range(nx*w)]
O=lambda *n:[png(PACK/'tiles'/('darkworld' if z.startswith('dw') else 'overworld')/(z+'.png')) for z in n]
def paare(D):
    g=lambda w,l:[f'{w}_m16_{i:04d}' for i in l]; S=lambda *a:sprite(D,*a)
    return [('Busch',O('ow_bush')[0],S('spr001',6,0,2,2,14)),('Busch braun',O('ow_m16_1834')[0],S('spr001',6,0,2,2,8)),('Stein hell',O('ow_m16_0527')[0],S('spr001',4,0,2,2,14)),('Stein schwer',O('ow_m16_0569')[0],S('spr001',4,0,2,2,8)),('Schild',O('ow_m16_0257')[0],S('spr001',2,0,2,2,14)),
     ('Fels',reihe(O(*g('ow',(571,572,573,574))),2),viertel(S('spr001',10,0,2,2,14))),('Fels schwer',reihe(O(*g('ow',(877,878,884,885))),2),viertel(S('spr001',10,0,2,2,8))),
     ('DW Busch',O('dw_m16_0054')[0],S('spr011',6,0,2,2,14)),('DW Busch braun',O('dw_m16_1834')[0],S('spr011',6,0,2,2,8)),('DW Stein',O('dw_m16_0527')[0],S('spr011',4,0,2,2,14)),('DW schwer',O('dw_m16_0569')[0],S('spr011',4,0,2,2,8)),('DW Schild',O('dw_m16_0257')[0],S('spr011',2,0,2,2,14)),
     ('DW Fels',reihe(O(*g('dw',(571,572,573,574))),2),viertel(S('spr011',10,0,2,2,14))),('DW Fels schwer',reihe(O(*g('dw',(877,878,884,885))),2),viertel(S('spr011',10,0,2,2,8)))]
def male(P,ziel,grund=(96,140,60)):
    X=8+sum(max(a[0],b[0])+8 for _,a,b in P); HH=8+128+8+128+8; B=bytearray(bytes(grund)*(X*HH)); x0=8
    for _,a,b in P:
        for y0,(w,h,o) in ((8,a),(144,b)):
            for i,(r,g_,bl,al) in enumerate(o):
                if al: j=((y0+i//w)*X+x0+i%w)*3; B[j:j+3]=bytes((c*al+B[j+k]*(255-al))//255 for k,c in enumerate((r,g_,bl)))
        x0+=max(a[0],b[0])+8
    subprocess.run(['ffmpeg','-v','error','-y','-f','rawvideo','-pix_fmt','rgb24','-s',f'{X}x{HH}','-i','-','-vf','scale=iw*2:-1',ziel],input=bytes(B),check=True)
if __name__=='__main__':
    D=mische.lies(open(sys.argv[2] if len(sys.argv)>2 else PACK/'sprites/shapes.bin','rb').read()); P=paare(D); male(P,sys.argv[1]); print([p[0] for p in P])
