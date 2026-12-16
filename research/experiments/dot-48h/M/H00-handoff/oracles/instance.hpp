// Integer input and independent direct objective for the radius experiments.
// Coordinates are 0-based in P order. Only id[] is 1-based for printing.
#ifndef M_INSTANCE_HPP
#define M_INSTANCE_HPP
#include "score_order.hpp"
#include <algorithm>
#include <cstdio>
#include <utility>
namespace mcase {
using mscore::Score;
using mscore::I64;
using Vec=std::vector<int>;
using Edges=std::vector<std::pair<int,int>>;
inline void require(bool c,const char* msg){if(!c)throw msg;}
struct Reader {
    std::FILE* f;
    explicit Reader(const char* path):f(std::fopen(path,"rb")){require(f!=nullptr,"cannot open input");}
    Reader(const Reader&)=delete;
    Reader& operator=(const Reader&)=delete;
    ~Reader(){if(f)std::fclose(f);}
    // Read a nonnegative integer or a three-decimal fixed point token.
    I64 get(I64 lo,I64 hi,bool real=false,int max_digits=19) {
        char w[40];
        require(std::fscanf(f,"%39s",w)==1,"short input");
        int i=0;
        I64 a=0;
        while(w[i]>='0' && w[i]<='9') {
            require(i<max_digits && a<=1000000000000000LL,"too many digits");
            a=10*a+w[i++]-'0';
        }
        require(i>0,"missing digits");
        if(real) {
            require(i<=3,"fixed point format");
            int h=0;
            if(w[i]=='.') {
                ++i;
                while(h<3 && w[i]>='0'&&w[i]<='9') {a=10*a+w[i++]-'0';++h;}
                require(h>0,"missing fractional part");
            }
            while(h++<3)a*=10;
        }
        require(!w[i] && lo<=a && a<=hi,"invalid token or range");
        return a;
    }
    void finish(){
        char c=0;
        require(std::fscanf(f," %c",&c)==EOF && !std::ferror(f),"extra data or input error");
    }
};
struct Instance {
    int n=0,Q=0;
    I64 C0=0,B=0;
    Vec id,O,p,l,r,S,R;
    Edges dag;
    explicit Instance(int n_=0):n(n_),id(n),O(n),p(n),l(n),r(n,n-1),S(n*n),R(n*n){
        for(int i=0;i<n;++i)id[i]=i+1;
    }
    int upperH() const {return Q+100000*(n-1);}
    bool structural(const Vec& a,Score& z) const {
        if(int(a.size())!=n)return false;
        int pos[500];std::fill(pos,pos+n,-1);
        z={C0,Q,0}; I64 prefix=0;
        for(int t=0;t<n;++t) {
            int v=a[t];
            if(v<0 || v>=n || pos[v]>=0 || t<l[v] || t>r[v])return false;
            pos[v]=t;
            z.cost+=prefix*p[v];prefix+=O[v];
            if(t){int j=a[t-1]*n+v;z.h+=S[j];z.risk+=R[j];}
        }
        for(auto [u,v]:dag)if(pos[u]>=pos[v])return false;
        return true;
    }
    bool direct(const Vec& a,Score& z) const {
        return structural(a,z) && z.cost<=B;
    }
    Vec identity() const {
        Vec v(n);for(int i=0;i<n;++i)v[i]=i;return v;
    }
    Score anchor() const {
        Score v{};require(direct(identity(),v),"anchor infeasible");return v;
    }
};
inline Instance read(const char* instance_path,const char* order_path) {
    Reader g(instance_path),o(order_path);
    int n=int(g.get(1,500));Instance a(n);
    I64 L=g.get(1,200000);a.B=g.get(1,1000000000000000LL);
    Vec pos(n,-1);
    for(int t=0;t<n;++t) {
        int v=int(o.get(1,n,false,10))-1;
        require(pos[v]<0,"repeated vertex");
        pos[v]=t; a.id[t]=v+1;
    }
    o.finish();
    for(int v:pos) {
        a.Q+=int(g.get(0,100000,true));
        a.O[v]=int(g.get(0,50000));a.p[v]=int(g.get(1,10000));
        I64 q=g.get(1,10000);a.C0+=q*a.O[v]+L*a.p[v];
    }
    for(int t=0;t<2;++t) {
        Vec& mat=t?a.R:a.S;
        for(int u:pos)for(int v:pos)
            mat[u*n+v]=int(g.get(0,u==v?0:t?1000:100000,true));
    }
    int m=int(g.get(0,5000));Vec seen(n*n,0);
    for(int h=0;h<m;++h){
        int u=pos[g.get(1,n)-1], v=pos[g.get(1,n)-1];
        require(u<v && !seen[u*n+v],"invalid DAG, duplicate, or root order");
        seen[u*n+v]=1;a.dag.emplace_back(u,v);
    }
    for(int v:pos) {
        a.l[v]=int(g.get(1,n))-1;
        a.r[v]=int(g.get(1,n))-1;
    }
    g.finish();a.anchor();return a;
}
}
#endif
