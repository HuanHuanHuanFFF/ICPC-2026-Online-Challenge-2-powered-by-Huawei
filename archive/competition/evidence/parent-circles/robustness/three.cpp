// Complete audit of re-pairings of three prescribed chords in isolated-500 only.
#include <algorithm>
#include <array>
#include <cassert>
#include <cstdint>
#include <iostream>
#include <tuple>
#include <utility>
#include <vector>

using namespace std;
constexpr int k = 250;
struct Mass { long long o=0, p=0; };
Mass operator+(Mass x, Mass y) { return {x.o+y.o,x.p+y.p}; }
Mass operator-(Mass x, Mass y) { return {x.o-y.o,x.p-y.p}; }
using Edge = pair<int,int>;
using Shape = array<Edge,3>;
using Triple = array<int,3>;
using Six = array<int,6>;
constexpr array<Shape,8> patterns {{
    {{{0,1},{2,3},{4,5}}}, {{{0,1},{2,4},{3,5}}}, {{{0,2},{1,3},{4,5}}},
    {{{0,2},{1,5},{3,4}}}, {{{0,4},{1,2},{3,5}}}, {{{0,4},{1,5},{2,3}}},
    {{{0,5},{1,2},{3,4}}}, {{{0,5},{1,3},{2,4}}}
}};
struct Report {
    int count=0; Triple first={};
    void add(Triple s){ if (!count) first=s; ++count; }
};
array<array<array<Report,5>,8>,8> result;
array<array<Report,4>,8> reverse_result;
array<Mass,501> pref, z, tasks;
long long budget;
int endpoint_count=0, near_count=0, first_count=0, equal_cost=0;
pair<int,long long> direct(const Shape& switched,int first=-1,int second=-1);

long long confirm_pair(Edge a, Edge b) {
    array<int,500> label;
    for(int j=0;j<500;++j) label[j]=j;
    swap(label[a.first],label[a.second]);
    swap(label[b.first],label[b.second]);
    long long cost=0,tokens=1;
    int x=0;
    for(int t=0;t<500;++t){
        assert((x==0)==(t==0));
        cost+=tokens*tasks[x].p+tasks[x].o;
        tokens+=tasks[x].o;
        x=(label[x]+1)%500;
    }
    assert(x==0);
    ++first_count;
    return cost+tokens*tasks[500].p+tasks[500].o-budget;
}

