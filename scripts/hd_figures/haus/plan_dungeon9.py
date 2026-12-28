"""Dungeons der Kachelsaetze 9 und 12, siehe dungeon9.cpp (Mauer, Boden), dungeon9b.cpp (Schleimsee), dungeon9c.cpp (Treppe)"""
PLAN=[("d9_wq",0x58,2,42,4),("d9_wl",0x39,2,2,48),("d9_schaedel",0x58,2,46,4),("d9_roq",0xa1,2,30,4),("d9_rol",0xd1,2,34,8),("d9_tropfen",0x98,2,22,36),
 ("d9_wurm",0x56,2,11,58),("d9_kroete",0x98,2,11,58),("d9_bild",0xa0,2,14,9),("d9_bein0",0xa8,2,13,44),("d9_bein1",0xa8,2,14,44),("d9_bein2",0xa8,2,12,45),("d9_bein3",0xa8,2,13,45),
 ("d9_sand",0x15,2,52,24),("d9_rohrv",0x15,2,53,22),("d9_rohrh",0x15,2,24,39),("d9_rost",0x97,2,14,19),("d9_antritt",0xb,2,49,11)]
PLAN+=[("d9_see",0x90,1,6,39),("d9_insel",0x90,1,23,44),("d9_rand1",0x90,1,5,49),("d9_rand3",0x90,1,16,49),("d9_klecks",0x90,1,15,50),("d9_spritz",0x90,1,14,51),("d9_grund",0x90,2,6,40)]
PLAN+=[(f"d9_becken{i}",(0x90,i),1,10,40) for i in range(3)]
# Ecke = Schleim (d9_see), Innenfeld 1a4 malt plan_dungeon18, 181 nur aus der sauberen Stelle (2,2)
AUS={(f"d9_becken{i}",x,y) for i in range(3) for x,y in((0,0),(1,0),(0,1),(3,1),(4,2),(5,2),(4,3),(5,3))}
