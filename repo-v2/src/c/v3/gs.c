/* Tester: fixed host graph, families of generalised splices with abstract weak (or BDP-strong) pieces.
   stdin: n m, m edges, then queries: k, then k lines "x a b y y2" (a,b = cycle neighbours of x; pole u1->a, w1->b,
   u2,w2->y, u3,w3->y2).  Output per query: "good <cycles>" (cycles counted in both directions), "bad", or
   "invalid".  k=0 counts Hamilton cycles of the host.  STRONG=1: BDP-strong piece.
   "invalid" (added 2026-12-07): some pole is attached to a deleted vertex (e.g. two deleted vertices adjacent on
   the cycle).  The model does not cover that case (it would need an edge between poles of two pieces); before
   this check such queries were evaluated as if the deleted vertex were still there, and the answer meant nothing. */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
typedef unsigned long long u64;
static int n; static u64 adj[64]; static int STRONG;
static int kp, bad; static long long ncyc; static int mate[8][6], nsegs[8], att[8][6]; static u64 XS,HVIS; static int startv,nhost;
static int piece_state(int q){ int*m=mate[q]; int nseg=nsegs[q];
  if(nseg==1) return m[0]==1?1:0;
  if(STRONG){ if(nseg==3) return 2; if(nseg==2){ int U=0; for(int p=0;p<6;p++) if(m[p]>=0) U|=1<<p; return (U==0x0f||U==0x33)?2:0; } return 0; }
  if(nseg==2){ int used[3]={0,0,0}; for(int p=0;p<6;p++) if(m[p]>=0) used[p/2]++;
    for(int t=0;t<3;t++) if(used[t]==1) return 0;
    for(int p=0;p<6;p+=2) if(m[p]>=0&&m[p]%2!=0) return 0; return 2; }
  if(nseg==3){ if(m[1]==2&&m[3]==4&&m[5]==0) return 0; int v=0,steps=0; do{ v=m[v]; v^=1; steps++; }while(v!=0&&steps<10); return steps==3?2:0; }
  return 0; }
static void closed(void){ for(int q=0;q<kp;q++) if(nsegs[q]==0) return; ncyc++; int allint=1,zero=0;
  for(int q=0;q<kp;q++){int s=piece_state(q); if(s==2)zero=1; if(s!=1)allint=0;} if(!allint&&!zero) bad=1; }
static void adfs(int v,int cntv){ if(bad)return;
  if(cntv==nhost){ if(adj[v]>>startv&1) closed();
    for(int q=0;q<kp&&!bad;q++) for(int p=0;p<6;p++) if(att[q][p]==v&&mate[q][p]<0) for(int p2=0;p2<6;p2++) if(p2!=p&&mate[q][p2]<0&&att[q][p2]==startv){ mate[q][p]=p2;mate[q][p2]=p;nsegs[q]++; closed(); mate[q][p]=mate[q][p2]=-1;nsegs[q]--; }
    return; }
  u64 c=adj[v]&~XS&~HVIS; while(c){int w=__builtin_ctzll(c);c&=c-1; HVIS|=1ull<<w; adfs(w,cntv+1); HVIS&=~(1ull<<w); if(bad)return; }
  for(int q=0;q<kp;q++) for(int p=0;p<6;p++) if(att[q][p]==v&&mate[q][p]<0) for(int p2=0;p2<6;p2++) if(p2!=p&&mate[q][p2]<0){ int w=att[q][p2]; if(HVIS>>w&1) continue;
      mate[q][p]=p2;mate[q][p2]=p;nsegs[q]++; HVIS|=1ull<<w; adfs(w,cntv+1); HVIS&=~(1ull<<w); mate[q][p]=mate[q][p2]=-1;nsegs[q]--; if(bad)return; } }
int main(void){ int m; STRONG=getenv("STRONG")!=0; if(scanf("%d %d",&n,&m)!=2) return 1; for(int i=0;i<m;i++){int a,b; scanf("%d %d",&a,&b); adj[a]|=1ull<<b; adj[b]|=1ull<<a;}
  int k; while(scanf("%d",&k)==1){ XS=0; kp=k; for(int q=0;q<k;q++){ int x,a,b,y,y2; scanf("%d %d %d %d %d",&x,&a,&b,&y,&y2); XS|=1ull<<x; att[q][0]=a;att[q][1]=b;att[q][2]=att[q][3]=y;att[q][4]=att[q][5]=y2; for(int p=0;p<6;p++)mate[q][p]=-1; nsegs[q]=0; }
    { int inv=0; for(int q=0;q<k;q++) for(int p=0;p<6;p++) if(XS>>att[q][p]&1) inv=1; if(inv){ printf("invalid\n"); fflush(stdout); continue; } }
    nhost=n-k; startv=0; while(XS>>startv&1) startv++; bad=0; ncyc=0; HVIS=1ull<<startv;
    if(k==0){ /* plain count: closed() needs kp=0 */ }
    adfs(startv,1); if(bad) printf("bad\n"); else printf("good %lld\n",ncyc); fflush(stdout); } }
