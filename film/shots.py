# shots.py: the shots of the film, and the camera of each picture.
# In:     score.txt; where the dancers are, from build/film/joints.npz
# Out:    eye, target, height of the view and roll for each picture, and notes on what is wrong with a shot
# Test:   none; board.py shows it, check.py looks at the film
import numpy as np, math
N=5915; NAMES=("Eldreda","Lindverne","Dracaene")
FOCUS=np.zeros(N)
STAGE=((1,(.42,.36,.62)),(9,(.66,.52,.76)),(25,(.42,.36,.62)),(33,(.88,.66,.77)),(49,(.66,.52,.76)),(57,(.88,.66,.77)))
def stage_at(i): 
    return [c for b,c in STAGE if i>=(0 if b==1 else fr(f"{b}.1"))][-1]
def fr(b): 
    a,c=b.split("."); return max(0,round((0.1095+(int(a)-1)*240/156+(int(c)-1)*60/156)*60)-2) if b!="1.1" else 0
shots=[]; import os
KEYS=5
for l in open(os.path.dirname(os.path.abspath(__file__))+"/score.txt",encoding="utf8"):
    if l[0]=="#" or not l.strip(): continue
    more=l[0]==">"; w=l.strip().lstrip(">").split("|"); slot=w.pop(4) if more else None
    bar,cam,who,mode,st,mv,what=w; p=[float(v) for v in st.split(",")]; p+=[0]*(KEYS-len(p)); K=[]; now=p
    for m in mv.split(";"):
        w,q=m.split(":"); q=[float(v) for v in q.split(",")]; now=q+now[len(q):]
        a,b=(float(w[1:])-.5,float(w[1:])+.5) if w[0]=="@" else map(float,w.split("-")); K.append((a,b,now))
    (shots[-1]["tiles"] if more else shots).append(dict(slot=slot,tiles=[],bar=bar,cam=cam[0],join="+" in cam,back="=" in cam,home="H" in cam,a=fr(bar),who=who,mode=mode,start=p,keys=K,move="pop" if bar in("33.1","57.1") else "dance",what=what,mm=[p[3],now[3]],az=[p[0],now[0]],el=[p[1],now[1]],H=[p[2],now[2]]))
for s,n in zip(shots,shots[1:]+[None]): s["b"]=n["a"] if n else N; s["take"]=s["join"] or bool(n and n["join"])
for s in shots:
    for p in s["tiles"]: p["b"]=s["b"]; p["take"]=False; assert s["a"]<=p["a"]<s["b"],p["bar"]
    if s["tiles"]: s["slot"]=next(x for x in(("left","right") if len(s["tiles"])==1 else ("left","middle","right")) if x not in[p["slot"] for p in s["tiles"]])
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
CAMERAS=dict(A=("crane, front middle",24,50,3.0),B=("steadicam, at home in the middle",24,70,2.5),C=("long lens, audience's left",70,200,2.0),D=("long lens, audience's right",70,200,2.0),E=("handheld, at the stage",28,135,2.0),F=("long lens, middle",70,200,2.0),G=("gimbal, goes with them",28,100,2.5))
APER=np.zeros(N); LOG=[]; SPEED=np.ones((3,N)); HANDS=[]
WAIT,EAGER=.09,1.9                                                      # in a long take: how much the camera still goes while they hold, and how much more while they move
PUSH=dict(full=.05,wide=.04,med=.085,close=.07); NUDGE=.03              # its answer to a strike: so much nearer, and so much of the picture's height the way the hand goes
def listen(J):
    """how fast each dancer moves in every picture, and when which hand of hers strikes which way"""
    HANDS.clear()
    for i,j in enumerate(J):
        SPEED[i]=smooth(sum(np.linalg.norm(np.gradient(j[:,k:k+3],axis=0),axis=1) for k in(0,3,6,9))[:,None]*60,5)[:N,0]
        V=[np.gradient(smooth(j[:,k:k+3]-j[:,0:3],2),axis=0)*60 for k in(6,9)]; v=[np.linalg.norm(x,axis=1) for x in V]; h=v[0]+v[1]
        HANDS.append([(f,min(h[f]/5,1),V[0][f]+V[1][f]) for f in range(9,N-10) if h[f]==h[f-9:f+10].max() and h[f]>1.2])
