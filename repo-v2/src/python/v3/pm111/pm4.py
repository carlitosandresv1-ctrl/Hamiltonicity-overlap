import itertools, sys
# Pruned search: a family is extended pair by pair and kept only while it is good (not rigorous).
# Note (2026-12-07): from the third pair on, candidates with two deleted vertices adjacent on the cycle are not
# covered by the model; gs answers "invalid" for them and they are dropped like the bad ones.
src=open('pm2.py').read(); exec(src.split("res={}")[0])
pairs=[(1,10),(6,15),(2,4),(7,9),(12,14)]
def hosts5():
    for sub in itertools.combinations_with_replacement(range(16),5):
        cnt={i:sub.count(i) for i in set(sub)}
        if all(c>=2 or i in (14,15) for i,c in cnt.items()): yield sub
tot=0; best={}; hits=[]
for strong in (False,True):
  nh=0
  for sub in hosts5():
    nh+=1
    n,c,edges,names=host(list(sub)); pos={v:j for j,v in enumerate(c)}; L=len(c)
    subs=sorted(names.values())
    fams=[[]]
    for lvl,(p,q) in enumerate(pairs):
        cand=[]
        for f in fams:
            used={s[4] for s in f}
            for x,y in ((p,q),(q,p)):
                a=c[(pos[x]-1)%L]; b=c[(pos[x]+1)%L]
                for y2 in subs:
                    if y2-1 in used: continue
                    for A,B in ((a,b),(b,a)): cand.append(f+[(x-1,A-1,B-1,y-1,y2-1)])
        if not cand: fams=[]; break
        r=run(n,edges,cand,strong); tot+=len(cand)
        fams=[f for f,o in zip(cand,r) if o.startswith('good')]
        best[(strong,lvl+1)]=best.get((strong,lvl+1),0)+len(fams)
        if not fams: break
    for f in fams: hits.append((strong,sub,f)); print("HIT","strong" if strong else "weak","sub",[cyc[i] for i in sub],"cycle",c,"sites",[tuple(v+1 for v in s) for s in f]); sys.stdout.flush()
  print("strong" if strong else "weak","hosts",nh,"good partial families by number of sites:",{k[1]:v for k,v in sorted(best.items()) if k[0]==strong}); sys.stdout.flush()
print("families tested",tot,"hits",len(hits))
