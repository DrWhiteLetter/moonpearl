"""gross.py aus.png vergroesserung idx...: grosse Ansicht einzelner Bilder"""
import sys; from kontakt import *
z=int(sys.argv[2]); I=list(map(int,sys.argv[3:]))
def nn(datei,I,sp):
    blatt(I,datei+'.t.png',sp); subprocess.check_call(['ffmpeg','-y','-loglevel','error','-i',datei+'.t.png','-vf',f'scale=iw*{z}:-1:flags=neighbor',datei])
nn(sys.argv[1],I,min(5,len(I)))
