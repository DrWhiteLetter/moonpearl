W=lambda x,y,n,m,b,sx=0,sy=0,w=24:('spr046',x,y,n,m,b,sx,sy,w)
# Obere zwei Kachelreihen in allen Vorderposen gleich (nur x 8..16 in der Augenzeile haengt vom Lid ab); unterste Reihe wechselt mit dem Schritt
PLAN=[W(12,0,2,3,'V0'),W(2,2,2,2,'V2'),W(4,2,2,2,'V1'),W(10,0,2,1,'V0',0,1),W(10,1,2,1,'Ps',0,2),W(12,3,1,1,'P',0,2),
 W(14,0,2,3,'H'),W(0,2,2,1,'H',0,1),W(0,3,2,1,'HPs',0,2),W(13,3,1,1,'HP',0,2),W(10,2,2,2,'K',0,0,16),W(6,2,2,2,'S0',0,0,16),W(8,2,2,2,'S1',0,0,16)]
