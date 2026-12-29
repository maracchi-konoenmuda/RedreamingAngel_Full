# shots.py: the shots of the film, and the camera of each picture.
# In:     where the dancers are, from build/film/joints.npz
# Out:    eye, target, height of the view and roll for each picture, and notes on what is wrong with a shot
# Test:   none; board.py shows it, check.py looks at the film
import numpy as np, math
N=5915; NAMES=("Eldreda","Lindverne","Dracaene")
# bar.beat | who | mode | visible height m, start>end | angle, start>end (+ = from the audience's left) | camera pitch, start>end | lens mm (full frame, 24 mm high), start>end | move | what
# mode: full = everyone named whole in the picture; med/close = follows her head
T="""
1.1  ELD wide  3.9>2.8   25>0     40>2    28      ease   Crane down and push in on the three, still
3.1  E   close .70>.62   58>44    14>4    100     drift  Eldreda, eyes shut, hands clasped
3.4  ELD full  2.7>2.5   -20>12   -4>8    35      glide  The turn, all three
5.1  EL  full  2.5>2.3   16>2     -5>-3   50      drift  The bow, reaching for each other
6.1  L   med   1.15>.95  46>32    16>4    85      glide  Lindverne looks across to Eldreda
7.1  E   med   1.15>.95  -46>-32  -11>-5  85      glide  Reverse: Eldreda looks across to Lindverne
8.1  D   med   1.2>.85   8>0      30>4    50>85   ease   Dracaene between them, push in
9.1  ELD full  2.7>2.7   6>6      13>13   50      hold   She comes forward, the camera rests
11.1 D   med   1.55>1.2  52>-20   3>18    35      ease   Dracaene, half orbit
13.1 E   med   1.45>1.3  38>12    -8>3    50      snap   Eldreda opens to the audience
14.1 L   med   1.35>1.2  -38>-14  24>6    50      snap   Lindverne opens in turn
15.1 D   close .85>.62   12>0     24>8    135     glide  The heart
16.1 ELD full  2.7>2.6   -45>15   32>5    35      glide  They change places
18.1 E   med   1.1>.95   -32>-12  -10>-3  85      drift  Eldreda in the middle
19.1 L   close 1.25>.74  -32>-12  26>5    100     rush1  Lindverne, claws
20.1 ELD full  2.5>2.5   26>26    9>9     85      hold   Diagonal, the camera rests
21.1 D   close .80>.68   -16>-22  16>6    85      tight  Finger gun
22.1 ELD full  2.7>2.7   24>12    52>40   35      drift  From high up: gathering
23.1 ELD full  2.35>2.8  0>0      -4>34   35>28   ease   Hand in hand, crane up over the bow
25.1 ELD full  2.7>2.4   -38>4    28>-3   28      ease   Long orbit into the pre-chorus
27.1 L   med   1.4>.75   22>0     24>3    50>85   ease   Lindverne in front, long push in
29.1 D   med   1.1>.95   30>16    28>10   85      glide  Build: Dracaene
30.1 E   med   1.1>.95   26>10    -11>-3  85      glide  Build: Eldreda
31.1 ELD full  2.9>2.8   -10>30   56>46   35      drift  From high up: all three cross
32.1 D   close .80>.55   -8>0     14>0    135>50  ease   The music holds its breath: Dracaene's face
33.1 ELD full  2.5>2.5   0>0      -5>-5   28      pop    Chorus: punch, then the camera rests
35.1 E   med   1.45>1.3  32>8     20>2    50      glide  Eldreda leans
36.1 D   rise  .62>.70   10>0     24>12   35      rush2  From marching feet up to the face
37.1 ELD full  2.4>2.8   -28>0    -5>24   28      snap   Hands up, crane up
38.1 L   med   1.2>1.05  -32>-14  16>3    85      drift  Lindverne
39.1 D   med   1.1>.70   -42>6    26>2    50>100  ease   Dracaene, long push in
41.1 ELD full  2.4>2.4   22>-10   2>18    35      ease   Truck across
43.1 L   med   1.3>1.1   20>4     -6>5    50      glide  Lindverne leans
44.1 ELD full  2.3>2.8   16>0     -3>30   50>28   ease   Pull back, hands up
46.1 E   close 1.4>.68   32>8     20>-4   85      rush1  Eldreda close
47.1 L   close .72>.56   -26>-8   20>7    100     drift  Lindverne close
48.1 D   close .72>.55   6>0      22>12   135     drift  Dracaene close
49.1 ELD full  2.7>2.6   32>-10   4>22    40      glide  Post-chorus: change of places
50.3 E   med   1.4>1.0   -32>0    22>0    35>50   ease   Eldreda steps in front
52.1 L   med   1.4>1.05  38>4     24>3    35>50   glide  Lindverne steps in front
53.1 ELD full  2.7>2.6   -22>20   54>34   35      glide  From high up through the change
54.3 D   med   1.6>.95   -32>-2   32>5    35>50   rush1  Dracaene steps in front
55.3 ELD full  2.6>2.4   0>0      3>3     85      hold   All three find their marks
56.1 E   close .75>.66   14>14    -10>-10 100     hold   Quick: Eldreda
56.3 L   close .70>.62   -14>-14  17>17   100     hold   Quick: Lindverne
56.4 D   close .66>.60   0>0      26>26   135     hold   Quicker: Dracaene
57.1 ELD full  2.5>2.6   -4>-4    -6>-6   24      pop    Drop: punch, low hero wide
59.1 L   med   1.35>1.2  -34>-10  18>-3   35      snap   Lindverne, arm up
60.1 E   med   1.35>1.2  36>12    -7>6    35      snap   Eldreda, arm up
61.1 D   close .85>.68   10>0     3>17    85      jolt2  Dracaene close
62.1 ELD full  2.5>2.8   0>0      8>15    50      drift  Arms wide, the camera rests
63.1 ELD wide  2.75>3.2  -40>0    1>24    35>24   ease   The turn and the last pose, arc and crane away
"""
ROLL={"59.1":(-3,-3),"60.1":(3,3)}
FOCUS=np.zeros(N)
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
def jerk(x): x=np.clip(x,0,1); return x**3*(x*(6*x-15)+10)          # the S-curve: at rest at both ends
def spring(goal,z=.60,w=20.):                                         # follows goal, runs a little past it and settles
    x,v,out=goal[0],0.,[]
    for g in goal:
        for _ in range(16): v+=(w*w*(g-x)-2*z*w*v)/960; x+=v/960
        out.append(x)
    return np.array(out)
