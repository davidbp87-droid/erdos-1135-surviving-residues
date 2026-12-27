// Exact a(n): binary words length n with 3^{ones in prefix} > 2^{len}
// for every prefix (OEIS A076227, Terras surviving residues).
// DP over (len, ones) with own base-1e9 big integers (addition only).
// jmin[m] = least j with 3^j > 2^m, decided exactly: jmin is
// nondecreasing, increases by 0 or 1; maintain comparison via
// long double seed then exact check with big integers pow3/pow2
// maintained incrementally in base 1e9 (multiply by small int).
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#include <math.h>
#define BASE 1000000000u
typedef struct { uint32_t *d; int n, cap; } Big;
static void big_init(Big*b){b->d=NULL;b->n=0;b->cap=0;}
static void big_reserve(Big*b,int cap){ if(cap>b->cap){ b->cap=cap*2+4; b->d=realloc(b->d,b->cap*sizeof(uint32_t)); } }
static void big_set_u32(Big*b,uint32_t v){ big_reserve(b,1); b->d[0]=v; b->n=v?1:0; }
static void big_add(Big*r,const Big*a,const Big*c){
 int n=a->n>c->n?a->n:c->n; big_reserve(r,n+1);
 uint64_t carry=0;
 for(int i=0;i<n;i++){ uint64_t s=carry+(i<a->n?a->d[i]:0)+(i<c->n?c->d[i]:0); r->d[i]=s%BASE; carry=s/BASE; }
 r->n=n; if(carry) r->d[r->n++]=carry;
 while(r->n>0 && r->d[r->n-1]==0) r->n--;
}
static void big_mul_small(Big*b,uint32_t m){
 uint64_t carry=0;
 for(int i=0;i<b->n;i++){ uint64_t s=(uint64_t)b->d[i]*m+carry; b->d[i]=s%BASE; carry=s/BASE; }
 while(carry){ big_reserve(b,b->n+1); b->d[b->n++]=carry%BASE; carry/=BASE; }
}
static int big_cmp(const Big*a,const Big*b){
 if(a->n!=b->n) return a->n<b->n?-1:1;
 for(int i=a->n-1;i>=0;i--) if(a->d[i]!=b->d[i]) return a->d[i]<b->d[i]?-1:1;
 return 0;
}
static void big_print(FILE*f,const Big*b){
 if(b->n==0){ fputc('0',f); return; }
 fprintf(f,"%u",b->d[b->n-1]);
 for(int i=b->n-2;i>=0;i--) fprintf(f,"%09u",b->d[i]);
}
int main(int argc,char**argv){
 int N=argc>1?atoi(argv[1]):6000;
 const char*out=argc>2?argv[2]:"a076227_ext.txt";
 int *jmin=malloc((N+1)*sizeof(int));
 Big pow2,pow3; big_init(&pow2); big_init(&pow3);
 big_set_u32(&pow2,1); big_set_u32(&pow3,1);
 int j=0;
 for(int m=0;m<=N;m++){
   while(big_cmp(&pow3,&pow2)<=0){ big_mul_small(&pow3,3); j++; }
   jmin[m]=j; big_mul_small(&pow2,2);
 }
 Big *dp=calloc(N+1,sizeof(Big)), *ndp=calloc(N+1,sizeof(Big));
 big_set_u32(&dp[0],1);
 FILE*f=fopen(out,"w"); if(!f) return 1;
 fprintf(f,"0 1\n");
 Big s; big_init(&s);
 for(int m=1;m<=N;m++){
   for(int jj=0;jj<=m;jj++) ndp[jj].n=0;
   big_set_u32(&s,0);
   for(int jj=jmin[m];jj<=m;jj++){
     big_add(&ndp[jj],&dp[jj],&dp[jj-1]);
     Big t; big_init(&t); big_add(&t,&s,&ndp[jj]);
     free(s.d); s=t;
   }
   Big*tmp=dp; dp=ndp; ndp=tmp;
   fprintf(f,"%d ",m); big_print(f,&s); fputc('\n',f);
   if(m%500==0){ fflush(f); fprintf(stderr,"checkpoint %d\n",m); }
 }
 fclose(f); return 0;
}
