# cut.py: films every picture by hidden viewers side by side, and cuts them with the song into one film.
# In:     the main folder with data/, and where the film is to go; build/film/joints.npz
# Out:    the film
# Run:    python film/cut.py "<main folder>" "<film.mp4>"
import sys,os; HERE=os.path.dirname(os.path.abspath(__file__)); REPO=os.path.dirname(HERE); S=REPO+"/build/film"; sys.path.insert(0,HERE); os.makedirs(S,exist_ok=True)
import subprocess,sys,os,time,threading
import numpy as np
MAIN,OUT=sys.argv[1:3]; N=5915; P=3; W,H=1920,1080; LOW=0x4000; from shots import build,stage_at,fr,fx_at; CAM,NOTES=build(np.load(S+"/joints.npz")); print([x for x in NOTES if "BLOCK" in x or "widened" in x or "jump" in x])
bad=[];fail=[]
w=np.cumsum([fx_at(i,CAM)[3]+3 for i in range(N)]); EDGE=[0]+[int(np.searchsorted(w,w[-1]*k/P)) for k in range(1,P)]+[N]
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
        L.append("%.9f effects %.4f %.4f %.4f %d"%((1+i/60,)+fx_at(i,CAM)))
        L.append("%.9f lens %s"%(1+i/60," ".join("%.5f"%v for v in CAM[i])))
        L.append("%.9f picture p%05d"%(1+i/60,i))
        if i in(a,b-1): L.append("%.9f write"%(1+i/60))
    open(f"{d}.txt","w").write("\n".join(L)+"\n")
    v=subprocess.Popen([REPO+"/build/RedreamingAngel.exe","--hidden",f"{d}.txt","--out",d,"--data",MAIN+"/data"],cwd=MAIN,creationflags=LOW)
    e=subprocess.Popen(["ffmpeg","-v","error","-y","-f","rawvideo","-pix_fmt","bgr24","-s",f"{W}x{H}","-r","60","-i","-",
      "-filter_complex","vflip,format=gbrp,split[a][b];[b]gblur=sigma=16[c];[a][c]blend=all_mode=lighten:all_opacity=0.28,eq=saturation=1.05,scale=out_color_matrix=bt709:out_range=tv,format=yuv420p","-c:v","libx264","-preset","medium","-crf","15","-threads","5",
      "-colorspace","bt709","-color_primaries","bt709","-color_trc","bt709","-color_range","tv",f"{d}.mp4"],stdin=subprocess.PIPE,creationflags=LOW)
    first=None
    for i in range(a,b):
        f,n=f"{d}/p{i:05d}.bmp",f"{d}/p{i+1:05d}.bmp"
        while not (os.path.exists(n) or v.poll() is not None): time.sleep(.005)
        data=open(f,"rb").read(); assert len(data)==54+W*H*3,(f,len(data))
        os.remove(f); e.stdin.write(white(i,memoryview(data)[54:]))
        if False:
            q=np.frombuffer(data,np.uint8,offset=54).reshape(H,W,3)
            s=np.concatenate([q[:12].reshape(-1),q[-12:].reshape(-1),q[:,:12].reshape(-1),q[:,-12:].reshape(-1)]).astype(np.int16)
            if first is None: first=s
            if ((s-first)>25).sum()>6: bad.append(i)
    e.stdin.close(); assert e.wait()==0 and v.wait()==0
  except Exception as x: fail.append((k,repr(x)))
t=time.time(); T=[threading.Thread(target=part,args=(k,)) for k in range(P)]
[x.start() for x in T];[x.join() for x in T]
print("filmed in %.0f s"%(time.time()-t),"faults",fail,"frames at the edge",sorted(bad)[:20],len(bad))
if fail: sys.exit(1)
open(f"{S}/cut/list.txt","w").write("".join(f"file '{k}.mp4'\n" for k in range(P)))
D=N/60
subprocess.run(["ffmpeg","-v","error","-y","-f","concat","-i",f"{S}/cut/list.txt","-i",MAIN+"/data/1_source/song.wav","-map","0:v","-map","1:a","-c:v","copy",
 "-af",f"atrim=0:{D},afade=t=out:st={D-0.4:.4f}:d=0.4","-c:a","aac","-b:a","256k","-movflags","+faststart",OUT],check=True)
