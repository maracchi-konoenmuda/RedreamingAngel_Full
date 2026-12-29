# pace.py: measures how fast the camera goes, turns and rests in each shot.
# In:     shots.py and build/film/joints.npz
# Out:    a table
# Run:    python film/pace.py
import sys,os; HERE=os.path.dirname(os.path.abspath(__file__)); REPO=os.path.dirname(HERE); S=REPO+"/build/film"; sys.path.insert(0,HERE); os.makedirs(S,exist_ok=True)
from shots import *
c,_=build(np.load(S+"/joints.npz")); R=[]
for s in shots:
    v=c[s["a"]:s["b"]]; e=v[:,:3]; f=v[:,3:6]-e; f/=np.linalg.norm(f,axis=1)[:,None]
    sp=np.linalg.norm(np.diff(e,axis=0),axis=1)*60; ac=np.linalg.norm(np.diff(e,2,axis=0),axis=1)*3600; tn=np.degrees(np.arccos(np.clip((f[1:]*f[:-1]).sum(1),-1,1)))*60; z=np.abs(np.diff(v[:,6]))*60
    still=((sp<.05)&(tn<1)&(z<1)).mean(); R.append((len(v)/60,still,sp[-5:].max()<.05)); print("%-5s%-7s%4.1fs speed %5.2f accel %6.1f turn %4.0f rest %3.0f%% %s"%(s["bar"],s["move"],len(v)/60,sp.max(),ac.max(),tn.max(),still*100,"follows" if s.get("follow") else ""))
R=np.array(R); print("at rest %.0f%% of the time; ends at rest %d of %d"%(100*(R[:,0]*R[:,1]).sum()/R[:,0].sum(),R[:,2].sum(),len(R)))
