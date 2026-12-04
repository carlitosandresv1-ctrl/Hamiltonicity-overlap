/* stdin: n s t forbid_u forbid_v (count paths; second count = those using edge forbid) then edges u v (0-based), -1 ends.
   Counts Hamilton paths s->t (if s==t: Hamilton cycles through vertex s, each counted once). Output: total using_marked */
#include <stdio.h>
#include <stdlib.h>
#define N 700
static int n,s,t,deg[N],adj[N][12],vis[N],mu,mv; static long long tot,usedm; static int nm; static long long cap=2000000000LL;
static int avail(int v,int cur){ int c=0; for(int i=0;i<deg[v];i++){int w=adj[v][i]; if(!vis[w]||w==cur)c++;} return c; }
static int cycmode,first;
static void dfs(int v,int cnt){
  if(cnt==n){ if(cycmode){ for(int i=0;i<deg[v];i++) if(adj[v][i]==s && v>first){tot++; if(nm)usedm++;} } else if(v==t){tot++; if(nm)usedm++;} return; }
  if(!cycmode && v==t) return;
  /* prune: neighbours of v that are unvisited with too few options */
  for(int i=0;i<deg[v];i++){int w=adj[v][i]; if(vis[w])continue;
     int need=(w==t&&!cycmode)?1:2; int a=avail(w,v); if(cycmode){ for(int k=0;k<deg[w];k++) if(adj[w][k]==s) a++; }
     if(a<need) return; }
  int forced=-1,nf=0;
  for(int i=0;i<deg[v];i++){int w=adj[v][i]; if(vis[w])continue; if(w==t&&!cycmode)continue;
     int a=avail(w,v)-1; if(cycmode){ for(int k=0;k<deg[w];k++) if(adj[w][k]==s) a++; }
     if(a<1){forced=w;nf++;} }
  if(nf>1) return;
  for(int i=0;i<deg[v];i++){int w=adj[v][i]; if(vis[w])continue; if(nf==1&&w!=forced)continue;
     int m=((v==mu&&w==mv)||(v==mv&&w==mu)); vis[w]=1; nm+=m; if(cnt==1&&cycmode)first=w; dfs(w,cnt+1); nm-=m; vis[w]=0; }
}
int main(){ if(scanf("%d %d %d %d %d",&n,&s,&t,&mu,&mv)!=5)return 1; int u,v;
  while(scanf("%d",&u)==1&&u>=0){ scanf("%d",&v); adj[u][deg[u]++]=v; adj[v][deg[v]++]=u; }
  cycmode=(s==t); vis[s]=1; dfs(s,1); printf("%lld %lld\n",tot,usedm); }
