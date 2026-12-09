/* Universal test for a generalised splice.  Host G: cycle 0..n-1 + chords, max degree 4, uniquely Hamiltonian.
   Operation: delete x (cycle nbrs x1,x2), add six poles p0..p5 forming K6 (universal piece: realises every
   traversal state), edges x1-p0, x2-p1, y-p2, y-p3, y2-p4, y2-p5.  The host is good for EVERY weak plugin
   iff the result has exactly 24 Hamilton cycles (the 4! Hamilton paths p0..p1 of K6).
   Reports good sites whose leftover weight L = sum(4-deg') over host vertices is <= LMAX. */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
typedef unsigned int u32;
static int n; static u32 adj[20],FULL; static int deg[20];
static int cu[200],cv[200],nc; static long long nUH; static int show,LMAX;
static long long cnt; static int T, lim;
static void dfsP(int v,u32 vis,u32 all){ if(cnt>=lim)return; if(vis==all){cnt+=(v==T);return;} if(v==T)return; u32 c=adj[v]&~vis&all; while(c){int w=__builtin_ctz(c);c&=c-1;dfsP(w,vis|1u<<w,all);} }
static long long hpaths(int a,int b,u32 all,int L){ cnt=0;T=b;lim=L; dfsP(a,1u<<a,all); return cnt; }
/* big graph */
static u32 B[32]; static int bn; static long long bc; static u32 BFULL; static int bstart;
static void bdfs(int v,u32 vis,int first){ if(bc>24)return; if(vis==BFULL){ if((B[v]>>bstart&1)&&v>first) bc++; return; }
  u32 c=B[v]&~vis; while(c){int w=__builtin_ctz(c);c&=c-1; bdfs(w,vis|1u<<w,first<0?w:first);} }
static long long good[8][3], tested; static int shown[8][3];
static void test(void){ nUH++; int W=0; for(int i=0;i<n;i++) W+=4-deg[i]; if(W>LMAX+6) return;
  for(int x=0;x<n;x++){ int x1=(x+n-1)%n,x2=(x+1)%n; int type=4-deg[x]; /* 0:A(deg4) 1:B 2:C */
    for(int y=0;y<n;y++) if(y!=x) for(int y2=y+1;y2<n;y2++) if(y2!=x){
      int L=0,ok=1; for(int v=0;v<n&&ok;v++) if(v!=x){ int d=deg[v]-((adj[x]>>v)&1)+(v==x1||v==x2)+2*(v==y||v==y2); if(d>4)ok=0; L+=4-d; }
      if(!ok||L>LMAX) continue;
      /* build */
      int id[20],k=0; for(int v=0;v<n;v++) if(v!=x) id[v]=k++; bn=k+6; memset(B,0,sizeof B);
      for(int v=0;v<n;v++) if(v!=x) for(int w=0;w<n;w++) if(w!=x&&(adj[v]>>w&1)) B[id[v]]|=1u<<id[w];
      for(int a=0;a<6;a++) for(int b=0;b<6;b++) if(a!=b) B[k+a]|=1u<<(k+b);
      #define E(a,b) B[a]|=1u<<(b); B[b]|=1u<<(a);
      E(id[x1],k+0) E(id[x2],k+1) E(id[y],k+2) E(id[y],k+3) E(id[y2],k+4) E(id[y2],k+5)
      BFULL=(1u<<bn)-1; bc=0; bstart=0; tested++; bdfs(0,1u,-1);
      if(bc==24){ good[L][type]++; if(shown[L][type]<show){ shown[L][type]++; printf("GOOD L=%d type=%c n=%d x=%d y=%d y2=%d chords:",L,"ABC"[type],n,x,y,y2); for(int i=0;i<nc;i++)printf(" %d-%d",cu[i],cv[i]); printf("  degs:"); for(int i=0;i<n;i++)printf("%d",deg[i]); printf("\n"); } }
    } } }
static int pu[200],pv[200],np;
static void rec(int i){ test();
  for(int k=i;k<np;k++){ int u=pu[k],v=pv[k]; if(deg[u]>=4||deg[v]>=4) continue;
    long long h=hpaths(u,v,FULL,1);
    if(h==0){ adj[u]|=1u<<v;adj[v]|=1u<<u;deg[u]++;deg[v]++; cu[nc]=u;cv[nc]=v;nc++; rec(k+1); nc--; adj[u]&=~(1u<<v);adj[v]&=~(1u<<u);deg[u]--;deg[v]--; } } }
int main(int c,char**v){ n=atoi(v[1]); show=c>2?atoi(v[2]):3; LMAX=c>3?atoi(v[3]):4; FULL=(1u<<n)-1;
  for(int i=0;i<n;i++){ adj[i]=(1u<<((i+1)%n))|(1u<<((i+n-1)%n)); deg[i]=2; }
  for(int u=0;u<n;u++)for(int w=u+2;w<n;w++){ if(u==0&&w==n-1)continue; pu[np]=u;pv[np]=w;np++; }
  rec(0); printf("n=%d UH=%lld tested=%lld\n",n,nUH,tested);
  for(int L=0;L<=LMAX;L++) printf("  leftover %d: type A %lld  B %lld  C %lld\n",L,good[L][0],good[L][1],good[L][2]); }
