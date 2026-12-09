/* Independent audit program (written from the problem statement, not from the repo code).
   Explicit model: every piece is a K6 on six pole vertices; all Hamilton cycles of the explicit graph are
   enumerated by brute force and the state of each piece is read off the cycle.
   Modes (argv[1]):
     uh  n                 : count UH hosts (cycle 0..n-1 + chords, maxdeg 4) with a FULL Hamilton-cycle count test,
                             weight histogram, degree patterns of weight-6 graphs
     fam n LMAX            : all families of generalised splices (x pairwise non-adjacent), JOINT degree check
     gen n LMAX            : general attachment of one piece (host7 semantics)
     stdin                 : gs-compatible query mode
   env PART/NPARTS: only process hosts with index%NPARTS==PART.  env ADJ=1: allow chord-adjacent deleted vertices. */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
typedef unsigned long long u64;

/* ------------------------------------------------------------ explicit checker */
static int N, NP; static u64 G[64]; static int pc[64], pl[64]; static int path[64];
static int badW, badS, badU, sawFW, sawFS, stopflag; static long long nHC, diffS, diffSall;
static int noearly;
static void addE(int a,int b){ G[a]|=1ULL<<b; G[b]|=1ULL<<a; }

/* weak piece: poles 0..5 = u1,w1,u2,w2,u3,w3 ; stretches (0,1),(2,3),(4,5) ; H pairs 1-2, 3-4, 5-0 */
static int forcedWeak(int ns,const int*mt){
  if(ns==2){ int c[3]={0,0,0}; for(int p=0;p<6;p++) if(mt[p]>=0) c[p/2]++;
    if(c[0]==1||c[1]==1||c[2]==1) return 0;
    for(int p=0;p<6;p++) if(mt[p]>=0 && ((mt[p]^p)&1)) return 0;   /* every segment joins two u's or two w's */
    return 1; }
  if(ns==3){ if(mt[1]==2&&mt[3]==4&&mt[5]==0) return 0;
    int seen=0,p=0; do{ seen|=1<<p; p=mt[p]; seen|=1<<p; p^=1; }while(p!=0);
    return seen==63; }
  return 0; }
/* strong piece G* (poles s,t,a,b,c,d = 0..5), unique Hamilton s-t path, ab and cd edges off it.
   TRUE forced-empty set: segments + (ab and/or cd) form one s-t path through everything. */
static int forcedStrongTrue(int ns,const int*mt){
  if(ns==2){ int U=0; for(int p=0;p<6;p++) if(mt[p]>=0) U|=1<<p;
    if(U==0x0f) return mt[0]!=1;      /* {s-t | a-b} is not forced */
    if(U==0x33) return mt[0]!=1;
    return 0; }
  if(ns==3) return !(mt[0]==1||mt[2]==3||mt[4]==5);
  return 0; }
static int forcedStrongRepo(int ns,const int*mt){
  if(ns==3) return 1;
  if(ns==2){ int U=0; for(int p=0;p<6;p++) if(mt[p]>=0) U|=1<<p; return U==0x0f||U==0x33; }
  return 0; }
static void process(void){
  int ns[8], mt[8][6]; for(int q=0;q<NP;q++){ ns[q]=0; for(int p=0;p<6;p++) mt[q][p]=-1; }
  for(int i=0;i<N;){ int v=path[i]; if(pc[v]<0){ i++; continue; } int q=pc[v], j=i; while(j+1<N&&pc[path[j+1]]==q) j++;
    int e=pl[v], x=pl[path[j]]; if(e==x){ fprintf(stderr,"one-vertex segment?\n"); exit(2); }
    if(mt[q][e]>=0||mt[q][x]>=0){ fprintf(stderr,"pole reused?\n"); exit(2); }
    mt[q][e]=x; mt[q][x]=e; ns[q]++; i=j+1; }
  nHC++; int allint=1,fw=0,fs=0,fr=0;
  for(int q=0;q<NP;q++){ if(ns[q]==0){ fprintf(stderr,"piece unvisited?\n"); exit(2);} if(!(ns[q]==1&&mt[q][0]==1)) allint=0;
    int a=forcedStrongTrue(ns[q],mt[q]), b=forcedStrongRepo(ns[q],mt[q]); if(a!=b) diffS++;
    fw|=forcedWeak(ns[q],mt[q]); fs|=a; fr|=b; }
  if(fs!=fr) diffSall++;
  if(allint) return;
  badU=1; if(fw) sawFW=1; else badW=1; if(fs) sawFS=1; else badS=1; }
