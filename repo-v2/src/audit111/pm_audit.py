# item 4: own pm2-style single-site enumeration on P^- + z with subdivisions; my checker (audit stdin) vs repo gs
import itertools, subprocess, os, sys
from collections import Counter
CH=[(5,11),(6,15),(1,10),(3,8),(8,13),(3,13),(2,4),(7,9),(12,14)]
def build(sub):
    """cycle 1..15,z(=16); sub = multiset of cycle-edge indices 0..15 (edge between base[i], base[i+1])"""
    base=list(range(1,17)); cyc=[]; nxt=17
    for i,v in enumerate(base):
        cyc.append(v)
        for s in sub:
            if s==i: cyc.append(nxt); nxt+=1
    idx={v:i for i,v in enumerate(sorted(cyc))}   # 0-based ids
    E=[(idx[cyc[i]],idx[cyc[(i+1)%len(cyc)]]) for i in range(len(cyc))]+[(idx[a],idx[b]) for a,b in CH]
    return len(cyc),[idx[v] for v in cyc],E
def sites(n,cyc,E):
    nb=[set() for _ in range(n)]
    for a,b in E: nb[a].add(b); nb[b].add(a)
    out=[]
    for j,x in enumerate(cyc):
        if x==15: continue           # z stays
        a=cyc[j-1]; b=cyc[(j+1)%n]
        for y,y2 in itertools.combinations([v for v in range(n) if v!=x],2):
            d=[len(nb[v]) for v in range(n)]
            for w in nb[x]: d[w]-=1
            d[a]+=1; d[b]+=1; d[y]+=2; d[y2]+=2; d[x]=0
            if max(d)>4: continue
            W=sum(4-d[v] for v in range(n) if v!=x)
            out.append(((x,a,b,y,y2),W)); out.append(((x,b,a,y,y2),W))
    return out,nb
def ask(prog,n,E,qs,env=None):
    inp="%d %d\n"%(n,len(E))+"".join("%d %d\n"%e for e in E)+"".join("1\n%d %d %d %d %d\n"%q for q in qs)
    e=dict(os.environ); e.update(env or {})
    return subprocess.run(prog,input=inp,capture_output=True,text=True,env=e).stdout.split("\n")[:-1]
maxsub=int(sys.argv[1])
for nsub in range(maxsub+1):
    tot=0; good=Counter(); mism=0; hookstat=Counter(); lo=Counter(); pairs=Counter()
    for sub in itertools.combinations_with_replacement(range(16),nsub):
        n,cyc,E=build(sub); S,nb=sites(n,cyc,E)
        if not S: continue
        qs=[s for s,W in S]; tot+=len(qs)
        mine=ask(['./audit','stdin'],n,E,qs); gw=ask(['bin/gs'],n,E,qs); gs_=ask(['bin/gs'],n,E,qs,{'STRONG':'1'})
        for (s,W),m,a,b in zip(S,mine,gw,gs_):
            f=dict(t.split('=') for t in m.split())
            w,st,u=f['W']=='1',f['S']=='1',f['U']=='1'
            if w!=a.startswith('good') or st!=b.startswith('good'): mism+=1; print("MISMATCH",sub,s,m,a,b)
            if w!=u: print("LEMMA VIOLATION",sub,s,m)
            if w: good['weak']+=1; lo[('weak',W)]+=1
            if st: good['strong']+=1; lo[('strong',W)]+=1
            if st:
                x,_,_,y,y2=s
                d2=lambda v: len(nb[v])==2 and any(len(nb[t])==2 for t in nb[v])
                hookstat[('weak' if w else 'strong-only', 'y adj x' if y in nb[x] else '', 'y2 adj x' if y2 in nb[x] else '', 'y deg2 w/ deg2 nbr' if d2(y) else '', 'y2 deg2 w/ deg2 nbr' if d2(y2) else '')]+=1
    print("subdivisions=%d sites=%d good=%s by leftover=%s mismatches(mine vs gs)=%d"%(nsub,tot,dict(good),dict(lo),mism))
    for k,v in sorted(hookstat.items()): print("    ",k,v)
    sys.stdout.flush()
