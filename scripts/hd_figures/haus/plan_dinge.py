"""Gemeinsame Dinge der Dungeons, siehe dinge.cpp"""
def drei(n,r,x,y,eb=2): return [(n+z,(r,i),eb,x,y) for i,z in enumerate(("","b","c"))]
PLAN=[("di_pfeiler",7,2,22,4),("di_pfeilers",7,2,2,22),("di_saeule",0x26,2,6,4),("di_fratze",7,2,30,4),("di_fratzes",0,2,32,7),
 ("di_speier",6,2,8,36),("di_gitter",0x46,2,24,8),("di_schwall",0x46,2,24,10),
 ("di_ufero",6,2,6,39),("di_ufers",6,2,5,40),("di_uferei",6,2,5,39),("di_ufera",8,[[0x1ff|7<<10]],0,0),
 ("di_stachel",0x29,2,37,39),("di_hoch",4,2,8,16),("di_tief",4,2,16,12),("di_stern",0x27,2,28,36),("di_sternh",0x17,2,10,34),("di_taster",0xb,2,10,48),("di_block",0x3f,2,14,46),
 ("di_auge",0x16,2,12,4),("di_bueste",4,2,41,40),("di_zyklop",0x1b,2,31,8),
 ("di_leistev",0x12,2,24,18),("di_leisteh",0x12,2,25,20),("di_leistee",0x12,2,24,20),("di_gewebe",0xa,2,28,21),("di_gewebe",1,1,22,13),("di_eis",0xe,2,8,43),
 ("di_ko",7,2,27,28),("di_ku",7,2,26,19),("di_schacht",0x1f,2,43,44),("di_dunkel",0xb,1,10,12),("di_dunkel",0xb,1,10,13),
 ("di_ks",7,[[0x1de|2<<10]],0,0),("di_koe",7,2,26,28),("di_kue",7,2,25,19),("di_kui",7,[[0x1dc|2<<10]],0,0),("di_fackelaus",0x11a,2,40,40)]
for n,r,x,y in(("di_lampe",7,24,5),("di_lampes",6,3,41),("di_wasser",6,6,40),("di_bandb",0x46,25,10),("di_bandq",0x3b,12,33),
 ("di_rubin",3,6,40),("di_dornen",0x3d,42,10),("di_pflock",0xb,47,14),("di_warp",9,44,16)): PLAN+=drei(n,r,x,y)
PLAN+=drei("di_bandg",0x34,0,0,[[0x1be|7<<10,0x1be|7<<10|0x4000]])  # in der bunten Farbreihe anpassen, sonst rauscht das Wasser; gleiche Kachel wie die Baender in 5d
PLAN+=drei("di_lava",0x14,0,0,1)
def truhe(*z): return [[n|6<<10 for n in r]+[n|6<<10|0x4000 for n in r[::-1]] for r in z]  # setzt teils erst das Spiel
PLAN+=[("di_truhe",0x44,truhe((0x120,0x121),(0x130,0x131),(0x126,0x127)),0,0),("di_truheauf",0x44,truhe((0x106,0x107),(0x116,0x117),(0x126,0x127)),0,0)]
PLAN+=[("di_pflockein",0xb,[[0x19d8,0x59d8],[0x19d9,0x59d9]],0,0)]  # eingeschlagen (setzt das Spiel)

BODEN={"di_eis":1}
TIEF={n:1.1 for n in("di_ko","di_ku","di_ks","di_koe","di_kue","di_kui")}
TIEF["di_ks"]=(1.1,0x58,5,44); TIEF["di_kui"]=(1.1,0x58,5,46)
