"""montage.py ORDNER ZIEL: alle 150 Figuren der Uebersicht als vier Kontaktblaetter ZIEL1..4.png"""
import sys,re,subprocess,os
F,Z=sys.argv[1:3]; s=open('../figuren-uebersicht/seite.py').read(); K=re.findall(r"([pqnmhk])([0-9a-f]+)_([0-9a-f]+) ",s)
L=[p for p in ('%s/%s/%s_%s.png'%(F,d,a.zfill(3),b) for d,a,b in K) if os.path.exists(p)]
for t in range(0,len(L),40):
    G=L[t:t+40]; f=[]; c=[]
    for i,p in enumerate(G): c+=['-i',p]; f.append(f"[{i}]scale='if(gt(max(iw,ih),230),230*iw/max(iw,ih),iw)':-1,pad=240:240:(ow-iw)/2:(oh-ih)/2:0x76965c,setsar=1[a{i}]")
    lay='|'.join(f'{i%8*240}_{i//8*240}' for i in range(len(G)))
    subprocess.run(['ffmpeg','-v','error','-y']+c+['-filter_complex',';'.join(f)+';'+''.join(f'[a{i}]' for i in range(len(G)))+f'xstack=inputs={len(G)}:layout={lay}:fill=0x76965c','-frames:v','1',f'{Z}{t//40+1}.png'],check=True)
print(len(L))
