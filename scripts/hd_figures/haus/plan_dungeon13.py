"""Dungeons Kachelsatz 13, 15, 17, 20, siehe dungeon13.cpp (Wasser, Boeden, Kleinteile) und dungeon13b.cpp (Reliefs, Tore, Panzer)"""
PLAN=[("d13_schleier",0x54,1,0,0),("d13_raute",0xb4,2,13,54),("d13_grund",0x16,2,8,46),("d13_sprung",0x1e,2,52,48),("d13_abgrund",0x14,2,8,10),
 ("d13_klotz",0xd6,2,14,28),("d13_findling",0x24,2,43,54),("d13_frage",0x24,2,48,51),("d13_matte",0x16,2,12,8),("d13_wappena",0x16,2,14,9),("d13_wappenb",0xb4,2,14,9)]
for i,z in enumerate("abc"): PLAN+=[("d13_band"+z,(0x16,i),1,6,44),("d13_becken"+z,(0x35,i),1,28,8),("d13_fliese"+z,(0x54,i),2,28,8),("d13_gischt"+z,(0x34,i),2,30,10)]
PLAN+=[("d13_panzer",0xa4,1,11,38),("d13_pfosten",0x24,2,43,58),("d13_eisquell",0x1e,2,12,59),("d13_stufen",0x1f,2,44,41),("d13_abfluss",0x16,2,6,49),("d13_wehr",0x16,2,14,43),("d13_meister",0x24,2,46,4)]
# fertige Bilder der Nachbarpakete, die hier dieselbe Kachel stellen: Schiene, Steinverschluss, Schwelle des Hoehlentors
PLAN+=[("d4_sv",0xb4,2,16,15),("h6_zl",0x1e,2,34,47),("h6_tq",0x16,2,14,4)]
AUS={("d13_meister",x,y) for x in range(4) for y in range(3) if x not in(1,2) or not y}|{("d13_fliese"+z,1,1) for z in "abc"}|{("h6_zl",x,y) for x in range(3) for y in range(4) if (x,y)!=(2,0)}|{("h6_tq",x,y) for x in range(4) for y in range(3) if (x,y)!=(1,2)}
BODEN={}
