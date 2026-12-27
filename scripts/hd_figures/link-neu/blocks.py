import pickle,sys
B,OFF,DI,S1,S2=pickle.load(open(__import__('os').environ.get('HD_TMP','/tmp/hd_figures')+'/link/tab.pkl','rb'))
sys.path.insert(0,__import__('os').path.dirname(__import__('os').path.abspath(__file__))+'/../figuren/werkzeug')
import figuren as f
use={}
def dirs():
    D={}
    for d in range(4):
        for yt in range(40):
            a=OFF[d*40+yt]; nx=min([o for o in OFF if o>a]+[511])
            for r in range(a,nx): D.setdefault(DI[r],set()).add((d,yt))
    return D
D=dirs()
def bl(a): t=(a-0x8000)//32; return t%16,t//16
for i in range(303):
    y,x,t=B[i]
    fk,fb=t>>4,t&15
    if fk!=15: use.setdefault(('K',bl(S1[i])),[]).append((i,fk,fb,x,y,bl(S2[i])))
    if fb!=15: use.setdefault(('B',bl(S2[i])),[]).append((i,fk,fb,x,y,bl(S1[i])))
if __name__=='__main__':
    for k in sorted(use):
        ds=set(); 
        for u in use[k]: ds|={(d if not((u[1] if k[0]=='K' else u[2])&4 and d>1) else 5-d) for d,yt in D.get(u[0],[])}
        print(k,sorted(ds),sorted({yt for u in use[k] for d,yt in D.get(u[0],[])}),[(u[0],u[1],u[2],u[3],u[4],u[5]) for u in use[k]][:3])
    A=f._h.ZeldaAssets.from_file(f._M.parent/'zelda3_assets.dat')
    print([n for n in dir(f._h) if 'ASSET' in n])
