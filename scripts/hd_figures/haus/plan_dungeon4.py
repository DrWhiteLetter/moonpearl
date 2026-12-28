"""Dungeons Kachelsatz 4 und 1, siehe dungeon4.cpp und dungeon4b.cpp"""
PLAN=[("d4_raute",0x60,1,28,10),("d4_himmel",0x20,1,0,0),("d4_plo",0xd,2,12,46),("d4_plk",0xd,2,10,42),("d4_pla",0xd,2,10,41),("d4_plb",0xd,2,8,45),
 ("d4_saeule",0x20,2,9,36),("d4_saeules",0x20,2,2,43),("d4_lauf",0x20,2,11,36),("d4_leere",0x20,2,11,37),("d4_sockel",0x20,2,11,38),("d4_laufs",0x20,2,2,45),("d4_sockels",0x20,2,4,45),
 ("d4_schraeg",0x20,2,8,36),("d4_schraeg2",0xd,2,8,39),
 ("d4_apsis",0x12,2,20,4),("d4_wappen",0x12,2,30,4),("d4_sfenster",0x12,2,14,17),("d4_bank",0x12,2,22,25),("d4_borte",0x12,2,29,21),
 ("d4_leiste",0x12,2,24,10),("d4_lende",0x12,2,29,19),
 ("d4_sh",0xb5,2,24,15),("d4_sv",0xb5,2,23,16),("d4_sbogen",0xb5,2,23,15),("d4_sbogen2",0xb5,2,35,21),("d4_skreuz",0xb5,2,23,18),("d4_sknoten",0xb5,2,23,21),
 ("d4_sunten",0xb5,2,19,18),("d4_slinks",0xb5,2,35,15)]
AUS=set()
BODEN={"d4_raute":1,"d4_plo":1}
PLAN+=[("d4_pfeiler",0x51,2,16,14),("d4_pfeilerh",0x3a,2,6,45),("d4_vorhang",0x51,2,16,16),("d4_thron",0x51,2,26,11),("d4_krone",1,2,26,7),("d4_rohrs",0x36,2,2,25),("d4_rohr",0x36,2,45,4),
 ("d4_gitter",0x64,2,38,42),("d4_licht",0x64,1,38,48),("d4_lichtu",0x64,1,38,51),("d4_randq",0xe0,2,11,54),("d4_auge",0xe0,2,14,56),("d4_matte",0xe0,2,15,59),("d4_torpf",0xe0,2,11,58),
 ("d4_pfo",0xb0,2,12,11),("d4_pfom",0xb0,2,10,18),("d4_brust",0xb0,2,14,11),("d4_kopfst",0x1d,2,45,8),("d4_falter",0x1d,2,14,9),
 ("d4_rissu",4,2,14,36),("d4_risss",4,2,34,47),("d4_sfen60",0x60,2,34,15),("d4_maske",0x4b,2,34,15),("d4_sturz",1,1,30,10),("d4_stufen",0x32,2,31,59),("d4_fratzeu",2,1,30,56),("d4_fratzes",0x71,1,24,47),("d4_schwelle",2,2,30,58),("d4_schwelles",0x71,2,26,47),
 ("d4_grubs",0x62,2,29,17),("d4_grubu",0x60,2,43,15)]+[(f"d4_schleier{i}",(6,i),2,8,39) for i in range(3)]
