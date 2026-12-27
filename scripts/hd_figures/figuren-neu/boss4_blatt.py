"""boss4_blatt.py aus.png [Z] [GRUPPE,..]: alle boss4-Bilder, oben Original, unten neu, in den Farben des Spiels"""
import sys,glob,importlib
sys.argv,A=sys.argv[:1],sys.argv[1:]
import boss2_schau as b
from filter import *
import bild
Z=int(A[1]) if len(A)>1 else 3
F=[0,(255,255,255),(205,49,16),(57,131,57),(82,180,148),(41,41,41),(255,205,32),(255,115,49)]
PA={'061':[0,(255,255,255),(222,98,98),(180,98,41),(246,164,106),(41,41,41),(180,148,255),(82,115,205)],'063':b.TE,'060':b.KH,'051':[0,(200,200,200),(74,49,32),(106,74,49),(139,98,57),(30,25,20),(172,139,90),(123,92,54)]}
X=[]
for n in (A[2].split(',') if len(A)>2 else ('boss4a','boss4b','boss4c','boss4d')):
    try: PL=importlib.import_module('plan_'+n).PLAN
    except ImportError: continue
    for bo,tx,ty,w,h,bd,sx,sy,bw in PL:
        P=PA.get(bo[3:],F); d=open(f'aus/{n}/{bd}','rb').read(); W=w*32; H=h*32; G=(70,84,62); O=[G]*(W*H*2+W*8)
        for y in range(H):
            for x in range(W):
                c=BOEGEN[bo][2][(ty+y//32)*16+tx+x//32][y%32//4*8+x%32//4]
                if c: O[y*W+x]=P[c&7]
                i=((sy*32+y)*bw*4+sx*32+x)*5; a,e,m,s,al=d[i:i+5]
                if al: a=P[a&7];e=P[e&7];O[(H+8+y)*W+x]=tuple(int(G[z]+(min(255,(a[z]+(e[z]-a[z])*m/255)*s/128)-G[z])*al/255) for z in range(3))
        X.append((W,2*H+8,O))
sp=8; CW=70; CH=142; z=-(-len(X)//sp); W=sp*CW*Z; H=z*CH*Z; O=[(70,84,62)]*(W*H)
for n,(w,h,B) in enumerate(X):
    for y in range(h*Z):
        o=(n//sp*CH*Z+y)*W+n%sp*CW*Z; r=B[y//Z*w:y//Z*w+w]; O[o:o+w*Z]=[c for c in r for _ in range(Z)]
bild.png(A[0],W,H,O)
