"""Numerical test of the generalised splice: host with site (x; y, y2), plugin = Gamma of a pair with
pattern {1,1,1} plus v~{u2,w2}, v2~{u3,w3}.  Prediction: #HC(result) = #Hamilton paths u1->w1 of Gamma."""
import random,sys,itertools
def hc_count(n,adj):
    c=0
    def dfs(v,vis,cnt,first):
        nonlocal c
        if cnt==n:
            if 0 in adj[v] and v>first: c+=1
            return
        for w in adj[v]:
            if w not in vis: vis.add(w); dfs(w,vis,cnt+1,first if cnt>1 else w); vis.remove(w)
    dfs(0,{0},1,-1); return c
def hp_count(n,adj,a,b):
    c=0
    def dfs(v,vis,cnt):
        nonlocal c
        if cnt==n: c+=(v==b); return
        if v==b: return
        for w in adj[v]:
            if w not in vis: vis.add(w); dfs(w,vis,cnt+1); vis.remove(w)
    dfs(a,{a},1); return c
def pairs111(m,rnd,want):
    """random pairs: H=0..m-1, stretches (0,1),(p,p+1),(q,q+1); F 2-factor with F∩H = S"""
    out=[]
    while len(out)<want:
        p=rnd.randrange(2,m-3); q=rnd.randrange(p+2,m-1)
        if q+1>=m: continue
        S=[(0,1),(p,p+1),(q,q+1)]; need=[2]*m
        for u,v in S: need[u]-=1; need[v]-=1
        H={(i,(i+1)%m) if i<(i+1)%m else ((i+1)%m,i) for i in range(m)}
        ch=[]; d=[0]*m; ok=True; verts=list(range(m)); 
        for _ in range(200):
            cand=[(u,v) for u in range(m) for v in range(u+1,m) if (u,v) not in H and (u,v) not in ch and d[u]<need[u] and d[v]<need[v]]
            if not cand: break
            u,v=rnd.choice(cand); ch.append((u,v)); d[u]+=1; d[v]+=1
        if d!=need: continue
        out.append((S,ch))
    return out
HOSTS={ "n10w8":(10,[(0,2),(0,4),(1,6),(1,8),(3,6),(3,8)],0,2,4),
        "n10clean":(10,[(0,2),(0,4),(1,7),(3,7),(5,9)],0,2,4),
        "n12":(12,[(0,2),(0,3),(1,8),(1,10),(3,7),(5,9),(5,11)],1,8,10) }
rnd=random.Random(5); bad=0; tot=0
for name,(n,chords,x,y,y2) in HOSTS.items():
    hadj={i:{(i+1)%n,(i-1)%n} for i in range(n)}
    for u,v in chords: hadj[u].add(v); hadj[v].add(u)
    assert hc_count(n,hadj)==1
    x1,x2=(x-1)%n,(x+1)%n
    for m in (7,8,9):
        for S,ch in pairs111(m,rnd,25):
            gadj={i:{(i+1)%m,(i-1)%m} for i in range(m)}
            for u,v in ch: gadj[u].add(v); gadj[v].add(u)
            h=hp_count(m,gadj,0,1)
            for (s1,s2,s3) in itertools.permutations(S):   # which stretch plays which role
                for flip in (0,1):
                    # build result: host vertices != x keep labels (relabelled), gamma offset
                    lab={}; k=0
                    for i in range(n):
                        if i!=x: lab[('h',i)]=k; k+=1
                    for i in range(m): lab[('g',i)]=k; k+=1
                    adj={i:set() for i in range(k)}
                    def add(a,b): adj[lab[a]].add(lab[b]); adj[lab[b]].add(lab[a])
                    for i in range(n):
                        for j in hadj[i]:
                            if i<j and x not in (i,j): add(('h',i),('h',j))
                    for i in range(m):
                        for j in gadj[i]:
                            if i<j: add(('g',i),('g',j))
                    a,b=(s1 if not flip else s1[::-1])
                    add(('h',x1),('g',a)); add(('h',x2),('g',b))
                    for w in s2: add(('h',y),('g',w))
                    for w in s3: add(('h',y2),('g',w))
                    c=hc_count(k,adj); hh=hp_count(m,gadj,s1[0],s1[1]); tot+=1
                    if c!=hh: bad+=1; print("MISMATCH",name,m,S,ch,(s1,s2,s3),c,hh) if bad<6 else None
    print(name,"tests so far",tot,"bad",bad,flush=True)
