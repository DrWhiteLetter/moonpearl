P=lambda x,y,w,h,n,sx=0,sy=0,bw=16:('spr059',x,y,w,h,n,sx,sy,bw)
PLAN=[P(i*2,0,2,2,'K%d'%i) for i in range(7)]+[P(6+i*2,2,2,2,'D%d'%i) for i in range(3)]+[P(14,0,2,2,'G1',0,0,32)]+[P(i*2,2,2,2,'G%d'%i,0,2,32) for i in range(3)]+[P(12,2,2,2,'H0',0,0,32),P(14,2,2,2,'H1',0,0,32)]
