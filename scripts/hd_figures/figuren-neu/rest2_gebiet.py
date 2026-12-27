"""rest2_gebiet.py SATZ...: Oberweltgebiete und deren Spritesorten je Kachelsatz (zelda3_assets.dat)"""
import struct,sys,glob
D=open('../../../../zelda3_assets.dat','rb').read(); n=struct.unpack_from('<I',D,80)[0]; o=88+4*n+struct.unpack_from('<I',D,84)[0]; A=[]
for s in struct.unpack_from('<%dI'%n,D,88): o=(o+3)&~3; A.append(D[o:o+s]); o+=s
G=A[161]; O=A[159]; S=A[160]; print(n,len(G),len(O),len(S)); import re
src=open('../../../external/zelda3/src/sprite_main.c').read(); NA=dict((int(a,16),b) for a,b in re.findall(r'&Sprite_([0-9A-F]{2})_(\w+)',src))
for i,g in enumerate(G):
    if g in [int(a) for a in sys.argv[1:]]:
        z=[]; ge=i-128 if i>=128 and i<192 else i-128 if i>=192 else i%64; ba=[2] if 128<=i<192 else [0,1,2] if i>=192 else [i//64]
        for b in ba:
            p=struct.unpack_from('<H',O,(ge+b*144)*2)[0]
            while p+2<len(S) and S[p]!=255: z.append(S[p+2]); p+=3
        print(i,hex(ge),g,[('%02x'%t,NA.get(t)) for t in sorted(set(z))])
