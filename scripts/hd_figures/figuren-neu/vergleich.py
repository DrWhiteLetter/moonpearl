import sys,teile,bild,pickle
P=[]
for t,z in ((0x76,[0]),(0x41,[1,2,4,5])):
    Q=[r for k,(r,n) in sorted(teile.posen({t}).items(),key=lambda e:-e[1][1]) if any(x[3] in('spr073','spr100','spr085') for x in k[1:])]; P+=[Q[i] for i in z]
X=[bild.malen(r) for r in P]; pickle.dump(X,open(sys.argv[1],'wb'))
