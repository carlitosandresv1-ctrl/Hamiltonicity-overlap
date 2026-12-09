import sys,random,functools
print=functools.partial(print,flush=True)
from chain import *
def strong(plug,rnd):
    """P^str as a 'plugin' tuple (n, edges, s, t, Vp) where Vp = {5,11}: v is added by splice()"""
    g,ids,dead=stage1(plug,rnd); g.rem(ids[1],ids[15])
    n,mp,EE=relabel(g,dead)
    return (n,EE,mp[ids[1]],mp[ids[15]],[mp[ids[5]],mp[ids[11]]])
def host():
    g=G(); A=[None]+[g.new() for _ in range(15)]; B=[None]+[g.new() for _ in range(15)]
    for X in (A,B):
        for u,v in PM:
            if 5 not in (u,v): g.add(X[u],X[v])
    # v=5: a=4,b=6,c=11 ; add a-c', b-b', c-a'
    g.add(A[4],B[11]); g.add(A[6],B[6]); g.add(A[11],B[4])
    dead=[A[5],B[5]]
    return g,A,B,dead
def hc(g,dead):
    """Hamilton cycles via a cubic vertex z: sum over pairs of neighbours of Hamilton paths in G-z"""
    n,mp,EE=relabel(g,dead)
    from collections import Counter
    d=Counter()
    for u,v in EE: d[u]+=1; d[v]+=1
    z=[x for x in range(n) if d[x]==3][0]; nb=[v if u==z else u for u,v in EE if z in (u,v)]
    E2=[(u if u<z else u-1, v if v<z else v-1) for u,v in EE if z not in (u,v)]; f=lambda x: x if x<z else x-1
    tot=0
    for i in range(3):
        for j in range(i+1,3): tot+=count(n-1,f(nb[i]),f(nb[j]),E2)[0]
    return tot,n,mp
rnd=random.Random(2)
g,A,B,dead=host()
c,n,mp=hc(g,dead); live=[x for x in range(g.n) if x not in dead]
print("host: n",n,"HC",c,"degs",dict(g.degs(live)))
# find the unique HC to get the matching of non-cycle edges at cubic vertices
import itertools
adj={x:set(g.nb(x)) for x in live}
sol=[]
def dfs(p,vis):
    if sol: return
    if len(p)==len(live):
        if p[0] in adj[p[-1]]: sol.append(list(p))
        return
    for w in adj[p[-1]]:
        if w not in vis: vis.add(w);p.append(w);dfs(p,vis);p.pop();vis.remove(w)
dfs([live[0]],{live[0]}); C=sol[0]; ce={(min(C[i],C[(i+1)%len(C)]),max(C[i],C[(i+1)%len(C)])) for i in range(len(C))}
non=[e for e in g.E if e not in ce]; deg={x:len(adj[x]) for x in live}
match=[e for e in non if deg[e[0]]==3 and deg[e[1]]==3]; rest=[e for e in non if e not in match]
print("non-cycle edges:",len(non),"matching on cubic:",len(match),"covers all cubic:",sorted(x for e in match for x in e)==sorted(x for x in live if deg[x]==3),"others (deg-4 only):",all(deg[u]==4 and deg[v]==4 for u,v in rest),len(rest))
m=int(sys.argv[1]); k=int(sys.argv[2]); S=sides(m)
for side in S[:int(sys.argv[3])]:
    E=side_edges(m,side); j=side[0]; h,_=count(m,0,m-1,E); plug=(m,E,0,m-1,[j,j+1])
    ps=strong(plug,rnd)
    # strong plugin checks
    n0,E0,s0,t0,Vp=ps
    a,_=count(n0,s0,t0,E0); E1=E0+[(n0,Vp[0]),(n0,Vp[1])]; b,_=count(n0+1,s0,t0,E1)
    print("side j",j,"hp",h,"| P^str-v paths",a,"(h^5=%d)"%h**5,"| P^str paths through v:",b)
    # full degree check: splice all 11
    g2,A,B,dead2=host(); dead2=list(dead2)
    for (u,v) in match:
        x,y=rnd.choice([(u,v),(v,u)]); splice(g2,x,y,ps,rnd.randint(0,1)); dead2.append(x)
    live2=[x for x in range(g2.n) if x not in dead2]; print("   full construction: n",len(live2),"degs",dict(g2.degs(live2)),"expected HC",(h**5)**11)
    # count with k splices
    g3,A,B,dead3=host(); dead3=list(dead3)
    for (u,v) in rnd.sample(match,k):
        x,y=rnd.choice([(u,v),(v,u)]); splice(g3,x,y,ps,rnd.randint(0,1)); dead3.append(x)
    if k==0: continue
    c3,n3,_=hc(g3,dead3); print("   host with",k,"splice(s): n",n3,"HC",c3,"expected",(h**5)**k,"OK" if c3==(h**5)**k else "MISMATCH")
