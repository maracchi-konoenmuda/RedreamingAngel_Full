# song.py: lists bar by bar how loud the song is and where it hits.
# In:     the song
# Out:    a table
# Run:    python film/song.py "<main folder>/data/1_source/song.wav"
import wave,sys,numpy as np
w=wave.open(sys.argv[1]); r=w.getframerate(); x=np.frombuffer(w.readframes(int(100*r)),np.int16).reshape(-1,2)/32768
m=x.mean(1); side=(x[:,0]-x[:,1])/2; hop=480; n=2048
F=np.fft.rfftfreq(n,1/r); win=np.hanning(n)
P=np.array([np.abs(np.fft.rfft(m[i:i+n]*win))**2 for i in range(0,len(m)-n,hop)])
b=lambda lo,hi:P[:,(F>=lo)&(F<hi)].sum(1)
low,mid,high=b(30,120),b(300,3400),b(6000,16000); tot=P.sum(1); T=np.arange(len(P))*hop/r+n/2/r
flux=np.maximum(np.diff(np.log(P[:,(F>30)&(F<16000)]+1e-3),axis=0),0).sum(1); flux=np.r_[0,flux]
db=lambda v:10*np.log10(v.mean()+1e-9)
print("bar start  all  low  mid  high  hit(on each beat, strongest flux near)")
for bar in range(1,65):
    t=0.1095+(bar-1)*240/156; s=(T>=t)&(T<t+240/156); f=[]
    for k in range(4):
        q=np.abs(T-(t+k*60/156))<.05; f.append(int(flux[q].max()/flux.max()*100))
    print(f"{bar:3d} {t:6.2f} {db(tot[s]):5.1f} {db(low[s]):5.1f} {db(mid[s]):5.1f} {db(high[s]):5.1f}  {f}")