def danced(u,start,length,ids):
    """an S-curve that goes on while they move and waits while they hold"""
    g=np.linspace(0,1,241); e=np.mean([SPEED[i] for i in ids],0)[np.clip(np.round(start+g*length).astype(int),0,N-1)]
    d=np.cumsum(g*g*(1-g)**2*(WAIT+e/e.mean())**EAGER); return np.interp(np.clip(u,0,1),g,d/d[-1])
def answers(E,A,m):
    """a small push on every strike in a long take: in with the hand, and slowly back"""
    first=0
    for k,s in enumerate(shots):
        if not s["join"]: first=s["a"]
        if not s["take"]: continue
        last=next((q["a"] for q in shots[k+1:] if not q["join"]),N); f=np.arange(first,last); near=np.zeros(len(f)); way=np.zeros((len(f),3))
        for o in [FULL[c] for c in s["who"]]:
            for at,force,v in HANDS[o]:
                if not s["a"]<=at<s["b"]: continue
                w=force*jerk((f-at+9)/18)*(1-jerk((f-at-9)/30)); near=np.maximum(near,w*PUSH[s["mode"]]); way+=(w*NUDGE/len(s["who"]))[:,None]*v/max(np.linalg.norm(v),1.)
        s["near"],s["way"],s["span"]=near,way,f
    for s in shots:
        if not s["take"]: continue
        f=s["span"]; to=A[f]-E[f]; d=np.linalg.norm(to,axis=1)[:,None]; fw=to/d; way=s["way"]-(s["way"]*fw).sum(1)[:,None]*fw; h=2*d*(12/m[f])[:,None]
        E[f]+=to*s["near"][:,None]+way*h*.5; A[f]+=way*h; FOCUS[f]-=d[:,0]*s["near"]; E[f,1]=np.maximum(E[f,1],.22)
