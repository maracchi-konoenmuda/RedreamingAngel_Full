# shots.py: the shots of the film, and the camera of each picture.
# In:     where the dancers are, from build/film/joints.npz
# Out:    eye, target, height of the view and roll for each picture, and notes on what is wrong with a shot
# Test:   none; board.py shows it, check.py looks at the film
import numpy as np, math
N=5915; NAMES=("Eldreda","Lindverne","Dracaene")
# bar.beat | who | mode | visible height m, start>end | angle, start>end (+ = from the audience's left) | camera pitch, start>end | lens deg | move | what
# mode: full = everyone named whole in the picture; med/close = follows her head
T="""
1.1  ELD wide  4.0>2.9  0>0     16>4   34 ease  Crane down and push in on the three, still
3.1  E   close .72>.60  58>44   2>0    18 lin   Eldreda, eyes shut, hands clasped, slow arc
3.4  ELD full  2.7>2.5  -6>4    3>3    34 lin   The turn, all three
5.1  EL  full  2.5>2.3  14>6    -3>-3  32 lin   The bow, reaching for each other
6.1  L   med   1.15>.95 38>30   1>0    24 lin   Lindverne looks across to Eldreda
7.1  E   med   1.15>.95 -38>-30 -1>-3  24 lin   Reverse: Eldreda looks across to Lindverne
8.1  D   med   1.2>.85  0>0     0>0    24 lin   Dracaene between them, push in
9.1  ELD full  2.7>2.9  10>-6   -5>-3  38 ease  She comes forward, framed by the raised arms
11.1 D   med   1.55>1.3 24>-8   -3>-1  28 lin   Dracaene, half orbit
13.1 E   med   1.5>1.3  22>10   -3>-2  28 lin   Eldreda opens to the audience
14.1 L   med   1.4>1.2  -26>-14 -1>0   28 lin   Lindverne opens in turn
15.1 D   close .85>.65  6>-4    1>0    20 lin   The heart
16.1 ELD full  2.7>2.6  -16>4   8>4    34 lin   They change places
18.1 E   med   1.2>.95  -24>-8  -2>0   24 lin   Eldreda in the middle
19.1 ELD full  2.5>2.4  34>16   -4>-3  34 lin   Diagonal truck along the line
20.1 L   med   1.0>.8   -22>-10 0>0    22 lin   Lindverne, claws
21.1 D   med   1.25>1.0 24>14   0>0    22 track Finger gun
22.1 ELD full  2.7>2.7  26>16   24>20  34 lin   From high up: gathering
23.1 ELD full  2.35>2.8 0>0     -5>10  36 ease  Hand in hand, crane up over the bow
25.1 ELD full  2.7>2.4  -34>-6  5>2    34 lin   Long orbit into the pre-chorus
27.1 L   med   1.4>.85  12>2    0>0    24 lin   Lindverne in front, push in
29.1 D   med   1.15>.95 28>18   0>0    24 lin   Build: Dracaene
30.1 E   med   1.15>.95 24>14   0>0    24 lin   Build: Eldreda
31.1 ELD full  2.9>2.8  0>10    14>8   36 lin   All three cross
32.1 D   close .85>.55  -4>0    0>0    20 track The music holds its breath: Dracaene's face
33.1 ELD full  2.5>2.5  -20>14  -5>-4  36 lin   Chorus: low truck across
35.1 E   med   1.5>1.3  16>6    -3>-2  28 track Eldreda leans
36.1 ELD full  2.5>2.9  0>0     -4>9   36 ease  Walk and hands up, crane up
38.1 L   med   1.25>1.05 -24>-12 -2>-1 26 lin   Lindverne
39.1 D   med   1.1>.75  -12>4   0>0    22 lin   Dracaene, push in
41.1 ELD full  2.4>2.4  26>-8   -5>-4  34 lin   Low truck back the other way
43.1 L   med   1.3>1.1  14>6    -2>-1  28 track Lindverne leans
44.1 ELD full  2.3>2.8  8>0     -6>-2  38 lin   Low pull-back, hands up
46.1 E   close .80>.62  20>8    0>0    20 track Eldreda close
47.1 L   close .72>.56  -22>-10 0>0    20 lin   Lindverne close
48.1 D   close .72>.55  0>0     0>0    20 lin   Dracaene close
49.1 ELD full  2.7>2.6  14>-4   4>3    34 lin   Post-chorus: change of places
50.3 E   med   1.4>1.0  -14>-2  -4>-2  28 lin   Eldreda steps in front
52.1 L   med   1.4>1.05 16>4    -3>-2  28 lin   Lindverne steps in front
53.1 ELD full  2.7>2.6  -14>12  6>3    34 lin   Orbit through the change
54.3 D   med   1.3>1.0  -16>-4  -1>0   26 lin   Dracaene steps in front
55.3 ELD full  2.6>2.4  -8>0    3>-3   36 lin   All three find their marks
56.1 E   close .75>.62  14>8    0>0    20 lin   Quick: Eldreda
56.3 L   close .70>.58  -14>-8  0>0    20 lin   Quick: Lindverne
57.1 ELD full  2.5>2.7  -8>10   -7>-7  42 lin   Drop: low hero wide
59.1 L   med   1.4>1.2  -20>-8  -4>-3  28 track Lindverne, arm up
60.1 E   med   1.4>1.2  26>12   -4>-3  28 track Eldreda, arm up
61.1 D   close .85>.65  10>-2   0>0    22 track Dracaene close
62.1 ELD full  2.4>2.9  -16>4   -5>6   36 lin   Arms wide, crane out
63.1 E   med   1.4>1.3  2>12    -3>-3  28 track The turn, with Eldreda
64.1 ELD wide  2.7>3.2  0>0     -3>10  34 ease  Last pose, crane up and away
"""
def fr(b): 
    a,c=b.split("."); return max(0,round((0.1095+(int(a)-1)*240/156+(int(c)-1)*60/156)*60)) if b!="1.1" else 0
