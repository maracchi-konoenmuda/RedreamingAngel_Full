# along.py: measures how alike the speeds of the dancers and of the camera run in each shot.
# In:     shots.py and build/film/joints.npz
# Out:    the mean over the shots; 1 = the same, 0 = nothing in common
# Run:    python film/along.py
import sys,os; HERE=os.path.dirname(os.path.abspath(__file__)); REPO=os.path.dirname(HERE); S=REPO+"/build/film"; sys.path.insert(0,HERE)
import numpy as np, shots as m
J=np.load(S+"/joints.npz")
C,_=m.build(J); r=[]; longs=[]; bars=[]
for s in m.shots:
    a,b=s["a"],s["b"]; 
    if b-a<60: continue
    ids=[m.NAMES[m.FULL[c]] for c in s["who"]]; body=sum(np.linalg.norm(np.gradient(J[n][a:b,k:k+3],axis=0),axis=1) for n in ids for k in(0,3,6,9))
    e,t,f=C[a:b,:3],C[a:b,3:6],np.radians(C[a:b,6]); d=np.linalg.norm(t-e,axis=1); cam=np.linalg.norm(np.gradient(e,axis=0),axis=1)/d+np.abs(np.gradient(np.log(f)))
    longs.append(s["take"]); bars.append(s["bar"]); k=np.exp(-.5*(np.arange(-15,16)/6)**2); sm=lambda x:np.convolve(np.pad(x,15,mode="edge"),k/k.sum(),"valid"); x,y=sm(body)[6:-6],sm(cam)[6:-6]
    r.append(max(np.corrcoef(x[max(0,-l):len(x)-max(0,l)],y[max(0,l):len(y)-max(0,-l)])[0,1] if y.std()>1e-7 else 0 for l in(0,4,8)))
r=np.nan_to_num(np.array(r)); print("mean likeness %.2f, shots above .5: %d of %d"%(r.mean(),(r>.5).sum(),len(r)))
longs=np.array(longs); print("in the long takes %.2f, elsewhere %.2f"%(r[longs].mean(),r[~longs].mean())); print("least alike:",", ".join(f"{bars[i]} {r[i]:.2f}" for i in np.argsort(r)[:8]))
