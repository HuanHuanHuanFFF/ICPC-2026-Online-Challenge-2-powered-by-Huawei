#include "frontier.hpp"
#include <numeric>
#include <chrono>
#include <iostream>
#include <random>
#include <iomanip>
#include <string>
using namespace std;
using rotation_frontier::Table;
struct Node {int l,r;vector<int> pre;};
long long words,spans,triples,perms,legal,windowChecks;
long long costRows,costTrials;
void check_cost(const Table& t,const int* o,const int* p,long long slack){
    auto ans=rotation_frontier::witness(t,o,p,slack);
    for(int i=0;i<int(ans.size());i++){
        ++costRows;
        auto [b,h,w,e]=t.rows[i];
        long long x=o[b]-o[b-h],y=p[b]-p[b-h];
        int best=0;long long bestNum=0,bestDen=1;
        for(int d=1;d<=w;d++){
            ++costTrials;
            long long u=o[b+d]-o[b],v=p[b+d]-p[b];
            long long ex=u*y-x*v-slack;
            if(!best||__int128_t(ex)*bestDen<__int128_t(bestNum)*v){bestNum=ex;bestDen=v;best=d;}
        }
        assert(ans[i]==(bestNum<=0?best:0));
    }
}
long long edgeBound(int n,int k){return 1LL*(k-1)*(2*n-k)/2;}
long long cutBound(int n,int k){return 1LL*(k-1)*(n/2)*(n-n/2);}
long long groups(int n,int k){
    int a=(n-k+2)/2;
    long long z=0;for(int i=0;i<k-1;i++)z+=1LL*(a+i)*(n-a-i);
    return z;
}
void color(int n,int k,int key,Table& q,long long& mx){
    int s[20]{},p[20]{},occ[20]{},h[20]{},r[20][20]{},owner[20]{};
    Node a[20];
    ++words;
    for(int i=1;i<=n;i++){
        p[i]=i;s[i]=key%k;key/=k;
        a[i]={1,n,{}};
        if(occ[s[i]])a[i].pre.push_back(occ[s[i]]);
        occ[s[i]]=i;
    }
    int t=0;
    for(int i=0;i<k;i++)if(i!=s[1])owner[i]=1<<t++;
    for(int j=2;j<=n;j++){
        int x=s[j-1],y=s[j];h[j]=h[j-1];
        if(x!=y){h[j]^=owner[y];swap(owner[x],owner[y]);}
    }
    for(int i=1;i<=n;i++)for(int j=i;j<=n;j++)r[i][j]=r[i][j-1]|(1<<s[j]);
    long long total=0,bound=0,internal=0,others=0;
    int bits=0,present=0,unique[20]{},mixed[20]{};
    for(int j=1;j<=n;j++){
        if(!(bits>>s[j]&1))unique[j]=++present;
        bits|=(1<<s[j]);
    }
    for(int i=1;i<n;i++)for(int j=i+1;j<=n;j++){
        int m=0;
        for(int b=i;b<j;b++){
            m+=!(r[i][b]&r[b+1][j]); ++triples;
        }
        int d=__builtin_popcount(h[i]^h[j]);
        assert(m<=d);++spans;total+=m;bound+=d;
        int fwd=0,bwd=0;
        for(int z=i;s[z]!=s[j];z++)fwd|=1<<s[z];
        for(int z=j;s[z]!=s[i];z--)bwd|=1<<s[z];
        assert(m<=__builtin_popcount(fwd)&&m<=__builtin_popcount(bwd));
        if(unique[i]&&unique[j])internal+=m;
        else if(unique[i]||unique[j])mixed[unique[i]?j:i]+=m;
        else others+=m;
    }
    assert(internal<=(present+1)*present*(present-1)/6);
    for(int i=1;i<=n;i++)assert(mixed[i]<=present*(present-1)/2);
    assert(others<=cutBound(n-present,present));
    assert(total<=rotation_frontier::maximum(n,present));
    q.build(n,p,a);
    assert(q.total==total&&total<=bound&&bound<=cutBound(n,k));
    assert((long long)q.rows.size()<=edgeBound(n,k)&&q.first<=edgeBound(n,k));
    mx=max(mx,total);
}
bool valid(const vector<int>& p,const vector<Node>& a){
    int n=(int)p.size()-1,seen=0;
    for(int i=1;i<=n;i++){
        auto& z=a[p[i]];
        if(z.l>i||z.r<i)return false;
        for(int j:z.pre)if(!(seen&(1<<j)))return false;
        seen|=1<<p[i];
    }
    return true;
}
void tiny(Table& t){
    mt19937 gen(128799);
    for(int z=0;z<240;z++){
        int n=z%8+1;
        vector<int> p(n+1);iota(p.begin(),p.end(),0);
        vector<Node> v(n+1);
        for(int i=1;i<=n;i++){
            v[i].l=1+(z%5?int(gen()%i):0);
            v[i].r=n-(z%5?int(gen()%(n-i+1)):0);
            for(int j=1;j<i;j++)if(gen()%7==0)v[i].pre.push_back(j);
        }
        do{
            ++perms;
            if(!valid(p,v))continue;
            ++legal;t.build(n,p.data(),v.data());
            int po[12]={},pp[12]={};
            for(int i=1;i<=n;i++){po[i]=po[i-1]+(z%9?gen()%50001:100);pp[i]=pp[i-1]+(z%10?1+gen()%10000:50);}
            check_cost(t,po,pp,0);check_cost(t,po,pp,gen()%350000000);
            long long f=0;
            for(int b=1;b<n;b++)for(int a=b-1;a>=0;a--)for(int d=b+1;d<=n;d++){
                auto cp=p;
                rotate(cp.begin()+a+1,cp.begin()+b+1,cp.begin()+d+1);
                ++windowChecks;
                if(!valid(cp,v))continue;
                assert(f<t.total);
                auto [aa,bb,dd]=t.decode(f++);
                assert(a==aa&&b==bb&&d==dd);
            }
            assert(f==t.total);
        }while(next_permutation(p.begin()+1,p.end()));
    }
}
void bulk(Table& t){
    string key;int n,k,m,reps=128;long long hb;
    cout<<setprecision(8)<<fixed;
    cout<<"case,n,k,rows,first,triples,rows_upper,hamming_upper,universal_upper,mean_us,digest,affordable_rows,budget_us,sharp\n";
    while(cin>>key>>n>>k>>m>>hb){
        vector<int> order(n+1),po(n+1),pp(n+1);vector<Node> v(n+1);
        for(int i=1;i<=n;i++)cin>>order[i];
        for(int i=1;i<=n;i++)cin>>v[i].l>>v[i].r;
        long long spare;cin>>spare;for(int i=1;i<=n;i++)cin>>po[i]>>pp[i];
        while(m--){int u,w;cin>>u>>w;v[w].pre.push_back(u);}
        if(!cin)abort();
        t.build(n,order.data(),v.data()); // warm-up allocates row capacity
        uint64_t digest=0;
        auto st=chrono::steady_clock::now();
        for(int z=0;z<reps;z++){
            t.build(n,order.data(),v.data());
            digest=digest*1000003+t.total;
            if(t.total){auto [a,b,d]=t.decode(digest%t.total);digest+=a*1000000+b*1000+d;}
        }
        double usec=chrono::duration<double,micro>(chrono::steady_clock::now()-st).count()/reps;
        auto witness=rotation_frontier::witness(t,po.data(),pp.data(),spare);
        auto start=chrono::steady_clock::now();
        for(int z=0;z<32;z++){
            auto candidate=rotation_frontier::witness(t,po.data(),pp.data(),spare);
            if(candidate.size())digest+=candidate[z%candidate.size()];
        }
        double query=chrono::duration<double,micro>(chrono::steady_clock::now()-start).count()/32;
        check_cost(t,po.data(),pp.data(),spare);check_cost(t,po.data(),pp.data(),0);
        check_cost(t,po.data(),pp.data(),1000000000000000LL);
        assert(t.total<=hb&&hb<=cutBound(n,k)&&t.total<=rotation_frontier::maximum(n,k));
        assert((long long)t.rows.size()<=edgeBound(n,k)&&t.first<=edgeBound(n,k));
        cout<<key<<","<<n<<","<<k<<","<<t.rows.size()<<","<<t.first<<","<<t.total<<","<<edgeBound(n,k)<<","<<hb<<","<<cutBound(n,k)<<","<<usec<<","<<digest<<","<<count_if(witness.begin(),witness.end(),[](int x){return x>0;})<<","<<query<<","<<rotation_frontier::maximum(n,k)<<"\n";
    }
}
int main(){
    Table t;
    for(int k=2;k<=4;k++){
        int num=1;
        for(int n=1;n<=(k==2?14:k==3?10:8);n++){
            num*=k;if(n<k)continue;
            long long mx=0;
            for(int key=0;key<num;key++)color(n,k,key,t,mx);
            assert(mx==groups(n,k)&&mx==rotation_frontier::maximum(n,k));
            cerr<<"max "<<k<<' '<<n<<' '<<mx<<' '<<groups(n,k)<<"\n";
        }
    }
    tiny(t);
    cerr<<"words "<<words<<" spans "<<spans<<" triples "<<triples<<" perms "<<perms<<" legal "<<legal<<" windowChecks "<<windowChecks<<"\n";
    bulk(t);
    cerr<<"costRows "<<costRows<<" costTrials "<<costTrials<<"\n";
}
