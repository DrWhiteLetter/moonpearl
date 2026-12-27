"""schau.py ORDNER aus.png palette teile... : setzt K+B Bloecke zusammen (Kopf ueber Koerper, 8 Punkte versetzt); Teil 'K0+B0'"""
import sys; sys.path[:0]=['../figuren-uebersicht']; import bild
PAL={'blau':[(0,0,0),(255,255,255),(222,98,98),(180,98,41),(246,164,106),(41,41,41),(180,148,255),(82,115,205)]}
def leg(O,W,d,X,Y,P,Z):
    for y in range(64):
        for x in range(64):
            a,b,m,s,al=d[(y*64+x)*5:(y*64+x)*5+5]
            if al:
                c=[min(255,(P[a][q]+(P[b][q]-P[a][q])*m/255)*s/128) for q in range(3)]
                for j in range(Z):
                    for i in range(Z): p=((Y+y)*Z+j)*W+(X+x)*Z+i; O[p]=tuple(int(O[p][q]+(c[q]-O[p][q])*al/255) for q in range(3))
def bildschau(o,aus,P,L,Z=3,dy=32):
    W=len(L)*76*Z; H=112*Z; O=[(118,150,92)]*(W*H)
    for n,t in enumerate(L):
        k,b=t.split('+'); leg(O,W,open(o+'/'+b,'rb').read(),n*76+6,8+dy,P,Z); leg(O,W,open(o+'/'+k,'rb').read(),n*76+6,8,P,Z)
    bild.png(aus,W,H,O)
if __name__=='__main__': bildschau(sys.argv[1],sys.argv[2],PAL[sys.argv[3]],sys.argv[4:])
