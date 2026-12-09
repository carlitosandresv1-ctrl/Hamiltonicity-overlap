"""Pattern {1,k}: removing the long stretch of a pair gives a one-stretch side X with
hp(X) = number of Hamilton cycles of Gamma.  Exhaustive over all pairs with H = 0..n-1,
unit stretch (0,1) and long stretch p..p+k, for small n."""
import itertools,sys
def ham_paths(V,adj,a,b):
    V=list(V); n=len(V); c=0
    def dfs(v,vis,cnt):
        nonlocal c
        if cnt==n: c+=(v==b); return
        if v==b: return
        for w in adj[v]:
            if w not in vis: vis.add(w); dfs(w,vis,cnt+1); vis.remove(w)
    dfs(a,{a},1); return c
def ham_cycles(n,adj):
    c=0
    def dfs(v,vis,cnt,first):
        nonlocal c
        if cnt==n:
            if 0 in adj[v] and v>first: c+=1
            return
        for w in adj[v]:
            if w not in vis: vis.add(w); dfs(w,vis,cnt+1,first if cnt>1 else w); vis.remove(w)
    dfs(0,{0},1,-1); return c
def two_factors(n,S,Hset):
    """2-factors F with F∩H = S exactly"""
    need=[2]*n
    for u,v in S: need[u]-=1; need[v]-=1
    pairs=[(u,v) for u in range(n) for v in range(u+1,n) if (u,v) not in Hset]
    out=[]
    def rec(i,cur,d):
        if i==len(pairs):
            if d==need: out.append(list(cur))
            return
        if any(d[x]<need[x] and all(x not in q for q in pairs[i:]) for x in range(n)): return
        rec(i+1,cur,d); u,v=pairs[i]
        if d[u]<need[u] and d[v]<need[v]:
            d[u]+=1;d[v]+=1;cur.append((u,v)); rec(i+1,cur,d); cur.pop(); d[u]-=1;d[v]-=1
    rec(0,[],[0]*n); return out
def E(u,v): return (min(u,v),max(u,v))
tot=bad=0; stats={}
for n in range(7,11):
  for k in (2,3):
    for p in range(2,n-k):           # long stretch p..p+k, disjoint from 0,1
        Hs={E(i,(i+1)%n) for i in range(n)}
        S=[(0,1)]+[E(p+i,p+i+1) for i in range(k)]
        for ch in two_factors(n,S,Hs):
            adj={i:set() for i in range(n)}
            for u,v in Hs|set(ch): adj[u].add(v); adj[v].add(u)
            hc=ham_cycles(n,adj); p0,pk=p,p+k; inner=set(range(p+1,p+k))
            if pk in adj[p0]:   # case B: closed component
                C=set(range(p,p+k+1)); q0,qk=(p-1)%n,(pk+1)%n; V=set(range(n))-C; case='B'
                a2={v:adj[v]-C for v in V}; a,b=q0,qk; extra=set()
            else:
                V=set(range(n))-inner; a2={v:adj[v]-inner for v in V}; a2[p0].add(pk); a2[pk].add(p0); a,b=p0,pk; case='A'; extra={E(p0,pk)}
            hp=ham_paths(V,a2,a,b)
            # side structure: path P = H restricted, chords+{01} 2-regular on V
            order=[(b+1+i)%n for i in range(n)] if case=='A' else None
            Pedges={e for e in Hs if e[0] in V and e[1] in V} - ({E(a,b)} if E(a,b) in Hs else set())
            allE={E(u,v) for u in V for v in a2[u]}
            Fx=(allE-Pedges)|{(0,1)}; deg={v:0 for v in V}
            for u,v in Fx: deg[u]+=1; deg[v]+=1
            ok=(hp==hc) and all(d==2 for d in deg.values()) and (0,1) in Pedges and len(Pedges)==len(V)-1
            tot+=1; bad+=not ok; stats[(n,k,case)]=stats.get((n,k,case),0)+1
            if not ok and bad<5: print("BAD",n,k,p,ch,hp,hc,deg)
for key in sorted(stats): print(key,stats[key])
print("pairs",tot,"bad",bad)
