W=lambda bo,x,y,n:('spr'+bo,x,y,2,2,n,0,0,16)
PLAN=[W('002',2*i,0,'a%d'%(2*i)) for i in range(8)]+[W('002',2*i,2,'b%d'%(2*i)) for i in range(4)]+[W('002',8,2,'kg'),W('002',10,2,'kk')]
PLAN+=[W('004',2*i,0,'q%d'%(2*i)) for i in range(8)]+[W('004',2*i,2,'r%d'%(2*i)) for i in range(6)]
PLAN+=[W('003',14,0,'f14')]+[W('003',2*i,2,'g%d'%(2*i)) for i in (1,2,4,5)]
