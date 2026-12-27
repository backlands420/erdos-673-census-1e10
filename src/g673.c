// Erdos 673: G(n)=sum d_i/d_{i+1} over consecutive divisors. Segmented census to X. usage: g673 X threads [keepthr]
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>
#include <math.h>
#include <omp.h>
typedef long double LD; typedef uint64_t u64;
#define SEG 1000000
static int cmpu(const void*a,const void*b){u64 x=*(u64*)a,y=*(u64*)b;return (x>y)-(x<y);}
typedef struct { LD sum,comp; double sumtau; LD sumratio; u64 gt[200]; u64 fl[1024]; u64 cnt; } Acc;
typedef struct { u64 n; LD G; int tau; } Cand;
int main(int argc,char**argv){
  u64 X=strtoull(argv[1],0,10); int th=atoi(argv[2]); LD keep=argc>3?strtold(argv[3],0):400;
  omp_set_num_threads(th);
  u64 L=(u64)sqrtl((LD)X)+2; char*comp=calloc(L+1,1); u64 *pr=malloc(sizeof(u64)*(L/2+10)); int np=0;
  for(u64 i=2;i<=L;i++){ if(!comp[i]){pr[np++]=i; for(u64 j=i*i;j<=L;j+=i) comp[j]=1;} }
  u64 nseg=(X+SEG-1)/SEG; // segments cover [1+s*SEG, (s+1)*SEG]
  Acc *accs=calloc(nseg,sizeof(Acc)); // per segment (small)
  Cand **cands=calloc(nseg,sizeof(Cand*)); int *ncand=calloc(nseg,sizeof(int));
  LD *seg_top_v=NULL;
  #pragma omp parallel
  {
    u64 *rem=malloc(SEG*sizeof(u64)); unsigned char *ne=malloc(SEG); u64 (*fp)[16]=malloc(SEG*sizeof(u64)*16); unsigned char (*fe)[16]=malloc(SEG*16);
    u64 *div=malloc(sizeof(u64)*20000);
    #pragma omp for schedule(dynamic,1)
    for(u64 s=0;s<nseg;s++){
      u64 a=1+s*SEG, b=a+SEG-1; if(b>X) b=X; u64 len=b-a+1;
      for(u64 i=0;i<len;i++){ rem[i]=a+i; ne[i]=0; }
      for(int k=0;k<np;k++){ u64 p=pr[k]; if(p*p>b) break;
        u64 st=((a+p-1)/p)*p;
        for(u64 m=st;m<=b;m+=p){ u64 i=m-a; int e=0; while(rem[i]%p==0){rem[i]/=p;e++;} fp[i][ne[i]]=p; fe[i][ne[i]]=e; ne[i]++; } }
      Acc*A=&accs[s]; int nc=0; int cap=64; Cand*cl=malloc(cap*sizeof(Cand));
      for(u64 i=0;i<len;i++){
        u64 n=a+i; if(rem[i]>1){ fp[i][ne[i]]=rem[i]; fe[i][ne[i]]=1; ne[i]++; }
        int nd=1; div[0]=1;
        for(int t=0;t<ne[i];t++){ u64 p=fp[i][t]; int e=fe[i][t]; int cur=nd; u64 mult=1; for(int k=1;k<=e;k++){mult*=p; for(int j=0;j<cur;j++) div[nd++]=div[j]*mult;} }
        if(nd>1) qsort(div,nd,sizeof(u64),cmpu);
        LD G=0; for(int j=0;j+1<nd;j++) G+=(LD)div[j]/(LD)div[j+1];
        LD y=G-A->comp; LD t2=A->sum+y; A->comp=(t2-A->sum)-y; A->sum=t2;
        A->sumtau+=nd; A->sumratio+=G/nd;
        for(int k=1;k<200;k++){ if(G>k) A->gt[k]++; else break; }
        int f=(int)floorl(G); if(f<1024) A->fl[f]++;
        if(G>keep){ if(nc==cap){cap*=2; cl=realloc(cl,cap*sizeof(Cand));} cl[nc].n=n; cl[nc].G=G; cl[nc].tau=nd; nc++; }
      }
      cands[s]=cl; ncand[s]=nc;
    }
  }
  // merge
  Acc T; memset(&T,0,sizeof T);
  // checkpoints for powers of 10: need prefix sums by segment; recompute sequentially
  LD sum=0,comp2=0,sumtau=0,sumratio=0; u64 gt[200]={0},fl[1024]={0};
  LD chk=1e6; 
  for(u64 s=0;s<nseg;s++){ Acc*A=&accs[s]; LD y=A->sum-comp2; LD t=sum+y; comp2=(t-sum)-y; sum=t; sumtau+=A->sumtau; sumratio+=A->sumratio; for(int k=0;k<200;k++) gt[k]+=A->gt[k]; for(int k=0;k<1024;k++) fl[k]+=A->fl[k];
    u64 end=(s+1)*SEG; if(end>X) end=X; while(chk<=end && (u64)chk==end){ printf("checkpoint %.0Lf sum %.9Lf sumtau %.0Lf\n",chk,sum,sumtau); chk*=10; } }
  printf("X %lu sum %.9Lf mean %.12Lf sumtau %.0Lf sum_G_over_tau %.9Lf\n",X,sum,sum/X,sumtau,sumratio);
  printf("count_G_gt"); for(int k=1;k<200&&gt[k];k++) printf(" %d:%lu",k,gt[k]); printf("\n");
  printf("floor_counts"); for(int k=0;k<1024;k++) if(fl[k]) printf(" %d:%lu",k,fl[k]); printf("\n");
  for(u64 s=0;s<nseg;s++) for(int j=0;j<ncand[s];j++) printf("cand %lu %.15Lf %d\n",cands[s][j].n,cands[s][j].G,cands[s][j].tau);
  return 0;
}
