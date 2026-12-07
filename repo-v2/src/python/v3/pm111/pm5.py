# Full joint test without partial pruning: every family of 5 sites (one per BDP pair), strong piece
# (a family good for the weak piece is also good for the strong one: by the lemma in CORTES-11.md a weak-good
# family has every piece in the intended state in every Hamilton cycle).
# Note (2026-12-07): the 122 880 families per host include those with two deleted vertices adjacent on the cycle
# (1-2, 6-7, 9-10, 14-15 when not separated by subdivision vertices).  The model does not cover them; gs now
# answers "invalid" for them (the gs binary of before that date gave a meaningless good/bad).  Well-defined
# families: 16 604 160 of 62 668 800 over the 510 hosts.
import itertools, sys
src=open('pm2.py').read(); exec(src.split("res={}")[0])
part=int(sys.argv[1]); nparts=int(sys.argv[2])
pairs=[(1,10),(6,15),(2,4),(7,9),(12,14)]
H=[sub for sub in itertools.combinations_with_replacement(range(16),5) if all(sub.count(i)>=2 or i in (14,15) for i in set(sub))]
tot=0; hits=0
for hi,sub in enumerate(H):
    if hi%nparts!=part: continue
    n,c,edges,names=host(list(sub)); pos={v:j for j,v in enumerate(c)}; L=len(c); subs=sorted(names.values())
    Q=[]
    for xs in itertools.product((0,1),repeat=5):
        for perm in itertools.permutations(subs):
            base=[]
            for i,(p,q) in enumerate(pairs):
                x,y=(p,q) if xs[i]==0 else (q,p)
                base.append((x,c[(pos[x]-1)%L],c[(pos[x]+1)%L],y,perm[i]))
            for os_ in itertools.product((0,1),repeat=5):
                Q.append([(x-1,(a if o==0 else b)-1,(b if o==0 else a)-1,y-1,y2-1) for (x,a,b,y,y2),o in zip(base,os_)])
    r=run(n,edges,Q,True); tot+=len(Q)
    for f,o in zip(Q,r):
        if o.startswith('good'): hits+=1; print("HIT sub",[cyc[i] for i in sub],"cycle",c,"sites",[tuple(v+1 for v in s) for s in f],o); sys.stdout.flush()
    print("part",part,"host",hi,"of",len(H),"tested",tot,"hits",hits); sys.stdout.flush()
