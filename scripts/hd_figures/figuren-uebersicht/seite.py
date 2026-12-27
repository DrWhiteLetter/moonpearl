"""seite.py ORDNER: beschriftete Uebersicht aus den Einzelbildern (Ordner p,q,n,m,h aus probe.py)"""
import sys,base64,os,struct
F=sys.argv[1]; A=[
('Link','q3e8_0 Grüne Tunika|q3e9_0 Blaue Tunika|q3ea_0 Rote Tunika|q3eb_0 Hasen-Link'),
('Personen','q076_0 Zelda|q073_2 Links Onkel|q073_1 Priester|p016_2 Sahasrahla|q078_0 Sahasrahlas Frau|q0ad_0 Alter Mann|q0b7_0 Maid|q02f_0 Frau mit Kopftuch|q03d_0 Alte Frau|q034_0 Frau im Gasthaus|q03c_0 Junge|q030_0 Mann mit Stirnband|q032_0 Läufer|q035_0 Mann mit Bart|q039_0 Schlosser|q029_2 Dorfbewohner|q029_0 Diebeschef|q029_4 Mann mit Turban|q0bb_6 Truhenspiel|q02a_1 Frau mit Besen|q02c_0 Holzfäller|q01f_0 Kranker Junge|q01a_1 Schmied|q01a_0 Schmied als Frosch|p036_0 Hexe|q031_0 Wahrsager|q074_0 Mann mit Hut|q075_0 Flaschenhändler|h02b_0 Landstreicher|q065_0 Bogenschütze|q0bb_0 Händler|q0e9_0 Trankhändler|q0bb_2 Räuber|q0bb_4 Tierhändler|q0bc_0 Betrunkener|q0b5_1 Bombenhändler|q0d5_0 Grabspiel|m0b6_0 Kiki|q0b9_1 Pinkes Wesen|q028_4 Hornwesen|q028_6 Baumwesen|h0c8_0 Große Fee|q0e3_0 Fee|q0c0_4 Wels|k052_17 Zora-König'),
('Wachen','p041_0 Blaue Wache|p042_0 Grüne Wache|q043_5 Rote Wache|p044_5 Schwertkämpfer|q043_0 Schweinewache|p041_1 Schweinewache, blau|q046_1 Bogenschütze|q047_2 Buschwache, grün|q049_2 Buschwache, rot|q048_4 Speerwerfer|n04a_2 Bombenwerfer|q04b_2 Messerwache|q06a_6 Kugelwache'),
('Gegner draußen','q00a_5 Oktorok|q008_4 Oktorok, Dunkelwelt|p00f_0 Oktoballon|q00d_1 Buzzblob|n012_2 Moblin|p011_0 Hinox|p0d0_0 Lynel|q0c9_1 Tektit, blau|q0c9_4 Tektit, rot|q058_0 Krabbe|q001_1 Geier|q000_0 Krähe|q000_3 Krähe, Dunkelwelt|q0c7_0 Pokey|q04c_2 Geldman|q022_2 Ropa|q00e_4 Schnappdrachen|p020_1 Sluggula|q071_4 Leever|q04d_0 Toppo|q04e_1 Popo|p0a8_0 Zirro, grün|p0a9_1 Zirro, blau|p019_0 Poe|q017_0 Buschkrabbe|q03e_0 Steinkrabbe|q0c4_1 Dieb|q0c4_3 Dieb, Dunkelwelt|m055_12 Zora|m055_7 Zora, Dunkelwelt|m056_f Zora an Land|q0ca_0 Kettenhund|q0cf_1 Swamola|q051_5 Armos-Statue|q027_0 Felswesen|p00b_4 Huhn'),
('Gegner in Höhlen und Dungeons','q0a7_3 Stalfos, rot|q0a7_5 Stalfos, blau|n091_2 Stalfos-Ritter|q08b_3 Gibdo|q0a5_3 Zazak, blau|q0a6_3 Zazak, rot|q083_3 Eyegore, grün|q084_3 Eyegore, rot|p083_0 Goriya, grün|p084_0 Goriya, rot|q09b_0 Zauberer|q09b_3 Zauberer, blau|q06f_1 Fledermaus|q06f_5 Augenfledermaus|q06e_2 Schlange|q06d_6 Ratte|q013_2 Mini-Helmasaurus|q026_0 Hardhat, blau|q026_2 Hardhat, rot|q023_1 Bari, rot|q024_1 Bari, blau|q08e_0 Terrorpin|n08f_3 Schleim|p086_4 Kodongo|q0aa_0 Pikit|q099_1 Pengator|q0a1_1 Eiswesen|q0c3_4 Gibo|q015_0 Antifee|q018_1 Mini-Moldorm|q090_0 Wandgreifer|q094_2 Pirogusu|p081_1 Wasserläufer|q061_0 Beamos|q0d3_0 Stal|q07c_0 Fliegender Schädel'),
('Bosse','q053_0 Armos-Ritter|q053_1 Armos-Ritter, rot|p054_2 Lanmola mit Erdbrocken|q009_3 Moldorm|q0c1_1 Agahnim|p07a_2 Agahnim im Kampf|q092_0 Helmasaurus-König|q08c_0 Arrghus|q088_1 Mothula|q0ce_0 Blind|q0a2_0 Kholdstare|q0bd_2 Vitreous|q0cb_1 Trinexx, Teile|q0cc_0 Trinexx, Feuerkopf|q0cd_0 Trinexx, Eiskopf|q0d6_0 Ganon'),]
H=[];n=0;fehl=[]
for t,z in A:
    H.append('<h2>%s</h2><div class="r">'%t)
    for e in z.split('|'):
        k,name=e.split(' ',1); d=k[0]; a,b=k[1:].split('_') if '_' in k else (k[1:],'0'); f='%s/%s/%s_%s.png'%(F,d,a.zfill(3),b)
        if not os.path.exists(f): fehl.append(k+' '+name); continue
        D=open(f,'rb').read(); w,h=struct.unpack_from('>II',D,16); s=1 if max(w/300,h/200)<=1 else min(300/w,200/h); n+=1
        H.append('<figure><div><img width="%d" src="data:image/png;base64,%s" alt=""></div><figcaption>%s</figcaption></figure>'%(round(w*s),base64.b64encode(D).decode(),name))
    H.append('</div>')
open('uebersicht.html','w').write('''<!doctype html><html lang="de"><meta charset="utf-8"><meta name="viewport" content="width=device-width"><title>Figuren in HD</title><style>
body{margin:0;padding:24px;background:#76965c;color:#14200c;font:15px/1.35 system-ui,sans-serif}h1{font-size:24px;margin:0}h2{font-size:18px;margin:32px 0 12px;border-bottom:1px solid #4f6a3a;padding-bottom:4px}
.r{display:flex;flex-wrap:wrap;gap:20px 12px}figure{margin:0;min-width:118px;display:flex;flex-direction:column}figure div{flex:1;display:flex;align-items:flex-end;justify-content:center;min-height:100px}figcaption{text-align:center;margin-top:6px;max-width:150px;align-self:center}img{display:block;height:auto}
</style><h1>Figuren in HD</h1>'''+''.join(H)+'</html>')
print(n,'fehlt',fehl); print(os.path.getsize('uebersicht.html'))
