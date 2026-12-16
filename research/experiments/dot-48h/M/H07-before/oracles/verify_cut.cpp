// Exhaust every forward DAG (not just reduced posets) and every topological order.
// Truth is built from permutations first; no use of cut logic in the reference.
#include "cut_distance.hpp"
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <ctime>
using std::vector;
using Edge=std::pair<int,int>;
using u64=std::uint64_t;
using u32=std::uint32_t;
using Byte=unsigned char;

static int dist(const vector<int>& a) {
    int n=int(a.size()), d=n-1;
    for(int z=1;z<n;++z) d-=a[z-1]+1==a[z];
    return d;
}
static bool legal(int n,const vector<Edge>& v,const vector<int>& a,int i,int j,int d) {
    if(int(a.size())!=n || dist(a)!=d) return false;
    int b[7]={};
    for(int z=0;z<n;++z) {
        if(a[z]<0 || a[z]>=n || b[a[z]]) return false;
        b[a[z]]=z+1;
    }
    if(b[i]+1!=b[j]) return false;
    for(auto [r,s]:v) if(b[r]>=b[s]) return false;
    return true;
}
static bool full(int n) {
    vector<Edge> pairs;
    for(int i=0;i<n;++i) for(int j=i+1;j<n;++j) pairs.emplace_back(i,j);
    int m=int(pairs.size()), n2=n*n;
    const u32 num=1u<<m;
    vector<Byte> truth(num*n2,Byte(n));
    vector<int> a(n),r(n),w;
    for(int i=0;i<n;++i) a[i]=i;
    u64 reps=0, perms=0;
    do {
        ++perms;
        for(int i=0;i<n;++i) r[a[i]]=i;
        u32 ok=0;
        for(int i=0;i<m;++i) if(r[pairs[i].first]<r[pairs[i].second]) ok|=1u<<i;
        Byte d=Byte(dist(a));
        for(u32 mask=ok;;mask=(mask-1)&ok) {
            ++reps;
            for(int i=1;i<n;++i) {
                Byte &x=truth[mask*n2+a[i-1]*n+a[i]];
                x=std::min(x,d);
            }
            if(!mask) break;
        }
    } while(std::next_permutation(a.begin(),a.end()));
    u64 checks=0, witnessed=0, capped=0, eq[7]={}, h=1469598103934665603ULL;
    vector<Edge> dag;
    for(u32 mask=0;mask<num;++mask) {
        dag.clear();
        for(int i=0;i<m;++i) if((mask>>i)&1) dag.push_back(pairs[i]);
        mcut::Distance t(n,dag);
        for(int i=0;i<n;++i) for(int j=0;j<n;++j) {
            int expect=int(truth[mask*n2+i*n+j]), got=t.solve(i,j,n-1,&w);
            if(got!=expect || (got<n ? !legal(n,dag,w,i,j,expect) : !w.empty())) {
                std::printf("FAIL n=%d mask=%u i=%d j=%d got=%d expected=%d w=",
                            n,mask,i,j,got,expect);
                for(int v:w) std::printf("%d,",v);
                std::puts("");
                return false;
            }
            if(i==j) continue;
            ++checks; ++eq[expect];
            witnessed+=expect<n;
            h=(h^u64(expect))*1099511628211ULL;
            int a0=n<=5?0:int((mask*37u+i*31u+j*17u)%n);
            for(int k=a0;k<(n<=5?n:a0+1);++k) {
                ++capped;
                int z=t.solve(i,j,k,&w);
                if(z!=std::min(expect,k+1) || (z<=k ? !legal(n,dag,w,i,j,z) : !w.empty())) {
                    std::printf("FAIL CAP n=%d mask=%u i=%d j=%d k=%d got=%d expected=%d\n",
                                n,mask,i,j,k,z,std::min(expect,k+1));
                    return false;
                }
            }
        }
    }
    std::printf("n=%d dags=%u perms=%llu legal_orders=%llu pairs=%llu witnessed=%llu impossible=%llu capped_queries=%llu d0..inf=",
                n,num,(unsigned long long)perms,(unsigned long long)reps,(unsigned long long)checks,
                (unsigned long long)witnessed,(unsigned long long)(checks-witnessed),(unsigned long long)capped);
    for(int i=0;i<=n;++i) std::printf("%s%llu",i?",":"",(unsigned long long)eq[i]);
    std::printf(" trace=%016llx\n",(unsigned long long)h);
    return true;
}
int main(int argc,char** argv) {
    const int hi=argc==2?std::atoi(argv[1]):6;
    if(hi<1 || hi>6) return 2;
    for(int n=1;n<=hi;++n) if(!full(n)) return 1;
    std::puts("PASS");
}
