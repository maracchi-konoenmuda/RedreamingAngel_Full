# shots.py: the shots of the film, and the camera of each picture.
# In:     where the dancers are, from build/film/joints.npz
# Out:    eye, target, height of the view and roll for each picture, and notes on what is wrong with a shot
# Test:   none; board.py shows it, check.py looks at the film
import numpy as np, math
N=5915; NAMES=("Eldreda","Lindverne","Dracaene")
# bar.beat | who | mode | visible height m, start>end | angle, start>end (+ = from the audience's left) | camera pitch, start>end | lens mm (full frame, 24 mm high), start>end | move | what
# mode: full = everyone named whole in the picture; med/close = follows her head
T="""
1.1  ELD wide  3.9>2.8   0>0      14>3   28      ease  Crane down and push in on the three, still
3.1  E   close .70>.62   56>46    1>0    100     lin   Eldreda, eyes shut, hands clasped
3.4  ELD full  2.7>2.5   -6>4     3>3    35      lin   The turn, all three
5.1  EL  full  2.5>2.3   10>4     0>0    50      lin   The bow, reaching for each other
6.1  L   med   1.15>.95  38>32    1>0    85      lin   Lindverne looks across to Eldreda
7.1  E   med   1.15>.95  -38>-32  0>0    85      lin   Reverse: Eldreda looks across to Lindverne
8.1  D   med   1.2>.85   0>0      0>0    50>85   ease  Dracaene between them, push in
9.1  ELD full  2.7>2.7   6>6      0>0    50      lin   She comes forward, the camera rests
11.1 D   med   1.55>1.2  24>-8    0>0    35      ease  Dracaene, half orbit
13.1 E   med   1.45>1.3  20>12    0>0    50      snap  Eldreda opens to the audience
14.1 L   med   1.35>1.2  -24>-16  0>0    50      snap  Lindverne opens in turn
15.1 D   close .85>.62   4>0      0>0    135     ease  The heart
16.1 ELD full  2.7>2.6   -14>6    7>4    35      lin   They change places
18.1 E   med   1.1>.95   -22>-12  0>0    85      lin   Eldreda in the middle
19.1 L   close .85>.72   -20>-12  0>0    100     lin   Lindverne, claws
20.1 ELD full  2.5>2.5   26>26    0>0    85      lin   Diagonal, the camera rests
21.1 D   close .80>.68   -16>-22  0>0    85      tight Finger gun
22.1 ELD full  2.7>2.7   22>14    27>24  35      lin   From high up: gathering
23.1 ELD full  2.35>2.8  0>0      -2>9   35>28   ease  Hand in hand, crane up over the bow
25.1 ELD full  2.7>2.4   -34>-8   5>2    28      ease  Long orbit into the pre-chorus
27.1 L   med   1.4>.75   12>2     0>0    50>85   ease  Lindverne in front, long push in
29.1 D   med   1.1>.95   28>20    0>0    85      lin   Build: Dracaene
30.1 E   med   1.1>.95   24>16    0>0    85      lin   Build: Eldreda
31.1 ELD full  2.9>2.8   4>10     30>25  24      lin   From high up: all three cross
32.1 D   close .80>.55   -4>0     0>0    135>50  track The music holds its breath: Dracaene's face
33.1 ELD full  2.5>2.5   0>0      0>0    28      punch Chorus: punch, then the camera rests
35.1 E   med   1.45>1.3  16>8     0>0    50      track Eldreda leans
36.1 D   rise  .80>.70   10>0     2>0    35      track From marching feet up to the face
37.1 ELD full  2.4>2.8   -6>0     -2>7   28      snap  Hands up, crane up
38.1 L   med   1.2>1.05  -24>-14  0>0    85      lin   Lindverne
39.1 D   med   1.1>.70   -12>4    0>0    50>100  ease  Dracaene, long push in
41.1 ELD full  2.4>2.4   26>-8    0>0    35      ease  Truck across
43.1 L   med   1.3>1.1   14>8     0>0    50      track Lindverne leans
44.1 ELD full  2.3>2.8   8>0      0>0    50>28   ease  Pull back, hands up
46.1 E   close .85>.66   18>8     0>0    85      track Eldreda close
47.1 L   close .72>.56   -20>-10  0>0    100     lin   Lindverne close
48.1 D   close .72>.55   0>0      0>0    135     lin   Dracaene close
49.1 ELD full  2.7>2.6   12>-4    5>4    40      lin   Post-chorus: change of places
50.3 E   med   1.4>1.0   -14>-2   0>0    35>50   ease  Eldreda steps in front
52.1 L   med   1.4>1.05  16>4     0>0    35>50   ease  Lindverne steps in front
53.1 ELD full  2.7>2.6   -10>8    24>20  35      lin   From high up through the change
54.3 D   med   1.3>.95   -14>-4   0>0    35>50   ease  Dracaene steps in front
55.3 ELD full  2.6>2.4   0>0      2>0    85      lin   All three find their marks
56.1 E   close .75>.66   14>10    0>0    100     lin   Quick: Eldreda
56.3 L   close .70>.62   -14>-10  0>0    100     lin   Quick: Lindverne
56.4 D   close .66>.60   0>0      0>0    135     track Quicker: Dracaene
57.1 ELD full  2.5>2.6   -4>6     -6>-6  24      punch Drop: punch, low hero wide
59.1 L   med   1.35>1.2  -20>-10  -2>-1  35      track Lindverne, arm up
60.1 E   med   1.35>1.2  24>14    -2>-1  35      track Eldreda, arm up
61.1 D   close .85>.65   8>0      0>0    85      track Dracaene close
62.1 ELD full  2.5>2.8   0>0      0>0    50      lin   Arms wide, the camera rests
63.1 ELD wide  2.75>3.2  -30>0    0>9    35>24   ease  The turn and the last pose, arc and crane away
"""
ROLL={"59.1":(-4,-2),"60.1":(4,2)}
STAGE=((1,(.42,.36,.62)),(9,(.66,.52,.76)),(25,(.42,.36,.62)),(33,(.88,.66,.77)),(49,(.66,.52,.76)),(57,(.88,.66,.77)))
def stage_at(i): 
    return [c for b,c in STAGE if i>=(0 if b==1 else fr(f"{b}.1"))][-1]
