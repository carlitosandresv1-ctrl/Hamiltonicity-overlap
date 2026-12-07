/* General attachment of one piece with the profile of a rigid pair with pattern {1,1,1}.
   Host G: cycle 0..n-1 + chords, max degree 4, uniquely Hamiltonian.
   Operation: delete a cycle edge ab (mode E) or a vertex x with cycle nbrs a,b (mode V); attach pole u1 to a and
   w1 to b; attach the poles u2,w2,u3,w3 to any host vertices with spare degree (final degree <= 4).
   H = u1 w1 A u2 w2 B u3 w3 C.  The piece is abstract: a Hamilton cycle crosses it in segments (entry pole,
   exit pole); the state is the pairing of the exit poles.  Allowed: the intended state (one segment u1..w1) and
   the states that rigidity forces to be empty (two segments {u_i u_j | w_i w_j}; three segments forming with the
   stretches a single 6-cycle other than H's).  Reports good sites with leftover weight <= LMAX.
   CHECK=1 compares the abstract search with an explicit K6 on the poles. */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
typedef unsigned long long u64; typedef unsigned int u32;
static int n; static u32 adj[20],FULL; static int deg[20];
static int cu[200],cv[200],nc; static long long nUH,ntest,nfound,nzero,mism; static int show,LMAX,CHECK;
static long long cnt; static int T, lim;
static void dfsP(int v,u32 vis,u32 all){ if(cnt>=lim)return; if(vis==all){cnt+=(v==T);return;} if(v==T)return; u32 c=adj[v]&~vis&all; while(c){int w=__builtin_ctz(c);c&=c-1;dfsP(w,vis|1u<<w,all);} }
static long long hpaths(int a,int b,u32 all,int L){ cnt=0;T=b;lim=L; dfsP(a,1u<<a,all); return cnt; }
static u32 hadj[20]; static u32 LIVE; static int nlive, att[6], mate[6], nseg, bad, startv; static u32 HVIS; static long long ncyc,nzc;
static int state(int*m,int ns){ /* 1 intended, 2 forced-empty, 0 other */
  if(ns==1) return m[0]==1?1:0;
  if(ns==2){ int used[3]={0,0,0}; for(int p=0;p<6;p++) if(m[p]>=0) used[p/2]++;
    for(int t=0;t<3;t++) if(used[t]==1) return 0;
    for(int p=0;p<6;p+=2) if(m[p]>=0&&m[p]%2!=0) return 0;
    return 2; }
  if(ns==3){ if(m[1]==2&&m[3]==4&&m[5]==0) return 0;
    for(int p=0;p<6;p+=2) if(m[p]==p+1) return 0;
    int v=0,steps=0; do{ v=m[v]; v^=1; steps++; }while(v!=0&&steps<10);
    return steps==3?2:0; }
  return 0; }
static void closed(void){ if(nseg==0) return; ncyc++; int s=state(mate,nseg); if(s==0) bad=1; if(s==2) nzc++; }
static void adfs(int v,int cntv){ if(bad)return;
  if(cntv==nlive){ if(hadj[v]>>startv&1) closed();
    for(int p=0;p<6&&!bad;p++) if(att[p]==v&&mate[p]<0) for(int p2=0;p2<6;p2++) if(p2!=p&&mate[p2]<0&&att[p2]==startv){ mate[p]=p2;mate[p2]=p;nseg++; closed(); mate[p]=mate[p2]=-1;nseg--; }
    return; }
  u32 c=hadj[v]&~HVIS; while(c){int w=__builtin_ctz(c);c&=c-1; HVIS|=1u<<w; adfs(w,cntv+1); HVIS&=~(1u<<w); if(bad)return; }
  for(int p=0;p<6;p++) if(att[p]==v&&mate[p]<0) for(int p2=0;p2<6;p2++) if(p2!=p&&mate[p2]<0){ int w=att[p2]; if(HVIS>>w&1) continue;
      mate[p]=p2;mate[p2]=p;nseg++; HVIS|=1u<<w; adfs(w,cntv+1); HVIS&=~(1u<<w); mate[p]=mate[p2]=-1;nseg--; if(bad)return; } }
static int abstract_test(void){ for(int p=0;p<6;p++) mate[p]=-1; nseg=0; bad=0; ncyc=0; nzc=0; startv=__builtin_ctz(LIVE); HVIS=1u<<startv; adfs(startv,1); return !bad&&ncyc>0; }
/* explicit K6 check */
static u32 B[32]; static int bn,K; static u32 BFULL; static int kbad, path[32], id[20]; static long long kcyc;
static void kdfs(int v,u32 vis,int d){ if(kbad)return; path[d]=v;
  if(vis==BFULL){ if((B[v]&1u)&&v>path[1]){ kcyc++; int m[6]; for(int i=0;i<6;i++)m[i]=-1; int ns=0; int s=0; while(path[s]>=K)s++;
      int i=1; int ok=1; while(i<=bn){ int u=path[(s+i)%bn]; if(u>=K){ int j=i; while(path[(s+j+1)%bn]>=K) j++; int b=path[(s+j)%bn]; if(u==b){ok=0;break;} m[u-K]=b-K; m[b-K]=u-K; ns++; i=j+1; } else i++; }
      if(!ok||state(m,ns)==0) kbad=1; } return; }
  u32 c=B[v]&~vis; while(c){int w=__builtin_ctz(c);c&=c-1; kdfs(w,vis|1u<<w,d+1);} }
