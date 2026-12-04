/* Internal modifications of a one-stretch side X (P=0..m-1, x=0,y=m-1, stretch s=ab, a=j,b=j+1, 1<=j<=m-3).
   State vector: Ns,N0 (Ham x-y paths with/without s), pab,pxa,pxb,pya,pyb (Ham paths),
   c1={x..y,a..b}, c2={x..a,y..b}, c3={x..b,y..a} (covers by two paths), hc = Ham cycles of X.
   Operations:
     A  apex z ~ x,y,a,b (4-regular):         HC = hp+pab+pxa+pxb+pya+pyb
     B  add edge xy (if absent; a,b ports):   HC = hc+hp ; hp_ab = pab+c2+c3
     C1 add xa,yb (if absent; 4-regular):     HC = hc+pxa+pyb+c1+c3
     C2 add xb,ya (if absent; 4-regular):     HC = hc+pxb+pya+c1+c2
*/
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
typedef unsigned int u32;
static int m,j,need[32]; static u32 F[32],G[32],FULL;
static long long cnt; static int T1,R,T2;
static void dfs2(int v,u32 vis){ if(vis==FULL){cnt+=(v==T2);return;} if(v==T2)return; u32 c=G[v]&~vis;
  while(c){int w=__builtin_ctz(c);c&=c-1; dfs2(w,vis|1u<<w);} }
static void dfs1(int v,u32 vis){ if(v==T1){ if(R<0){cnt+=(vis==FULL);} else if(!(vis>>R&1)&&!(vis>>T2&1)) dfs2(R,vis|1u<<R); return;}
  u32 c=G[v]&~vis; if(R>=0) c&=~(1u<<R)&~(1u<<T2)|(1u<<T1); 
  while(c){int w=__builtin_ctz(c);c&=c-1; dfs1(w,vis|1u<<w);} }
static long long path(int p,int q){ R=-1;T1=q;cnt=0;dfs1(p,1u<<p);return cnt; }
static long long cover(int p,int q,int r,int t){ R=r;T1=q;T2=t;cnt=0;dfs1(p,1u<<p);return cnt; }
static long long hcyc(void){ /* Ham cycles: through vertex 0, pairs of nbrs */ long long tot=0; u32 nb=G[0];
  for(int u=1;u<m;u++) if(nb>>u&1) for(int w=u+1;w<m;w++) if(nb>>w&1){ /* path u..w in X-0 */
     u32 save=G[0]; R=-1;T1=w;cnt=0; /* forbid 0 by marking visited */ dfs1(u,(1u<<u)|1u); tot+=cnt; (void)save; }
  return tot; }
