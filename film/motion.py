# motion.py: lists for each shot when hands strike and rest, and where the dancers go and turn.
# In:     shots.py and build/film/joints.npz
# Out:    a list, from which score.txt was written
# Run:    python film/motion.py
import sys,os; HERE=os.path.dirname(os.path.abspath(__file__)); REPO=os.path.dirname(HERE); S=REPO+"/build/film"; sys.path.insert(0,HERE); os.makedirs(S,exist_ok=True)
# what each body does in each shot: when it strikes, where it lands, which way it goes
from shots import *
J=np.load(S+"/joints.npz"); F=lambda v,s=2: smooth(v,s)
beat=60*60/156
def acc(n,a,b):
    j=J[n]; root=j[:,0:3]; L=[]
    for nm,c in (("R/Lhand1",6),("hand2",9),("foot1",12),("foot2",15),("head",3)):
        p=F(j[:,c:c+3]-(root if c in(6,9,3) else 0)); v=np.linalg.norm(np.gradient(p,axis=0),axis=1)*60; L.append(v)
    return np.array(L)
for s in shots:
    a,b=s["a"],s["b"]; print(f"== {s['bar']} {s['who']} {s['move']} {(b-a)/60:.1f}s  {s['what']}")
    for c in s["who"]:
        n=NAMES[FULL[c]]; j=J[n][a:b]; V=acc(n,max(a-1,0),b)[:,a:b]; h=V[0]+V[1]
        pk=[i for i in range(2,len(h)-2) if h[i]==h[max(0,i-9):i+10].max() and h[i]>1.2]
        lo=[i for i in range(2,len(h)-2) if h[i]==h[max(0,i-9):i+10].min() and h[i]<.8]
        d=lambda c,i,k: np.round(j[min(i+k,len(j)-1),c:c+3]-j[max(i-k,0),c:c+3],1)
        def way(i):
            c=6 if V[0][i]>V[1][i] else 9; x,y,z=d(c,i,7); w=[]
            if abs(y)>.15: w.append("up" if y>0 else "down")
            if abs(x)>.15: w.append("scr-left" if x>0 else "scr-right")
            if abs(z)>.15: w.append("front" if z>0 else "back")
            return "+".join(w) or "small"
        t=j[-1,0:3]-j[0,0:3]; q=np.degrees(np.unwrap(np.arctan2(j[:,18],j[:,20]))); 
        print(f"  {c}: strikes "+", ".join(f"{(i-2)/beat+1:.1f}:{way(i)}({h[i]:.0f})" for i in pk)+" | rests "+" ".join(f"{(i-2)/beat+1:.1f}" for i in lo)+f" | travels x{t[0]:+.1f} z{t[2]:+.1f} | dips {np.ptp(j[:,1]):.2f} | faces {q[0]:.0f}>{q[-1]:.0f}, turn {np.ptp(q):.0f}")
