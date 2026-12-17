// T57: ten integer features and three realized prefix utilities.
#ifdef __CUDACC__
#define FN __device__ __forceinline__
#else
#include <cstdio>
#include <vector>
#include <cassert>
#include <chrono>
using namespace std;
#define FN inline
#endif
constexpr int X=10,Y=13,Z=7;
FN void chain(const int* f,const int *w,const int *end,int chain0,int *sum,int *exit0){
    int l=end[chain0],r=end[chain0+1];int k=l;
    for(;k<r-1;k++){
        auto p=f+k*Y;
        int v=p[0]*16;
        #pragma unroll
        for(int j=1;j<X;j++)v+=w[j]*p[j];
        if(v<0)break;
    }
    auto p=f+k*Y;
    sum[0]+=(k+1<r);
    sum[1]+=r-1-k;
    sum[2]+=p[10];sum[3]+=p[11];sum[4]+=p[12];sum[5]+=(p[10]>0);
    sum[6]+=(k-l+1)*(1+chain0%179);
    if(exit0)exit0[chain0]=k-l;
}
#ifdef __CUDACC__
extern "C" __global__ void evaluate(const int *f,const int *w,const int *end,const int *part,int *out,int groups,int offset,int *exit0){
    int b=offset+blockIdx.x,g=blockIdx.y,t=threadIdx.x;
    int a[Z]={};
    for(int i=part[g]+t;i<part[g+1];i+=128)chain(f,w+X*b,end,i,a,exit0?exit0+b*part[groups]:nullptr);
    __shared__ int r[Z][128];
    #pragma unroll
    for(int j=0;j<Z;j++)r[j][t]=a[j];
    __syncthreads();
    for(int d=64;d;d>>=1){
        if(t<d){
            #pragma unroll
            for(int j=0;j<Z;j++)r[j][t]+=r[j][t+d];
        }
        __syncthreads();
    }
    if(t<Z)out[(b*groups+g)*Z+t]=r[t][0];
}
#else
int main(int argc,char**argv){
    assert(argc==3);
    FILE* f=fopen(argv[1],"rb");assert(f);
    auto read=[&](int n){vector<int> a(n);assert(fread(a.data(),4,n,f)==size_t(n));return a;};
    auto h=read(5);int n=h[0],m=h[1],g=h[2],b=h[3],full=h[4];
    auto data=read(Y*n),w=read(b*X),end=read(m+1),part=read(g+1);
    assert(fgetc(f)==EOF);fclose(f);
    vector<int> res(b*g*Z),exit0(full?b*m:0);
    auto t=chrono::steady_clock::now();
    for(int i=0;i<b;i++)
        for(int j=0;j<g;j++)
            for(int k=part[j];k<part[j+1];k++)chain(data.data(),w.data()+i*X,end.data(),k,res.data()+(i*g+j)*Z,full?exit0.data()+i*m:nullptr);
    printf("%.9f\n",chrono::duration<double>(chrono::steady_clock::now()-t).count());
    f=fopen(argv[2],"wb");assert(f);
    fwrite(res.data(),4,res.size(),f);
    if(full)fwrite(exit0.data(),4,exit0.size(),f);
    fclose(f);
}
#endif