static int k6_test(void){ int k=0; for(int v=0;v<n;v++) if(LIVE>>v&1) id[v]=k++; K=k; bn=k+6; memset(B,0,sizeof B);
  for(int v=0;v<n;v++) if(LIVE>>v&1) for(int w=0;w<n;w++) if((hadj[v]>>w&1)) B[id[v]]|=1u<<id[w];
  for(int a=0;a<6;a++) for(int b=0;b<6;b++) if(a!=b) B[k+a]|=1u<<(k+b);
  for(int p=0;p<6;p++){ B[id[att[p]]]|=1u<<(k+p); B[k+p]|=1u<<id[att[p]]; }
  BFULL=(1u<<bn)-1; kbad=0; kcyc=0; kdfs(0,1u,0); return !kbad&&kcyc>0; }
static int cap[20]; static char mode; static int da,db,dx;
static void try_site(int L){ ntest++; int g=abstract_test();
  if(CHECK){ int g2=k6_test(); if(g!=g2){ mism++; if(mism<4) printf("MISMATCH abstract=%d k6=%d\n",g,g2); } }
  if(g){ nfound++; if(nzc) nzero++; if(nfound<=show||(nzc&&nzero<=show)){ printf("GOOD L=%d mode=%c %s n=%d ",L,mode,nzc?"USES-EMPTY-STATES":"",n); if(mode=='E')printf("edge=%d-%d",da,db); else printf("x=%d",dx); printf(" att=[%d %d | %d %d | %d %d] chords:",att[0],att[1],att[2],att[3],att[4],att[5]); for(int i=0;i<nc;i++)printf(" %d-%d",cu[i],cv[i]); printf("  degs:"); for(int i=0;i<n;i++)printf("%d",deg[i]); printf("\n"); fflush(stdout);} } }
static void assign(int p,int L){ if(p==6){ if(L<=LMAX) try_site(L); return; }
  for(int v=0;v<n;v++) if((LIVE>>v&1)&&cap[v]>0){ cap[v]--; att[p]=v; assign(p+1,L-1); cap[v]++; } }
static void test(void){ nUH++; int W=0; for(int i=0;i<n;i++) W+=4-deg[i]; if(W>LMAX+6) return;
  /* mode E: delete cycle edge i,i+1 */
  for(int i=0;i<n;i++){ int a=i,b=(i+1)%n; mode='E'; da=a; db=b; LIVE=FULL; nlive=n; for(int v=0;v<n;v++){hadj[v]=adj[v]; cap[v]=4-deg[v];}
    hadj[a]&=~(1u<<b); hadj[b]&=~(1u<<a); int tot=W; /* a,b lose the edge and gain a pole: unchanged */
    if(tot-4>LMAX||tot<4) continue;
    for(int o=0;o<2;o++){ att[0]=o?b:a; att[1]=o?a:b; assign(2,tot); } }
  /* mode V: delete vertex x */
  for(int x=0;x<n;x++){ int a=(x+n-1)%n,b=(x+1)%n; mode='V'; dx=x; LIVE=FULL&~(1u<<x); nlive=n-1; int tot=0;
    for(int v=0;v<n;v++){ hadj[v]=adj[v]&~(1u<<x); cap[v]=4-deg[v]+((adj[x]>>v)&1); if(v==a||v==b) cap[v]--; if(v!=x) tot+=cap[v]; }
    cap[x]=0; if(tot-4>LMAX||tot<4) continue;
    for(int o=0;o<2;o++){ att[0]=o?b:a; att[1]=o?a:b; assign(2,tot); } } }
static int pu[200],pv[200],np;
static void rec(int i){ test();
  for(int k=i;k<np;k++){ int u=pu[k],v=pv[k]; if(deg[u]>=4||deg[v]>=4) continue;
    long long h=hpaths(u,v,FULL,1);
    if(h==0){ adj[u]|=1u<<v;adj[v]|=1u<<u;deg[u]++;deg[v]++; cu[nc]=u;cv[nc]=v;nc++; rec(k+1); nc--; adj[u]&=~(1u<<v);adj[v]&=~(1u<<u);deg[u]--;deg[v]--; } } }
int main(int c,char**v){ n=atoi(v[1]); show=c>2?atoi(v[2]):5; LMAX=c>3?atoi(v[3]):4; CHECK=getenv("CHECK")!=0; FULL=(1u<<n)-1;
  for(int i=0;i<n;i++){ adj[i]=(1u<<((i+1)%n))|(1u<<((i+n-1)%n)); deg[i]=2; }
  for(int u=0;u<n;u++)for(int w=u+2;w<n;w++){ if(u==0&&w==n-1)continue; pu[np]=u;pv[np]=w;np++; }
  rec(0); printf("n=%d UH=%lld sites tested=%lld good(L<=%d)=%lld using forced-empty states=%lld%s",n,nUH,ntest,LMAX,nfound,nzero,CHECK?"":"\n"); if(CHECK) printf(" mismatches=%lld\n",mism); }