BEAT=60*60/156
def profile(m,n):
    """progress 0..1 for each picture, and where the camera is at rest at the start and at the end"""
    f=np.arange(n); k=2+BEAT*float(m[-1]) if m[-1].isdigit() else 0
    if m=="hold": return np.zeros(n),0,n
    if m=="pop": return np.zeros(n),0,n
    if m in("drift","tight"): return f/max(n-1,1),0,n
    if m=="glide": return jerk(f/(.76*n)),1,int(n*.76)
    if m=="ease": return jerk((f-.02*n)/(.88*n)),1,int(n*.90)
    if m=="snap": return .93*spring(jerk((f+3)/12))+.07*f/n,1,min(28,n-8)
    if m[:4]=="rush": return spring(jerk((f-k)/11)),int(k),int(min(k+28,n-8))
    if m[:4]=="jolt": return spring((f>=k)*1.,.62,48.),int(k),int(min(k+8,n-6))
def build(J):
    J=[J[n] for n in NAMES]; out=np.zeros((N,8)); notes=[]
    for k,s in enumerate(shots):
        a,b=s["a"],s["b"]; n=b-a; t,r0,r1=profile(s["move"],n)
        lerp=lambda p:p[0]+(p[1]-p[0])*t
        H,az,el=lerp(s["H"]),np.radians(lerp(s["az"])),np.radians(lerp(s["el"])); mm=s["mm"][0]*(s["mm"][-1]/s["mm"][0])**t; th=12/mm
        ids=[FULL[c] for c in s["who"]]; seg=[j[a:b] for j in J]
        full=s["mode"] in("full","wide"); sig=36 if full else 4 if s["move"]=="tight" else 12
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
        def key(p):                                                  # two keyframes and the curve between them
            if s["move"] in("hold","pop"): return np.repeat(p.mean(0)[None],n,0)
            if s["move"]=="drift": A,B=p[:n//3].mean(0),p[-(n//3):].mean(0)
            else: A,B=p[:max(r0,6)].mean(0),p[min(r1,n-6):].mean(0)
            return A+(B-A)*t[:,None]
        follow=s["move"]=="tight"
        while True:
            h=H*scale
            if full: c2=c.copy() if follow else key(c); c2[:,1]=.88
            else:
                hk,fk=(hd,f) if follow else (key(hd),key(f))
                right=np.stack([-np.cos(az),0*az,np.sin(az)],1); side=(fk*right).sum(1)
                lead=(.13 if s["mode"]!="ots" else -.10)*h*np.clip(side,-1,1)
                c2=hk+right*lead[:,None]; c2[:,1]=hk[:,1]+.27-h*.43
                if s["mode"]=="rise":
                    q=t; c2[:,1]=.22*(1-q)+c2[:,1]*q; pts=[]
            d=h/2/th; d=np.broadcast_to(d,(n,)); eye=c2+np.stack([np.sin(az)*np.cos(el),np.sin(el),np.cos(az)*np.cos(el)],1)*d[:,None]; eye[:,1]=np.maximum(eye[:,1],.22)
            fw=c2-eye; fw/=np.linalg.norm(fw,axis=1)[:,None]; rt=np.cross(np.array([0,1.,0]),fw); rt/=np.linalg.norm(rt,axis=1)[:,None]; up=np.cross(fw,rt)
            U=V=0; 
            for p in pts:
                q=p-eye; z=(q*fw).sum(1); u=(q*rt).sum(1)/z/th/(16/9); v=(q*up).sum(1)/z/th; U=max(U,np.abs(u).max()); V=max(V,np.abs(v).max())
            if U<.94 and V<.94: break
            if scale>(1.12 if s["mode"]!="full" else 1.25) and not follow: follow=True; scale=.72 if s["mode"]=="full" else 1.; continue
            if scale>2.2: break
            scale*=1.02
        fv=np.degrees(2*np.arctan(12/mm))
        if s["move"]=="pop":
            fv=fv*(1+.40*(1-spring(np.r_[0,np.ones(n-1)],.62,15.)))
            m=np.arange(n)/2; rng=np.random.default_rng(k); ks=rng.uniform(-1,1,(n//2+2,2)); q=np.stack([np.interp(m,np.arange(len(ks)),ks[:,x]) for x in(0,1)],1)
            q*=(.011*h*np.exp(-np.arange(n)/7))[:,None]; c2=c2+rt*q[:,:1]+up*q[:,1:]          # a key every two pictures, gone in a third of a second
        if full: FOCUS[a:b]=d
        else: FOCUS[a:b]=smooth((((hd if follow else seg[ids[0]][:,3:6])-eye)*fw).sum(1)[:,None],4)[:,0]
        s["follow"]=follow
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
        under=0                                                        # how steeply the lens looks up at any skirt that is in the picture
        for o in range(3):
            p=seg[o][:,0:3]-[0,.12,0]; q=p-eye; z=(q*fw).sum(1); vis=(np.abs((q*rt).sum(1)/z/th/(16/9))<1.1)&(np.abs((q*up).sum(1)/z/th)<1.1)&(z>0)
            g=np.degrees(np.arctan2(q[:,1],np.hypot(q[:,0],q[:,2]))); under=max(under,g[vis].max() if vis.any() else 0)
        s["under"]=under; s["eye"]=eye
        near=min(np.linalg.norm((seg[o][:,3:6]-eye),axis=1).min() for o in range(3))
        spd=np.linalg.norm(np.diff(eye,axis=0),axis=1).max()*60
        s.update(scale=scale,blocked=blocked)
        nt=[]
        if under>10: nt.append(f"UNDER {under:.0f}")
        if follow: nt.append("follows her")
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
    return (st,0.,f,1) if s["mode"] in("full","wide") else (st,mm/1000/stop,max(float(FOCUS[i])-.06,.4),48)
