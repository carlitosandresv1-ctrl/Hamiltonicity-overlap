import itertools,sys
sys.setrecursionlimit(10000)
n=15
base=[(i,i+1) for i in range(1,15)]+[(1,15),(5,11),(6,15),(1,10)]
rest=[2,3,4,7,8,9,12,13,14]
def cyc_adj(u,v): return abs(u-v)==1 or {u,v}=={1,15}
def hcs(E):
    adj={i:set() for i in range(1,n+1)}
    for u,v in E: adj[u].add(v); adj[v].add(u)
    res=[]
    def dfs(p,vis):
        if len(p)==n:
            if 1 in adj[p[-1]] and p[1]<p[-1]: res.append(tuple(p))
            return
        for w in adj[p[-1]]:
            if w not in vis:
                vis.add(w); p.append(w); dfs(p,vis); p.pop(); vis.remove(w)
    dfs([1],{1}); return res
def matchings(vs):
    if not vs: yield []; return
    a=vs[0]
    for b in vs[1:]:
        if cyc_adj(a,b): continue
        r=[x for x in vs if x not in(a,b)]
        for m in matchings(r): yield [(a,b)]+m
C2=(1,2,3,4,5,11,12,13,14,15,6,7,8,9,10)
for T in itertools.combinations(rest,3):
    if any(cyc_adj(a,b) for a,b in itertools.combinations(T,2)): continue
    others=[x for x in rest if x not in T]
    for M in matchings(others):
        E=base+list(itertools.combinations(T,2))+M
        H=hcs(E)
        if len(H)==2: print("T",T,"M",M)
