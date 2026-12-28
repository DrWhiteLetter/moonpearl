"""Paket schloss: besondere Einrichtung, Endkampf- und Bossraeume, Eiswand; siehe schloss.cpp, schlossb.cpp, schlossc.cpp"""
PLAN=[("sc_eh",0xe,2,6,4),("sc_ev",0xe,2,2,8),("sc_eck",0xe,2,2,4),("sc_vor",0xe,2,11,40),("sc_schr",0xe,2,37,40),("sc_et",0xe,2,14,36),("sc_es",0xe,2,29,47),
 ("sc_graet",0x29,1,0,0),("sc_pfu",0x2a,2,33,18),("sc_pfr",0x2a,2,13,25),("sc_strich",0x2a,2,32,20),("sc_schwarz",0x2a,2,21,44),("sc_schwarz",0x2a,2,22,45),
 ("sc_briss",0x4a,2,15,49),("sc_schluss",7,2,53,14)]
AUS={("sc_schr",5,0)}|{("sc_vor",x,y) for x in range(3) for y in range(3) if x!=y}|{("sc_eck",x,y) for x in range(4) for y in range(4) if x!=y}
BODEN={}
PLAN+=[("sc_bahn",0x30,2,8,4),("sc_stufe",0x30,2,14,22),("sc_leisto",0x30,2,9,10),("sc_tauge",0x30,2,14,11),("sc_fauge",0x30,2,14,40),("sc_zweige",0x6a,2,46,8)]
AUS|={("sc_tauge",x,y) for x,y in((0,0),(3,0),(0,3),(3,3))}|{(n,x,y) for n in("sc_fauge","sc_zweige") for x in range(4) for y in(0,3)}
PLAN+=[("sc_eber",0,2,44,2),("sc_tri",0,2,36,2),("sc_altar",0x30,2,12,15),("sc_sockel",0x4a,2,10,15),("sc_wd",0xe,2,43,58),("sc_wb",0x4a,2,27,58),("sc_wk",0xdb,2,27,58)]
PLAN+=[("sc_btri",0,2,43,13)]
AUS|={("sc_sockel",x,y) for x in(2,3) for y in range(4)}  # Spiegelhaelfte
_tri={1:(4,5),2:(3,4,5,6),3:(3,4,5,6),4:(2,3,6,7),5:range(1,9),6:range(1,9)}
AUS|={("sc_btri",x,y) for x in range(10) for y in range(8) if x not in _tri.get(y,())}
