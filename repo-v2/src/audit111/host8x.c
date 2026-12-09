/* AUDIT VARIANT of host8.c: lines 1-51 of the repo file verbatim (abstract tester + leftover), then my own driver that enumerates ALL jointly degree-valid families (no per-site validity filter, no single-site prefilter). */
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
static int STRONG, NOPRE, EXH;
static int piece_state(int q){ int*m=mate[q]; int nseg=nsegs[q];
  if(nseg==1) return m[0]==1?1:0;
  if(STRONG){ /* piece = G* + v~{a,b} + v'~{c,d}, ab and cd edges off the unique s-t path */
    if(nseg==3) return 2;
    if(nseg==2){ int U=0; for(int p=0;p<6;p++) if(m[p]>=0) U|=1<<p; return (U==0x0f||U==0x33)?2:0; }
    return 0; }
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
static Site cur[8]; static int kk; static u32 xm; static int cap[20]; static long long shp[8][8], bycat[2][8][40]; static int shown;
static long long sampG,sampB; static FILE*SF;
static void dump(const char*tag,int L){ fprintf(SF,"%s %d %d %d",tag,n,nc,kk); for(int i=0;i<nc;i++) fprintf(SF," %d %d",cu[i],cv[i]); for(int i=0;i<kk;i++) fprintf(SF," %d %d %d %d",cur[i].x,cur[i].y,cur[i].y2,cur[i].o); fprintf(SF," L%d\n",L); }
static void evalfam(int L){ for(int om=0;om<(1<<kk);om++){ int inval=0; for(int i=0;i<kk;i++){ cur[i].o=om>>i&1; if(leftover(&cur[i],1)<0) inval=1; }
    njoint++; if(leftover(cur,kk)!=L){ fprintf(stderr,"leftover() disagrees with joint degree count\n"); exit(1); }
    int g=build_and_test(cur,kk); if(SF&&kk>=2){ if(g){ if(sampG++%97==0) dump("G",L);} else if(sampB++%20011==0) dump("B",L); }
    if(g){ nfound++; bycat[inval][kk][L]++; int n2=0,n3=0; for(int v=0;v<n;v++) if(!(xm>>v&1)){ n2+=cap[v]==2; n3+=cap[v]==1; } if(n2<8&&n3<8) shp[n2][n3]++;
      if((inval||L<=4)&&shown++<20){ printf("FOUND%s L=%d k=%d n=%d chords:",inval?" [member invalid alone]":"",L,kk,n); for(int i=0;i<nc;i++)printf(" %d-%d",cu[i],cv[i]); printf("  degs:"); for(int i=0;i<n;i++)printf("%d",deg[i]); printf("  sites:"); for(int i=0;i<kk;i++) printf(" (x=%d y=%d y2=%d o=%d)",cur[i].x,cur[i].y,cur[i].y2,cur[i].o); printf("\n"); fflush(stdout);} } } }
static void assign(int i,int L){ if(i==kk){ evalfam(L); return; }
  for(int y=0;y<n;y++) if(!(xm>>y&1)&&cap[y]>=2) for(int y2=y+1;y2<n;y2++) if(!(xm>>y2&1)&&cap[y2]>=2){ cap[y]-=2;cap[y2]-=2; cur[i].y=y;cur[i].y2=y2; assign(i+1,L); cap[y]+=2;cap[y2]+=2; } }
static void xsets(int from){
  if(kk>=1){ int tot=0; for(int v=0;v<n;v++) if(!(xm>>v&1)){ int d=deg[v]; for(int i=0;i<kk;i++){ int x=cur[i].x; if((adj[x]>>v&1)&&v!=(x+1)%n&&v!=(x+n-1)%n) d--; } cap[v]=4-d; tot+=cap[v]; }
    int L=tot-4*kk; if(L<0) return; if(L<=LMAX) assign(0,L); }
  if(kk>=6) return;
  for(int x=from;x<n;x++){ if(adj[x]&xm) continue; cur[kk++].x=x; xm|=1u<<x; xsets(x+1); kk--; xm&=~(1u<<x); } }
static void test(void){ nUH++; int W=0; for(int i=0;i<n;i++) W+=4-deg[i]; if(W>WMAX) return; kk=0; xm=0; xsets(0); }
static int pu[200],pv[200],np;
static void rec(int i){ test();
  for(int k=i;k<np;k++){ int u=pu[k],v=pv[k]; if(deg[u]>=4||deg[v]>=4) continue;
    long long h=hpaths(u,v,FULL,1);
    if(h==0){ adj[u]|=1u<<v;adj[v]|=1u<<u;deg[u]++;deg[v]++; cu[nc]=u;cv[nc]=v;nc++; rec(k+1); nc--; adj[u]&=~(1u<<v);adj[v]&=~(1u<<u);deg[u]--;deg[v]--; } } }
int main(int c,char**v){ n=atoi(v[1]); show=0; LMAX=c>2?atoi(v[2]):4; WMAX=c>3?atoi(v[3]):99; FULL=(1u<<n)-1; STRONG=getenv("STRONG")!=0; if(getenv("SAMPLE")) SF=fopen(getenv("SAMPLE"),"w");
  for(int i=0;i<n;i++){ adj[i]=(1u<<((i+1)%n))|(1u<<((i+n-1)%n)); deg[i]=2; }
  for(int u=0;u<n;u++)for(int w=u+2;w<n;w++){ if(u==0&&w==n-1)continue; pu[np]=u;pv[np]=w;np++; }
  rec(0); printf("JOINT mode=%s n=%d UH=%lld families tested=%lld good(L<=%d)=%lld ; shapes:",STRONG?"strong":"weak",n,nUH,njoint,LMAX,nfound); for(int i=0;i<8;i++)for(int j=0;j<8;j++) if(shp[i][j]) printf(" (%d,%d):%lld",i,j,shp[i][j]);
  printf(" ; good by (member-invalid-alone,k,L):"); for(int a=0;a<2;a++)for(int k=1;k<8;k++)for(int L=0;L<=LMAX;L++) if(bycat[a][k][L]) printf(" (%d,%d,%d):%lld",a,k,L,bycat[a][k][L]); printf("\n"); }
