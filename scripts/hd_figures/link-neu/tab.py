import re,pickle,sys
R=__import__('os').path.dirname(__import__('os').path.abspath(__file__))+'/../../../external/zelda3/src/'
def arr(f,n):
    s=open(R+f).read(); m=re.search(r'\b'+n+r'\s*\[[^\]]*\]\s*=\s*\{(.*?)\};',s,re.S); return [int(x,0) for x in re.findall(r'-?(?:0x[0-9a-fA-F]+|\d+)',re.sub(r'//.*','',m.group(1)))]
B=arr('player_oam.c','kLinkSpriteBodys'); B=[tuple(B[i:i+3]) for i in range(0,len(B),3)]
OFF=arr('player_oam.c','kPlayerOamOtherOffs'); DI=arr('player_oam.c','kLinkDmaGraphicsIndices')
S1=arr('tables/kLinkDma.h' if 0 else 'misc.c','kLinkDmaSources1'); S2=arr('misc.c','kLinkDmaSources2')
print(len(B),len(OFF),len(DI),len(S1),len(S2))
pickle.dump((B,OFF,DI,S1,S2),open(__import__('os').environ.get('HD_TMP','/tmp/hd_figures')+'/link/tab.pkl','wb'))
dirs={}
for d in range(4):
    for yt in range(40):
        a=OFF[d*40+yt]
        # Ende: naechstgroesserer Anfang
        nx=min([o for o in OFF if o>a]+[511])
        for r in range(a,nx): dirs.setdefault(DI[r],set()).add((d,yt))
for i in range(303): print(i,B[i],hex(S1[i]),hex(S2[i]),sorted(dirs.get(i,[]))[:5])
