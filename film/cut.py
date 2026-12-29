# cut.py: films every picture by hidden viewers side by side, and cuts them with the song into one film.
# In:     the main folder with data/, and where the film is to go; build/film/joints.npz
# Out:    the film
# Run:    python film/cut.py "<main folder>" "<film.mp4>" [<first bar.beat> <bar.beat after the last>]    the two film only that much
import sys,os; HERE=os.path.dirname(os.path.abspath(__file__)); REPO=os.path.dirname(HERE); S=REPO+"/build/film"; sys.path.insert(0,HERE); os.makedirs(S,exist_ok=True)
import subprocess,sys,os,time,threading
import numpy as np
MAIN,OUT=sys.argv[1:3]; N=5915; P=5; W,H=1920,1080; LOW=0x4000; from shots import build,stage_at,fr,fx_at; from tiles import prepare,split,compose,alone; J=np.load(S+"/joints.npz"); CAM,NOTES=build(J); prepare(J,CAM); print([x for x in NOTES if "BLOCK" in x or "widened" in x or "jump" in x])
fail=[]
w=np.cumsum([fx_at(i,CAM)[3]+3+sum(fx_at(i,CAM,x)[3]+12 for x in split(i)[1]) for i in range(N)]); FROM,TO=(fr(sys.argv[3]),fr(sys.argv[4])) if len(sys.argv)>4 else (0,N); w0=w[FROM-1] if FROM else 0; EDGE=[FROM]+[int(np.searchsorted(w,w0+(w[TO-1]-w0)*k/P)) for k in range(1,P)]+[TO]
F1,F2=fr("33.1"),fr("57.1")
def white(i,px):
    w=max(1-i/30,(i-(N-40))/38,*[.65*(1-(i-f)/14)**2 if 0<=i-f<14 else 0 for f in(F1,F2)])
    if w<=0: return px
    v=np.frombuffer(px,np.uint8).astype(np.float32); return (v+(255-v)*min(w,1)).astype(np.uint8).tobytes()
def part(k):
  try:
    a,b=EDGE[k],EDGE[k+1]; d=f"{S}/cut/{k}"; os.makedirs(d,exist_ok=True)
    L=["0 size 1920 1080","0 key F5","0 key H","0 key V","1 key F6"]
    for i in range(a,b):
        if i==a or stage_at(i)!=stage_at(i-1): L.append("%.9f stage %f %f %f"%((1+i/60,)+stage_at(i)))
        for m,x in reversed(list(enumerate([None]+split(i)[1]))):     # the panels first, so that the shot's own picture tells that all are there
            L.append("%.9f %s"%(1+i/60,alone(i,x)))
            L.append("%.9f effects %.4f %.4f %.4f %d"%((1+i/60,)+fx_at(i,CAM,x)))
            L.append("%.9f lens %s"%(1+i/60," ".join("%.5f"%v for v in(CAM[i] if x is None else x["cams"][i-x["a"]]))))
            L.append("%.9f picture p%05d%s"%(1+i/60,i,f"_{m}" if m else ""))
        if i in(a,b-1): L.append("%.9f write"%(1+i/60))
    open(f"{d}.txt","w").write("\n".join(L)+"\n")
    v=subprocess.Popen([REPO+"/build/RedreamingAngel.exe","--hidden",f"{d}.txt","--out",d,"--data",MAIN+"/data"],cwd=MAIN,creationflags=LOW)
    e=subprocess.Popen(["ffmpeg","-v","error","-y","-f","rawvideo","-pix_fmt","bgr24","-s",f"{W}x{H}","-r","60","-i","-",
      "-filter_complex","vflip,format=gbrp,split[a][b];[b]gblur=sigma=16[c];[a][c]blend=all_mode=lighten:all_opacity=0.28,eq=saturation=1.05,scale=out_color_matrix=bt709:out_range=tv,format=yuv420p","-c:v","libx264","-preset","medium","-crf","15","-threads","5",
      "-colorspace","bt709","-color_primaries","bt709","-color_trc","bt709","-color_range","tv",f"{d}.mp4"],stdin=subprocess.PIPE,creationflags=LOW)
    for i in range(a,b):
        more=len(split(i)[1]); f=f"{d}/p{i:05d}.bmp"; after=len(split(min(i+1,N-1))[1]); n=f"{d}/p{i+1:05d}{f'_{after}' if after else ''}.bmp"
        while not (os.path.exists(n) or v.poll() is not None): time.sleep(.005)
        got=[]
        for g in [f]+[f"{d}/p{i:05d}_{m}.bmp" for m in range(1,more+1)]:
            data=open(g,"rb").read(); assert len(data)==54+W*H*3,(g,len(data)); os.remove(g); got.append(memoryview(data)[54:])
        px=got[0] if not more else compose(i,[np.frombuffer(q,np.uint8).reshape(H,W,3)[::-1,:,::-1] for q in got])[::-1,:,::-1].tobytes()
        e.stdin.write(white(i,px))
    e.stdin.close(); assert e.wait()==0 and v.wait()==0
  except Exception as x: fail.append((k,repr(x)))
t=time.time(); T=[threading.Thread(target=part,args=(k,)) for k in range(P)]
[x.start() for x in T];[x.join() for x in T]
print("filmed in %.0f s"%(time.time()-t),"faults",fail)
if fail: sys.exit(1)
open(f"{S}/cut/list.txt","w").write("".join(f"file '{k}.mp4'\n" for k in range(P)))
D=(TO-FROM)/60
subprocess.run(["ffmpeg","-v","error","-y","-f","concat","-i",f"{S}/cut/list.txt","-ss",f"{FROM/60:.6f}","-i",MAIN+"/data/1_source/song.wav","-map","0:v","-map","1:a","-c:v","copy",
 "-af",f"atrim=0:{D},afade=t=out:st={D-0.4:.4f}:d=0.4","-c:a","aac","-b:a","256k","-movflags","+faststart",OUT],check=True)