/* CANON=1: inside a K6, the interior poles of a segment (those that are neither its entry nor its exit) must be
   visited in increasing order.  This keeps exactly one representative of each (entry, interior set, exit) and
   removes the 24-fold internal symmetry; verdicts are unchanged, cycle counts are divided accordingly. */
static int canon;
static void dfs2(int v,u64 vis,int d,int isentry,int lastint){
  if(d==N){ if(G[v]>>path[0]&1){ process(); if(!noearly&&badW&&badS) stopflag=1; } return; }
  u64 c=G[v]&~vis; while(c){ int w=__builtin_ctzll(c); c&=c-1; path[d]=w;
    if(pc[v]>=0&&pc[w]==pc[v]){ /* stay inside the piece: v becomes interior unless it is the entry */
      if(isentry) dfs2(w,vis|1ULL<<w,d+1,0,-1);
      else { if(pl[v]<lastint) continue; dfs2(w,vis|1ULL<<w,d+1,0,pl[v]); } }
    else dfs2(w,vis|1ULL<<w,d+1,1,-1);
    if(stopflag) return; } }
static void dfs(int v,u64 vis,int d){
  if(canon){ dfs2(v,vis,d,1,-1); return; }
  if(d==N){ if(G[v]>>path[0]&1){ process(); if(!noearly&&badW&&badS) stopflag=1; } return; }
  u64 c=G[v]&~vis; while(c){ int w=__builtin_ctzll(c); c&=c-1; path[d]=w; dfs(w,vis|1ULL<<w,d+1); if(stopflag) return; } }
/* host: nh vertices, adjacency hadj, deleted mask del, k pieces with attachments att[q][0..5] (host labels) */
static int hid[64];
static void explicit_test(int nh,const u64*hadj,u64 del,int k,int att[][6]){
  int m=0; for(int v=0;v<nh;v++) if(!(del>>v&1)) hid[v]=m++; else hid[v]=-1;
  N=m+6*k; NP=k; if(N>64){ fprintf(stderr,"too big\n"); exit(2);} memset(G,0,sizeof G);
  for(int i=0;i<N;i++){ pc[i]=-1; pl[i]=-1; }
  for(int v=0;v<nh;v++) if(hid[v]>=0) for(int w=v+1;w<nh;w++) if(hid[w]>=0&&(hadj[v]>>w&1)) addE(hid[v],hid[w]);
  for(int q=0;q<k;q++){ int b=m+6*q; for(int p=0;p<6;p++){ pc[b+p]=q; pl[b+p]=p; for(int p2=p+1;p2<6;p2++) addE(b+p,b+p2);
      if(att[q][p]>=1000){ addE(b+p,m+att[q][p]-1000); continue; }  /* pole-to-pole edge (stdin mode only): 1000+6*piece+pole */
      if(hid[att[q][p]]<0){ fprintf(stderr,"attach to deleted\n"); exit(2);} addE(b+p,hid[att[q][p]]); } }
  badW=badS=badU=sawFW=sawFS=stopflag=0; nHC=0; path[0]=0; dfs(0,1ULL,1); }

