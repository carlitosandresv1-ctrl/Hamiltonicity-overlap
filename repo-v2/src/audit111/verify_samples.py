# check sampled multi-site families (verdict of the repo's abstract tester, as used in host8x) with my explicit K6 checker
import sys, subprocess
fn, flag = sys.argv[1], sys.argv[2]   # flag: W or S
agree=dis=0; cnt={}
for line in open(fn):
    t=line.split(); tag=t[0]; n,nc,kk=map(int,t[1:4]); r=list(map(int,t[4:4+2*nc+4*kk]))
    ch=[(r[2*i],r[2*i+1]) for i in range(nc)]; ss=[r[2*nc+4*i:2*nc+4*i+4] for i in range(kk)]
    E=[(i,(i+1)%n) for i in range(n)]+ch
    q="%d\n"%kk
    for x,y,y2,o in ss:
        a,b=(x-1)%n,(x+1)%n
        if o: a,b=b,a
        q+="%d %d %d %d %d\n"%(x,a,b,y,y2)
    inp="%d %d\n"%(n,len(E))+"".join("%d %d\n"%e for e in E)+q
    out=subprocess.run(['./audit','stdin'],input=inp,capture_output=True,text=True).stdout
    f=dict(u.split('=') for u in out.split())
    mine = f[flag]=='1'
    if mine==(tag=='G'): agree+=1
    else: dis+=1; print("DISAGREE",line.strip(),out.strip())
    cnt[(tag,kk)]=cnt.get((tag,kk),0)+1
    if tag=='G' and f['W']!=f['U']: print("LEMMA?",line.strip(),out.strip())
print(fn,"sampled",cnt,"agree",agree,"disagree",dis)
