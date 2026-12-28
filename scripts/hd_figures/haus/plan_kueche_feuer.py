"""Feuerschalen: Fackelstaender 12c 13c 1c2 1c3 und Kohlebecken 1c0 1c1, je ein Bild fuer die drei Phasen der animierten Kacheln."""
PLAN=[(n+z,(r,i),2,x,y) for n,r,x,y in(("fackel",0x109,6,45),("schale",0x110,12,54)) for i,z in enumerate(("","b","c"))]
