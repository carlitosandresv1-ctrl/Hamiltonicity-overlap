# pm5 with the true semantics (gs2), only x-choices that have cycle-adjacent deleted vertices (the ones gs mis-evaluates);
# argv: part nparts [maxhosts]
from pmlib import *
import time
part,nparts=int(sys.argv[1]),int(sys.argv[2]); maxh=int(sys.argv[3]) if len(sys.argv)>3 else 10**9
tot=hits=0; done=0; t0=time.time()
for hi,sub in enumerate(HOSTS):
    if hi%nparts!=part: continue
    if done>=maxh: break
    n,cyc,E=build(sub); pos={v:i for i,v in enumerate(cyc)}; subs=list(range(16,21)); h=hdr(n,E); Q=[]; F=[]
    for xs in itertools.product((0,1),repeat=5):
        X=[(p if c==0 else q_)-1 for (p,q_),c in zip(PAIRS,xs)]
        if not any(abs(pos[u]-pos[v]) in (1,n-1) for u,v in itertools.combinations(X,2)): continue
        for ys in itertools.permutations(subs):
            for os_ in itertools.product((0,1),repeat=5):
                s=raw_sites(n,cyc,pos,PAIRS,xs,ys,os_); Q.append(q(true_sites(s)[0])); F.append(s)
    r=run(['./gs2'],h+"".join(Q)); assert len(r)==len(Q); tot+=len(Q); done+=1
    for s,o in zip(F,r):
        if 'S=1' in o: hits+=1; print("HIT",o,"sub",sub,"cycle(0-based ids)",cyc,"sites(x,a,b,y,y2 0-based)",s,flush=True)
    print("part",part,"host",hi,sub,"adjacent-x families tested",tot,"strong-good hits",hits,"elapsed %.0fs"%(time.time()-t0),flush=True)
