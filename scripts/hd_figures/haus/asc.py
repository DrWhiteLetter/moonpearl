"""asc.py RAUM x0 y0 x1 y1 [1|2|b]: Farbindizes, Palette und Lage einer Stelle (8er-Kacheln)"""
from haus import *
def dump(r,x0,y0,x1,y1,l='b'):
    R=A[int(r,16)]
    for n,L in(('bg1',R.bg1),('bg2',R.bg2)):
        if l!='b' and n[-1]!=l: continue
        W=[[L[y*64+x] for x in range(x0,x1)] for y in range(y0,y1)]
        if not any(any(R.kachel(w&1023)) for z in W for w in z): continue
        print(n,r)
        for z in W:
            print(' '.join(f'{w&1023:03x}{"h" if w&0x4000 else "-"}{"v" if w&0x8000 else "-"}p{w>>10&7} ' for w in z))
            for y in range(8):
                o=''
                for w in z:
                    k=R.kachel(w&1023); o+=''.join('.123456789abcdef'[k[(7-y if w&0x8000 else y)*8+(7-x if w&0x4000 else x)]] for x in range(8))+' '
                print(o)
A=lade()
if __name__=='__main__': dump(sys.argv[1],*map(int,sys.argv[2:6]),*(sys.argv[6:7]))
