import sys; sys.path.insert(0,'../figuren-glatt'); from filter import *; import vorschau
G=lies(str(FIG/'gesamt/hd.bin')); S=sys.argv[1]
def alt(e): d=G[e['key']]; return [(d[i]&15,d[i]>>4,d[i+1],d[i+2],d[i+3]) for i in range(0,4096,4)]
N=lies(str(HIER/'hd.bin'))
def ne(e): d=N[e['key']]; return [(d[i]&15,d[i]>>4,d[i+1],d[i+2],d[i+3]) for i in range(0,4096,4)]
for n in sys.argv[2:]:
    w,h,T=BOEGEN[n]
    for a,f in (('alt',alt),('neu',ne)):
        W,H,B=vorschau.zeichne(T,w,h,f); vorschau.png(f'{S}/{n}-{a}.png',W,H,B)