/* ------------------------------------------------------------ hosts */
static int n; static u64 hadj[64]; static int hdeg[64]; static int chU[100],chV[100],nch; static long long nUH;
static int hp[64];
static int hcnt, hlim;
static void hdfs(int v,u64 vis,int d){ if(hcnt>=hlim) return;
  if(d==n){ if((hadj[v]&1)&&hp[1]<v) hcnt++; return; }
  u64 c=hadj[v]&~vis; while(c){ int w=__builtin_ctzll(c); c&=c-1; hp[d]=w; hdfs(w,vis|1ULL<<w,d+1); } }
static int host_hc(int lim){ hcnt=0; hlim=lim; hp[0]=0; hdfs(0,1ULL,1); return hcnt; }
static int MODE, LMAX, PART=0, NPARTS=1, ADJ=0;
static long long wh[64], w6pat[8], w6generic;
/* fam statistics: [mode W,S,U][cat][k][L] ; cat 0 = all members valid alone and good alone (repo with prefilter),
   1 = all members valid alone, some not good alone (repo only with NOPRE), 2 = some member invalid alone (repo never),
   3 = family has chord-adjacent deleted vertices (only with ADJ=1) */
static long long cnt[3][4][8][40], shape[3][4][8][8], ntested[8], lemmaviol, nfamHCforced;
static unsigned char sg[12][12][12][2];
static int xs[8], ys[8], y2s[8], cap[16], kk; static u64 xm;
static void evaluate(int L,int pass){
  for(int om=0;om<(1<<kk);om++){ int att[8][6]; int cat=0, allgood[3]={1,1,1};
    for(int i=0;i<kk;i++){ int x=xs[i],o=om>>i&1,a=(x+n-1)%n,b=(x+1)%n; att[i][0]=o?b:a; att[i][1]=o?a:b; att[i][2]=att[i][3]=ys[i]; att[i][4]=att[i][5]=y2s[i]; }
    if(pass==1){ explicit_test(n,hadj,xm,kk,att); ntested[1]++;
      sg[xs[0]][ys[0]][y2s[0]][om]=1|(!badW)<<1|(!badS)<<2|(!badU)<<3; if(L>LMAX) continue; }
    else { if(L>LMAX) continue;
      for(int i=0;i<kk;i++){ int s=sg[xs[i]][ys[i]][y2s[i]][om>>i&1]; if(!s) cat=2; for(int md=0;md<3;md++) if(!(s>>(md+1)&1)) allgood[md]=0; }
      for(int i=0;i<kk;i++) for(int j=i+1;j<kk;j++) if(hadj[xs[i]]>>xs[j]&1) cat=3;
      explicit_test(n,hadj,xm,kk,att); ntested[kk]++; }
    int g[3]={!badW,!badS,!badU}; if(g[0]!=g[2]) lemmaviol++; if(g[0]&&sawFW) nfamHCforced++;
    int n2=0,n3=0; for(int v=0;v<n;v++) if(!(xm>>v&1)){ n2+=cap[v]==2; n3+=cap[v]==1; }
    for(int md=0;md<3;md++) if(g[md]){ int c=cat; if(c==0&&!allgood[md]) c=1; cnt[md][c][kk][L]++; if(n2<8&&n3<8) shape[md][c][n2][n3]++; } } }
static void assign(int i,int L,int pass){
  if(i==kk){ evaluate(L,pass); return; }
  for(int y=0;y<n;y++) if(!(xm>>y&1)&&cap[y]>=2) for(int y2=y+1;y2<n;y2++) if(!(xm>>y2&1)&&cap[y2]>=2){
    cap[y]-=2; cap[y2]-=2; ys[i]=y; y2s[i]=y2; assign(i+1,L,pass); cap[y]+=2; cap[y2]+=2; } }
