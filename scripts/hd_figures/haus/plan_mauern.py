"""Zweite Mauerart, Schraegwaende, Tueren, Risse, Rahmen, siehe mauern.cpp.
Fundstellen moeglichst in Raeumen mit farbigen Reihen: bei Grau waehlt fit sonst beliebige Farbpaare."""
def _aus(n,w,h,nur): return {(n,x,y) for x in range(w) for y in range(h) if (x,y) not in nur}
_diag={(i,i) for i in range(4)}
PLAN=[("ma_ecke2",0x38,2,34,4),("ma_h2",0x38,2,38,4),("ma_v2",0x38,2,34,8),("ma_vor2",0x21,2,38,14),
 ("ma_vor1",0x10,2,10,36),("ma_schraeg1",0x87,2,8,8),("ma_schraeg2",0x67,2,3,8),("ma_zschraeg",0xc,1,9,9),
 ("ma_schloss1",4,2,14,4),("ma_schloss2",0x28,2,14,4),("ma_meister",0x1d,2,14,4),("ma_tor1",4,2,46,36),("ma_tor2",0x57,2,14,36),
 ("ma_sschloss2",0x44,2,34,47),("ma_stor2",0x49,2,34,15),("ma_sschloss1",0x36,2,2,15),
 ("ma_schw1",0x30,2,14,36),("ma_schw2",0x21,2,30,36),("ma_schw3",0x46,2,30,7),("ma_sschw1",0x10,2,34,47),("ma_sschw2",0x49,2,34,47),("ma_sschw3",0x76,2,37,15),
 ("ma_auf",0x11,2,46,4),("ma_ab",1,1,30,12),("ma_abstufen",0x42,2,30,6),("ma_seitenrand",1,1,7,15),
 ("ma_pfeilab",0x42,2,30,4),("ma_pfeilabz",1,1,30,10),("ma_toru",2,1,30,56),("ma_storz",0x71,1,24,47),
 ("ma_riss",4,2,14,36),("ma_sriss",4,2,34,47),("ma_riss2",0x11d,2,31,37),
 ("ma_putz",0x10,2,0,0),("ma_polster",0x1d,2,12,8),("ma_kante",0x2a,2,15,24),("ma_grubr",0x1f,2,43,41),
 ("ma_tiefe",0x10,2,44,12),("ma_dunkel",0x10,2,45,14),("ma_dunkel",0x10,2,46,13)]
AUS=_aus("ma_vor2",4,4,_diag)|_aus("ma_vor1",4,4,_diag)|{("ma_auf",0,1),("ma_auf",3,1),("ma_auf",0,2),("ma_auf",3,2),("ma_abstufen",0,0),("ma_abstufen",3,0)}
AUS|={("ma_riss",0,0),("ma_riss",3,0),("ma_sriss",0,0),("ma_sriss",0,3)}
BODEN={}