def over(p,s): return int(min(46,.47*(p["b"]-p["a"]),.47*(s["b"]-s["a"])))    # so many pictures before and after the bar one shot of a take turns into the next
def rig(s,J,lo,hi,seat=None):
    """one camera on frames lo to hi, which may reach beyond its shot; seat: where its operator stands as the shot begins"""
    a,b=s["a"],s["b"]; n=hi-lo; at=np.clip(np.arange(lo,hi),0,N-1); full=s["mode"] in("full","wide"); ids=[FULL[c] for c in s["who"]]
    P0=np.array(s["start"],float); keys=[(x,y,np.array(q,float)) for x,y,q in s["keys"]]; sig=36 if full else 7 if s["bar"] in("21.1","44.4","61.1") else 12 if s["bar"]=="32.1" else 20
    pad=3*sig; aa=np.clip(np.arange(lo-pad,hi+pad),0,N-1); sm=lambda v:smooth(v,sig)[pad:-pad]
    if full:
        c=np.mean([(J[i][aa,0:3]+J[i][aa,3:6])/2 for i in ids],0); x=[J[i][aa,0] for i in ids]; c[:,0]=(np.max(x,0)+np.min(x,0))/2; c=sm(c)
        bob=np.mean([J[i][aa,1:2] for i in ids],0); c[:,1]=.88+.5*(smooth(bob,5)[pad:-pad,0]-bob.mean())
    else: i=ids[0]; hd=sm(J[i][aa,3:6]); fc=sm(J[i][aa,18:21])
    def place(P0,keys,scale):
        f=np.arange(lo,hi)-a; pre=60; f=np.arange(lo-a-pre,hi-a)+3; g=np.tile(P0,(len(f),1)); g[:,3]=np.log(g[:,3]); last=P0.copy(); last[3]=math.log(last[3])
        for x0,x1,q in keys:
            q=q.copy(); q[3]=math.log(q[3]); u=(f-2-(x0-1)*BEAT)/((x1-x0)*BEAT); g+=(q-last)*(danced(u,a+(x0-1)*BEAT,(x1-x0)*BEAT,ids) if s["take"] else jerk(u))[:,None]; last=q
        g=np.stack([spring(g[:,k],.66,24.) for k in range(KEYS)],1)[pre:]; az,el,h,mm=np.radians(g[:,0]),np.radians(g[:,1]),g[:,2]*scale,np.exp(g[:,3]); th=12/mm
        if full: c2=c.copy()
        else:
            right=np.stack([-np.cos(az),0*az,np.sin(az)],1); c2=hd+right*(.13*h*np.clip((fc*right).sum(1),-1,1))[:,None]; c2[:,1]=hd[:,1]+.27-h*.43
            if s["mode"]=="rise": q=jerk((np.arange(lo,hi)-a-2-1.55*BEAT)/(.9*BEAT)); c2[:,1]=.22*(1-q)+c2[:,1]*q
        d=h/2/th; eye=c2+np.stack([np.sin(az)*np.cos(el),np.sin(el),np.cos(az)*np.cos(el)],1)*d[:,None]; eye[:,1]=np.maximum(eye[:,1],.22); return eye,c2,mm,g[:,4]
    inside=slice(max(a-lo,0),b-lo); scale=.72 if s["mode"]=="full" else 1.
    if s["mode"]=="rise": pts=[]
    elif full: pts=[p for i in ids for j in [J[i][at]] for p in (j[:,3:6]+[0,TOP[i],0],j[:,6:9]+[0,.1,0],j[:,9:12]+[0,.1,0],j[:,12:15]-[0,.17,0],j[:,15:18]-[0,.17,0],j[:,3:6]+[.22,0,0],j[:,3:6]-[.22,0,0])]
    else: h0=J[ids[0]][at,3:6]; pts=[h0+[0,.24,0],h0-[0,.1,0]]
    mn,mx=CAMERAS[s["cam"]][1:3]
    while True:
        p0,ks=P0.copy(),[(x,y,q.copy()) for x,y,q in keys]
        if seat is not None:                                  # he films from where he stands: angle and pitch follow from it, the framing he sets by zooming
            for _ in range(6):
                e,c2,mm,_r=place(p0,ks,scale); v=seat-c2[a-lo]; d=np.linalg.norm(v); p0[0]=np.degrees(np.arctan2(v[0],v[2])); p0[1]=np.degrees(np.arcsin(v[1]/d)); m=np.clip(24*d/(p0[2]*scale),mn,mx); r=m/p0[3]; p0[3]=m
                u=min(1,P0[3]/m); ks=[(x,y,np.r_[p0[:2]+(q0[:2]-P0[:2])*u,q0[2],np.clip(m*(P0[2]/q0[2] if s['mode'] in('close','med') else q0[3]/P0[3]),mn,mx),q0[4]]) for x,y,q0 in keys]
        eye,c2,mm,ro=place(p0,ks,scale); th=12/mm; fw=c2-eye; fw/=np.linalg.norm(fw,axis=1)[:,None]; rt=np.cross(np.array([0,1.,0]),fw); rt/=np.linalg.norm(rt,axis=1)[:,None]; up=np.cross(fw,rt); m=0
        for p in pts:
            q=p-eye; z=(q*fw).sum(1); m=max(m,np.abs((q*rt).sum(1)/z/th/(16/9))[inside].max(),np.abs((q*up).sum(1)/z/th)[inside].max())
        if m<.94 or scale>2.2: break
        scale*=1.02
    foc=np.linalg.norm(c2-eye,axis=1) if full else smooth(((J[ids[0]][at,3:6]-eye)*fw).sum(1)[:,None],4)[:,0]
    ap=np.zeros(n) if full else mm/1000/np.where(mm>86,2.8,STOP.get(s["bar"],1.8))
    s["scale"]=scale; return dict(eye=eye,at=c2,mm=mm,roll=ro,foc=foc,ap=ap)
