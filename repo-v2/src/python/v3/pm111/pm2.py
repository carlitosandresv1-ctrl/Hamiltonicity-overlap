import itertools, sys, os, subprocess
exec(open('pm1.py').read().split("print(\"host cycles")[0])
def allsites(n,c,edges):
    # vertices are labels (1-based) in c; edges 0-based
    deg=[0]*n; nb=[set() for _ in range(n)]
    for a,b in edges: deg[a]+=1;deg[b]+=1;nb[a].add(b);nb[b].add(a)
    L=len(c); out=[]
    for j in range(L):
        x=c[j]-1; a=c[(j-1)%L]-1; b=c[(j+1)%L]-1
        if x==15: continue   # keep z
        for y in range(n):
            if y==x: continue
            for y2 in range(y+1,n):
                if y2==x: continue
                d=deg[:]
                for w in nb[x]: d[w]-=1
                d[a]+=1; d[b]+=1; d[y]+=2; d[y2]+=2
                if max(d[v] for v in range(n) if v!=x)>4: continue
                W=sum(4-d[v] for v in range(n) if v!=x)
                for (A,B) in ((a,b),(b,a)): out.append(((x,A,B,y,y2),W))
    return out
res={}
for nsub in (0,1,2):
  for sub in itertools.combinations_with_replacement(range(16),nsub):
    n,c,edges,names=host(list(sub)); S=allsites(n,c,edges)
    if not S: continue
    for strong in (False,True):
        r=run(n,edges,[[s] for s,W in S],strong)
        key=(nsub,strong); t=res.setdefault(key,[0,0,{}]); t[0]+=len(S)
        for (s,W),o in zip(S,r):
            if o.startswith('good'):
                t[1]+=1; t[2][W]=t[2].get(W,0)+1
                if t[1]<=3: print("  e.g. nsub=%d %s sub=%s site(x,a,b,y,y2)=%s (1-based) leftover=%d %s"%(nsub,"strong" if strong else "weak",[cyc[i] for i in sub],tuple(v+1 for v in s),W,o))
  for strong in (False,True):
    t=res.get((nsub,strong),[0,0,{}]); print("subdivisions=%d %s: sites tested %d, good %d, by leftover weight %s"%(nsub,"strong" if strong else "weak",t[0],t[1],dict(sorted(t[2].items())))); sys.stdout.flush()
