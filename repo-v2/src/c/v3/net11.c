/* Networks of k copies of a rigid {1,1} pair T (poles u1,w1,u2,w2 = 0..3) and l extra vertices,
   joined by a perfect matching on the 4(k+l) half-edges.  Known states of T: a={u1w1}, b={u2w2},
   Y={u1w2|w1u2}, each realised in exactly one way; state Z impossible; unknown states X={u1w1|u2w2}
   and the four cross paths.  Look for a matching with exactly one Hamilton cycle in known states
   and none using an unknown state. */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static int k,l,E,NH; static int mate[64];
/* T states: paths as pole pairs */
static const int TS[8][5]={{1,0,1},{1,2,3},{2,0,3,1,2},{2,0,1,2,3},{1,0,2},{1,0,3},{1,1,2},{1,1,3}}; /* first 3 known */
static const int VS[6][3]={{1,0,1},{1,0,2},{1,0,3},{1,1,2},{1,1,3},{1,2,3}};
static int st[16]; static int used[64], partner[64];
static long long Nknown,Nunk; static int nunkstates;
static int ALLOWINTRA=1,SYM=0,FIRST=-1,SECOND=-1,MOD=0,REM=0,npairs=0; static long long cnt3=0;
static void set_st(int e,int s){ const int*p = e<k?TS[s]:VS[s]; for(int i=0;i<4;i++){used[4*e+i]=0;partner[4*e+i]=-1;}
  for(int i=0;i<p[0];i++){int x=4*e+p[1+2*i],y=4*e+p[2+2*i]; used[x]=used[y]=1; partner[x]=y; partner[y]=x;} }
static void assign(int e){
  if(e==E){ /* check single cycle */
    int tot=0; for(int h=0;h<NH;h++) tot+=used[h]; 
    int h=-1; for(int i=0;i<NH;i++) if(used[i]){h=i;break;}
    int c=0,cur=h; do{ cur=partner[cur]; c+=2; cur=mate[cur]; }while(cur!=h);
    if(c==tot){ if(nunkstates) Nunk++; else Nknown++; } return; }
  int ns = e<k?8:6;
  for(int s=0;s<ns;s++){ set_st(e,s); int ok=1;
    for(int i=0;i<4&&ok;i++){int h=4*e+i,o=mate[h]; if(o/4<e && used[o]!=used[h]) ok=0; if(o/4==e && used[o]!=used[h]) ok=0;}
    if(!ok)continue; if(e<k&&s>=3)nunkstates++; assign(e+1); if(e<k&&s>=3)nunkstates--;
    if(Nunk>0||Nknown>1) return; }
}
static long long nmatch,found; static int CNT;
static void match(int h){ while(h<NH&&mate[h]>=0)h++;
  if(h==NH){ nmatch++; if(CNT) return; Nknown=Nunk=0; nunkstates=0; assign(0);
    if(Nknown==1&&Nunk==0){ found++; if(found<=30){printf("FOUND:"); for(int i=0;i<NH;i++)if(mate[i]>i)printf(" %d.%d-%d.%d",i/4,i%4,mate[i]/4,mate[i]%4); printf("\n");} } return; }
  for(int o=h+1;o<NH;o++){ if(mate[o]>=0)continue; if(h==0&&FIRST>=0&&o!=FIRST)continue; if(h==1&&SECOND>=0&&o!=SECOND)continue; int e1=h/4,e2=o/4;
    if(e1==e2){ if(e1>=k) continue; int p=h%4,q=o%4; if(!ALLOWINTRA) continue; if((p==0&&q==1)||(p==2&&q==3)) continue; }
    if(e1>=k&&e2>=k){ int dup=0; for(int i=0;i<4;i++){int m2=mate[4*e1+i]; if(m2>=0&&m2/4==e2)dup=1;} if(dup)continue; }
    if(e1<k&&e2>=k){ /* vertex adjacent twice to same pole? impossible, poles distinct */ }
    if(SYM&&e2>=k){ int ff=0; for(int i=0;i<o%4;i++) if(mate[4*e2+i]<0) ff=1; if(ff) continue; }
    mate[h]=o;mate[o]=h;
    if(SYM){ int bad=0; int es[2]={e1,e2}; for(int q=0;q<2&&!bad;q++){int e=es[q]; if(e<k)continue; int last=-1; for(int i=0;i<4;i++){int m2=mate[4*e+i]; if(m2<0)continue; if(m2<last){bad=1;break;} last=m2;} }
      if(bad){mate[h]=mate[o]=-1;continue;} }
    if(MOD&&npairs==2&&(cnt3++)%MOD!=REM){mate[h]=mate[o]=-1;continue;} /* MOD/REM: reparte por la tercera pareja */
    npairs++; match(h+1); npairs--; mate[h]=mate[o]=-1; }
}
int main(int c,char**v){ k=atoi(v[1]); l=atoi(v[2]); if(c>3)ALLOWINTRA=atoi(v[3]); if(getenv("SYM"))SYM=1; if(getenv("FIRST"))FIRST=atoi(getenv("FIRST")); if(getenv("SECOND"))SECOND=atoi(getenv("SECOND")); if(getenv("MOD")){MOD=atoi(getenv("MOD"));REM=atoi(getenv("REM"));} CNT=getenv("COUNT")!=0; E=k+l; NH=4*E; memset(mate,-1,sizeof mate); match(0);
  printf("k=%d l=%d matchings=%lld robustly-unique=%lld\n",k,l,nmatch,found); }
