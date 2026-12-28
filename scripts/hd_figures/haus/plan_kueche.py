"""Kueche und Sonderteile.  Feuerschalen: plan_kueche_feuer.py."""
PLAN=[("bruch",0xf3,2,20,52),("fliese",0xf3,2,18,40),("herd",0xf3,2,20,42),("becken",0xf3,2,10,40),("becken2",0x121,2,14,41),("fliese2",0x121,2,21,46),
 ("eckein",0x11c,2,40,52),("schraeg",0x109,2,9,36),
 ("rissv",0xf4,2,59,47),("rissh",0x106,2,47,59),
 ("grubeck",0x106,2,39,39),("grubinn",0x55,2,18,18),("grubh",0x106,2,42,40),("grubv",0x106,2,40,42),("grubv",0x106,2,40,43),("treppe",0x106,2,46,49),
 ("pfosten",0x106,2,39,53),("balken",0x106,2,40,53),("kaefig",0x102,2,5,39)]
AUS={("eckein",x,y) for x in range(4) for y in range(4) if x+y!=3}|{("grubinn",x,y) for x in range(3) for y in range(3) if x!=y}
BODEN={"bruch":1}  # die Randfliese nicht: sie laege sonst einzeln unter Moebeln
