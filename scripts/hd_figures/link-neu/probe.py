"""Zusammengesetzte Ansichten: python3 probe.py aus.png paletteNr -> liest probe.txt-Figuren"""
import sys,subprocess,os,struct,zlib,pickle
S=__import__('os').environ.get('HD_TMP','/tmp/hd_figures')+'/link/'; H=os.path.dirname(os.path.abspath(__file__))+'/'
P=pickle.load(open(S+'pal.pkl','rb'))
def png(f,w,h,B):
    ch=lambda t,d: struct.pack('>I',len(d))+t+d+struct.pack('>I',zlib.crc32(t+d)&0xffffffff)
    open(f,'wb').write(b'\x89PNG\r\n\x1a\n'+ch(b'IHDR',struct.pack('>IIBBBBB',w,h,8,2,0,0,0))+ch(b'IDAT',zlib.compress(b''.join(b'\0'+bytes(B[y*w*3:y*w*3+w*3]) for y in range(h)),2))+ch(b'IEND',b''))
def lege(B,W,D,X,Y,p):
    for y in range(64):
        for x in range(64):
            a,b,m,s,al=D[(y*64+x)*5:(y*64+x)*5+5]
            if al and 0<=X+x<W and (Y+y)*W*3<len(B):
                o=((Y+y)*W+X+x)*3
                for q in range(3): c=min(255,(P[p][a][q]+(P[p][b][q]-P[p][a][q])*m/255)*s/128); B[o+q]=int(B[o+q]+(c-B[o+q])*al/255)
def bau(): subprocess.check_call(['clang++','-O3','-ffast-math','-std=c++17','-o',S+'link',H+'link.cpp'])
def gross(B,W,Hh,z): return W*z,Hh*z,b''.join(b''.join(bytes(B[(y*W+x)*3:(y*W+x)*3+3])*z for x in range(W)) for y in range(Hh) for _ in range(z))
if __name__=='__main__':
    bau(); K=[(0,.12,0),(.98,.12,0),(3.0,.05,0)]
    st=dict(vorn='-4.6 4.6 1.6 4.6 4.6 1.6 -1.9 0 .3 1.9 0 .3',seite='-3.6 4.4 2.2 3.8 4.6 .6 -1.6 .3 -1.8 1.6 0 2',hinten='-4.6 4.6 1.2 4.6 4.6 1.2 -1.9 0 .3 1.9 .6 -.6')
    J=[]
    for i,((y,p,r),n) in enumerate(zip(K,('vorn','seite','hinten'))):
        J.append(f'K {S}k{i} {y} {p} {r} 0 -1.6 .97 0 0 1 0 0'); J.append(f'B {S}b{i} {y} 0 0 0 -6.6 1 {st[n]} 0 0')
    open(S+'j.txt','w').write('\n'.join(J)+'\n'); subprocess.check_call([S+'link',S+'j.txt'])
    W,Hh=3*80,112; B=bytearray((104,128,84)*(W*Hh)); p=int(sys.argv[2]) if len(sys.argv)>2 else 0
    for i in range(3): lege(B,W,open(S+f'b{i}','rb').read(),i*80+8,40,p); lege(B,W,open(S+f'k{i}','rb').read(),i*80+8,8,p)
    w,h,G=gross(B,W,Hh,5); png(sys.argv[1],w,h,G)
