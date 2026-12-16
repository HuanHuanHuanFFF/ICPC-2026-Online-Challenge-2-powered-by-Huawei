#include "quota_distance.hpp"
#include "cut_distance.hpp"
#include <cstdio>
#include <cstdlib>
#include <string_view>
using namespace mcut;
using I=std::vector<int>;
using Graph=std::vector<std::pair<int,int>>;
using U=unsigned long long;
static unsigned seed=0x14B56192u;
static unsigned next_u(){seed^=seed<<13;seed^=seed>>17;seed^=seed<<5;return seed;}
static void gaps(){
    U queries=0,tests=0;
    for(int n=2,p=9;n<=6;++n,p*=3)for(int s=0;s<p;++s) {
        int c[7],z=s;
        for(int v=0;v<n;++v) {c[v]=-1+z%3;z/=3;}
        for(int i=0;i<n;++i)for(int j=0;j<n;++j)if(j!=i && j!=i+1) {
            int f[7];std::fill(f,f+n+1,n);
            for(int m=0;m<(1<<n);++m) {
                bool valid=true;int cnt=0,d=0;
                for(int v=0;v<n;++v){
                    int a=(m>>v)&1;
                    if(c[v]>=0 && c[v]!=a)valid=false;
                    cnt+=a;
                    if(v+1<n && (v==i || v+1==j || a!=((m>>(v+1))&1)))++d;
                }
                if(valid)f[cnt]=std::min(f[cnt],d);
                ++tests;
            }
            for(int a=0;a<=n;++a)for(int b=a;b<=n;++b) {
                int expected=*std::min_element(f+a,f+b+1),got=Gaps::solve(c,n,i,j,a,b);
                ++queries;
                if(expected!=got) {
                    std::printf("FAIL n=%d mask=%d i=%d j=%d a=%d b=%d expected=%d got=%d\n",n,s,i,j,a,b,expected,got);
                    std::exit(1);
                }
            }
        }
    }
    std::printf("all_ternary_n2..6 assignments=%llu cardinality_queries=%llu\n",tests,queries);
}
static int distance(const I& p) {
    int d=0;
    for(int v=1;v<int(p.size());++v)d+=p[v]!=1+p[v-1];
    return d;
}
static bool legal(const I& a,const I& l,const I& r,const Graph& dag,I& pos) {
    int n=int(l.size());
    if(int(a.size())!=n)return false;
    std::fill(pos.begin(),pos.end(),-1);
    for(int i=0;i<n;++i) {
        int v=a[i];
        if(v<0 || v>=n || pos[v]!=-1 || i<l[v] || i>r[v])return false;
        pos[v]=i;
    }
    for(auto [u,v]:dag)if(pos[u]>=pos[v])return false;
    return true;
}
static I normalize(int i,int j,const I& pos) {
    int n=int(pos.size());I a;a.reserve(n);
    auto part=[&](int l,int r,int c=-1) {
        for(int v=l;v<r;++v)if(c<0 || int(pos[v]<=pos[i])==c)a.push_back(v);
    };
    if(j<i) {
        part(0,j);part(j,i+1,1);part(j,i+1,0);part(i+1,n);
    } else {
        int x=0,y=n;
        for(int v=0;v<i;++v)if(pos[v]+1!=pos[v+1])x=i;
        for(int v=j;v+1<n;++v)if(pos[v]+1!=pos[v+1])y=j+1;
        part(0,x);part(i+1,j,1);part(x,i+1);part(j,y);part(i+1,j,0);part(y,n);
    }
    return a;
}
static void windows() {
    U graphs=0,perms=0,structure=0,affordable=0,normal=0,normal_orig=0,queries=0;
    U static_help=0,sweep_help=0,loose=0,fee_miss=0,bad_window=0;
    for(int n=2;n<=8;++n)for(int rep=0;rep<40;++rep) {
        ++graphs;
        int rate=(rep/3%4)*23;
        Graph dag;I l(n),r(n),o(n),p(n),a(n),pos(n),py(n);
        for(int i=0;i<n;++i){
            a[i]=i;
            l[i]=rep%3?int(next_u()%(i+1)):0;
            r[i]=rep%3?i+int(next_u()%(n-i)):n-1;
            o[i]=rep%5?int(next_u()%11):1;
            p[i]=rep%5?1+int(next_u()%9):1;
            for(int j=i+1;j<n;++j) if(int(next_u()%100)<rate)dag.emplace_back(i,j);
        }
        if(rep%3==1) {
            for(int i=1;i<n;++i)l[i]=std::max(l[i],l[i-1]);
            for(int i=n-2;i>=0;--i)r[i]=std::min(r[i],r[i+1]);
        }
        I L=l,R=r;
        for(int i=n-2;i>=0;--i)L[i]=std::min(L[i],L[i+1]);
        for(int i=1;i<n;++i)R[i]=std::max(R[i],R[i-1]);
        auto cash=[&](const I& b){
            int c=0,h=1;
            for(int x:b) {c+=h*p[x]+o[x];h+=o[x];}
            return c;
        };
        int budget=(rep%2)?cash(a):1000000;
        Quota q(l,r,dag);Distance t(n,dag);
        I ds(n*n,n),df(n*n,n);
        do {
            ++perms;
            if(!legal(a,l,r,dag,pos))continue;
            ++structure;bool ok=cash(a)<=budget;affordable+=ok;
            int d=distance(a);
            for(int h=0;h+1<n;++h) {
                int i=a[h],j=a[h+1],z=i*n+j;
                ds[z]=std::min(ds[z],d);
                if(ok)df[z]=std::min(df[z],d);
                if(j==i+1)continue;
                ++normal; normal_orig+=(l==L&&r==R);
                I b=normalize(i,j,pos);
                if(!legal(b,L,R,dag,py)||py[i]+1!=py[j]||distance(b)>d) {
                    std::printf("FAIL NORMAL n=%d rep=%d i=%d j=%d d=%d\n",n,rep,i,j,d);
                    std::exit(1);
                }
                if(!legal(b,l,r,dag,py))++bad_window;
                else if(ok && cash(b)>budget)++fee_miss;
            }
        }while(std::next_permutation(a.begin(),a.end()));
        for(int i=0;i<n;++i)for(int j=0;j<n;++j)if(i!=j) {
            ++queries;int z=i*n+j;
            int qt=q.bound(i,j),qs=q.bound(i,j,true),d=t.solve(i,j);
            if(qt>qs || std::max(d,qs)>ds[z] || ds[z]>df[z]) {
                std::printf("FAIL LOWER n=%d rep=%d i=%d j=%d dag=%d q=%d sweep=%d ds=%d df=%d\n",
                    n,rep,i,j,d,qt,qs,ds[z],df[z]);std::exit(1);
            }
            static_help+=qt>d;
            sweep_help+=qs>std::max(qt,d);
            loose+=std::max(d,qs)<ds[z];
        }
    }
    std::printf("graphs=%llu permutations=%llu dag_and_windows=%llu affordable=%llu queries=%llu static_gt_dag=%llu sweep_strictly_more=%llu joint_still_loose=%llu\n",
        graphs,perms,structure,affordable,queries,static_help,sweep_help,loose);
    std::printf("normalizations=%llu monotone_original=%llu nonmonotone_window_misses=%llu extra_budget_misses=%llu\n",
        normal,normal_orig,bad_window,fee_miss);
}
static void pressure() {
    for(int n=4;n<=30;n+=2) {
        Graph g;
        for(int v=1;v<n-1;v+=2)g.emplace_back(v,n-1);
        I l(n,0),r(n);
        for(int v=0;v<n;++v)r[v]=std::min(n-1,v+n/2);
        Quota q(l,r,g);Distance t(n,g);
        int d=t.solve(n-1,0),s=q.bound(n-1,0);
        if(d!=1 || s!=n-1) {std::printf("FAIL pressure n=%d d=%d s=%d\n",n,d,s);std::exit(1);}
    }
    std::puts("pressure n=4,6,...,30 DAG=1 window_quota=n-1");
}
int main(int argc,char**argv){
    if(argc!=2)return 2;
    std::string_view mode=argv[1];
    if(mode=="gaps")gaps();
    else if(mode=="windows") {windows();pressure();}
    else return 2;
    std::puts("PASS");
}
