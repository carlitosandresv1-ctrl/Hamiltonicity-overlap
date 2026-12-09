/* For every one-stretch side X (P=0..m-1, stretch j,j+1, 2-factor F with F∩P={s}):
   Ns = #Ham 0->m-1 paths containing s, N0 = # avoiding s,
   Na = #Ham 0->m-1 paths of X-a, Nb = same for X-b  (a=j,b=j+1).
   hp(X)=Ns+N0, hp(X/s)=Ns+Na+Nb (when a,b have no common neighbour). */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
typedef unsigned int u32;
static int m,j,need[32]; static u32 F[32],G[32];
static long long cnt; static u32 FULL;
static void dfs(int v,u32 vis){ if(vis==FULL){cnt+=(v==m-1);return;} u32 c=G[v]&~vis; if(v==m-1)return;
  while(c){int w=__builtin_ctz(c);c&=c-1; dfs(w,vis|1u<<w);} }
static long long hp(u32 removed){ if(removed&1u||removed>>(m-1)&1) return 0; FULL=((1u<<m)-1); cnt=0; dfs(0,1u|removed); return cnt; }
static long long tot; 
#define MAXK 12
static long long tab[MAXK+1][MAXK+1]; /* [min(N0,K)][min(Na+Nb,K)] restricted Ns==1 */
static long long tabh[MAXK+1][MAXK+1]; /* [min(hpX,K)][min(hpX/s,K)] all, simple contraction only */
static long long par[2][2];
static void process(void){ tot++;
  for(int i=0;i<m;i++){G[i]=F[i]; if(i>0)G[i]|=1u<<(i-1); if(i<m-1)G[i]|=1u<<(i+1);}
  int a=j,b=j+1; long long all=hp(0);
  G[a]&=~(1u<<b); G[b]&=~(1u<<a); long long N0=hp(0); G[a]|=1u<<b; G[b]|=1u<<a;
  long long Ns=all-N0, Na=hp(1u<<a), Nb=hp(1u<<b);
  int common = (G[a]&G[b])!=0;
  long long c=Na+Nb; par[N0&1][c&1]++;
  if(Ns==1) tab[N0>MAXK?MAXK:N0][c>MAXK?MAXK:c]++;
  if(!common){ long long h=all,q=Ns+c; tabh[h>MAXK?MAXK:h][q>MAXK?MAXK:q]++; }
  if(N0==0 && c>0 && Ns<=2){ printf("EX m=%d j=%d Ns=%lld Na=%lld Nb=%lld common=%d F=",m,j,Ns,Na,Nb,common);
    for(int x=0;x<m;x++)for(int y=x+1;y<m;y++)if(F[x]>>y&1)printf(" %d-%d",x,y); printf("\n"); }
}
static int Padj(int x,int y){int d=x-y;return d==1||d==-1;}
static void gen(int v,int lo){ while(v<m&&need[v]==0){v++;lo=0;} if(v==m){process();return;}
  for(int w=(lo>v+1?lo:v+1);w<m;w++){ if(need[w]==0||Padj(v,w)||(F[v]>>w&1))continue;
    F[v]|=1u<<w;F[w]|=1u<<v;need[v]--;need[w]--; gen(v,w+1); F[v]&=~(1u<<w);F[w]&=~(1u<<v);need[v]++;need[w]++; } }
int main(int c,char**v){ m=atoi(v[1]);
  for(j=0;j<=m-2;j++){ memset(F,0,sizeof F); for(int i=0;i<m;i++)need[i]=2; F[j]|=1u<<(j+1);F[j+1]|=1u<<j;need[j]--;need[j+1]--; gen(0,0);}
  printf("m=%d sides=%lld\nparity [N0][Na+Nb]: %lld %lld / %lld %lld\n",m,tot,par[0][0],par[0][1],par[1][0],par[1][1]);
  printf("Ns==1: rows N0, cols Na+Nb (cap %d)\n",MAXK); for(int i=0;i<=MAXK;i++){int nz=0;for(int k=0;k<=MAXK;k++)nz|=tab[i][k]!=0; if(!nz)continue; printf("N0=%2d:",i);for(int k=0;k<=MAXK;k++)printf(" %lld",tab[i][k]);printf("\n");}
  printf("all (no common nbr): rows hp(X), cols hp(X/s)\n"); for(int i=0;i<=MAXK;i++){int nz=0;for(int k=0;k<=MAXK;k++)nz|=tabh[i][k]!=0; if(!nz)continue; printf("hp=%2d:",i);for(int k=0;k<=MAXK;k++)printf(" %lld",tabh[i][k]);printf("\n");}
}
