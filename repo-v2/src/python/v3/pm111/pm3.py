import itertools, sys, pickle
src=open('pm2.py').read(); exec(src.split("res={}")[0])
out=[]
for sub in itertools.combinations_with_replacement(range(16),2):
    n,c,edges,names=host(list(sub)); S=allsites(n,c,edges)
    for strong in (False,True):
        r=run(n,edges,[[s] for s,W in S],strong)
        for (s,W),o in zip(S,r):
            if o.startswith('good'): out.append((strong,sub,tuple(v+1 for v in s),tuple(c)))
pickle.dump(out,open('pm3.pkl','wb'))
from collections import Counter
for strong in (False,True):
    L=[o for o in out if o[0]==strong]
    print("strong" if strong else "weak",len(L))
    print("  (x,y) pairs:",dict(Counter((o[2][0],o[2][3]) for o in L)))
    print("  subdivided edges:",dict(Counter(tuple(cyc[i] for i in o[1]) for o in L)))
    k=0
    for o in L:
        x,a,b,y,y2=o[2]; print("   sub",[cyc[i] for i in o[1]],"cycle",o[3],"site x=%d a=%d b=%d y=%d y2=%d"%o[2]); k+=1
        if k>=25: break
# Shape of the good single sites (added 2026-12-07).  "host": one of y, y2 has degree 2 and a neighbour of degree 2
# in the host.  "after x": one of y, y2 has degree 2, is not adjacent to x, and has a neighbour w != x whose degree
# is 2 once x is deleted (the cycle neighbours of x keep their degree: they receive u1, w1).
for strong in (False,True):
    na=nb_=0; L=[o for o in out if o[0]==strong]
    for _,sub,(x,a,b,y,y2),c in L:
        nb={v:set() for v in c}
        for i in range(len(c)): u,w=c[i],c[(i+1)%len(c)]; nb[u].add(w); nb[w].add(u)
        for u,w in chords: nb[u].add(w); nb[w].add(u)
        d0={v:len(nb[v]) for v in c}; d1={v:len(nb[v]-{x})+(v in (a,b)) for v in c if v!=x}
        na+=any(d0[v]==2 and any(d0[w]==2 for w in nb[v]) for v in (y,y2))
        nb_+=any(d0[v]==2 and x not in nb[v] and any(d1[w]==2 for w in nb[v] if w!=x) for v in (y,y2))
    print("pm3 shape","strong" if strong else "weak","good sites",len(L),"with a degree-2 attachment having a degree-2 neighbour: in the host",na,"; after deleting x",nb_)
