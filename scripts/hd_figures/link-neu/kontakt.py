"""kontakt.py aus-praefix: je Bild (DMA-Index) Original links, neu rechts, Kopf ueber Koerper"""
import sys,subprocess,os; S=os.environ.get('HD_TMP','/tmp/hd_figures')+'/link/'; sys.path[:0]=[S,os.path.dirname(os.path.abspath(__file__))]
from ziele import *; import probe
os.makedirs(S+'t',exist_ok=True)
def render(posen=S+'posen.txt'):
    L=[z.split('#')[0].split() for z in open(posen) if z.strip()]
    open(S+'j.txt','w').write('\n'.join(' '.join([z[0],S+'t/'+z[1]]+z[2:]) for z in L)+'\n'); subprocess.check_call([S+'link',S+'j.txt'])
def lad(n):
    try: return open(S+'t/'+n,'rb').read()
    except FileNotFoundError: return None
def flip(D,h): return b''.join(D[(y*64+(63-x if h else x))*5:(y*64+(63-x if h else x))*5+5] for y in range(64) for x in range(64)) if h else D
def orig(b): return bytes(v for y in range(64) for x in range(64) for c in [px(b)[(y//4)*16+x//4]] for v in ((c,c,0,128,255) if c else (0,0,0,0,0)))
def blatt(IDX,datei,sp=10,p=0):
    Z=(len(IDX)+sp-1)//sp; CW,CH=150,124; W=sp*CW; B=bytearray((104,128,84)*(W*Z*CH)); 
    for n,i in enumerate(IDX):
        y,x,t=B_[i]; X,Y=n%sp*CW,n//sp*CH
        for q in range(2):
            for art,b,c,dx,dy in(('B',bl(S2[i]),t&15,0,8),('K',bl(S1[i]),t>>4,x,y)):
                if c==15: continue
                D=orig(b) if q==0 else (lad(f'{art}{b[0]}_{b[1]}') or orig(b)); D=flip(D,c&4)
                probe.lege(B,W,D,X+5+q*72+dx*4,Y+12+dy*4,p)
    probe.png(datei,W,Z*CH,B)
B_=B
if __name__=='__main__':
    render(); D_=dirs(); seen=set(); I=[]
    for i in range(303):
        k=(S1[i],S2[i])
        if i in D_ and k not in seen and k[1]!=0x8000: seen.add(k); I.append(i)
    print(len(I)); open(S+'idx.txt','w').write(' '.join(map(str,I)))
    from multiprocessing import Process
    P=[Process(target=blatt,args=(I[a:a+60],S+f'k{a//60}.png')) for a in range(0,len(I),60)]
    [p.start() for p in P]; [p.join() for p in P]; print(I)
