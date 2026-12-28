"""Hoehlen, Kachelsatz 6: Felswaende und Gruben (hoehle6.cpp), Tore (hoehle6b.cpp)"""
PLAN=[("h6_wq",3,2,6,4),("h6_wl",3,2,2,8),("h6_we",3,2,2,4),("h6_wv",0x1e,2,10,52),("h6_ws",0x16,2,40,8),
 ("h6_gq",8,1,11,39),("h6_gl",8,1,5,45),("h6_ge",8,1,37,43),("h6_gv",0x2f,1,31,45),("h6_gs",8,1,6,43),
 ("h6_tq",0x16,2,46,4),("h6_tt",0x1e,2,14,36),("h6_tg",0xdf,1,14,39),("h6_tl",0x14,2,2,15),("h6_tgl",0xe1,1,37,31),
 ("h6_zq",0x1e,2,46,36),("h6_zl",0x1e,2,34,47),("h6_zg",8,1,37,47),("h6_sl",0x14,2,2,47),("h6_bq",0x16,2,31,37),("h6_bl",0x2c,2,35,48),
 ("h6_gkq",0x18,2,14,7),("h6_gkl",8,2,37,47),("h6_gkl",0xe1,2,37,31),("h6_gkq",0xfa,2,13,38),
 ("h6_aus",3,2,14,58),("h6_st",0x10a,2,14,38),("h6_st",0x7e,2,7,51)]
# Rohre, Haufen, Risse, Nischen ... (hoehle6c.cpp)
PLAN+=[("h6_rv",0x14,2,26,12),("h6_rh",0x14,2,24,9),("h6_rk1",0x14,2,26,9),("h6_rk2",0x14,2,22,14),("h6_rk3",0x14,2,26,18),("h6_rtv",0x14,2,49,14),("h6_rth",0x14,2,18,8),
 ("h6_hf",0x2f,2,13,42),("h6_ri",0x1e,2,48,14),("h6_tr",0x12,2,30,19),("h6_le",0x10c,2,11,12),("h6_le",0x10c,2,18,20),("h6_gb",0x27,2,26,17),
 ("h6_l0",0x20,2,8,44),("h6_l1",0x20,2,10,44),("h6_l2",0x20,2,8,42),("h6_sl2",0x20,2,7,40),("h6_sf",0x20,2,7,41),
 ("h6_n0",0xe,2,43,36),("h6_n1",0x7e,2,8,36),("h6_n2",0x9f,2,27,47),("h6_za",0x1e,2,10,44)]
PLAN+=[("h6_fee",8,1,10,48),("h6_alt",0xe3,1,44,10),("h6_kri",0xde,1,43,8)]  # hoehle6d.cpp
PLAN+=[("h6_sq",0x16,2,14,36)]+[(f"h6_sch{i}",(6,i),2,8,40) for i in range(3)]
PLAN+=[(f"h6_fl{i}",(6,i),2,9,38) for i in range(3)]
LOCH={(x,y) for x in(1,2) for y in(1,)}
AUS={(n,x,y) for n in("h6_we","h6_wv","h6_ge","h6_gv") for x in range(4) for y in range(4) if x!=y}|{("h6_ge",3,3),("h6_gv",3,3),("h6_gs",4,0)}|{("h6_gq",x,3) for x in range(2)}|{("h6_gl",3,y) for y in range(2)}
AUS|={(n,x,1) for n in("h6_tq","h6_tg") for x in(1,2)}|{(n,1,y) for n in("h6_tl","h6_tgl") for y in(1,2)}|{("h6_tgl",0,y) for y in range(4)}|{("h6_zg",0,y) for y in range(4)}
AUS|={("h6_n1",x,0) for x in range(4)}|{("h6_rth",1,y) for y in(1,2)}|{("h6_rtv",x,1) for x in(1,2)}
