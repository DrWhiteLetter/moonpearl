D=lambda x,y,n,m,b,sx,sy:('spr023',x,y,n,m,b,sx,sy,24)
O=lambda b,x,y,n:(b,x,y,2,2,n,0,0,16)
# Schnappdrache: Rumpf 3x2 Kacheln, darueber zwei Kacheln (nur bei D0 in meinem Bogen; Rest siehe wild2_022.py)
PLAN=[D(12,0,3,2,'D0',0,1),D(15,0,1,1,'D0',1,0),D(15,1,1,1,'D0',2,0),D(10,2,3,2,'D2',0,1),D(13,2,3,2,'D3',0,1),
 O('spr044',0,0,'P0'),O('spr044',2,0,'P1'),O('spr039',8,2,'H0'),O('spr039',6,0,'H1'),O('spr039',10,2,'H2'),O('spr039',12,0,'H3'),O('spr039',6,2,'H4'),('spr039',11,0,1,1,'G',0,0,8)]
