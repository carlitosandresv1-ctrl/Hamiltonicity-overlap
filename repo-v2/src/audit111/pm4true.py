# pm4-style level-wise (pruned, NOT rigorous) search with the TRUE semantics for cycle-adjacent deleted vertices
# (gs2: pole joined to the facing pole of the neighbouring piece).  All orders of the five BDP pairs if argv[1]=='all'.
from pmlib import *
from collections import Counter
orders=list(itertools.permutations(range(5))) if sys.argv[1]=='all' else [tuple(range(5))]
part,nparts=int(sys.argv[2]),int(sys.argv[3])
lvl=Counter(); pipe=Counter(); hits=[]
for hi,sub in enumerate(HOSTS):
    if hi%nparts!=part: continue
    n,cyc,E=build(sub); pos={v:i for i,v in enumerate(cyc)}; subs=list(range(16,21)); h=hdr(n,E)
    seen={}                        # family (frozenset of site tuples) -> "W=.. S=.."
    for mode in ('W','S'):
        for order in orders:
            fams=[()]
            for depth,pi in enumerate(order):
                p,q_=PAIRS[pi]; cand=[]
                for f in fams:
                    used={s[4] for s in f}
                    for x,y in ((p,q_),(q_,p)):
                        x-=1; y-=1; a=cyc[pos[x]-1]; b=cyc[(pos[x]+1)%n]
                        for y2 in subs:
                            if y2 in used: continue
                            for A,B in ((a,b),(b,a)): cand.append(tuple(sorted(f+((x,A,B,y,y2),))))
                cand=sorted(set(cand)); new=[c for c in cand if frozenset(c) not in seen]
                if new:
                    r=run(['./gs2'],h+"".join(q(true_sites([list(s) for s in c])[0]) for c in new))
                    assert len(r)==len(new)
                    for c,o in zip(new,r): seen[frozenset(c)]=o
                fams=[c for c in cand if (mode+'=1') in seen[frozenset(c)]]
                if order==tuple(range(5)): pipe[(mode,depth+1)]+=len(fams); pipe[(mode,depth+1,'adjacent-x')]+=sum(1 for c in fams if true_sites([list(s) for s in c])[1])
                if not fams: break
            # fams non-empty after 5 levels => hit
            if fams and len(fams[0])==5:
                for f in fams: hits.append((mode,sub,f)); print("HIT",mode,"sub",sub,"cycle(0-based)",cyc,"sites",f,flush=True)
    for f,o in seen.items():
        adjx=true_sites([list(s) for s in f])[1]
        for mode in ('W','S'):
            if (mode+'=1') in o: lvl[(mode,len(f),'adjacent-x' if adjx else 'non-adjacent')]+=1
    if hi%20==part: print("host",hi,dict(sorted(lvl.items())),flush=True)
print("pm4-order pipeline counts (mode,level[,adjacent]):",dict(sorted(pipe.items(),key=str)))
print("DONE part",part,"good families reached by level-wise search:",dict(sorted(lvl.items())),"5-site hits:",len(hits))