shots=[]
for l in T.strip().splitlines():
    w=l.split(None,8); r=lambda s:[float(v) for v in s.split(">")]
    shots.append(dict(bar=w[0],a=fr(w[0]),who=w[1],mode=w[2],H=r(w[3]),az=r(w[4]),el=r(w[5]),fov=float(w[6]),move=w[7],what=w[8]))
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
        lerp=lambda p:p[0]+(p[1]-p[0])*t
        H,az,el=lerp(s["H"]),np.radians(lerp(s["az"])),np.radians(lerp(s["el"])); th=math.tan(math.radians(s["fov"]/2))
        ids=[FULL[c] for c in s["who"]]; seg=[j[a:b] for j in J]
        full=s["mode"] in("full","wide"); sig=36 if full else 9 if s["move"]=="track" else 20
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
            d=h/2/th; eye=c2+np.stack([np.sin(az)*np.cos(el),np.sin(el),np.cos(az)*np.cos(el)],1)*d[:,None]; eye[:,1]=np.maximum(eye[:,1],.22)
            fw=c2-eye; fw/=np.linalg.norm(fw,axis=1)[:,None]; rt=np.cross(np.array([0,1.,0]),fw); rt/=np.linalg.norm(rt,axis=1)[:,None]; up=np.cross(fw,rt)
            U=V=0; 
            for p in pts:
                q=p-eye; z=(q*fw).sum(1); u=(q*rt).sum(1)/z/th/(16/9); v=(q*up).sum(1)/z/th; U=max(U,np.abs(u).max()); V=max(V,np.abs(v).max())
            if (U<.92 and V<.92) or scale>2.2: break
            scale*=1.02
        out[a:b]=np.c_[eye,c2,np.full(n,s["fov"]),np.zeros(n)]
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
