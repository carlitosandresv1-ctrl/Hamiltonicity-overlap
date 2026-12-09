/* Search for hosts of a generalised splice (two attachment vertices).
   G = cycle 0..n-1 plus chords, max degree 4, uniquely Hamiltonian.
   Site: x of degree 4 with cycle nbrs x1,x2 and off-cycle nbrs y,y2, both of degree 3.
   Conditions: N(y): G-y not Hamiltonian; N(y2); N(y,y2): G-y-y2 not Hamiltonian;
               M: G-x has no cover by two disjoint paths with ends {x1,x2,y,y2}. */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
typedef unsigned int u32;
static int n; static u32 adj[20],FULL; static int deg[20];
static int cu[200],cv[200],nc; static long long nUH,nsite,ngraphsWithSite; static int show,shown;
static long long cnt; static int T, lim;
static void dfsP(int v,u32 vis,u32 all){ if(cnt>=lim)return; if(vis==all){cnt+=(v==T);return;} if(v==T)return; u32 c=adj[v]&~vis&all; while(c){int w=__builtin_ctz(c);c&=c-1;dfsP(w,vis|1u<<w,all);} }
static long long hpaths(int a,int b,u32 all,int L){ cnt=0;T=b;lim=L; dfsP(a,1u<<a,all); return cnt; }
static int hamiltonian_count(u32 all,int L){ /* number of HC in induced subgraph 'all', capped */
  int s=__builtin_ctz(all); long long tot=0; u32 nb=adj[s]&all;
  for(int u=0;u<n;u++) if(nb>>u&1) for(int w=u+1;w<n;w++) if(nb>>w&1){ tot+=hpaths(u,w,all&~(1u<<s),L); if(tot>=L) return (int)tot; }
  return (int)tot; }
/* two-path cover of 'all' with path a..b and c..d */
static int found; static int C2,D2;
static void dfsQ(int v,u32 vis,u32 all,int tgt,int stage){ if(found)return;
  if(v==tgt){ if(stage==0){ if(!(vis>>C2&1)&&!(vis>>D2&1)) dfsQ(C2,vis|1u<<C2,all,D2,1); } else if(vis==all) found=1; return; }
  u32 c=adj[v]&~vis&all; if(stage==0) c&=~(1u<<C2)&~(1u<<D2);
  while(c){int w=__builtin_ctz(c);c&=c-1;dfsQ(w,vis|1u<<w,all,tgt,stage);} }
static int cover2(int a,int b,int c,int d,u32 all){ found=0;C2=c;D2=d; dfsQ(a,1u<<a,all,b,0); return found; }
static void test(void){ nUH++; int any=0;
  for(int x=0;x<n;x++) if(deg[x]==4){ int x1=(x+n-1)%n,x2=(x+1)%n; u32 off=adj[x]&~(1u<<x1)&~(1u<<x2); int y=__builtin_ctz(off); int y2=__builtin_ctz(off&(off-1));
    if(deg[y]!=3||deg[y2]!=3) continue;
    if(hamiltonian_count(FULL&~(1u<<y),1)) continue; if(hamiltonian_count(FULL&~(1u<<y2),1)) continue;
    if(hamiltonian_count(FULL&~(1u<<y)&~(1u<<y2),1)) continue;
    u32 all=FULL&~(1u<<x);
    if(cover2(x1,x2,y,y2,all)||cover2(x1,y,x2,y2,all)||cover2(x1,y2,x2,y,all)) continue;
    nsite++; any=1;
    if(shown<show){ shown++; printf("SITE n=%d x=%d y=%d y2=%d chords:",n,x,y,y2); for(int i=0;i<nc;i++)printf(" %d-%d",cu[i],cv[i]); printf("  degs:"); for(int i=0;i<n;i++)printf("%d",deg[i]); printf("\n"); }
  }
  ngraphsWithSite+=any; }
static int pu[200],pv[200],np;
static void rec(int i){ test();
  for(int k=i;k<np;k++){ int u=pu[k],v=pv[k]; if(deg[u]>=4||deg[v]>=4) continue;
    adj[u]|=1u<<v;adj[v]|=1u<<u;deg[u]++;deg[v]++;
    /* new HCs must use the chord uv: count Ham paths u->v */
    adj[u]&=~(1u<<v);adj[v]&=~(1u<<u); long long h=hpaths(u,v,FULL,1); adj[u]|=1u<<v;adj[v]|=1u<<u;
    if(h==0){ cu[nc]=u;cv[nc]=v;nc++; rec(k+1); nc--; }
    adj[u]&=~(1u<<v);adj[v]&=~(1u<<u);deg[u]--;deg[v]--; } }
int main(int c,char**v){ n=atoi(v[1]); show=c>2?atoi(v[2]):5; FULL=(1u<<n)-1;
  for(int i=0;i<n;i++){ adj[i]=(1u<<((i+1)%n))|(1u<<((i+n-1)%n)); deg[i]=2; }
  for(int u=0;u<n;u++)for(int w=u+2;w<n;w++){ if(u==0&&w==n-1)continue; pu[np]=u;pv[np]=w;np++; }
  rec(0); printf("n=%d UH graphs (labelled, cycle fixed)=%lld graphs with a site=%lld sites=%lld\n",n,nUH,ngraphsWithSite,nsite); }
