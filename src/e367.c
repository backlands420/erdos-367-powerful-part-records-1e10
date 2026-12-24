/* Erdos #367: B_2(m) = 2-full part of m (product of p^a || m with a >= 2).
   For k = 2..KM and every n in [2, X], Q_k(n) = B_2(n) B_2(n+1) ... B_2(n+k-1) / n^2.
   Prints the running records of Q_k(n) (n with Q_k(n) > Q_k(n') for all n' < n), using log Q in long double;
   the record list is re-verified exactly afterwards (checks/verify367.py).
   B_2 only involves primes p <= sqrt(X+KM): segmented, only multiples of p^2 are visited. */
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <math.h>
#include <omp.h>
typedef uint64_t u64;
#define KM 8
#define SEG (1u<<22)
#define MAXREC 4096
typedef struct { u64 n; long double v; } R;
int main(int argc,char**argv){
  u64 X=strtoull(argv[1],0,10); u64 L=(u64)sqrtl((long double)(X+KM))+2;
  char*c=calloc(L+1,1); u64*P=malloc(8*(L+1)); long np=0;
  for(u64 i=2;i<=L;i++) if(!c[i]){P[np++]=i; for(u64 j=i*i;j<=L;j+=i) c[j]=1;}
  u64 nseg=(X-2)/SEG+1;
  R (*loc)[KM+1][256] = calloc(nseg, sizeof(*loc)); int (*nl)[KM+1]=calloc(nseg,sizeof(*nl));
  #pragma omp parallel
  { double *lb = malloc(sizeof(double)*(SEG+KM));
    #pragma omp for schedule(dynamic,1)
    for(u64 s=0;s<nseg;s++){
      u64 lo=2+s*SEG, hi=lo+SEG+KM-1; /* B2 for m in [lo, hi) */
      for(u64 i=0;i<SEG+KM-1;i++) lb[i]=0;
      for(long t=0;t<np;t++){ u64 p=P[t], q=p*p; if(q>=hi) break; long double lp=logl(p);
        for(u64 m=(lo+q-1)/q*q; m<hi; m+=q){ u64 x=m/q; int a=2; while(x%p==0){x/=p;a++;} lb[m-lo]+= a*lp; } }
      u64 nend=lo+SEG; if(nend>X+1) nend=X+1;
      for(int k=2;k<=KM;k++){ long double best=-1e300L; int cnt=0;
        long double w=0; for(int i=0;i<k-1;i++) w+=lb[i];
        for(u64 n=lo;n<nend;n++){ u64 i=n-lo; w+=lb[i+k-1]; long double v=w-2*logl((long double)n);
          if(v>best){ best=v; if(cnt<256){ loc[s][k][cnt].n=n; loc[s][k][cnt].v=v; cnt++; } else { loc[s][k][255].n=n; loc[s][k][255].v=v; } }
          w-=lb[i]; }
        nl[s][k]=cnt; } }
    free(lb); }
  printf("# X=%llu ; records of Q_k(n) = prod_{i<k} B_2(n+i) / n^2 ; columns: k n Q exponent=log(prod)/log(n)\n",(unsigned long long)X);
  for(int k=2;k<=KM;k++){ long double gb=-1e300L;
    for(u64 s=0;s<nseg;s++) for(int j=0;j<nl[s][k];j++){ R r=loc[s][k][j]; if(r.v>gb+1e-12L){ gb=r.v;
          printf("%d %llu %.12Lf %.9Lf\n",k,(unsigned long long)r.n,expl(r.v),(r.v+2*logl((long double)r.n))/logl((long double)r.n)); } }
  }
  return 0; }