static void xsets(int from,int pass){
  if(kk>=1&&(pass==1)==(kk==1)){ int tot=0;
    for(int v=0;v<n;v++) if(!(xm>>v&1)){ int d=hdeg[v]; for(int w=0;w<n;w++) if((xm>>w&1)&&(hadj[v]>>w&1)&&w!=(v+1)%n&&w!=(v+n-1)%n) d--; cap[v]=4-d; tot+=cap[v]; }
    int L=tot-4*kk; if(L>=0&&(pass==1||L<=LMAX)) assign(0,L,pass); }
  if(pass==1&&kk==1) return; if(kk>=6) return;
  for(int x=from;x<n;x++){ int ok=1; for(int i=0;i<kk;i++){ int z=xs[i]; if(z==(x+1)%n||z==(x+n-1)%n) ok=0; if(!ADJ&&(hadj[x]>>z&1)) ok=0; }
    if(!ok) continue; xs[kk++]=x; xm|=1ULL<<x; xsets(x+1,pass); kk--; xm&=~(1ULL<<x); } }
static void families(void){ memset(sg,0,sizeof sg); kk=0; xm=0; xsets(0,1); kk=0; xm=0; xsets(0,2); }
/* general attachment, one piece */
static long long gtested, ggoodW[40], ggoodU[40], ggoodS[40], gforced; static int gatt[1][6], gcap[16]; static u64 ghadj[64], gdel;
static void gassign(int p,int L){
  if(p==6){ if(L>LMAX) return; gtested++; explicit_test(n,ghadj,gdel,1,gatt); if(!badW){ ggoodW[L]++; if(sawFW) gforced++; } if(!badU) ggoodU[L]++; if(!badS) ggoodS[L]++; if(badW!=badU) lemmaviol++; return; }
  for(int v=0;v<n;v++) if(!(gdel>>v&1)&&gcap[v]>0){ gcap[v]--; gatt[0][p]=v; gassign(p+1,L-1); gcap[v]++; } }
static void general(void){
  for(int i=0;i<n;i++){ int a=i,b=(i+1)%n; gdel=0; int tot=0; for(int v=0;v<n;v++){ ghadj[v]=hadj[v]; gcap[v]=4-hdeg[v]; tot+=gcap[v]; }
    ghadj[a]&=~(1ULL<<b); ghadj[b]&=~(1ULL<<a); if(tot<4||tot-4>LMAX) continue;
    for(int o=0;o<2;o++){ gatt[0][0]=o?b:a; gatt[0][1]=o?a:b; gassign(2,tot); } }
  for(int x=0;x<n;x++){ int a=(x+n-1)%n,b=(x+1)%n; gdel=1ULL<<x; int tot=0;
    for(int v=0;v<n;v++){ ghadj[v]=hadj[v]; if(v==x) continue; int d=hdeg[v]; if(hadj[v]>>x&1) d--; if(v==a||v==b) d++; gcap[v]=4-d; tot+=gcap[v]; }
    if(tot<4||tot-4>LMAX) continue;
    for(int o=0;o<2;o++){ gatt[0][0]=o?b:a; gatt[0][1]=o?a:b; gassign(2,tot); } } }
static void visit(void){ long long idx=nUH++; int W=0,n2=0; for(int i=0;i<n;i++){ W+=4-hdeg[i]; n2+=hdeg[i]==2; } wh[W]++;
  if(W==6){ w6pat[n2]++; }
  if(idx%NPARTS!=PART) return;
  if(MODE==1) families(); if(MODE==2) general(); }
static void rec(int i){ visit();
  for(int k=i;k<nch;k++){ int u=chU[k],v=chV[k]; if(hdeg[u]>=4||hdeg[v]>=4) continue;
    hadj[u]|=1ULL<<v; hadj[v]|=1ULL<<u; hdeg[u]++; hdeg[v]++;
    if(host_hc(2)==1) rec(k+1);
    hadj[u]&=~(1ULL<<v); hadj[v]&=~(1ULL<<u); hdeg[u]--; hdeg[v]--; } }
