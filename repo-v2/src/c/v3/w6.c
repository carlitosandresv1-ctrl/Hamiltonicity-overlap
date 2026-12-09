/* Uniquely Hamiltonian graphs with max degree 4 and weight 6: degree patterns.
   Pattern G: one vertex z of degree 2 whose two neighbours have degree 4, four vertices of degree 3, rest 4
   (then G - z has a unique Hamilton path between two cubic vertices and four further cubic vertices).
   Usage: w6 n.  Second output line (added 2026-12-07): number of UH graphs by weight (all weights). */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
typedef unsigned int u32;
static int n; static u32 adj[20],FULL; static int deg[20]; static int cu[200],cv[200],nc;
static long long cnt; static int T, lim; static long long nUH,w6,pat[4],generic,shown,whist[100];
static void dfsP(int v,u32 vis,u32 all){ if(cnt>=lim)return; if(vis==all){cnt+=(v==T);return;} if(v==T)return; u32 c=adj[v]&~vis&all; while(c){int w=__builtin_ctz(c);c&=c-1;dfsP(w,vis|1u<<w,all);} }
static long long hpaths(int a,int b,u32 all,int L){ cnt=0;T=b;lim=L; dfsP(a,1u<<a,all); return cnt; }
static void test(void){ nUH++; int W=0,n2=0,n3=0; for(int i=0;i<n;i++){ W+=4-deg[i]; n2+=deg[i]==2; n3+=deg[i]==3; } whist[W]++; if(W!=6) return; w6++; pat[n2]++;
  if(n2==1){ int z=0; while(deg[z]!=2) z++; int a=(z+1)%n,b=(z+n-1)%n; if(deg[a]==4&&deg[b]==4){ generic++; 
      /* cubic vertices pairwise non-adjacent on the cycle? */
      int adjpairs=0; for(int i=0;i<n;i++) if(deg[i]==3&&deg[(i+1)%n]==3) adjpairs++;
      if(shown<3){ shown++; printf("GENERIC n=%d z=%d cubic-adjacent-pairs=%d chords:",n,z,adjpairs); for(int i=0;i<nc;i++)printf(" %d-%d",cu[i],cv[i]); printf("  degs:"); for(int i=0;i<n;i++)printf("%d",deg[i]); printf("\n"); } } } }
static int pu[200],pv[200],np;
static void rec(int i){ test(); for(int k=i;k<np;k++){ int u=pu[k],v=pv[k]; if(deg[u]>=4||deg[v]>=4) continue; long long h=hpaths(u,v,FULL,1);
    if(h==0){ adj[u]|=1u<<v;adj[v]|=1u<<u;deg[u]++;deg[v]++; cu[nc]=u;cv[nc]=v;nc++; rec(k+1); nc--; adj[u]&=~(1u<<v);adj[v]&=~(1u<<u);deg[u]--;deg[v]--; } } }
int main(int c,char**v){ n=atoi(v[1]); FULL=(1u<<n)-1; for(int i=0;i<n;i++){ adj[i]=(1u<<((i+1)%n))|(1u<<((i+n-1)%n)); deg[i]=2; }
  for(int u=0;u<n;u++)for(int w=u+2;w<n;w++){ if(u==0&&w==n-1)continue; pu[np]=u;pv[np]=w;np++; }
  rec(0); printf("n=%d weight-6 UH graphs=%lld by number of degree-2 vertices: 0:%lld 1:%lld 2:%lld 3:%lld ; pattern (2 with nbrs of degree 4, 3,3,3,3)=%lld\n",n,w6,pat[0],pat[1],pat[2],pat[3],generic);
  printf("n=%d UH graphs (labelled, cycle fixed)=%lld by weight:",n,nUH); for(int w=0;w<100;w++) if(whist[w]) printf(" %d:%lld",w,whist[w]); printf("\n"); }
