#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
// independent: full smallest-prime-factor table, divisors by merge, G in double-double-ish via long double
static int cmp(const void*a,const void*b){uint32_t x=*(uint32_t*)a,y=*(uint32_t*)b;return x<y?-1:x>y;}
int main(int c,char**v){ uint32_t X=atoi(v[1]); uint32_t*spf=calloc(X+1,4);
 for(uint32_t i=2;i<=X;i++) if(!spf[i]){ for(uint64_t j=i;j<=X;j+=i) if(!spf[j]) spf[j]=i; }
 long double S=0; unsigned long long st=0; long double cs=0;
 uint32_t d[4096];
 for(uint32_t n=1;n<=X;n++){ int nd=1; d[0]=1; uint32_t m=n;
  while(m>1){ uint32_t p=spf[m]; int e=0; while(m%p==0){m/=p;e++;} int cur=nd; uint64_t pk=1; for(int k=0;k<e;k++){ pk*=p; for(int j=0;j<cur;j++) d[nd++]=d[j]*(uint32_t)pk; } }
  qsort(d,nd,4,cmp); long double g=0; for(int j=0;j+1<nd;j++) g+=(long double)d[j]/d[j+1];
  S+=g; st+=nd;
  if(n==10000000||n==100000000||n==X) printf("n=%u sum=%.9Lf sumtau=%llu\n",n,S,st); }
 return 0; }
