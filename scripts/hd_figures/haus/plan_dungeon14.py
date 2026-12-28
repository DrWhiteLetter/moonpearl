"""Dungeons Kachelsatz 14 und 8, siehe dungeon14.cpp (Mauer, Boeden, Gelaender, Gitter) und dungeon14b.cpp (Reliefs, Statuen)"""
PLAN=[("d14_ecke",0x1c,2,2,4),("d14_h",0x1c,2,6,4),("d14_v",0x1c,2,2,8),("d14_vor",0x40,2,10,9),("d14_vorr",0xc,1,22,17),("d14_schraeg",0xc,2,5,10),("d14_zrand",0xc,1,10,11),
 ("d14_riss",0x1c,2,14,27),("d14_srissk",0x7c,2,59,48),("d14_wirbel",0x1c,2,6,8),("d14_spalt",0x7c,2,42,42),("d14_bruch",0x8c,2,40,40),("d14_glas",0x3c,2,46,16),("d14_bandgc",(0x5d,2),2,9,12),
 ("d14_gelh",0x6b,2,7,39),("d14_gelp",0x6b,2,5,39),("d14_gelpv",0x8b,2,10,48),("d14_kle",0x5c,2,5,14),("d14_klv",0xc,2,26,8),("d14_gitter",0x45,1,43,16),("d14_schloss",0x45,2,50,18),
 ("bo_wriss",0x2a,2,59,48),("di_speier",0x28,2,46,24)]
PLAN+=[("d14_welle"+"abc"[i],(0x44,i),2,6,15) for i in range(3)]
AUS={("d14_schraeg",3,0),("d14_schraeg",4,0)}
BODEN={"d14_wirbel":1,"d14_wellea":1,"d14_welleb":1,"d14_wellec":1}
PLAN+=[("d14_dreieck",0x1c,2,42,36),("d14_krone",0x1c,2,46,36),("d14_krones",0x1c,2,34,47),("d14_sturzs",0x5c,2,2,15),("d14_sturzu",0xc,2,30,61),("d14_drache",0x3d,2,38,4),("d14_draches",0x5b,2,34,13),
 ("d14_wacht",0xc,2,27,58),("d14_eule",0x10b,2,39,12),("d14_riss2",0xcb,2,59,31),("d14_goetze",0xc,1,26,22),("d14_kroete",0x45,2,8,15)]
AUS|={("d14_riss2",x,y) for x in range(3) for y in range(4) if (x,y) not in((1,0),(1,3),(2,1),(2,2))}
