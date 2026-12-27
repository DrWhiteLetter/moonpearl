import sys
from teile import *
I={e['px']:e for e in FORMEN}
for b in sys.argv[1:]:
    T=BOEGEN['spr'+b][2]
    for Y in (0,2):
        print('==',b,'ty',Y)
        for bx in range(0,16,2):
            e=None
            for k in (0,1,16,17):
                e=e or (I.get(T[Y*16+bx+k]) if any(T[Y*16+bx+k]) else None)
            P=D.palette(e) if e else None
            print(bx,' '.join('%d=%s'%(i,','.join(str(int(v)) for v in c)) for i,c in enumerate(P[:8]) if c and i) if P else None, '' if not e else e.get('key_hoch') and 'hoch' or '')
        for y in range(16):
            print(' '.join(''.join('.' if not (c:=T[(Y+y//8)*16+x//8][y%8*8+x%8]) else '%x'%c for x in range(bx*8,bx*8+16)) for bx in range(0,16,2)))
