"""orig_m16.py ZIEL.png GEBIET SPALTEN map16 ... : links Vorlage, rechts HD-Kachel (Lichtwelt)"""
import sys; from gleich import *
import re
def original(gebiet,nr):
    A=T._A; M=A.get_uint16_array(X.ASSET_MAP16_TO_MAP8); t=open(R_/'external/zelda3/src/load_gfx.c').read(); v=[int(x) for x in re.findall(r'\b\d+\b',re.sub(r'//.*','',re.search(r'kAuxTilesets\[\d+\]\[4\] = \{(.*?)\n\};',t,re.S).group(1)))]
    for i in range(len(v)//4): X.K_AUX_TILESETS.setdefault(i,tuple(v[i*4:i*4+4]))
    d=gebiet>=64; vr=X.load_bg_vram_512(A,33 if d else 32,A.get_bytes(X.ASSET_OVERWORLD_AUX_TILE_THEMES)[gebiet]); cg=X.build_ow_cgram(A,(gebiet&63 in(3,5,7))*2+d,A.get_bytes(X.ASSET_OVERWORLD_BG_PALETTES)[gebiet],0); O={}
    for n in nr:
        o=[]
        for y in range(16):
            for x in range(16):
                w=M[n*4+(y//8)*2+x//8]; a,b=x%8,y%8; a=7-a if w&0x4000 else a; b=7-b if w&0x8000 else b; q=vr[w&0x1ff][b*8+a]; o.append((*cg[w>>10&7][q][:3],255) if q else (0,0,0,255))
        O[n]=(64,64,[o[(i//64)//4*16+i%64//4] for i in range(4096)])
    return O
if __name__=='__main__':
    g,s=int(sys.argv[2],16),int(sys.argv[3]); L=[int(x,0) for x in sys.argv[4:]]; O=original(g,L); P=[]
    for n in L:
        f=R_/KP/('darkworld/dw' if g>=64 else 'overworld/ow'); f=Path(f'{f}_m16_{n:04d}.png'); P.append(png(f) if f.exists() else (64,64,[(255,0,0,255)]*4096)); 
        if not f.exists(): print('fehlt',n)
    a,b=reihe([O[n] for n in L],s),reihe(P,s); w,h,_=a; B=bytearray()
    for y in range(h): B+=bytes(sum((p[:3] for p in a[2][y*w:y*w+w]),()))+bytes(30)+bytes(sum((p[:3] for p in b[2][y*w:y*w+w]),()))
    subprocess.run(['ffmpeg','-v','error','-y','-f','rawvideo','-pix_fmt','rgb24','-s',f'{2*w+10}x{h}','-i','-','-vf','scale=iw*3:-1:flags=neighbor',sys.argv[1]],input=bytes(B),check=True)
