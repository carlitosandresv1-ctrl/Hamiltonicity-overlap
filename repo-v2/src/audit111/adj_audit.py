# pm4/pm5 feed gs families whose deleted vertices are adjacent on the cycle (pole attached to a deleted vertex).
# Compare gs's verdict with the true sequential-splice semantics (pole joined to the facing pole of the other piece).
import itertools, random, sys, subprocess, os
exec(open('pm_audit.py').read().split("def sites")[0])
def run(prog,inp,env=None):
    e=dict(os.environ); e.update(env or {})
    return subprocess.run(prog,input=inp,capture_output=True,text=True,env=e).stdout.split("\n")[:-1]
PAIRS=[(1,10),(6,15),(2,4),(7,9),(12,14)]
H=[s for s in itertools.combinations_with_replacement(range(16),5) if all(s.count(i)>=2 or i in (14,15) for i in set(s))]
rnd=random.Random(int(sys.argv[1])); nh=int(sys.argv[2]); K=int(sys.argv[3]); per=int(sys.argv[4])
stat={}
nadj_total=0; nfam_total=0
for sub in rnd.sample(H,nh):
    n,cyc,E=build(sub); pos={v:i for i,v in enumerate(cyc)}; subs=list(range(16,21))
    fams=[]
    for ps in itertools.combinations(PAIRS,K):
        for xs in itertools.product((0,1),repeat=K):
            X=[(p if c==0 else q)-1 for (p,q),c in zip(ps,xs)]
            adjx=any(abs(pos[a]-pos[b]) in (1,n-1) for a,b in itertools.combinations(X,2))
            nfam_total+=1; nadj_total+=adjx
            if not adjx: continue
            for ys in itertools.permutations(subs,K):
                for os_ in itertools.product((0,1),repeat=K):
                    fams.append((ps,xs,ys,os_))
    if len(fams)>per: fams=rnd.sample(fams,per)
    hdr="%d %d\n"%(n,len(E))+"".join("%d %d\n"%e for e in E)
    qg=""; qm=""
    for ps,xs,ys,os_ in fams:
        sites=[]
        for (p,q),c,y2,o in zip(ps,xs,ys,os_):
            x,y=((p,q) if c==0 else (q,p)); x-=1; y-=1
            a=cyc[pos[x]-1]; b=cyc[(pos[x]+1)%n]
            if o: a,b=b,a
            sites.append([x,a,b,y,y2])
        qg+="%d\n"%K+"".join("%d %d %d %d %d\n"%tuple(s) for s in sites)
        X={s[0]:i for i,s in enumerate(sites)}
        tr=[]
        for i,s in enumerate(sites):
            t=s[:]
            for side in (1,2):
                if s[side] in X:           # neighbour deleted: join to the pole of that piece that faces x
                    j=X[s[side]]; pj=0 if sites[j][1]==s[0] else 1; assert sites[j][1+pj]==s[0]
                    t[side]=1000+6*j+pj
            tr.append(t)
        qm+="%d\n"%K+"".join("%d %d %d %d %d\n"%tuple(s) for s in tr)
    m=run(['./audit2','stdin'],hdr+qm); gw=run(['bin/gs'],hdr+qg); gs_=run(['bin/gs'],hdr+qg,{'STRONG':'1'})
    for f,a,b,c in zip(fams,m,gw,gs_):
        d=dict(u.split('=') for u in a.split())
        for name,mine,theirs in (('weak',d['W']=='1',b.startswith('good')),('strong',d['S']=='1',c.startswith('good'))):
            key=(name,'true='+('good' if mine else 'bad'),'gs='+('good' if theirs else 'bad')); stat[key]=stat.get(key,0)+1
            if mine!=theirs and stat[key]<=3: print("EXAMPLE",key,"sub",sub,"family",f,"|",a,"|",b,"|",c)
    print("host",sub,"sampled",len(fams),stat,flush=True)
print("K=%d: x-choices with cycle-adjacent deleted vertices: %d of %d"%(K,nadj_total,nfam_total)); print(stat)
