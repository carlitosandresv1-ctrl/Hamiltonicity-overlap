# item 4: P^- data, own Hamilton cycle enumeration
import sys
sys.setrecursionlimit(10000)
def hcs(vs, edges):
    adj={v:set() for v in vs}
    for a,b in edges: adj[a].add(b); adj[b].add(a)
    s=vs[0]; out=[]; path=[s]; seen={s}
    def dfs(v):
        if len(path)==len(vs):
            if s in adj[v] and path[1]<path[-1]: out.append(path[:])
            return
        for w in sorted(adj[v]):
            if w not in seen: seen.add(w); path.append(w); dfs(w); path.pop(); seen.discard(w)
    dfs(s); return out
def hps(vs,edges,a,b):
    adj={v:set() for v in vs}
    for x,y in edges: adj[x].add(y); adj[y].add(x)
    out=[]; path=[a]; seen={a}
    def dfs(v):
        if len(path)==len(vs):
            if v==b: out.append(path[:])
            return
        if v==b: return
        for w in sorted(adj[v]):
            if w not in seen: seen.add(w); path.append(w); dfs(w); path.pop(); seen.discard(w)
    dfs(a); return out
cyc=[(i,i%15+1) for i in range(1,16)]
ch=[(5,11),(6,15),(1,10),(3,8),(8,13),(3,13),(2,4),(7,9),(12,14)]
V=list(range(1,16))
H=hcs(V,cyc+ch); print("P^-: HCs =",len(H)); [print("  ",h) for h in H]
print("P^-: Hamilton paths 1..15:",hps(V,cyc+ch,1,15))
e2=[e for e in cyc if e!=(15,1)]+[(15,16),(16,1)]+ch
H=hcs(V+[16],e2); print("P^- with 1-z-15: HCs =",len(H)); [print("  ",h) for h in H]
deg={v:0 for v in V+[16]}
for a,b in e2: deg[a]+=1; deg[b]+=1
print("degrees",deg,"weight",sum(4-d for d in deg.values()))
