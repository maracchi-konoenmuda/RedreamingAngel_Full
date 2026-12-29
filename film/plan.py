# plan.py: reads what that run wrote, and lists bar by bar who stands where and moves how fast.
# In:     build/film/joints/shown.txt
# Out:    build/film/joints.npz, private like the dance
# Run:    python film/plan.py
import sys,os; HERE=os.path.dirname(os.path.abspath(__file__)); REPO=os.path.dirname(HERE); S=REPO+"/build/film"; sys.path.insert(0,HERE); os.makedirs(S,exist_ok=True)
import numpy as np; D={n:[] for n in("Eldreda","Lindverne","Dracaene")}
for l in open(S+"/joints/shown.txt"):
    if l[0]=="J": w=l.split(); D[w[2]].append([float(v) for v in w[3:]])
D={k:np.array(v) for k,v in D.items()}; np.savez(S+"/joints.npz",**D)
print("bar  time | for each: x z headheight, face turn (0 audience, + to screen left), hand-high, speed m/s of hands")
for bar in range(1,65):
    t=0.1095+(bar-1)*240/156; f=int((t+.77)*60); a,b=int(t*60),int((t+240/156)*60); o=f"{bar:2d} {t:5.1f}"
    for n,v in D.items():
        p=v[f]; sp=np.linalg.norm(np.diff(v[a:b+1,6:12],axis=0).reshape(-1,2,3),axis=2).mean()*60
        o+=f" | {n[0]} {p[0]:5.2f} {p[2]:5.2f} {p[4]:4.2f} {np.degrees(np.arctan2(p[18],p[20])):5.0f} {max(p[7],p[10]):4.2f} {sp:3.1f}"
    print(o)
