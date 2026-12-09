import itertools,subprocess,sys,random
def count(n,s,t,E,mark=(-9,-9)):
    inp=f"{n} {s} {t} {mark[0]} {mark[1]}\n"+"\n".join(f"{u} {v}" for u,v in E)+"\n-1\n"
    a,b=subprocess.run(["./hpc"],input=inp,capture_output=True,text=True).stdout.split(); return int(a),int(b)
class G:
    def __init__(s): s.E=set(); s.n=0
    def new(s): s.n+=1; return s.n-1
    def add(s,u,v): assert u!=v and (min(u,v),max(u,v)) not in s.E; s.E.add((min(u,v),max(u,v)))
    def rem(s,u,v): s.E.remove((min(u,v),max(u,v)))
    def nb(s,x): return [v if u==x else u for u,v in s.E if x in (u,v)]
    def degs(s,live):
        from collections import Counter; d=Counter()
        for u,v in s.E: d[u]+=1; d[v]+=1
        return Counter(d[x] for x in live)
def sides(m):
    """one-stretch sides: path 0..m-1, stretch (j,j+1), chords so that chords+stretch is 2-regular"""
    pairs=[(u,v) for u in range(m) for v in range(u+2,m)]
    out=[]
    for j in range(0,m-1):
        need=[2]*m; need[j]-=1; need[j+1]-=1
        def rec(i,cur,d):
            if i==len(pairs):
                if d==need: out.append((j,list(cur)))
                return
            rec(i+1,cur,d)
            u,v=pairs[i]
            if d[u]<need[u] and d[v]<need[v]:
                d[u]+=1;d[v]+=1;cur.append(pairs[i]); rec(i+1,cur,d); cur.pop(); d[u]-=1;d[v]-=1
        rec(0,[],[0]*m)
    return out
def side_edges(m,side): j,ch=side; return [(i,i+1) for i in range(m-1)]+ch
PM=[(i,i+1) for i in range(1,15)]+[(1,15),(5,11),(6,15),(1,10),(3,8),(8,13),(3,13),(2,4),(7,9),(12,14)]
def splice(g,x,y,plug,order=0):
    """plug=(m,edges,s,t,Vp): weak plugin W_{Vp}(X); remove x, join x1-s, x2-t, v:=y"""
    m,E,s,t,Vp=plug
    nb=[w for w in g.nb(x) if w!=y]; assert len(nb)==2 and y in g.nb(x)
    if order: nb.reverse()
    for w in g.nb(x): g.rem(x,w)
    ids=[g.new() for _ in range(m)]
    for u,v in E: g.add(ids[u],ids[v])
    g.add(nb[0],ids[s]); g.add(nb[1],ids[t])
    for w in Vp: g.add(y,ids[w])
    return ids
def stage1(plug,rnd):
    g=G(); ids=[None]+[g.new() for _ in range(15)]
    for u,v in PM: g.add(ids[u],ids[v])
    dead=[]
    for x,y in [(10,1),(6,15)]+[rnd.choice([(a,b),(b,a)]) for a,b in [(2,4),(7,9),(12,14)]]:
        splice(g,ids[x],ids[y],plug,rnd.randint(0,1)); dead.append(ids[x])
    return g,ids,dead
def relabel(g,dead):
    live=[x for x in range(g.n) if x not in dead]; mp={x:i for i,x in enumerate(live)}
    return len(live),mp,[(mp[u],mp[v]) for u,v in g.E]
if __name__=="__main__":
    rnd=random.Random(1); m=int(sys.argv[1]); S=sides(m); print("m",m,"sides",len(S))
    rnd.shuffle(S); bad=0
    for side in S[:int(sys.argv[2])]:
        E=side_edges(m,side); j=side[0]
        h,_=count(m,0,m-1,E)
        plug=(m,E,0,m-1,[j,j+1])
        g,ids,dead=stage1(plug,rnd)
        n,mp,EE=relabel(g,dead)
        tot,used=count(n,mp[ids[1]],mp[ids[15]],EE,(mp[ids[5]],mp[ids[11]]))
        dg=dict(g.degs([x for x in range(g.n) if x not in dead]))
        ok=(tot==h**5 and used==0); bad+=not ok
        print("j",j,"hp",h,"stage1 paths",tot,"=h^5" if tot==h**5 else "!= h^5 (%d)"%h**5,"using 5-11:",used,"n",n,"degs",dg)
    print("bad",bad)