def faults(s,J,a,b,eye,c2,mm):
    """what is wrong with a shot: a look up a skirt, a hidden face, too near, too fast, too wide"""
    n=b-a; th=12/mm; seg=[j[a:b] for j in J]; full=s["mode"] in("full","wide"); fw=c2-eye; fw/=np.linalg.norm(fw,axis=1)[:,None]; rt=np.cross(np.array([0,1.,0]),fw); rt/=np.linalg.norm(rt,axis=1)[:,None]; up=np.cross(fw,rt)
    nt=[]; blocked=0; under=0
    for o in range(3):
        q=seg[o][:,0:3]-[0,.12,0]-eye; z=(q*fw).sum(1); vis=(np.abs((q*rt).sum(1)/z/th/(16/9))<1.1)&(np.abs((q*up).sum(1)/z/th)<1.1)&(z>0); g=np.degrees(np.arctan2(q[:,1],np.hypot(q[:,0],q[:,2]))); under=max(under,g[vis].max() if vis.any() else 0)
        if len(s["who"])>1 or o==FULL[s["who"]]: continue
        tgt=seg[FULL[s["who"]]][:,3:6]+[0,.05,0]; w=tgt-eye; LL=(w*w).sum(1); hit=np.zeros(n,bool)
        for x in(0,.25,.5,.75,1,1.15):
            p=seg[o][:,0:3]*(1-x)+seg[o][:,3:6]*x; u=((p-eye)*w).sum(1)/LL; hit|=(u>0)&(u<.95)&(np.linalg.norm(eye+w*u[:,None]-p,axis=1)<.24)
        blocked=max(blocked,hit.mean())
    s["under"]=under; near=min(np.linalg.norm(seg[o][:,3:6]-eye,axis=1).min() for o in range(3)); spd=np.linalg.norm(np.diff(eye,axis=0),axis=1).max()*60
    if under>10: nt.append(f"UNDER {under:.0f}")
    if s["scale"]>1.3: nt.append(f"widened x{s['scale']:.2f}")
    if blocked>.05: nt.append(f"BLOCKED {blocked:.0%}")
    if near<.7: nt.append(f"near {near:.2f} m")
    if spd>7: nt.append(f"fast {spd:.1f} m/s")
    return nt
