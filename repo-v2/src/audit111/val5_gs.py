from pmlib import *
rnd=random.Random(5); st={}
for sub in rnd.sample(HOSTS,3):
    n,cyc,E=build(sub); pos={v:i for i,v in enumerate(cyc)}; subs=list(range(16,21)); F=[]
    for K in (5,):
      for _ in range(40000):
        ps=tuple(rnd.sample(PAIRS,K)); xs=[rnd.randrange(2) for _ in ps]; ys=rnd.sample(subs,K); os_=[rnd.randrange(2) for _ in ps]
        s=raw_sites(n,cyc,pos,ps,xs,ys,os_); t,ad=true_sites(s)
        if not ad: F.append(s)
    F=F[:4000]; h=hdr(n,E)
    a=run(['./gs2'],h+"".join(q(s) for s in F)); b=run(['bin/gs'],h+"".join(q(s) for s in F)); c=run(['bin/gs'],h+"".join(q(s) for s in F),{'STRONG':'1'})
    for s,x,y,z in zip(F,a,b,c):
        th="W=%d S=%d"%(y.startswith('good'),z.startswith('good')); k=(len(s),x==th,x); st[k]=st.get(k,0)+1
        if x!=th: print("MISMATCH",sub,s,x,y,z)
    print(sub,st,flush=True)
