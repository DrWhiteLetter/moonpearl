"""boss4_kette.py aus.png: Blitzketten und Laserstrahlen so aneinandergesetzt wie im Spiel"""
import sys,random
A=sys.argv[1:]; sys.argv=sys.argv[:1]
import boss2_schau as b, bild
X=[-15,0,0,-15,0,-15,-15,0,-15,0,0,-15,0,-15,-15,0,0,15,15,0,15,0,0,15,0,15,15,0,15,0,0,15,0,15,15,0,15,0,0,15,0,15,15,0,15,0,0,15,-15,0,0,-15,0,-15,-15,0,-15,0,0,-15,0,-15,-15,0]
Z=4; W=300;H=130; B=[(70,84,62)]*(W*Z*H*Z)
F=[0,(255,255,255),(205,49,16),(57,131,57),(82,180,148),(41,41,41),(255,205,32),(255,115,49)]
def setz(n,g,X0,Y0,w,fx=0,fy=0):
    d=open(f'aus/{n}/{g}','rb').read(); N=w*4
    for y in range(N):
        for x in range(N):
            i=((N-1-y if fy else y)*N+(N-1-x if fx else x))*5; a,e,m,s,al=d[i:i+5]; px=X0*4+x; py=Y0*4+y
            if not al or not(0<=px<W*Z and 0<=py<H*Z): continue
            p=F[a&7];q=F[e&7];o=py*W*Z+px; B[o]=tuple(int(B[o][z]+(min(255,(p[z]+(q[z]-p[z])*m/255)*s/128)-B[o][z])*al/255) for z in range(3))
for k in range(4):
    random.seed(k+3); a=random.randrange(8); x=40+k*42
    for i in range(8):
        setz('boss4b','z%d'%(a&3),x,i*16,16,fx=a>>2); r=random.randrange(8); x+=X[a*8+r]; a=r
for i in range(6): setz('boss4b','l0',200,8+i*8,8); setz('boss4b','l2',232-i*4,8+i*8,8); setz('boss4b','l3',238+i*8,40-i*4,8); setz('boss4b','l1',238+i*8,50,8); setz('boss4b','l2',250+i*4,64+i*8,8,fx=1)
bild.png(A[0],W*Z,H*Z,B)
