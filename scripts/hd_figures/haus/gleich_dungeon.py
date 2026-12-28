"""gleich_dungeon.py ZIEL.png RAEUME.bin [FIGUREN.bin]: wie gleich_tafel.py fuer die Dungeons; Zeilen: Vorlage Kachel, Kachel HD, Vorlage Figur, Figur HD"""
import sys
AV=sys.argv[:]; import haus; from haus import *
sys.path.insert(0,str(R/'scripts')); import hd_export_assets as X
AS=X.ZeldaAssets.from_file(R.parent/'zelda3_assets.dat'); PT=AS.get_uint16_array(X.ASSET_PREDEFINED_TILE_DATA)
import gleich_tafel as T
PG=[(0,0,0),(49,49,49),(90,90,90),(172,123,82),(213,172,49),(123,74,74),(238,238,238),(164,164,164)]
def worte(o): a=PT[o//2:o//2+4]; return [[a[0],a[2]],[a[1],a[3]]]   # spaltenweise
def kachel(D,raum,W):
    r=RAEUME[raum]; w=len(W[0])*32; roh=[(0,0,0,0)]*(w*len(W)*32); hd=roh[:]
    for y,z in enumerate(W):
        for x,u in enumerate(z):
            k=r.kachel(u&1023); p=u>>10&7
            if not any(k): continue
            c,f=kanon(k); t=D.get(fnv(c)); f^=u>>14&3
            for i in range(1024):
                X_,Y_=i%32,i//32; X2=31-X_ if f&1 else X_; Y2=31-Y_ if f&2 else Y_; j=(y*32+Y_)*w+x*32+X_; q=c[(Y2>>2)*8+(X2>>2)]
                if q: roh[j]=(*map(int,r.farbe(p,q)),255)
                if t:
                    a,mi,s,cv=t[(Y2*32+X2)*4:][:4]
                    if cv: A,B=r.farbe(p,a&15),r.farbe(p,a>>4); hd[j]=(*[min(255,round((A[z]*(1-mi/255)+B[z]*mi/255)*s/128)) for z in range(3)],255)
    return (w,len(W)*32,roh),(w,len(W)*32,hd)
def figroh(b,tx,ty,n,m,P):
    W=n*32; return W,m*32,[((*P[c],255) if (c:=T.BOEGEN[b][2][(ty+(i//W)//32)*16+tx+(i%W)//32][((i//W)%32//4)*8+(i%W)%32//4]) else (0,0,0,0)) for i in range(W*m*32)]
def fig(S,b,tx,ty,n,m,P):
    W=n*32; O=[(0,0,0,0)]*(W*m*32)
    for y in range(m):
        for x in range(n):
            k=T.BOEGEN[b][2][(ty+y)*16+tx+x]; t=S[T.I[k]['key']]
            for i in range(1024):
                a,mi,s,c=t[i*4:i*4+4]
                if c: O[(y*32+i//32)*W+x*32+i%32]=(*[min(255,round((P[a&15][z]*(1-mi/255)+P[a>>4][z]*mi/255)*s/128)) for z in range(3)],c)
    return W,m*32,O
if __name__=='__main__':
    D=mische.lies(open(AV[2],'rb').read()); S=mische.lies(open(AV[3] if len(AV)>3 else T.PACK/'sprites/shapes.bin','rb').read()); Z=[]
    print({hex(o):[[hex(q) for q in z] for z in worte(o)] for o in (0xe92,0xe52,0xe62,0xe6a,0xe72,0xe7a)})
    gr=[a+b for a,b in zip(worte(0xe62),worte(0xe6a))]+[a+b for a,b in zip(worte(0xe72),worte(0xe7a))]
    for name,raum,W,b,tx,ty,n,m,v in (('Krug',0x80,[[0xd28,0x4d28],[0xd38,0x4d38]],'spr010',6,0,2,2,0),('Schaedel',0x4a,worte(0xe92),'spr010',4,0,2,2,0),('Schiebeblock',0x80,worte(0xe52),'spr000',12,0,2,2,0),('Grosser Stein',0x4a,gr,'spr010',10,0,2,2,1)):
        a,h=kachel(D,raum,W); P=PG; x,y=figroh(b,tx,ty,n,m,P),fig(S,b,tx,ty,n,m,P)
        if v: x,y=T.viertel(x),T.viertel(y)
        Z+=[(name,a,h),(name,x,y)]
    T.male(Z,AV[1],(90,110,120))
