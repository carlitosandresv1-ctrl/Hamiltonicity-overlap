/* Profile-aware test for the pattern {1,1,1}.
   Host G: cycle 0..n-1 + chords, max degree 4, uniquely Hamiltonian.  Delete x (cycle nbrs x1,x2); add six
   poles p0=u1,p1=w1,p2=u2,p3=w2,p4=u3,p5=w3 forming K6 (each K6-segment of a Hamilton cycle stands for a path
   of Gamma between its two end poles); edges a-p0, b-p1 with {a,b}={x1,x2}, y-p2, y-p3, y2-p4, y2-p5.
   H = u1 w1 A u2 w2 B u3 w3 C.  A Hamilton cycle of the result induces a state = pairing of the exit poles.
   Allowed states: the intended one (one segment p0..p1) and the states that rigidity forces to be empty:
     two segments with ends {u_i,w_i,u_j,w_j} paired {u_i u_j | w_i w_j};
     three segments whose pairing, together with the stretches, is a single 6-cycle different from H's.
   A site is good if every Hamilton cycle has an allowed state. */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
typedef unsigned int u32;
static int n; static u32 adj[20],FULL; static int deg[20];
static int cu[200],cv[200],nc; static long long nUH; static int show,LMAX;
static long long cnt; static int T, lim;
static void dfsP(int v,u32 vis,u32 all){ if(cnt>=lim)return; if(vis==all){cnt+=(v==T);return;} if(v==T)return; u32 c=adj[v]&~vis&all; while(c){int w=__builtin_ctz(c);c&=c-1;dfsP(w,vis|1u<<w,all);} }
static long long hpaths(int a,int b,u32 all,int L){ cnt=0;T=b;lim=L; dfsP(a,1u<<a,all); return cnt; }
static u32 B[32]; static int bn,K; static u32 BFULL; static int bad, path[32], nint;
static int allowed(void){ /* path[0..bn-1] is the cycle */
  int mate[6]; for(int i=0;i<6;i++) mate[i]=-1; int nseg=0;
  /* rotate to start at a non-pole followed... find segments */
  int s=0; while(path[s]>=K) s++; /* a host vertex (host has >=1 vertex) */
  int i=1; while(i<=bn){ int v=path[(s+i)%bn]; if(v>=K){ int a=v; int j=i; while(path[(s+j+1)%bn]>=K) j++; int b=path[(s+j)%bn]; if(a==b) return 0; mate[a-K]=b-K; mate[b-K]=a-K; nseg++; i=j+1; } else i++; }
  if(nseg==1) return mate[0]==1;
  if(nseg==2){ /* ends must be two full stretches, paired u_i u_j | w_i w_j */
    int used[3]={0,0,0}; for(int p=0;p<6;p++) if(mate[p]>=0) used[p/2]++;
    for(int t=0;t<3;t++) if(used[t]==1) return 0;
    for(int p=0;p<6;p+=2) if(mate[p]>=0){ if(mate[p]%2!=0) return 0; } /* u_i paired with u_j */
    return 1; }
  if(nseg==3){ /* pairing + stretches single 6-cycle, not H's (w1u2,w2u3,w3u1 = 1-2,3-4,5-0) */
    if(mate[1]==2&&mate[3]==4&&mate[5]==0) return 0;
    int v=0,steps=0; do{ v=mate[v]; v^=1; steps++; }while(v!=0&&steps<10);
    return steps==3; }
  return 0; }
static void bdfs(int v,u32 vis,int d){ if(bad)return; path[d]=v;
  if(vis==BFULL){ if((B[v]&1u)&&v>path[1]){ nint++; if(!allowed()) bad=1; } return; }
  u32 c=B[v]&~vis; while(c){int w=__builtin_ctz(c);c&=c-1; bdfs(w,vis|1u<<w,d+1);} }
static long long good[16][3], tested; static int shown[16][3];
static void test(void){ nUH++; int W=0; for(int i=0;i<n;i++) W+=4-deg[i]; if(W>LMAX+6) return;
  for(int x=0;x<n;x++){ int x1=(x+n-1)%n,x2=(x+1)%n; int type=4-deg[x];
    for(int y=0;y<n;y++) if(y!=x) for(int y2=y+1;y2<n;y2++) if(y2!=x){
      int L=0,ok=1; for(int v=0;v<n&&ok;v++) if(v!=x){ int d=deg[v]-((adj[x]>>v)&1)+(v==x1||v==x2)+2*(v==y||v==y2); if(d>4)ok=0; L+=4-d; }
      if(!ok||L>LMAX) continue;
      for(int orient=0;orient<2;orient++){
        int id[20],k=0; for(int v=0;v<n;v++) if(v!=x) id[v]=k++; K=k; bn=k+6; memset(B,0,sizeof B);
        for(int v=0;v<n;v++) if(v!=x) for(int w=0;w<n;w++) if(w!=x&&(adj[v]>>w&1)) B[id[v]]|=1u<<id[w];
        for(int a=0;a<6;a++) for(int b=0;b<6;b++) if(a!=b) B[k+a]|=1u<<(k+b);
        #define E(a,b) B[a]|=1u<<(b); B[b]|=1u<<(a);
        E(id[orient?x2:x1],k+0) E(id[orient?x1:x2],k+1) E(id[y],k+2) E(id[y],k+3) E(id[y2],k+4) E(id[y2],k+5)
        BFULL=(1u<<bn)-1; bad=0; nint=0; tested++; bdfs(0,1u,0);
        if(!bad&&nint>0){ good[L][type]++; if(shown[L][type]<show){ shown[L][type]++; printf("GOOD L=%d type=%c n=%d x=%d y=%d y2=%d orient=%d cycles=%d chords:",L,"ABC"[type],n,x,y,y2,orient,nint); for(int i=0;i<nc;i++)printf(" %d-%d",cu[i],cv[i]); printf("  degs:"); for(int i=0;i<n;i++)printf("%d",deg[i]); printf("\n"); } }
      } } } }
static int pu[200],pv[200],np;
static void rec(int i){ test();
  for(int k=i;k<np;k++){ int u=pu[k],v=pv[k]; if(deg[u]>=4||deg[v]>=4) continue;
    long long h=hpaths(u,v,FULL,1);
    if(h==0){ adj[u]|=1u<<v;adj[v]|=1u<<u;deg[u]++;deg[v]++; cu[nc]=u;cv[nc]=v;nc++; rec(k+1); nc--; adj[u]&=~(1u<<v);adj[v]&=~(1u<<u);deg[u]--;deg[v]--; } } }
int main(int c,char**v){ n=atoi(v[1]); show=c>2?atoi(v[2]):3; LMAX=c>3?atoi(v[3]):4; if(LMAX>15)LMAX=15; FULL=(1u<<n)-1;
  for(int i=0;i<n;i++){ adj[i]=(1u<<((i+1)%n))|(1u<<((i+n-1)%n)); deg[i]=2; }
  for(int u=0;u<n;u++)for(int w=u+2;w<n;w++){ if(u==0&&w==n-1)continue; pu[np]=u;pv[np]=w;np++; }
  rec(0); printf("n=%d UH=%lld tested=%lld\n",n,nUH,tested);
  for(int L=0;L<=LMAX;L++) printf("  leftover %d: type A %lld  B %lld  C %lld\n",L,good[L][0],good[L][1],good[L][2]); }
