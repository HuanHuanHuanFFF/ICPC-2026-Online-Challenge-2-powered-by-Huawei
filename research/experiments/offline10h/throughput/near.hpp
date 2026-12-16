#pragma once
#include <vector>
#include <algorithm>
#include <cassert>
// Distance-preserving neighborhood. If positions x < y in the root satisfy y-x >= K,
// impose x before y. Return the best linear objective without enforcing the budget.
namespace near_order {
using Wide=__int128_t;
struct Result { Wide value;std::vector<int> order; };
template<int K,class Node,class Edge>
Result optimize(int n,const int* root,const Node* v,long long rate,Edge edge) {
    constexpr int M=1<<(K-1),W=2*K+1;
    constexpr Wide neg=-(Wide(1)<<126);
    int size=(n+2)*M*W;
    std::vector<Wide> D(size,neg);
    std::vector<int> prev(size,-1),pos(n+1),sum(n+1);
    for(int i=1;i<=n;++i){pos[root[i]]=i;sum[i]=sum[i-1]+v[root[i]].o;}
    auto id=[](int i,int mask,int delta){return (i*M+(mask>>1))*W+K+delta;};
    const int start=id(1,0,-1);D[start]=0;
    for(int i=1;i<=n;i++){
        int count=std::min(n+1-i,K);
        int out[M]={};
        int need[K]={};
        for(int j=0;j<count;j++)for(int x:v[root[i+j]].pre){
            assert(pos[x]<i+j);if(pos[x]>=i)need[j]|=1<<(pos[x]-i);
        }
        for(int bits=0;bits<(1<<count);bits+=2){
            int base=id(i,bits,0);
            if(bits)out[bits>>1]=out[(bits&(bits-1))>>1]+v[root[i+__builtin_ctz(bits)]].o;
            int place=i+__builtin_popcount(bits);
            int carry=sum[i-1]+out[bits>>1];
            for(int j=0;j<count;j++){
                int z=root[i+j];
                if(((bits>>j)&1)||(need[j]&~bits)||place<v[z].l||place>v[z].r)continue;
                int t=bits|(1<<j);
                int len=__builtin_ctz(~unsigned(t));
                int next=id(i+len,t>>len,j-len);
                auto gain=-Wide(rate)*carry*v[z].p;
                for(int l=-std::min(K,i);l<count;l++)if(D[base+l]!=neg){
                    auto x=D[base+l]+gain+edge(root[i+l],z);
                    if(x>D[next])D[next]=x,prev[next]=base+l;
                }
            }
        }
    }
    int t=id(n+1,0,0);
    int end=std::max_element(D.begin()+t-K,D.begin()+t)-D.begin();
    assert(D[end]!=neg);
    Result r{D[end],std::vector<int>(n+1)};
    for(int j=n;j>=1;j--){
        int last=end/(M*W)+end%W-K;
        assert(last>=1&&last<=n);
        r.order[j]=root[last];end=prev[end];
    }
    assert(end==start);return r;
}
}
