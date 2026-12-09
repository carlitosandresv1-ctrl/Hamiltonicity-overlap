/* Several simultaneous generalised splices, pattern {1,1,1} (profile-aware).
   Host: cycle 0..n-1 + chords, max degree 4, uniquely Hamiltonian.
   Site = (x, y, y2, orient): delete x, add K6 on poles p0..p5 (u1,w1,u2,w2,u3,w3),
   edges a-p0, b-p1 ({a,b} = cycle nbrs of x), y-p2, y-p3, y2-p4, y2-p5.
   A Hamilton cycle is harmless if every piece is in the intended state, or some piece is in a state
   that rigidity forces to be empty.  A family of sites is good if all Hamilton cycles are harmless.
   Reports good families whose leftover weight (sum of 4-deg' over the remaining host vertices) is <= LMAX.
   Usage: host6 n [show] [LMAX] [WMAX]
   The search is RESTRICTED: (a) only sites that are good on their own are combined (single-site prefilter);
   (b) every site must be degree-feasible on its own, and so must every prefix of the family in the order of
   enumeration (not a monotone condition: deleting a chord neighbour lowers a degree).  Deleted vertices are
   pairwise non-adjacent and attachment vertices are not deleted.  host8.c (weak mode) is the same program with
   the options NOPRE=1 (drops (a)) and EXH=1 (drops (a) and (b)). */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
typedef unsigned long long u64; typedef unsigned int u32;
static int n; static u32 adj[20],FULL; static int deg[20];
static int cu[200],cv[200],nc; static long long nUH,nsingle,njoint,nfound; static int show,LMAX,WMAX;
static long long cnt; static int T, lim;
static void dfsP(int v,u32 vis,u32 all){ if(cnt>=lim)return; if(vis==all){cnt+=(v==T);return;} if(v==T)return; u32 c=adj[v]&~vis&all; while(c){int w=__builtin_ctz(c);c&=c-1;dfsP(w,vis|1u<<w,all);} }
static long long hpaths(int a,int b,u32 all,int L){ cnt=0;T=b;lim=L; dfsP(a,1u<<a,all); return cnt; }
typedef struct { int x,y,y2,o; } Site;
static int kp, bad; static long long ncyc;
static int mate[8][6], nsegs[8]; static int att[8][6]; static u32 XS, HVIS; static int startv, nhost;
static int piece_state(int q){ int*m=mate[q]; int nseg=nsegs[q];
  if(nseg==1) return m[0]==1?1:0;
  if(nseg==2){ int used[3]={0,0,0}; for(int p=0;p<6;p++) if(m[p]>=0) used[p/2]++;
    for(int t=0;t<3;t++) if(used[t]==1) return 0;
    for(int p=0;p<6;p+=2) if(m[p]>=0&&m[p]%2!=0) return 0;
    return 2; }
  if(nseg==3){ if(m[1]==2&&m[3]==4&&m[5]==0) return 0;
    int v=0,steps=0; do{ v=m[v]; v^=1; steps++; }while(v!=0&&steps<10);
    return steps==3?2:0; }
  return 0; }
static void closed(void){ for(int q=0;q<kp;q++) if(nsegs[q]==0) return; ncyc++; int allint=1,zero=0;
  for(int q=0;q<kp;q++){int s=piece_state(q); if(s==2)zero=1; if(s!=1)allint=0;} if(!allint&&!zero) bad=1; }
/* abstract search: host vertices are visited; a piece is crossed by segments (entry pole, exit pole) */
static void adfs(int v,int cntv){ if(bad)return;
  if(cntv==nhost){ if(adj[v]>>startv&1) closed(); 
    for(int q=0;q<kp&&!bad;q++) for(int p=0;p<6;p++) if(att[q][p]==v&&mate[q][p]<0) for(int p2=0;p2<6;p2++) if(p2!=p&&mate[q][p2]<0&&att[q][p2]==startv){ mate[q][p]=p2;mate[q][p2]=p;nsegs[q]++; closed(); mate[q][p]=mate[q][p2]=-1;nsegs[q]--; }
    return; }
  u32 c=adj[v]&~XS&~HVIS; while(c){int w=__builtin_ctz(c);c&=c-1; HVIS|=1u<<w; adfs(w,cntv+1); HVIS&=~(1u<<w); if(bad)return; }
  for(int q=0;q<kp;q++) for(int p=0;p<6;p++) if(att[q][p]==v&&mate[q][p]<0) for(int p2=0;p2<6;p2++) if(p2!=p&&mate[q][p2]<0){ int w=att[q][p2]; if(HVIS>>w&1) continue;
      mate[q][p]=p2;mate[q][p2]=p;nsegs[q]++; HVIS|=1u<<w; adfs(w,cntv+1); HVIS&=~(1u<<w); mate[q][p]=mate[q][p2]=-1;nsegs[q]--; if(bad)return; } }
