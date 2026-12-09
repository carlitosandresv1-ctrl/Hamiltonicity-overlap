import itertools, random, sys, subprocess, os
exec(open('pm_audit.py').read().split("def sites")[0])
PAIRS=[(1,10),(6,15),(2,4),(7,9),(12,14)]
HOSTS=[s for s in itertools.combinations_with_replacement(range(16),5) if all(s.count(i)>=2 or i in (14,15) for i in set(s))]
def run(prog,inp,env=None):
    e=dict(os.environ); e.update(env or {})
    return subprocess.run(prog,input=inp,capture_output=True,text=True,env=e).stdout.split("\n")[:-1]
def hdr(n,E): return "%d %d\n"%(n,len(E))+"".join("%d %d\n"%e for e in E)
def raw_sites(n,cyc,pos,ps,xs,ys,os_):
    out=[]
    for (p,q),c,y2,o in zip(ps,xs,ys,os_):
        x,y=((p,q) if c==0 else (q,p)); x-=1; y-=1
        a=cyc[pos[x]-1]; b=cyc[(pos[x]+1)%n]
        if o: a,b=b,a
        out.append([x,a,b,y,y2])
    return out
def true_sites(sites):
    """replace attachments to deleted vertices by the facing pole of the piece that replaced that vertex"""
    X={s[0]:i for i,s in enumerate(sites)}; tr=[]; adjx=False
    for i,s in enumerate(sites):
        t=s[:]
        for side in (1,2):
            if s[side] in X:
                j=X[s[side]]; pj=0 if sites[j][1]==s[0] else 1; assert sites[j][1+pj]==s[0]
                t[side]=1000+6*j+pj; adjx=True
        tr.append(t)
    return tr,adjx
def q(sites): return "%d\n"%len(sites)+"".join("%d %d %d %d %d\n"%tuple(s) for s in sites)
