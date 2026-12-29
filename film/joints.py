# joints.py: writes the script of the hidden run that says where the dancers are in each picture.
# In:     nothing
# Out:    build/film/joints.txt, for the viewer; it writes into build/film/joints/
# Run:    python film/joints.py
import sys,os; HERE=os.path.dirname(os.path.abspath(__file__)); REPO=os.path.dirname(HERE); S=REPO+"/build/film"; sys.path.insert(0,HERE); os.makedirs(S,exist_ok=True)
L=["0 size 640 360","0 key F5","0 key H","0 key V","1 key F6"]+["%.9f joints"%(1+i/60) for i in range(5916)]
open(S+"/joints.txt","w").write("\n".join(L)+"\n")
