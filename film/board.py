# board.py: draws the storyboard, a few pictures of every shot.
# In:     the main folder with data/; shots.py
# Out:    build/film/board0.png, board1.png, and the notes on each shot
# Run:    python film/board.py "<main folder>"
import sys,os; HERE=os.path.dirname(os.path.abspath(__file__)); REPO=os.path.dirname(HERE); S=REPO+"/build/film"; sys.path.insert(0,HERE); os.makedirs(S,exist_ok=True)
import subprocess,glob; M=sys.argv[1]
import numpy as np; from shots import *
from tiles import prepare,split,compose,alone; J=np.load(S+"/joints.npz"); cam,notes=build(J); prepare(J,cam); print("\n".join(notes)); np.save(S+"/cam.npy",cam)
d=S+"/board"; os.makedirs(d,exist_ok=True); [os.remove(f) for f in glob.glob(d+"/*.bmp")]
L=["0 size 640 360","0 key F5","0 key H","0 key V","1 key F6"]; names=[]
for k,s in enumerate(shots):
    for q in (.06,.36,.65,.94):
        i=int(s["a"]+(s["b"]-s["a"])*q); L.append("%.9f stage %f %f %f"%((1+i/60,)+stage_at(i)))
        for m,x in enumerate([None]+split(i)[1]): L+=["%.9f %s"%(1+i/60,alone(i,x)),"%.9f effects %.4f %.4f %.4f %d"%((1+i/60,)+fx_at(i,cam,x)),"%.9f lens %s"%(1+i/60," ".join("%.5f"%v for v in(cam[i] if x is None else x["cams"][i-x["a"]]))),"%.9f picture s%02d_%d%s"%(1+i/60,k+1,q*100,f"_{m}" if m else "")]
        names.append((k,q))
open(S+"/board.txt","w").write("\n".join(L)+"\n")
subprocess.run([REPO+"/build/RedreamingAngel.exe","--hidden",S+"/board.txt","--out",d,"--data",M+"/data"],check=True)
from PIL import Image,ImageDraw,ImageFont
F=ImageFont.truetype("C:/Windows/Fonts/arial.ttf",22); per=26
for pg in range((len(shots)+per-1)//per):
    im=Image.new("RGB",(8*300+20,13*169))
    for m,k in enumerate(range(pg*per,min(len(shots),(pg+1)*per))):
        for c,q in enumerate((6,36,65,94)):
            i=int(shots[k]["a"]+(shots[k]["b"]-shots[k]["a"])*(.06,.36,.65,.94)[c]); more=len(split(i)[1]); p=Image.open(f"{d}/s{k+1:02d}_{q}.bmp")
            if more: p=Image.fromarray(compose(i,[np.asarray(p)]+[np.asarray(Image.open(f"{d}/s{k+1:02d}_{q}_{m}.bmp")) for m in range(1,more+1)])); p.save(f"{d}/t{k+1:02d}_{q}.png")
            p=p.resize((300,169)); x=(m%2)*1220+c*300; y=(m//2)*169; im.paste(p,(x,y))
            if c==0: ImageDraw.Draw(im).text((x+5,y+3),f"{k+1} bar {shots[k]['bar']} {shots[k]['cam']}{'+' if shots[k]['join'] else '=' if shots[k]['back'] else ''}",font=F,fill="yellow")
    im.save(f"{S}/board{pg}.png")
