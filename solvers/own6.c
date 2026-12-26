/* Own second method (independent of covb): decides whether k offsets of one parity in [0,H] can cover the targets.
   E half: even c, odd targets 3..N; O half: odd c, even targets 4..N (target m covered by c iff m+c prime).
   Branching: always on the LOWEST-indexed uncovered target, trying every allowed offset that covers it; an offset
   is forbidden in later branches once tried (standard exhaustive scheme). Bound: if the sum of the r largest gains
   among allowed offsets is below the number of uncovered targets, prune. Primality from a sieve.
   usage: own6 N E|O k  -> SAT <offsets> | UNSAT, nodes */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#define W 8
typedef struct { uint64_t w[W]; } B;
static int ns, ne, K; static B cov[512]; static int off[512], tg[512]; static char *comp; static long long nodes; static int pick[64];
static int pcnt(const B*a){int s=0;for(int i=0;i<W;i++)s+=__builtin_popcountll(a->w[i]);return s;}
static int go(B U, int r, char *allowed){
  nodes++;
  int u=pcnt(&U); if(!u) return 1; if(!r) return 0;
  int g[512], top[64]; for(int i=0;i<r;i++) top[i]=0;
  for(int s=0;s<ns;s++){ if(!allowed[s]){g[s]=0;continue;} int x=0; for(int i=0;i<W;i++) x+=__builtin_popcountll(cov[s].w[i]&U.w[i]); g[s]=x;
     if(x>top[r-1]){ int j=r-1; while(j>0&&top[j-1]<x){top[j]=top[j-1];j--;} top[j]=x; } }
  int sum=0; for(int i=0;i<r;i++) sum+=top[i]; if(sum<u) return 0;
  int e=-1; for(int i=0;i<W&&e<0;i++) if(U.w[i]) e=i*64+__builtin_ctzll(U.w[i]);
  char al2[512]; memcpy(al2,allowed,ns);
  for(int s=0;s<ns;s++){ if(!al2[s]) continue; if(!((cov[s].w[e>>6]>>(e&63))&1)) continue;
    B V; for(int i=0;i<W;i++) V.w[i]=U.w[i]&~cov[s].w[i];
    pick[K-r]=off[s]; al2[s]=0;
    if(go(V,r-1,al2)) return 1; }
  return 0;
}
int main(int c,char**v){
  int N=atoi(v[1]); char h=v[2][0]; K=atoi(v[3]); int H=(N-1)/2; int L=N+H+2;
  comp=calloc(L,1); comp[0]=comp[1]=1; for(int i=2;(long)i*i<L;i++) if(!comp[i]) for(int j=i*i;j<L;j+=i) comp[j]=1;
  ns=0; for(int x=(h=='E'?0:1);x<=H;x+=2) off[ns++]=x; ne=0; for(int m=(h=='E'?3:4);m<=N;m+=2) tg[ne++]=m;
  if(ns>512||ne>W*64){fprintf(stderr,"big\n");return 2;}
  memset(cov,0,sizeof cov); for(int s=0;s<ns;s++) for(int e=0;e<ne;e++) if(!comp[off[s]+tg[e]]) cov[s].w[e>>6]|=1ULL<<(e&63);
  B U; memset(&U,0,sizeof U); for(int e=0;e<ne;e++) U.w[e>>6]|=1ULL<<(e&63);
  char al[512]; memset(al,1,sizeof al); for(int i=0;i<64;i++) pick[i]=-1;
  int r=go(U,K,al);
  if(r){ printf("N=%d half=%c k=%d SAT",N,h,K); for(int i=0;i<K;i++) if(pick[i]>=0) printf(" %d",pick[i]); }
  else printf("N=%d half=%c k=%d UNSAT",N,h,K);
  printf(" nodes=%lld\n",nodes); return 0; }
