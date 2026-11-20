#include <stdio.h>

#include <stdlib.h>

#include <string.h>

#include <time.h>

int naive(const char *text, const char *pat, int *res, long *comps) {

    int n=strlen(text), m=strlen(pat), cnt=0; *comps=0;

    for(int s=0;s<=n-m;s++) { int j=0;

        while(j<m){ (*comps)++; if(text[s+j]!=pat[j]) break; j++; }

        if(j==m) res[cnt++]=s;

    } return cnt;

}

int rabin_karp(const char *text,const char *pat,int *res,long *comps,long *spurious,int d,long q){

    int n=strlen(text),m=strlen(pat),cnt=0; *comps=0; *spurious=0;

    if(m>n) return 0; long h=1,p=0,t=0;

    for(int i=0;i<m-1;i++) h=(h*d)%q;

    for(int i=0;i<m;i++){ p=(d*p+(unsigned char)pat[i])%q; t=(d*t+(unsigned char)text[i])%q; }

    for(int s=0;s<=n-m;s++){

        if(p==t){ int ok=1; for(int j=0;j<m;j++){ (*comps)++; if(text[s+j]!=pat[j]){ok=0;break;} }

            if(ok) res[cnt++]=s; else (*spurious)++; }

        if(s<n-m){ t=(d*(t-(unsigned char)text[s]*h)+(unsigned char)text[s+m])%q; if(t<0)t+=q; }

    } return cnt;

}

void compute_lps(const char *pat,int *lps){

    int m=strlen(pat),k=0; lps[0]=0;

    for(int i=1;i<m;i++){ while(k>0 && pat[i]!=pat[k]) k=lps[k-1]; if(pat[i]==pat[k])k++; lps[i]=k; }

}

int kmp(const char *text,const char *pat,int *res,long *comps){

    int n=strlen(text),m=strlen(pat),cnt=0,j=0; int *lps=malloc(m*sizeof(int)); compute_lps(pat,lps); *comps=0;

    for(int i=0;i<n;i++){ while(1){ (*comps)++; if(text[i]==pat[j]){j++;break;} if(j==0)break; j=lps[j-1]; }

        if(j==m){res[cnt++]=i-m+1;j=lps[j-1];}}

    free(lps); return cnt;

}

int main(void){

    const char *T="ABABDABACDABABCABAB"; const char *P="ABABCABAB";

    int r1[100],r2[100],r3[100]; long c1,c2,c3,sp;

    int k1=naive(T,P,r1,&c1); int k2=rabin_karp(T,P,r2,&c2,&sp,256,1000003); int k3=kmp(T,P,r3,&c3);

    printf("Naive matches: %d, RK matches: %d, KMP matches: %d\\n",k1,k2,k3);

    printf("First valid shift = %d\\n",r1[0]);

    return 0;

}