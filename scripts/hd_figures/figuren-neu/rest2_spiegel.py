"""rest2_spiegel.py OUT: Baumkrone und Felsblock aus gespiegelten Teilen wie im Spiel"""
import sys,re; sys.path[:0]=['../figuren-uebersicht']
import bild
P={}
for f in ('waffen_g.h','rest2b.cpp'):
    for m in re.finditer(r'float (\w+)\[16\]\[3\]=\{(.*?)\}\};',open(f).read()): P[m[1]]=[(0,)*3]+[tuple(map(int,w.split(','))) for w in re.findall(r'\{(\d+,\d+,\d+)',m[2])]
G=(118,150,92); W=720;H=256;O=[G]*(W*H)
def z(bd,bw,F,x0,y0,sx,sy):
    d=open('aus/rest2b/'+bd,'rb').read()
    for y in range(bw*4):
        for x in range(bw*4):
            X=bw*4-1-x if sx and x>=bw*2 else x; Y=bw*4-1-y if sy and y>=bw*2 else y; i=(Y*bw*4+X)*5; A,B,m,s,a=d[i:i+5]
            O[(y0+y)*W+x0+x]=tuple(int(G[c]+(min(255,(F[A][c]+(F[B][c]-F[A][c])*m/255)*s/128)-G[c])*a/255) for c in range(3))
z('krone',64,P['LAUB'],10,0,1,0); z('fels',32,P['STEIN'],300,60,1,1)
bild.png(sys.argv[1],W,H,O)