int main(int argc,char**argv){
  if(getenv("PART")) PART=atoi(getenv("PART")); if(getenv("NPARTS")) NPARTS=atoi(getenv("NPARTS")); ADJ=getenv("ADJ")!=0; noearly=getenv("NOEARLY")!=0; canon=getenv("CANON")!=0;
  if(!strcmp(argv[1],"stdin")){ int nh,m; static u64 a[64]; if(scanf("%d %d",&nh,&m)!=2) return 1;
    for(int i=0;i<m;i++){ int x,y; scanf("%d %d",&x,&y); a[x]|=1ULL<<y; a[y]|=1ULL<<x; }
    int k; while(scanf("%d",&k)==1){ int att[8][6]; u64 del=0; for(int q=0;q<k;q++){ int x,p,b,y,y2; scanf("%d %d %d %d %d",&x,&p,&b,&y,&y2); del|=1ULL<<x; att[q][0]=p; att[q][1]=b; att[q][2]=att[q][3]=y; att[q][4]=att[q][5]=y2; }
      explicit_test(nh,a,del,k,att); printf("W=%d S=%d U=%d sawFW=%d sawFS=%d hc=%lld\n",!badW,!badS,!badU,sawFW,sawFS,nHC/2); fflush(stdout); }
    return 0; }
  MODE=!strcmp(argv[1],"fam")?1:!strcmp(argv[1],"gen")?2:0; n=atoi(argv[2]); LMAX=argc>3?atoi(argv[3]):8;
  for(int i=0;i<n;i++){ hadj[i]=(1ULL<<((i+1)%n))|(1ULL<<((i+n-1)%n)); hdeg[i]=2; }
  for(int u=0;u<n;u++) for(int w=u+2;w<n;w++){ if(u==0&&w==n-1) continue; chU[nch]=u; chV[nch]=w; nch++; }
  rec(0);
  printf("n=%d UH=%lld ; weight histogram:",n,nUH); for(int w=0;w<64;w++) if(wh[w]) printf(" %d:%lld",w,wh[w]); printf("\n");
  printf("weight-6 by #deg2:"); for(int i=0;i<8;i++) if(w6pat[i]) printf(" %d:%lld",i,w6pat[i]); printf("\n");
  if(MODE==1){ const char*mn[3]={"weak","strong(true set)","universal"};
    printf("families tested by k:"); for(int k=1;k<8;k++) if(ntested[k]) printf(" k=%d:%lld",k,ntested[k]); printf("\n");
    printf("weak-good != universal-good (lemma violations): %lld ; weak-good families having a HC in a forced-empty state: %lld\n",lemmaviol,nfamHCforced);
    printf("piece states where repo STRONG set != true strong set: %lld (cycle-level: %lld)\n",diffS,diffSall);
    for(int md=0;md<3;md++) for(int c=0;c<4;c++){ long long t=0; for(int k=1;k<8;k++) for(int L=0;L<=LMAX;L++) t+=cnt[md][c][k][L]; if(!t) continue;
      printf("%s cat%d good families (L<=%d): %lld ; by (k,L):",mn[md],c,LMAX,t); for(int k=1;k<8;k++) for(int L=0;L<=LMAX;L++) if(cnt[md][c][k][L]) printf(" (%d,%d):%lld",k,L,cnt[md][c][k][L]);
      printf(" ; by shape (#deg2,#deg3):"); for(int i=0;i<8;i++) for(int j=0;j<8;j++) if(shape[md][c][i][j]) printf(" (%d,%d):%lld",i,j,shape[md][c][i][j]); printf("\n"); } }
  if(MODE==2){ printf("general attachment: tested=%lld lemma violations=%lld good-weak-with-forced-HC=%lld\n",gtested,lemmaviol,gforced);
    printf(" weak good by L:"); for(int L=0;L<=LMAX;L++) if(ggoodW[L]) printf(" %d:%lld",L,ggoodW[L]);
    printf("\n universal good by L:"); for(int L=0;L<=LMAX;L++) if(ggoodU[L]) printf(" %d:%lld",L,ggoodU[L]);
    printf("\n strong(true) good by L:"); for(int L=0;L<=LMAX;L++) if(ggoodS[L]) printf(" %d:%lld",L,ggoodS[L]); printf("\n"); }
  return 0; }
