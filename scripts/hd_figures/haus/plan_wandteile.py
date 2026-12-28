PLAN=[("fensterunten",0x104,2,38,59),("fensterseite",0x104,2,34,49),("konsole",0xf2,2,40,36),("konsoleseite",0xf2,2,34,41),
 ("tuerunten",0x104,2,46,59),("tuerseite",0xf2,2,59,47),("rissunten",0x107,2,47,59),("rissseite",0x108,2,35,48),("rissrand",0xf4,2,59,47),("rissbalken",0xf4,2,61,48),
 ("geschirr",0x101,2,6,36),("kamin",0xf3,2,14,36),("regal",0xf2,2,43,36),("nische",0x101,2,14,37),("wt_kiste",0x102,2,5,39),("wt_schraeg",0x109,2,5,40),("winkel",0x11c,2,40,46)]
AUS={("tuerunten",1,1),("tuerunten",2,1),("tuerseite",1,1),("tuerseite",1,2)}|{("winkel",x,y) for x in range(4) for y in range(4) if x!=y}
