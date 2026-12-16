// Shared integer scoring. One policy and one input at a time.
#ifdef __CUDACC__
#define FN __device__ __forceinline__
#else
#include <cstdio>
#include <cstdlib>
#include <vector>
#include <chrono>
#include <cassert>
#define FN inline
#endif
struct Rule{int a,b,c,x,y,z;};
struct Score{int value,count,ids;};
FN bool use(const int* f,Rule w,int k,int n) {
    return 32*f[k]+w.x*f[w.a*n+k]+w.y*f[w.b*n+k]+w.z*f[w.c*n+k]<0;
}
#ifdef __CUDACC__
extern "C" __global__ void score(const int* f,const int* y,const int* end,const Rule *pol,Score* out,int n,int groups,int base,int* flags){
    int t=threadIdx.x,g=blockIdx.y,id=base+blockIdx.x;
    Rule w=pol[id];
    int v=0,c=0,fi=0;
    for(int k=end[g]+t;k<end[g+1];k+=128){
        int z=use(f,w,k,n);
        v+=z*y[k];c+=z;fi+=z*k;
        if(flags)flags[id*n+k]=z;
    }
    __shared__ Score s[128];
    s[t]={v,c,fi};
    __syncthreads();
    for(int b=64;b>0;b>>=1){
        if(t<b){s[t].value+=s[t+b].value;s[t].count+=s[t+b].count;s[t].ids+=s[t+b].ids;}
        __syncthreads();
    }
    if(t==0)out[id*groups+g]=s[0];
}
#else
template<class T>std::vector<T> get(FILE* f,int n){
    std::vector<T> v(n); if(fread(v.data(),sizeof(T),n,f)!=size_t(n))std::abort();return v;
}
int main(int argc,char**argv){
    assert(argc==4);
    FILE* in=fopen(argv[1],"rb");assert(in);
    auto h=get<int>(in,5);
    int n=h[0],d=h[1],groups=h[2],r=h[3],full=h[4];
    auto f=get<int>(in,n*d),y=get<int>(in,n),end=get<int>(in,groups+1);
    auto w=get<Rule>(in,r);fclose(in);
    std::vector<Score> out(r*groups);
    std::vector<int> flags(full?r*n:0);
    auto now=[](){return std::chrono::steady_clock::now();};
    auto t=now();
    for(int rep=0;rep<std::atoi(argv[3]);++rep){
        for(int i=0;i<r;i++){
            Rule rule=w[i];
            for(int g=0;g<groups;g++){
                int value=0,num=0,ids=0;
                for(int k=end[g];k<end[g+1];k++){
                    int z=use(f.data(),rule,k,n);
                    value+=z*y[k]; num+=z; ids+=z*k;
                    if(full)flags[i*n+k]=z;
                }
                out[i*groups+g]={value,num,ids};
            }
        }
        auto u=now(); printf("%.7f\n",std::chrono::duration<double>(u-t).count());t=u;
    }
    FILE* file=fopen(argv[2],"wb");assert(file);
    fwrite(out.data(),sizeof(Score),out.size(),file);
    if(full)fwrite(flags.data(),sizeof(int),flags.size(),file);
    return fclose(file);
}
#endif