def build(J):
    """the camera of the whole film: every camera remembers where it was left, and walks on while another one films"""
    J=[J[n] for n in NAMES]; listen(J); out=np.zeros((N,8)); notes=[]; left={}; LOG.clear(); R=[]
    for k,s in enumerate(shots):
        a,b=s["a"],s["b"]; p=shots[k-1] if k else None; q=shots[k+1] if k+1<len(shots) else None
        lo=a-over(p,s) if s["join"] else a; hi=b+over(s,q) if q and q["join"] else b; seat=None; why="starts here"
        if s["join"]: assert p["cam"]==s["cam"]; why="goes on without a cut"
        else:
            assert not p or p["cam"]!=s["cam"],s["bar"]
            if s["cam"] in left:
                f0,was=left[s["cam"]]; free=(a-f0)/60; r=rig(s,J,lo,hi); want=r["eye"][0]; far=np.linalg.norm(want-was); can=CAMERAS[s["cam"]][3]*max(free-.3,0)
                if s["home"]: seat=home; far=np.linalg.norm(home-was); assert far<=can,(s["bar"],far,can); why=f"walked {far:.1f} m home in {free:.1f} s off the air"
                elif s["back"]: seat=was; why=f"back after {free:.1f} s, stands where it was left"
                elif far>can: seat=was+(want-was)*can/far; why=f"had {free:.1f} s, came {can:.1f} of {far:.1f} m"
                else: why=f"moved {far:.1f} m in {free:.1f} s off the air"
        r=rig(s,J,lo,hi,seat); s["lo"]=lo; R.append(r); LOG.append((s["bar"],s["cam"],why)); s["r"]=r
        left[s["cam"]]=(b,r["eye"][b-1-lo].copy())
        if s["bar"]=="33.1": home=r["eye"][0].copy()
        for key in("eye","at","mm","roll","foc","ap"):
            v=r[key][a-lo:b-lo]; s[key]=v
        for x in s["tiles"]:                                  # the cameras of its other panels, whose operators walk by the same rules
            assert x["cam"]!=s["cam"],x["bar"]; seat=None; f0,was=left.get(x["cam"],(None,None)); free=99 if f0 is None else (x["a"]-f0)/60
            r=rig(x,J,x["a"],x["b"]); far=0 if f0 is None else np.linalg.norm(r["eye"][0]-was); can=CAMERAS[x["cam"]][3]*max(free-.3,0)
            if far>can: seat=was+(r["eye"][0]-was)*can/far; r=rig(x,J,x["a"],x["b"],seat)
            x.update(r); left[x["cam"]]=(x["b"],r["eye"][-1].copy()); x["why"]=f"{far:.1f} m to go in {free:.1f} s" if f0 is not None else "starts here"
    # two shots of one take: the camera passes over from the one into the other
    E,A=np.zeros((N,3)),np.zeros((N,3)); m,ro=np.zeros(N),np.zeros(N)
    for s in shots:
        i=slice(s["a"],s["b"]); E[i],A[i],m[i],ro[i],FOCUS[i],APER[i]=(s[x] for x in("eye","at","mm","roll","foc","ap"))
    for k,s in enumerate(shots):
        if not s["join"]: continue
        p=shots[k-1]; EXT=over(p,s); i=np.arange(s["a"]-EXT,s["a"]+EXT); w=danced((np.arange(2*EXT)+.5)/(2*EXT),s["a"]-EXT,2*EXT,sorted({FULL[c] for c in p["who"]+s["who"]})); x,y=p["r"],s["r"]; u,v=i-p["lo"],i-s["lo"]; W=w[:,None]
        E[i]=x["eye"][u]*(1-W)+y["eye"][v]*W; A[i]=x["at"][u]*(1-W)+y["at"][v]*W; m[i]=np.exp(np.log(x["mm"][u])*(1-w)+np.log(y["mm"][v])*w); ro[i]=x["roll"][u]*(1-w)+y["roll"][v]*w
        FOCUS[i]=x["foc"][u]*(1-w)+y["foc"][v]*w; APER[i]=x["ap"][u]*(1-w)+y["ap"][v]*w
        if s is not shots[-1] or True: left[s["cam"]]=(s["b"],E[s["b"]-1].copy())
    answers(E,A,m)
    for k,s in enumerate(shots):
        a,b=s["a"],s["b"]; n=b-a; eye,c2,mm=E[a:b],A[a:b],m[a:b]; th=12/mm; fv=np.degrees(2*np.arctan(th)); seg=[j[a:b] for j in J]; full=s["mode"] in("full","wide")
        fw=c2-eye; fw/=np.linalg.norm(fw,axis=1)[:,None]; rt=np.cross(np.array([0,1.,0]),fw); rt/=np.linalg.norm(rt,axis=1)[:,None]; up=np.cross(fw,rt)
        if s["move"]=="pop":
            h=2*np.linalg.norm(c2-eye,axis=1)*th; fv=fv*(1+.40*(1-spring(np.r_[0,np.ones(n-1)],.62,15.)))
            t=np.arange(n)/2; rng=np.random.default_rng(k); ks=rng.uniform(-1,1,(n//2+2,2)); q=np.stack([np.interp(t,np.arange(len(ks)),ks[:,x]) for x in(0,1)],1)*(.011*h*np.exp(-np.arange(n)/7))[:,None]; c2=c2+rt*q[:,:1]+up*q[:,1:]
        out[a:b]=np.c_[eye,c2,fv,ro[a:b]]; notes.append(f"{k+1:2d} bar {s['bar']:5s} {n/60:4.1f}s cam {s['cam']} {mm.min():3.0f}-{mm.max():3.0f} mm  {LOG[k][2]}; "+", ".join(faults(s,J,a,b,eye,c2,mm)))
        for x in s["tiles"]:
            x["cams"]=np.c_[x["eye"],x["at"],np.degrees(2*np.arctan(12/x["mm"])),x["roll"]]; notes.append(f"   + {x['bar']:5s} {(x['b']-x['a'])/60:4.1f}s cam {x['cam']} {x['mm'].min():3.0f}-{x['mm'].max():3.0f} mm  {x['slot']}, {x['why']}; "+", ".join(faults(x,J,x["a"],x["b"],x["eye"],x["at"],x["mm"])))
    return out,notes

STOP={"32.1":5.6,"36.1":2.8}
STRENGTH=((1,.7),(9,.85),(25,.7),(29,.95),(33,1.3),(49,.95),(57,1.6))
def fx_at(i,cam,tile=None):
    k=[n for n,s in enumerate(shots) if s["a"]<=i][-1]; s=tile or shots[k]
    st=[v for b,v in STRENGTH if i>=(0 if b==1 else fr(f"{b}.1"))][-1]
    A,focus=(float(APER[i]),float(FOCUS[i])) if tile is None else (float(tile["ap"][i-tile["a"]]),float(tile["foc"][i-tile["a"]])); return (st,A,max(focus-(.06 if s["mode"] not in("full","wide") else 0),.4),48 if A>.001 else 1)
