# check.py: looks for jumps, cuts that do not show and frozen pictures in a finished film.
# In:     the film; shots.py
# Out:    what was found
# Run:    python film/check.py "<film.mp4>"
import sys,os; HERE=os.path.dirname(os.path.abspath(__file__)); REPO=os.path.dirname(HERE); S=REPO+"/build/film"; sys.path.insert(0,HERE); os.makedirs(S,exist_ok=True)
import subprocess,sys,numpy as np; from shots import *
p=subprocess.run(["ffmpeg","-v","error","-i",sys.argv[1],"-vf","scale=320:180","-f","rawvideo","-pix_fmt","gray","-"],stdout=subprocess.PIPE).stdout
v=np.frombuffer(p,np.uint8).reshape(-1,180,320).astype(np.int16); d=np.abs(np.diff(v,axis=0)).mean((1,2)); print("pictures",len(v))
opens={i for s in shots for x in s["tiles"] for i in range(x["a"],x["a"]+24)}; cuts={s["a"] for s in shots[1:] if not s.get("join")}; med=np.array([np.median(d[max(0,i-6):i+7]) for i in range(len(d))])
print("jumps in the picture that are no cut:",[i+1 for i in range(len(d)) if d[i]>3*med[i]+1 and i+1 not in cuts and i+1 not in opens]); print("panels slide in at",sorted({x["a"] for s in shots for x in s["tiles"]})); print("cuts that do not show:",[c for c in cuts if d[c-1]<2*med[c-1]])
print("stands still for a picture:",[i+1 for i in range(24,len(d)-24) if d[i]<.01][:10])