def fr(b): 
    a,c=b.split("."); return max(0,round((0.1095+(int(a)-1)*240/156+(int(c)-1)*60/156)*60)-2) if b!="1.1" else 0
shots=[]
for l in T.strip().splitlines():
    w=l.split(None,8); r=lambda s:[float(v) for v in s.split(">")]
    shots.append(dict(bar=w[0],a=fr(w[0]),who=w[1],mode=w[2],H=r(w[3]),az=r(w[4]),el=r(w[5]),mm=r(w[6]),move=w[7],what=w[8]))
for s,n in zip(shots,shots[1:]+[None]): s["b"]=n["a"] if n else N
def smooth(v,sig):
    k=np.exp(-.5*(np.arange(-3*sig,3*sig+1)/sig)**2); k/=k.sum(); p=np.pad(v,((3*sig,3*sig),(0,0)),mode="edge")
    return np.stack([np.convolve(p[:,i],k,"valid") for i in range(v.shape[1])],1)
FULL={"E":0,"L":1,"D":2}; TOP=(.34,.36,.27)
def build(J):
    J=[J[n] for n in NAMES]; out=np.zeros((N,8)); notes=[]
    for k,s in enumerate(shots):
        a,b=s["a"],s["b"]; n=b-a; t=np.arange(n)/max(n-1,1)
        if s["move"]=="ease": t=t*t*(3-2*t)
        if s["move"]=="snap": t=1-(1-t)**4
        lerp=lambda p:p[0]+(p[1]-p[0])*t
        H,az,el=lerp(s["H"]),np.radians(lerp(s["az"])),np.radians(lerp(s["el"])); mm=s["mm"][0]*(s["mm"][-1]/s["mm"][0])**t; th=12/mm
        ids=[FULL[c] for c in s["who"]]; seg=[j[a:b] for j in J]
        full=s["mode"] in("full","wide"); sig=36 if full else 4 if s["move"]=="tight" else 9 if s["move"]=="track" else 20
        pts=[]
        if full:
            for i in ids:
                j=seg[i]; pts+= [j[:,3:6]+[0,TOP[i],0], j[:,6:9]+[0,.1,0], j[:,9:12]+[0,.1,0], j[:,12:15]-[0,.17,0], j[:,15:18]-[0,.17,0]]
                pts+= [j[:,3:6]+[.22,0,0], j[:,3:6]-[.22,0,0]]
            c=np.mean([ (seg[i][:,0:3]+seg[i][:,3:6])/2 for i in ids],0); x=[seg[i][:,0] for i in ids]; c=c.copy(); c[:,0]=(np.max(x,0)+np.min(x,0))/2
            c=smooth(c,min(sig,60)); 
        else:
            i=ids[0]; hd=smooth(seg[i][:,3:6],sig); f=smooth(seg[i][:,18:21],sig)
            pts=[seg[i][:,3:6]+[0,.24,0], seg[i][:,3:6]+[0,-.1,0]]
        scale=.72 if s["mode"]=="full" else 1.
        while True:
            h=H*scale
            if full: c2=c.copy(); c2[:,1]=.88
            else:
                right=np.stack([-np.cos(az),0*az,np.sin(az)],1); side=(f*right).sum(1)
                lead=(.13 if s["mode"]!="ots" else -.10)*h*np.clip(side,-1,1)
                c2=hd+right*lead[:,None]; c2[:,1]=hd[:,1]+.27-h*.43
                if s["mode"]=="rise":
                    q=np.clip((np.arange(n)-46)/24,0,1); q=q*q*q*(q*(6*q-15)+10); c2[:,1]=.30*(1-q)+c2[:,1]*q; pts=[]
            d=h/2/th; d=np.broadcast_to(d,(n,)); eye=c2+np.stack([np.sin(az)*np.cos(el),np.sin(el),np.cos(az)*np.cos(el)],1)*d[:,None]; eye[:,1]=np.maximum(eye[:,1],.22)
            fw=c2-eye; fw/=np.linalg.norm(fw,axis=1)[:,None]; rt=np.cross(np.array([0,1.,0]),fw); rt/=np.linalg.norm(rt,axis=1)[:,None]; up=np.cross(fw,rt)
            U=V=0; 
            for p in pts:
                q=p-eye; z=(q*fw).sum(1); u=(q*rt).sum(1)/z/th/(16/9); v=(q*up).sum(1)/z/th; U=max(U,np.abs(u).max()); V=max(V,np.abs(v).max())
            if (U<.92 and V<.92) or scale>2.2: break
            scale*=1.02
        fv=np.degrees(2*np.arctan(12/mm))
        if s["move"]=="punch": fv=fv*(1+.40*np.clip(1-np.arange(n)/14,0,1)**3)
        ro=ROLL.get(s["bar"],(0,0)); out[a:b]=np.c_[eye,c2,fv,ro[0]+(ro[1]-ro[0])*t]
        # blocked: somebody else's body between lens and her
        blocked=0
        if not full:
            i=ids[0]; tgt=seg[i][:,3:6]+[0,.05,0]
            for o in range(3):
                if o==i: continue
                m=np.zeros(n,bool)
                for q in (0,.25,.5,.75,1,1.15):
                    p=seg[o][:,0:3]*(1-q)+seg[o][:,3:6]*q; w=tgt-eye; L=(w*w).sum(1); u=((p-eye)*w).sum(1)/L
                    m|=(u>0)&(u<.95)&(np.linalg.norm(eye+w*u[:,None]-p,axis=1)<.24)
                blocked=max(blocked,m.mean())
        near=min(np.linalg.norm((seg[o][:,3:6]-eye),axis=1).min() for o in range(3))
        spd=np.linalg.norm(np.diff(eye,axis=0),axis=1).max()*60
        s.update(scale=scale,blocked=blocked)
        nt=[]
        if scale>1.25: nt.append(f"widened x{scale:.2f}")
        if blocked>.02: nt.append(f"BLOCKED {blocked:.0%}")
        if near<.7: nt.append(f"near {near:.2f} m")
        if spd>2.5: nt.append(f"fast {spd:.1f} m/s")
        if max(abs(v) for v in s["az"])>=85: nt.append("crosses the line")
        if k:
            p=shots[k-1]
            if p["who"]==s["who"]:
                r=max(p["H"][1]*p["scale"],s["H"][0]*scale)/min(p["H"][1]*p["scale"],s["H"][0]*scale)
                if abs(p["az"][1]-s["az"][0])<30 and r<1.35 and abs(p["el"][1]-s["el"][0])<12: nt.append(f"jump cut? turn {abs(p['az'][1]-s['az'][0]):.0f} size x{r:.2f}")
        notes.append(f"{k+1:2d} bar {s['bar']:5s} {(b-a)/60:4.1f}s {s['who']:3s} {s['mode']:5s} "+", ".join(nt))
    return out,notes

STOP={"32.1":5.6,"36.1":2.8}
STRENGTH=((1,.7),(9,.85),(25,.7),(29,.95),(33,1.3),(49,.95),(57,1.6))
def fx_at(i,cam):
    k=[n for n,s in enumerate(shots) if s["a"]<=i][-1]; s=shots[k]; c=cam[i]
    st=[v for b,v in STRENGTH if i>=(0 if b==1 else fr(f"{b}.1"))][-1]
    f=float(np.linalg.norm(c[:3]-c[3:6])); mm=12/math.tan(math.radians(c[6]/2))
    stop=STOP.get(s["bar"],2.8 if mm>86 else 1.8)
    return (st,0.,f,1) if s["mode"] in("full","wide") else (st,mm/1000/stop,max(f-.06,.4),48)
