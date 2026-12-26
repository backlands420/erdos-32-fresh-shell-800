/* Independent exact decision: can k offsets of one parity in [0,H] cover all targets?
   half E: even c in [0,H], targets odd m in [3,N];  half O: odd c in [1,H], targets even m in [4,N].
   usage: cov N E|O k   -> prints SAT + solution (verified) or UNSAT, with node count. */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#define EW 8
#define SW 4
typedef struct { uint64_t w[EW]; } ES;
typedef struct { uint64_t w[SW]; } SS;
static int ne, ns, K; static ES setel[256]; static SS inc[512];
static int setoff[256], elm[512]; static long long nodes=0; static int sol[64];
static int isp(int n){ if(n<2) return 0; for(int i=2;i*i<=n;i++) if(n%i==0) return 0; return 1; }
static int pc(const ES*a){int s=0;for(int i=0;i<EW;i++)s+=__builtin_popcountll(a->w[i]);return s;}
static int dfs(ES U, int r, SS A){
  nodes++;
  int u=pc(&U); if(u==0) return 1; if(r==0) return 0;
  if(r==1){ SS X=A; for(int i=0;i<EW;i++){uint64_t x=U.w[i]; while(x){int b=__builtin_ctzll(x); x&=x-1; int e=i*64+b; for(int j=0;j<SW;j++) X.w[j]&=inc[e].w[j];}}
    for(int j=0;j<SW;j++) if(X.w[j]){ sol[K-1]=j*64+__builtin_ctzll(X.w[j]); return 1;} return 0; }
  /* choose element with fewest allowed covering sets */
  int best=-1,bc=1<<30;
  for(int i=0;i<EW;i++){uint64_t x=U.w[i]; while(x){int b=__builtin_ctzll(x); x&=x-1; int e=i*64+b; int c=0; for(int j=0;j<SW;j++) c+=__builtin_popcountll(inc[e].w[j]&A.w[j]); if(c<bc){bc=c;best=e;}}}
  if(bc==0) return 0;
  /* bound: max intersection over allowed sets */
  int mx=0; int gain[256];
  for(int s=0;s<ns;s++){ gain[s]=-1; if(!((A.w[s>>6]>>(s&63))&1)) continue; int g=0; for(int i=0;i<EW;i++) g+=__builtin_popcountll(setel[s].w[i]&U.w[i]); gain[s]=g; if(g>mx) mx=g; }
  if((long)mx*r < u) return 0;
  /* candidates: allowed sets covering best, sorted by gain desc */
  int cand[256],nc=0; for(int s=0;s<ns;s++) if(((A.w[s>>6]>>(s&63))&1) && ((inc[best].w[s>>6]>>(s&63))&1)) cand[nc++]=s;
  for(int a=1;a<nc;a++){int t=cand[a],b=a; while(b>0&&gain[cand[b-1]]<gain[t]){cand[b]=cand[b-1];b--;} cand[b]=t;}
  SS A2=A;
  for(int a=0;a<nc;a++){ int s=cand[a]; A2.w[s>>6]&=~(1ULL<<(s&63));
    ES V; for(int i=0;i<EW;i++) V.w[i]=U.w[i]&~setel[s].w[i];
    sol[K-r]=s; if(dfs(V,r-1,A2)) return 1; }
  return 0;
}
int main(int argc,char**argv){
  int N=atoi(argv[1]); char h=argv[2][0]; K=atoi(argv[3]); int H=(N-1)/2;
  ns=0; for(int c=(h=='E'?0:1); c<=H; c+=2) setoff[ns++]=c;
  ne=0; for(int m=(h=='E'?3:4); m<=N; m+=2) elm[ne++]=m;
  if(ne>EW*64||ns>SW*64){fprintf(stderr,"too big\n");return 2;}
  memset(setel,0,sizeof setel); memset(inc,0,sizeof inc);
  for(int s=0;s<ns;s++) for(int e=0;e<ne;e++) if(isp(setoff[s]+elm[e])){ setel[s].w[e>>6]|=1ULL<<(e&63); inc[e].w[s>>6]|=1ULL<<(s&63);}
  ES U; memset(&U,0,sizeof U); for(int e=0;e<ne;e++) U.w[e>>6]|=1ULL<<(e&63);
  SS A; memset(&A,0,sizeof A); for(int s=0;s<ns;s++) A.w[s>>6]|=1ULL<<(s&63);
  int r=dfs(U,K,A);
  if(r){ /* verify independently; solution may use fewer than K if U emptied early */
    int ok=1; for(int e=0;e<ne;e++){int cv=0; for(int i=0;i<K;i++){ if(sol[i]<0) continue; if(isp(elm[e]+setoff[sol[i]])) cv=1;} if(!cv) ok=0;}
    printf("N=%d half=%c k=%d SAT verified=%d sol=",N,h,K,ok); for(int i=0;i<K;i++) printf("%d ",setoff[sol[i]]); printf("nodes=%lld\n",nodes);
  } else printf("N=%d half=%c k=%d UNSAT nodes=%lld\n",N,h,K,nodes);
  return 0;
}
