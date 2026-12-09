/* My own abstract tester (independent of gs.c), extended with pole-to-pole edges.
   stdin: n m, edges, then queries "k" + k lines "x a b y y2"; a or b may be 1000+6*q+p = pole p of piece q
   (used when the cycle neighbour of x is itself deleted: sequential splicing joins the two facing poles).
   Output per query: "W=<0/1> S=<0/1>" (good for weak piece / for strong piece, true forced-empty sets). */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
typedef unsigned long long u64;
static int n,K,nhost,start; static u64 adj[64],DEL,VIS; static int att[8][6], mt[8][6], ns[8]; static int badW,badS; static long long ncyc;
static int fW(int s,const int*m){
  if(s==2){ int c[3]={0,0,0}; for(int p=0;p<6;p++) if(m[p]>=0) c[p/2]++; if(c[0]==1||c[1]==1||c[2]==1) return 0;
    for(int p=0;p<6;p++) if(m[p]>=0&&((m[p]^p)&1)) return 0; return 1; }
  if(s==3){ if(m[1]==2&&m[3]==4&&m[5]==0) return 0; int seen=0,p=0; do{ seen|=1<<p; p=m[p]; seen|=1<<p; p^=1; }while(p!=0); return seen==63; }
  return 0; }
static int fS(int s,const int*m){
  if(s==2){ int U=0; for(int p=0;p<6;p++) if(m[p]>=0) U|=1<<p; if(U==0x0f||U==0x33) return m[0]!=1; return 0; }
  if(s==3) return !(m[0]==1||m[2]==3||m[4]==5);
  return 0; }
static void closed(void){ int allint=1,w=0,s=0; for(int q=0;q<K;q++){ if(ns[q]==0) return; if(!(ns[q]==1&&mt[q][0]==1)) allint=0; w|=fW(ns[q],mt[q]); s|=fS(ns[q],mt[q]); }
  ncyc++; if(allint) return; if(!w) badW=1; if(!s) badS=1; }
static void host(int v,int c);
static void piece(int q,int p,int c){               /* enter piece q at pole p; c host vertices visited so far */
  for(int p2=0;p2<6;p2++) if(p2!=p&&mt[q][p2]<0){ mt[q][p]=p2; mt[q][p2]=p; ns[q]++;
      int t=att[q][p2];
      if(t>=1000){ int q2=(t-1000)/6,p3=(t-1000)%6; if(mt[q2][p3]<0) piece(q2,p3,c); }
      else if(c==nhost){ if(t==start) closed(); }
      else if(!(VIS>>t&1)){ VIS|=1ULL<<t; host(t,c+1); VIS&=~(1ULL<<t); }
      mt[q][p]=mt[q][p2]=-1; ns[q]--; if(badW&&badS) return; } }
static void host(int v,int c){ if(badW&&badS) return;
  if(c==nhost){ if(adj[v]>>start&1) closed(); }
  else { u64 x=adj[v]&~DEL&~VIS; while(x){ int w=__builtin_ctzll(x); x&=x-1; VIS|=1ULL<<w; host(w,c+1); VIS&=~(1ULL<<w); if(badW&&badS) return; } }
  for(int q=0;q<K;q++) for(int p=0;p<6;p++) if(att[q][p]==v&&mt[q][p]<0){ piece(q,p,c); if(badW&&badS) return; } }
int main(void){ int m; if(scanf("%d %d",&n,&m)!=2) return 1; for(int i=0;i<m;i++){ int a,b; scanf("%d %d",&a,&b); adj[a]|=1ULL<<b; adj[b]|=1ULL<<a; }
  while(scanf("%d",&K)==1){ DEL=0; for(int q=0;q<K;q++){ int x,a,b,y,y2; scanf("%d %d %d %d %d",&x,&a,&b,&y,&y2); DEL|=1ULL<<x; att[q][0]=a; att[q][1]=b; att[q][2]=att[q][3]=y; att[q][4]=att[q][5]=y2; ns[q]=0; for(int p=0;p<6;p++) mt[q][p]=-1; }
    for(int q=0;q<K;q++) for(int p=0;p<6;p++) if(att[q][p]<1000&&(DEL>>att[q][p]&1)){ fprintf(stderr,"pole attached to a deleted vertex\n"); return 2; }
    nhost=n-K; start=0; while(DEL>>start&1) start++; badW=badS=0; ncyc=0; VIS=1ULL<<start; host(start,1);
    printf("W=%d S=%d\n",!badW&&ncyc>0,!badS&&ncyc>0); fflush(stdout); }
  return 0; }
