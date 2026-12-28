# "truheauf" (offene Truhe, Kacheln 1e2/1f2 p6, h-Spiegel rechts) steht in keinem Raum und fehlt deshalb hier
PLAN=[("bett",0x104,2,39,43),("theke",0x100,2,8,42),("flasche",0x100,2,14,42),("thekev",0x103,2,11,43),("thekeo",0x103,2,10,41),("thekeu",0x103,2,10,54),
 ("truhe",0x104,2,56,54),("topf",0x104,2,37,43),("kiste",0x102,2,5,39),("stumpf",0x111,2,24,53)]
# Offene Truhe: setzt erst das Spiel
PLAN.append(("truheauf",0x118,[[0x1e2|6<<10,0x1e2|6<<10|0x4000],[0x1f2|6<<10,0x1f2|6<<10|0x4000]],0,0))
