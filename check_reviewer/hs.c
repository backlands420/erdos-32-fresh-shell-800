/* Independent exact solver: can k offsets of parity P in [0,Hmax] cover all targets
   m in [lo,Tmax] with m of parity 1-P (lo = 3 for even offsets, 4 for odd offsets)?
   usage: hs P Tmax Hmax k   -> prints SAT <offsets> or UNSAT */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#define W 8               /* 512 bits >= 400 targets */
#define MAXO 512
typedef struct { uint64_t w[W]; } bs;
static int isp[4096];
static int nT, nO, offv[MAXO], tgt[1024];
static bs cov[MAXO];      /* targets covered by offset i */
static int *cand[1024]; static int ncand[1024];
static int K; static long long nodes;
static int chosen[64];
static int pc(const bs*a){int s=0;for(int i=0;i<W;i++)s+=__builtin_popcountll(a->w[i]);return s;}
static int cmpd(const void*a,const void*b){return *(int*)b-*(int*)a;}
static int dfs(bs unc, uint8_t *excl, int r){
  nodes++;
  int u=pc(&unc);
  if(u==0) return 1;
  if(r==0) return 0;
  /* gains */
  int g[MAXO], gs[MAXO], ng=0;
  for(int i=0;i<nO;i++){ if(excl[i]){g[i]=0;continue;} int s=0; for(int j=0;j<W;j++) s+=__builtin_popcountll(cov[i].w[j]&unc.w[j]); g[i]=s; if(s) gs[ng++]=s; }
  qsort(gs,ng,sizeof(int),cmpd);
  int tot=0; for(int i=0;i<r && i<ng;i++) tot+=gs[i];
  if(tot<u) return 0;
  /* pick uncovered target with fewest non-excluded candidates */
  int best=-1,bc=1<<30;
  for(int j=0;j<W;j++){ uint64_t x=unc.w[j]; while(x){ int b=__builtin_ctzll(x); x&=x-1; int t=j*64+b; int c=0;
      for(int q=0;q<ncand[t];q++) if(!excl[cand[t][q]]) c++;
      if(c<bc){bc=c;best=t; if(c==0) return 0;} } }
  uint8_t ex2[MAXO]; memcpy(ex2,excl,nO);
  for(int q=0;q<ncand[best];q++){ int o=cand[best][q]; if(ex2[o]) continue;
    bs nu; for(int j=0;j<W;j++) nu.w[j]=unc.w[j]&~cov[o].w[j];
    chosen[K-r]=o; ex2[o]=1;
    if(dfs(nu,ex2,r-1)) return 1;
    /* o stays excluded for later siblings */
  }
  return 0;
}
int main(int argc,char**argv){
  if(argc<5){fprintf(stderr,"usage\n");return 2;}
  int P=atoi(argv[1]), Tmax=atoi(argv[2]), Hmax=atoi(argv[3]); K=atoi(argv[4]);
  for(int i=2;i<4096;i++){isp[i]=1;for(int d=2;d*d<=i;d++) if(i%d==0){isp[i]=0;break;}}
  int lo = (P==0)?3:4;
  nT=0; for(int m=lo;m<=Tmax;m++) if((m&1)!=(P&1)) tgt[nT++]=m;
  nO=0; for(int c=0;c<=Hmax;c++) if((c&1)==(P&1)) offv[nO++]=c;
  if(nT>W*64||nO>MAXO){fprintf(stderr,"too big\n");return 2;}
  memset(cov,0,sizeof cov);
  for(int t=0;t<nT;t++){ ncand[t]=0; cand[t]=malloc(sizeof(int)*nO);
    for(int i=0;i<nO;i++) if(isp[tgt[t]+offv[i]]){ cov[i].w[t>>6]|=1ULL<<(t&63); cand[t][ncand[t]++]=i; } }
  bs unc; memset(&unc,0,sizeof unc); for(int t=0;t<nT;t++) unc.w[t>>6]|=1ULL<<(t&63);
  uint8_t excl[MAXO]; memset(excl,0,sizeof excl);
  int res=dfs(unc,excl,K);
  printf("P=%d T=%d H=%d k=%d %s",P,Tmax,Hmax,K,res?"SAT":"UNSAT");
  if(res){ /* independent recheck */
    for(int i=0;i<K;i++) printf(" %d",offv[chosen[i]]);
    for(int t=0;t<nT;t++){int ok=0; for(int i=0;i<K;i++) if(isp[tgt[t]+offv[chosen[i]]]) ok=1; if(!ok){printf(" RECHECK_FAIL");break;}}
  }
  printf(" nodes=%lld\n",nodes);
  return 0;
}