#define K 16
static long long tot, seen[2][1<<11];
static long long tabB[2][K+1][K+1]; /* nonadjacent ports: [hp][hc] */
static long long minv[2][8][K+1]; /* per adjacency, op, hp -> min count */
static long long tabab[K+1][K+1];
static void upd(int adj,int op,long long hp,long long v){ int h=hp>K?K:hp; if(minv[adj][op][h]<0||v<minv[adj][op][h])minv[adj][op][h]=v; }
static void process(void){ tot++;
  for(int i=0;i<m;i++){G[i]=F[i]; if(i>0)G[i]|=1u<<(i-1); if(i<m-1)G[i]|=1u<<(i+1);}
  int x=0,y=m-1,a=j,b=j+1; int adj=(G[x]>>y)&1;
  long long hp=path(x,y);
  G[a]&=~(1u<<b); G[b]&=~(1u<<a); long long N0=path(x,y); G[a]|=1u<<b; G[b]|=1u<<a; long long Ns=hp-N0;
  long long pab=path(a,b),pxa=path(x,a),pxb=path(x,b),pya=path(y,a),pyb=path(y,b);
  long long c1=cover(x,y,a,b),c2=cover(x,a,y,b),c3=cover(x,b,y,a),hc=hcyc();
  long long v[10]={Ns,N0,pab,pxa,pxb,pya,pyb,c1,c2,c3}; int bits=1; for(int i=0;i<10;i++) bits|=(int)(v[i]&1)<<(i+1);
  /* hc parity kept separately: fold into bit by xor? use second array index for hc parity */
  seen[hc&1][bits]++;
  long long A=hp+pab+pxa+pxb+pya+pyb; upd(adj,0,hp,A);
  upd(adj,1,hp,hc); upd(adj,2,hp,pab+c2+c3);
  if(!(G[x]>>a&1)&&!(G[y]>>b&1)) upd(adj,3,hp,hc+pxa+pyb+c1+c3);
  if(!(G[x]>>b&1)&&!(G[y]>>a&1)) upd(adj,4,hp,hc+pxb+pya+c1+c2);
  upd(adj,5,hp,c1); upd(adj,6,hp,pxa+pxb+pya+pyb); upd(adj,7,hp,pab);
  if(!adj) tabB[0][hp>K?K:hp][hc>K?K:hc]++; else tabB[1][hp>K?K:hp][hc>K?K:hc]++;
}
static int Padj(int x,int y){int d=x-y;return d==1||d==-1;}
static void gen(int v,int lo){ while(v<m&&need[v]==0){v++;lo=0;} if(v==m){process();return;}
  for(int w=(lo>v+1?lo:v+1);w<m;w++){ if(need[w]==0||Padj(v,w)||(F[v]>>w&1))continue;
    F[v]|=1u<<w;F[w]|=1u<<v;need[v]--;need[w]--; gen(v,w+1); F[v]&=~(1u<<w);F[w]&=~(1u<<v);need[v]++;need[w]++; } }
int main(int c,char**v){ m=atoi(v[1]); FULL=(1u<<m)-1; memset(minv,-1,sizeof minv);
  for(j=1;j<=m-3;j++){ memset(F,0,sizeof F); for(int i=0;i<m;i++)need[i]=2; F[j]|=1u<<(j+1);F[j+1]|=1u<<j;need[j]--;need[j+1]--; gen(0,0);}
  printf("m=%d sides(interior stretch)=%lld\n",m,tot);
  const char*nm[8]={"A apex HC","hc(X)","B hp_ab(X+xy)","C1 HC(X+xa+yb)","C2 HC(X+xb+ya)","c1 cover{xy,ab}","crossed paths","pab"};
  for(int ad=0;ad<2;ad++){ printf("ports %s: min of each quantity by hp (hp=1..%d+)\n",ad?"adjacent":"nonadjacent",K);
    for(int op=0;op<8;op++){ printf("  %-18s",nm[op]); for(int h=1;h<=K;h++){ if(minv[ad][op][h]<0)printf("  ."); else printf(" %2lld",minv[ad][op][h]);} printf("\n"); } }
  for(int ad=0;ad<2;ad++){ printf("ports %s: rows hp, cols hc(X) 0..%d+\n",ad?"adjacent":"nonadjacent",K);
    for(int h=0;h<=K;h++){int nz=0;for(int k=0;k<=K;k++)nz|=tabB[ad][h][k]!=0; if(!nz)continue; printf("hp=%2d:",h);for(int k=0;k<=K;k++)printf(" %lld",tabB[ad][h][k]);printf("\n");} }
  /* GF(2) relations among (1,Ns,N0,pab,pxa,pxb,pya,pyb,c1,c2,c3,hc) */
  const char*vn[12]={"1","Ns","N0","pab","pxa","pxb","pya","pyb","c1","c2","c3","hc"};
  printf("GF(2) relations holding on all sides:\n"); int nrel=0;
  for(int f=1;f<(1<<12);f++){ int ok=1; for(int h=0;h<2&&ok;h++)for(int s=0;s<(1<<11)&&ok;s++) if(seen[h][s]){ int vec=s|(h<<11); if(__builtin_parity(vec&f)) ok=0; }
    if(ok){ nrel++; printf("  "); for(int i=0;i<12;i++) if(f>>i&1) printf("%s ",vn[i]); printf("= 0\n"); } }
  printf("relations: %d\n",nrel);
}
