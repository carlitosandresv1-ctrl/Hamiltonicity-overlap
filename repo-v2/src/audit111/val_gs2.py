from pmlib import *
rnd=random.Random(int(sys.argv[1])); nh=int(sys.argv[2]); K=int(sys.argv[3]); per=int(sys.argv[4])
st={}
for sub in rnd.sample(HOSTS,nh):
    n,cyc,E=build(sub); pos={v:i for i,v in enumerate(cyc)}; subs=list(range(16,21)); F=[]
    for ps in itertools.combinations(PAIRS,K):
        for xs in itertools.product((0,1),repeat=K):
            for ys in itertools.permutations(subs,K):
                for os_ in itertools.product((0,1),repeat=K):
                    s=raw_sites(n,cyc,pos,ps,xs,ys,os_); t,ad=true_sites(s); F.append((s,t,ad))
    A=[f for f in F if f[2]]; B=[f for f in F if not f[2]]
    S=rnd.sample(A,min(per,len(A)))+rnd.sample(B,min(per,len(B)))
    h=hdr(n,E)
    g2=run(['./gs2'],h+"".join(q(t) for s,t,ad in S)); ex=run(['./audit2','stdin'],h+"".join(q(t) for s,t,ad in S),{'CANON':'1'})
    nonadj=[i for i,f in enumerate(S) if not f[2]]
    gw=run(['bin/gs'],h+"".join(q(S[i][0]) for i in nonadj)); gs_=run(['bin/gs'],h+"".join(q(S[i][0]) for i in nonadj),{'STRONG':'1'})
    assert len(g2)==len(S)==len(ex) and len(gw)==len(nonadj)==len(gs_)
    for (s,t,ad),a,b in zip(S,g2,ex):
        d=dict(u.split('=') for u in b.split()); k=('gs2 vs explicit','adjacent' if ad else 'non-adjacent',a==("W=%s S=%s"%(d['W'],d['S'])),a); st[k]=st.get(k,0)+1
        if a!=("W=%s S=%s"%(d['W'],d['S'])): print("MISMATCH gs2/explicit",sub,t,a,b)
    for i,a,b in zip(nonadj,gw,gs_):
        mine=g2[i]; theirs="W=%d S=%d"%(a.startswith('good'),b.startswith('good')); k=('gs2 vs repo gs','non-adjacent',mine==theirs,mine); st[k]=st.get(k,0)+1
        if mine!=theirs: print("MISMATCH gs2/gs",sub,S[i][0],mine,a,b)
    print(sub,flush=True)
for k in sorted(st): print(k,st[k])