static int build_and_test(Site*S,int k){ XS=0; for(int i=0;i<k;i++) XS|=1u<<S[i].x; kp=k; nhost=n-k;
  for(int q=0;q<k;q++){ int x=S[q].x,x1=(x+n-1)%n,x2=(x+1)%n; att[q][0]=S[q].o?x2:x1; att[q][1]=S[q].o?x1:x2; att[q][2]=att[q][3]=S[q].y; att[q][4]=att[q][5]=S[q].y2; for(int p=0;p<6;p++) mate[q][p]=-1; nsegs[q]=0; }
  startv=0; while(XS>>startv&1) startv++; bad=0; ncyc=0; HVIS=1u<<startv; adfs(startv,1); return !bad&&ncyc>0; }
static int leftover(Site*S,int k){ /* -1 if invalid */ u32 xs=0; for(int i=0;i<k;i++){ if(xs>>S[i].x&1) return -1; xs|=1u<<S[i].x; }
  for(int i=0;i<k;i++){ if(adj[S[i].x]&xs) return -1; if((xs>>S[i].y&1)||(xs>>S[i].y2&1)) return -1; }
  int L=0; for(int v=0;v<n;v++) if(!(xs>>v&1)){ int d=deg[v]; for(int i=0;i<k;i++){ int x=S[i].x; d-= (adj[x]>>v)&1; d+= (v==(x+1)%n||v==(x+n-1)%n); d+=2*(v==S[i].y||v==S[i].y2); } if(d>4) return -1; L+=4-d; }
  return L; }
#define MAXS 4000
static Site good[MAXS]; static int ng; static Site cur[8]; static int W;
static void report(int k,int L){ nfound++; if(nfound<=show||L<=2){ printf("FOUND L=%d k=%d n=%d cycles=%lld chords:",L,k,n,ncyc); for(int i=0;i<nc;i++)printf(" %d-%d",cu[i],cv[i]); printf("  degs:"); for(int i=0;i<n;i++)printf("%d",deg[i]); printf("  sites:"); for(int i=0;i<k;i++) printf(" (x=%d y=%d y2=%d o=%d)",cur[i].x,cur[i].y,cur[i].y2,cur[i].o); printf("\n"); fflush(stdout);} }
static void combine(int start,int k){ 
  if(k>=1){ int L=leftover(cur,k); if(L<0) return; if(L<=LMAX){ njoint++; if(build_and_test(cur,k)) report(k,L); } } /* k==1 is re-tested so that report() prints its own cycle count */
  if(k>=6) return;
  for(int i=start;i<ng;i++){ cur[k]=good[i]; if(leftover(cur,k+1)<0) continue; combine(i+1,k+1); } }
static void test(void){ nUH++; W=0; for(int i=0;i<n;i++) W+=4-deg[i]; if(W>WMAX) return; ng=0;
  for(int x=0;x<n;x++) for(int y=0;y<n;y++) if(y!=x) for(int y2=0;y2<n;y2++) if(y2!=x&&y2!=y) { Site s={x,y,y2,0}; 
      if(y>y2) continue; if(leftover(&s,1)<0) continue;
      for(int o=0;o<2;o++){ s.o=o; nsingle++; if(build_and_test(&s,1)&&ng<MAXS) good[ng++]=s; } }
  if(ng) combine(0,0); }
static int pu[200],pv[200],np;
static void rec(int i){ test();
  for(int k=i;k<np;k++){ int u=pu[k],v=pv[k]; if(deg[u]>=4||deg[v]>=4) continue;
    long long h=hpaths(u,v,FULL,1);
    if(h==0){ adj[u]|=1u<<v;adj[v]|=1u<<u;deg[u]++;deg[v]++; cu[nc]=u;cv[nc]=v;nc++; rec(k+1); nc--; adj[u]&=~(1u<<v);adj[v]&=~(1u<<u);deg[u]--;deg[v]--; } } }
int main(int c,char**v){ n=atoi(v[1]); show=c>2?atoi(v[2]):5; LMAX=c>3?atoi(v[3]):4; WMAX=c>4?atoi(v[4]):99; FULL=(1u<<n)-1;
  for(int i=0;i<n;i++){ adj[i]=(1u<<((i+1)%n))|(1u<<((i+n-1)%n)); deg[i]=2; }
  for(int u=0;u<n;u++)for(int w=u+2;w<n;w++){ if(u==0&&w==n-1)continue; pu[np]=u;pv[np]=w;np++; }
  rec(0); printf("n=%d UH=%lld single tests=%lld joint candidates=%lld found(L<=%d)=%lld\n",n,nUH,nsingle,njoint,LMAX,nfound); }