Mass interval(Edge x){ return pref[x.second]-pref[x.first]; }
// 0 = not a cheap pair, 1 = tie, 2 = cheaper than the old word.
int cheap(Edge x, Edge y){
    if (x.first>y.first) swap(x,y);
    if (y.first>=x.second || y.second<=x.second) return 0;
    Mass v=interval(x), w=interval(y);
    long long d=v.p*w.o-v.o*w.p;
    return d<0 ? 2 : d==0;
}
bool moved(const Triple& s,int i){ return i==s[0] || i==s[1] || i==s[2]; }
int status(const Shape& switched,const Triple& s,bool all){
    int best=0;
    Edge witness1{},witness2{};
    auto inspect=[&](Edge a,Edge b){
        int t=cheap(a,b);
        if(t>best) {best=t; witness1=a; witness2=b;}
    };
    for (int i=0;i<3;++i){
        auto e=switched[i];
        for (int j=0;j<i;++j) inspect(e,switched[j]);
        auto test=[&](int t){inspect(e,Edge{t,k+t});};
        if (all) {
            for (int t=0;t<k;++t) if (!moved(s,t)) test(t);
            continue;
        }
        auto [a,b]=e;
        if (b<k){
            int t=a+1; while (moved(s,t)) ++t;
            if (t<b) test(t);
        } else if (a>=k){
            int t=b-k-1; while (moved(s,t)) --t;
            if (t>a-k) test(t);
        } else {
            int l=min(a,b-k)-1, r=max(a,b-k)+1;
            while (moved(s,l)) --l;
            while (moved(s,r)) ++r;
            if (l>=0) test(l);
            if (r<k) test(r);
        }
    }
    if(all && best){
        auto val=confirm_pair(witness1,witness2);
        assert(best==2 ? val<0 : val==0);
    }
    return best;
}
long long area(Six order,const array<Mass,6>& segments){
    long long prefix=0, value=0;
    for (int i:order) {
        value += prefix*segments[i].p;
        prefix += segments[i].o;
    }
    assert(prefix==0);
    return value;
}
pair<int,long long> direct(const Shape& switched,int first,int second){
    array<int,500> partner;
    for (int x=0;x<500;++x) partner[x]=(x+k)%500;
    for (auto [a,b]:switched) partner[a]=b,partner[b]=a;
    if(first>=0) for(int v:{first,second}){
        int u=partner[v];
        assert(u!=v);
        partner[u]=u;
        partner[v]=v;
    }
    int loops=0;
    array<bool,500> marked{};
    long long cost=0,tokens=1;
    for (int i=0;i<500;++i) if (!marked[i]){
        ++loops;
        int x=i;
        while (!marked[x]){
            marked[x]=true;
            cost+=tasks[x].p*tokens+tasks[x].o;
            tokens+=tasks[x].o;
            x=(partner[x]+1)%500;
        }
    }
    return {loops,cost+tasks[500].p*tokens+tasks[500].o-budget};
}
// Return the first tier exhibiting a feasible deletion. The full second endpoint is fixed.
int reverse_test(const Shape& changed,const Triple& s,long long gap){
    array<int,500> partner, pos{};
    array<Mass,500> prefix{};
    for(int i=0;i<500;++i) partner[i]=(i+k)%500;
    for(auto [x,y]:changed) partner[x]=y,partner[y]=x;
    int x=0;
    for(int i=1;i<500;++i){
        x=(partner[x]+1)%500;
        assert(x);
        pos[x]=i;
        prefix[i]=prefix[i-1]+tasks[x];
    }
    assert(partner[x]==499 && prefix[499].p==pref[499].p);
    auto admissible=[&](int i,int j){
        int a=pos[i],b=pos[partner[i]],c=pos[j],d=pos[partner[j]];
        if(a>b) swap(a,b);
        if(c>d) swap(c,d);
        if(a>c){swap(a,c);swap(b,d);}
        if(b<=c || b>=d) return false;
        auto u=prefix[b]-prefix[a], v=prefix[d]-prefix[c];
        long long value=gap+u.p*v.o-u.o*v.p;
        if(value>0) return false;
        auto [rings,seen]=direct(changed,i,j);
        assert(rings==1 && seen==value);
        ++near_count;
        return true;
    };
    int first=0;
    while(moved(s,first)) ++first;
    for(auto e:changed) if(admissible(e.first,first)) return 1;
    for(auto e:changed) for(int t=0;t<500;++t)
        if(t<partner[t] && t!=e.first && admissible(e.first,t)) return 2;
    for(int i=0;i<k;++i) if(!moved(s,i))
        for(int j=i+1;j<k;++j) if(!moved(s,j) && admissible(i,j)) return 3;
    return 0;
}
int main(){
    int n,L;
    cin>>n>>L>>budget;
    assert(n==500 && L==1 && budget==44784821838LL);
    for(int i=1;i<=500;++i){
        int q,r;
        cin>>q>>tasks[i].o>>tasks[i].p>>r;
        assert(q==1 && r==1);
        pref[i]=pref[i-1]+tasks[i];
    }
    for (int j=1;j<500;++j){
        int x=(251*j)%500;
        z[x]=tasks[x]+z[(x+249)%500];
    }
    for(int j=0;j<k-1;++j) assert(cheap({j,k+j},{j+1,k+j+1})==0);
    int count=0, audited=0;
    for(int a=0;a<k;++a) for(int b=a+1;b<k;++b) for(int c=b+1;c<k;++c){
        Triple s{a,b,c};
        Six y{a,b,c,a+k,b+k,c+k},order{},next{};
        int parity=0;
        for(int i=0;i<3;++i){
            parity |= (s[i]%2)<<i;
            order[i]=i+3*(s[i]%2);
            order[i+3]=(order[i]+3)%6;
        }
        array<Mass,6> segment;
        for(int i=0;i<6;++i){
            int j=order[i], r=order[(i+1)%6];
            next[j]=r;
            segment[j]=z[y[r]]-z[y[j]];
        }
        long long base=area(order,segment);
        for(int pi=0;pi<8;++pi){
            Shape switched;
            Six to{},modified{};
            for(int i=0;i<3;++i){
                auto [u,v]=patterns[pi][i];
                switched[i]={y[u],y[v]};
                to[u]=(v+3)%6; to[v]=(u+3)%6;
            }
            int x=0,d=0;
            do { modified[d++]=to[x]; x=next[to[x]]; } while (x);
            long long gap=d<6 ? 0 : area(modified,segment)-base-107750;
            int kind=d<6 ? 0 : gap>0 ? 1 : 2+status(switched,s,false);
            result[pi][parity][kind].add(s);
            if(kind>=2){
                auto [loops,actual]=direct(switched);
                assert(loops==1 && actual==gap);
                ++endpoint_count;
                equal_cost+=gap==0;
                assert(status(switched,s,true)==kind-2);
            }
            if(kind==2){
                int tier=reverse_test(switched,s,gap);
                reverse_result[pi][tier].add(s);
                if (!tier) cerr<<pi<<" "<<a+1<<" "<<b+1<<" "<<c+1<<" "<<gap<<"\n";
            }
            if (++count%4093==0){
                auto [loops,actual]=direct(switched);
                assert((loops==1)==(d==6) && (loops!=1 || gap==actual));
                ++audited;
            }
        }
    }
    cout<<count<<" "<<audited<<"\n";
    for(int i=0;i<8;++i) for(int j=0;j<8;++j) for(int t=0;t<5;++t){
        auto [freq,tri]=result[i][j][t];
        if (freq) cout<<i<<" "<<j<<" "<<t<<" "<<freq<<" "<<tri[0]+1<<" "<<tri[1]+1<<" "<<tri[2]+1<<"\n";
    }
    cout<<"reverse_test\n";
    for(int i=0;i<8;++i) for(int t=0;t<4;++t){
        auto [n,tri]=reverse_result[i][t];
        if(n) cout<<i<<" "<<t<<" "<<n<<" "<<tri[0]+1<<" "<<tri[1]+1<<" "<<tri[2]+1<<"\n";
    }
    assert(endpoint_count==162234 && first_count==147489 && near_count==14741);
    cout<<"confirmed "<<endpoint_count<<" "<<equal_cost<<" "<<first_count<<" "<<near_count<<"\n";
}
