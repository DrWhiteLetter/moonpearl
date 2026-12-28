"""Dungeons Kachelsatz 18 und 5, siehe dungeon18.cpp und dungeon18b.cpp"""
PLAN=[("d18_platte",0,2,35,5),("d18_moder",0x91,2,6,8),("d18_duene",0x33,2,6,8),("d18_duene5",0x6c,2,5,39),
 ("d18_podo",0x73,2,8,10),("d18_podu",0x73,2,8,19),("d18_podend",0x73,2,12,20),("d18_borte",0xb8,2,44,14),("d18_bortv",0xb8,2,44,15),("d18_feld",0xb8,2,45,15),("d18_medaillon",0xb8,2,48,16),
 ("d18_stufen",0x73,2,13,20),("d18_bruecke",0xa2,1,30,10),("d18_schaedel",0x17,2,52,19),("d18_scheibe",0xa9,2,6,40)]
PLAN+=[("d18_strom"+"abc"[i],(0x3d,i),2,5,19) for i in range(3)]
AUS={("d18_podo",2,2),("d18_podu",2,0),("d18_podu",3,0)}
BODEN={"d18_duene5":1}
PLAN+=[("d18_ruineh",0x1a,2,38,36),("d18_ruinev",0xa,2,11,12),("d18_sandh",0x83,2,50,52),("d18_sandv",0x83,2,34,22),("d18_wurzeln",0xa1,2,59,8),("d18_eispf",0x3e,2,38,4),("d18_eisloch",0x3e,2,10,37),
 ("d18_fratze",0x63,2,2,43),("d18_nischeh",0xb9,1,32,12),("d18_nischev",0xd9,2,2,39),("d18_waechter",0x28,2,27,58),("d18_schacht",0x1b,2,50,11),("d18_zeck",0x77,1,12,10),
 ("d18_schnitt",0x43,1,18,4),("d18_schnitts",0x1b,1,37,5),("d18_torfuss",0x77,1,14,9),("d18_zyklop",0x27,2,30,33)]
AUS|={(n,x,y) for n in("d18_schnitt","d18_schnitts") for x in range(3) for y in range(3) if (x if n=="d18_schnitt" else 2-x)!=y}
AUS|={("d18_nischeh",1,1),("d18_nischev",1,1),("d18_nischev",1,2)}  # einfarbig dunkel, in 195 Raeumen benutzt: bleibt wie im Ausgangsstand
TIEF={"d18_eisloch":1.1}
