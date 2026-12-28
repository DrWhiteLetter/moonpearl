"""Geteilte Boeden der Dungeons, Gelaender, Kanten und Bodenobjekte, siehe boeden_neu.cpp"""
PLAN=[("bo_panzer",0x58,2,38,8),("bo_scheiben",0x27,2,18,8),("bo_hoehle",0x10a,2,48,8),("bo_sumpf",0xc1,2,12,8),("bo_kopf",5,1,0,0),("bo_sechs",0x40,1,0,0),
 ("bo_raute",0x1d,2,6,8),("bo_sand",0x1b,2,14,10),("bo_wasser",0x28,2,36,28),("bo_fliese",0xc1,1,0,0),("bo_palast",0x20,2,6,8),("bo_blau",0x92,2,6,8)]
PLAN+=[("bo_gelv",0x58,2,9,45),("bo_gelh",0x58,2,11,48),("bo_pfo",0x58,2,9,43),("bo_pfu",0x58,2,9,48),("bo_gelv",0x27,2,24,8),("bo_kuo",0x27,2,24,6),("bo_kuu",0x27,2,24,17),("bo_geld",0x58,2,10,14),
 ("bo_mond",0x58,2,12,55),("bo_laib",0x58,2,14,59),("bo_rot",0x58,2,11,54),("bo_wriss",0x92,2,27,16),("bo_brboden",0x4b,2,11,40),("bo_rautpl",0x4b,2,44,16),("bo_block",0x92,2,38,24),
 ("bo_pfeil",0x27,2,31,32),("bo_maul",0x92,2,22,10),("bo_kalt",0x92,2,42,30),("bo_gtruhe",0x58,2,14,43),("bo_kessel",0x27,2,20,10),("bo_ritter",0x58,2,6,54),("bo_saeule",0x10a,2,46,7),
 ("bo_schlange",0x1d,2,12,4),("bo_sturz",0x1d,2,46,4)]
PLAN+=[(n+z,(0x27,i),2,x,y) for n,x,y in(("bo_leuo",27,5),("bo_leus",3,23)) for i,z in enumerate(("","b","c"))]
AUS={("bo_mond",x,y) for x in(0,1,2) for y in(4,5)}|{("bo_mond",x,3) for x in(0,1)}
