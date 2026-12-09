import subprocess, itertools, sys, os
# P^- with the edge 1-15 replaced by the path 1-z-15 (z=16); unique Hamilton cycle 1..15,z
cyc=list(range(1,16))+[16]
chords=[(5,11),(6,15),(1,10),(3,8),(8,13),(3,13),(2,4),(7,9),(12,14)]
def run(n,edges,queries,strong=False):
    inp=f"{n} {len(edges)}\n"+"\n".join(f"{a} {b}" for a,b in edges)+"\n"
    for q in queries: inp+=f"{len(q)}\n"+"".join(" ".join(map(str,s))+"\n" for s in q)
    env=dict(os.environ); 
    if strong: env['STRONG']='1'
    return subprocess.run(['./gs'],input=inp,capture_output=True,text=True,env=env).stdout.split('\n')[:-1]
def host(sub):  # sub: list of positions i (edge cyc[i]-cyc[i+1]) to subdivide, possibly repeated
    c=[]; new=17; names={}
    for i,v in enumerate(cyc):
        c.append(v)
        for j,s in enumerate(sub):
            if s==i: c.append(new); names[j]=new; new+=1
    n=new
    # relabel to 0..n-1 : vertex v -> v-1
    edges=[(c[i]-1,c[(i+1)%len(c)]-1) for i in range(len(c))]+[(a-1,b-1) for a,b in chords]
    return n-1,c,edges,names
print("host cycles:",run(16,host([])[2],[[]]))
pairs=[(1,10),(6,15),(2,4),(7,9),(12,14)]
good={}
for strong in (False,True):
  tot=0;ng=0
  for i in range(16):
    n,c,edges,names=host([i]); y2=names[0]
    pos={v:j for j,v in enumerate(c)}
    for (p,q) in pairs:
        for x,y in ((p,q),(q,p)):
            a=c[(pos[x]-1)%len(c)]; b=c[(pos[x]+1)%len(c)]
            for o in (0,1):
                A,B=(a,b) if o==0 else (b,a)
                r=run(n,edges,[[(x-1,A-1,B-1,y-1,y2-1)]],strong)[0]; tot+=1
                if r.startswith('good'):
                    ng+=1; good.setdefault(strong,[]).append((x,y,i,o,r))
  print("strong" if strong else "weak","single sites tested",tot,"good",ng)
  for g in good.get(strong,[])[:40]: print("   x=%d y=%d subdivided edge %d-%d o=%d %s"%(g[0],g[1],cyc[g[2]],cyc[(g[2]+1)%16],g[3],g[4]))
import pickle; pickle.dump(good,open('pm1_good.pkl','wb'))
