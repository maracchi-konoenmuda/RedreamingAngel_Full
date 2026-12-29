# tiles.py: puts up to three cameras into one picture, side by side in slanted panels.
# In:     the shots with their panels, from shots.py; the picture of each camera
# Out:    one picture, with filled bars between the panels
# Test:   none; board.py shows it
import numpy as np
from shots import *
# where the bars cross the upper and the lower edge of the picture, as shares of its width: the bar between two panels, and the two between three
SLANT=((.64,.36),(.50,.235),(.855,.505))                              # the owner's sketch: quick, for faces that come one after the other
SHAPE={"19.1":((.42,.58),)*3,                                         # leans the other way
 "39.3":((.42,.58),(.25,.41),(.59,.75)),
 "47.1":((.5,.5),(.265,.375),(.735,.625)),                            # a curtain that opens around the one in the middle
 "59.1":((.54,.46),(.385,.305),(.695,.615))}                          # all but upright, so that whole bodies have room
PAST_LEFT=(-.06,-.34); PAST_RIGHT=(1.34,1.06)
WIDE=(.040,.027)                                                      # how wide a bar is up there and down there
LEAN=.36                                                              # how far down the picture a face stands
def bars_for(slots,shape):
    TWO,ONE_OF_THREE,TWO_OF_THREE=shape
    if len(slots)==3: return ONE_OF_THREE,TWO_OF_THREE
    if slots=={"left","right"}: return TWO,TWO
    if slots=={"left","middle"}: return TWO,PAST_RIGHT
    if slots=={"middle","right"}: return PAST_LEFT,TWO
    return dict(left=(PAST_RIGHT,PAST_RIGHT),middle=(PAST_LEFT,PAST_RIGHT),right=(PAST_LEFT,PAST_LEFT))[next(iter(slots))]
def plan(s):
    """where the two bars are in each picture of a shot, and how far it has given way to its panels"""
    n=s["b"]-s["a"]; goal=np.zeros((n,5)); slots={s["slot"]}; goal[:,:4]=np.ravel(bars_for(slots,SHAPE.get(s["bar"],SLANT)))
    for at in sorted({x["a"] for x in s["tiles"]}):
        slots|={x["slot"] for x in s["tiles"] if x["a"]==at}; goal[at-s["a"]:,:4]=np.ravel(bars_for(slots,SHAPE.get(s["bar"],SLANT))); goal[at-s["a"]:,4]=1
    return np.stack([spring(goal[:,k],.78,19.) for k in range(5)],1)
def stands(s,cams,who):
    """how far across her camera's picture she stands, on average"""
    e,a,f=cams[:,:3],cams[:,3:6],np.tan(np.radians(cams[:,6]/2)); fw=a-e; fw/=np.linalg.norm(fw,axis=1)[:,None]; rt=np.cross([0,1.,0],fw); rt/=np.linalg.norm(rt,axis=1)[:,None]
    q=who-e; return float(np.median(.5+(q*rt).sum(1)/(q*fw).sum(1)/f/(16/9)/2))
def prepare(J,cam):
    for s in shots:
        if not s["tiles"]: continue
        s["bars"]=plan(s); first=min(x["a"] for x in s["tiles"])
        for x,a,c in [(s,first,cam[first:s["b"]])]+[(x,x["a"],x["cams"]) for x in s["tiles"]]:
            j=J[NAMES[FULL[x["who"][0]]]][a:x["b"]]; tall=x["start"][2]>1.5; x["stands"]=stands(x,c,(j[:,:3]+j[:,3:6])/2 if tall else j[:,3:6]); x["lean"]=.5 if tall else LEAN
def split(i):
    """the panels of picture i besides its shot, or none"""
    s=[s for s in shots if s["a"]<=i][-1]; return s,[x for x in s["tiles"] if x["a"]<=i]
def alone(i,x=None):
    """who is on the stage for a panel, as the viewer's word only wants it: whom it is about; all for a shot without panels"""
    s,more=split(i)
    if x is None:
        if not s["tiles"] or (s["join"] and s["bars"][i-s["a"],4]<.95): return "only"    # in a take the others leave only once the panel hides them
        x=s
    return "only %d"%(FULL[x["who"][0]]+1)
def compose(i,pictures):
    """pictures: height x width x 3, the upper edge first; that of the shot, then those of its panels"""
    s,more=split(i); H,W=pictures[0].shape[:2]; b=s["bars"][i-s["a"]]; y=(np.arange(H)+.5)/H; x=np.arange(W)+.5
    line=[(b[0]+(b[1]-b[0])*y)*W,(b[2]+(b[3]-b[2])*y)*W]; half=(WIDE[0]+(WIDE[1]-WIDE[0])*y)*W/2
    edge=dict(left=(np.zeros(H),line[0]),middle=(line[0],line[1]),right=(line[1],np.full(H,float(W))))
    out=np.zeros((H,W,3),np.float32)
    for v,p in zip([s]+more,pictures):
        l,r=(np.clip(q,0,W) for q in edge[v["slot"]]); at=int(v["lean"]*H); given=b[4] if v is s else 1.
        move=(l[at]+r[at])/2-W/2-given*(v["stands"]-.5)*W; seen=r-l>1
        if not seen.any(): continue
        move=min(max(move,r[seen].max()-W),l[seen].min()) if r[seen].max()-W<=l[seen].min() else 0
        whole=int(np.floor(move)); part=float(move-whole); p=p.astype(np.float32); idx=np.clip(np.arange(W)-whole,0,W-1); q=p[:,idx]
        if part>.02: q=q*(1-part)+p[:,np.clip(idx-1,0,W-1)]*part
        a=np.clip(x[None]-l[:,None]+.5,0,1)*np.clip(r[:,None]-x[None]+.5,0,1); out+=q*a[:,:,None]
    tint=np.array(stage_at(i)); tint=tint/tint.max()
    for m in line:
        d=x[None]-m[:,None]; a=np.clip(half[:,None]-np.abs(d)+.5,0,1)[:,:,None]; stripe=(.5+.5*np.sin((d*.9+(np.arange(H)[:,None]+i*H/540)*1.0)*2*np.pi/(H/9)))[:,:,None]; stripe=np.clip((stripe-.5)*8+.5,0,1)
        rim=np.clip(np.abs(d)-(half[:,None]-H/270)+.5,0,1)[:,:,None]; color=255*(1-(.10+.16*stripe)*(1-tint)*1.6); color=color*(1-rim)+255*rim; out=out*(1-a)+color*a
    return np.clip(out,0,255).astype(np.uint8)
