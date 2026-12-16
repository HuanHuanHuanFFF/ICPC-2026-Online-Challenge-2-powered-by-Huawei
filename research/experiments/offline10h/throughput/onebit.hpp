#pragma once
#include <array>
#include <vector>
#include <cassert>
#include <algorithm>
// Optimize over exact old-adjacency break sets at Hamming distance <= 1 in total linear time.
namespace onebit {
using I=__int128_t;using ll=long long;
struct Result{
    bool ok=false;I gain=0;ll delta=0;
    int edit=0; // +position insert, -position delete, 0 leave unchanged
    std::vector<int> order;
};
struct Tile{
    int a,b,d; // b=0 indicates a single unchanged contracted block (a,d]
    int first()const{return b?b+1:a+1;}
    int last()const{return b?b:d;}
};
struct Cell{bool ok=false;I value=0;ll fee=0;int type=0;};
template<class Node,class Weight>
Result solve(int n,const int* order,const Node* v,const std::vector<int>& cuts,ll rate,Weight price){
    const int k=int(cuts.size())+1;
    std::vector<int> b{0};b.insert(b.end(),cuts.begin(),cuts.end());b.push_back(n);
    std::vector<int> pos(n+1),num(n+1),po(n+1),pp(n+1),lt(n+1),rt(n+1),lo(n+1),hi(n+1),
                     mn(k+1),mx(k+1),cross(n+1),left(k+1,n),right(k+1,n);
    std::vector<std::vector<int>> succ(n+1);
    auto E=[&](int i,int j)->I{return (i&&j)?price(order[i],order[j]):0;};
    I baseline=0;
    for(int t=1;t<=k;++t){
        assert(b[t]>b[t-1]);
        for(int i=b[t-1]+1;i<=b[t];++i){
            int x=order[i];pos[x]=i;num[i]=t;
            po[i]=po[i-1]+v[x].o;pp[i]=pp[i-1]+v[x].p;
            lt[i]=i-v[x].l;rt[i]=v[x].r-i;
            right[t]=hi[i]=std::min(right[t],rt[i]);
            for(int y:v[x].pre){
                int j=pos[y];assert(j&&j<i);
                succ[j].push_back(i);
                if(num[j]==t)++cross[j],--cross[i];
            }
        }
        for(int i=b[t];i>b[t-1];--i)left[t]=lo[i]=std::min(left[t],lt[i]);
        if(t<k)baseline+=E(b[t],b[t]+1);
    }
    for(int i=1;i<=n;i++)cross[i]+=cross[i-1];
    for(int t=1;t<k;t++){
        int mid=b[t],a=b[t-1],d=b[t+1];
        mn[t]=mx[t]=mid;
        for(int j=mid+1;j<=b[std::min(k,t+2)];j++){
            if(j-mid>right[t]||lt[j]<mid-a)break;
            bool bad=false;for(int x:v[order[j]].pre)if(pos[x]>a&&pos[x]<=mid){bad=true;break;}
            if(bad)break;
            mx[t]=j;
        }
        for(int j=mid;j>b[std::max(0,t-2)];--j){
            if(mid-j+1>left[t+1]||rt[j]<d-mid)break;
            bool bad=false;for(int x:succ[j])if(x>mid&&x<=d){bad=true;break;}
            if(bad)break;
            mn[t]=j-1;
        }
    }
    auto feasible=[&](Tile x){
        if(!x.b)return true;
        int t=num[x.b];
        if(x.b==b[t]){
            if(x.a==b[t-1])return x.d<=mx[t];
            assert(x.d==b[t+1]);return x.a>=mn[t];
        }
        assert(x.a==b[t-1]&&x.d==b[t]);
        return !cross[x.b]&&hi[x.b]>=x.d-x.b&&lo[x.b+1]>=x.b-x.a;
    };
    auto fee=[&](Tile x)->ll{
        if(!x.b)return 0;
        return 1LL*(po[x.d]-po[x.b])*(pp[x.b]-pp[x.a])-1LL*(pp[x.d]-pp[x.b])*(po[x.b]-po[x.a]);
    };
    auto add=[&](Tile x)->I{return x.b?E(x.d,x.a+1)-I(rate)*fee(x):0;};
    auto better=[](I val,ll dc,const Cell& y){
        return !y.ok||val>y.value||(val==y.value&&dc<y.fee);
    };
    auto old=[&](int a,int t){return Tile{b[a],t?b[a+1]:0,b[a+1+t]};};
    auto tail=[&](int t,int type){return t?b[t-type]:0;};
    auto head=[&](int t,int type){return t==k?0:b[t+type]+1;};
    using State=std::array<Cell,2>;
    std::vector<State> L(k+1),R(k+1);
    L[0][1].ok=R[k][1].ok=true;
    for(int a=0;a<k;a++)for(int z=0;a+1+z<=k&&z<=1;z++){
        auto x=old(a,z);if(!feasible(x))continue;
        auto& dst=L[a+1+z][z];
        for(int s=0;s<=1;s++)if((s||z)&&L[a][s].ok){
            I value=L[a][s].value+E(tail(a,s),x.first())+add(x);auto dc=L[a][s].fee+fee(x);
            if(better(value,dc,dst))dst={true,value,dc,s};
        }
    }
    for(int a=k-1;a>=0;a--)for(int z=0;a+1+z<=k&&z<=1;z++){
        auto x=old(a,z);if(!feasible(x))continue;
        auto& dst=R[a][z];int d=a+1+z;
        for(int s=0;s<=1;s++)if((s||z)&&R[d][s].ok){
            I value=R[d][s].value+E(x.last(),head(d,s))+add(x);auto dc=R[d][s].fee+fee(x);
            if(better(value,dc,dst))dst={true,value,dc,s};
        }
    }
    Cell best;int a0=0,d0=0,s0=0,z0=0,edit=0;
    Tile bestX{},bestY{};
    for(int s=0;s<=1;s++)if(L[k][s].ok&&better(L[k][s].value-baseline,L[k][s].fee,best)){
        best=L[k][s];best.value-=baseline;a0=d0=k;s0=s;
    }
    auto visit=[&](int e,int a,int d,Tile x,Tile y=Tile{}){
        if(!feasible(x)||!feasible(y))return;
        int p=e>0?e:-e;
        I delta=add(x)+add(y)+(y.d?E(x.last(),y.first()):0)-baseline-(e>0?1:-1)*E(p,p+1);
        Tile last=y.d?y:x;
        for(int s=0;s<=1;s++)if((s||x.b)&&L[a][s].ok)
            for(int z=0;z<=1;z++)if((z||last.b)&&R[d][z].ok){
                I val=L[a][s].value+R[d][z].value+delta+E(tail(a,s),x.first())+E(last.last(),head(d,z));
                ll dc=L[a][s].fee+R[d][z].fee+fee(x)+fee(y);
                if(better(val,dc,best)){
                    best={true,val,dc,0};a0=a;d0=d;s0=s;z0=z;edit=e;bestX=x;bestY=y;
                }
            }
    };
    for(int t=1;t<=k;t++){
        int a=b[t-1],d=b[t];
        for(int i=a+1;i<d;i++){
            visit(i,t-1,t,{a,i,d});
            if(t>1)visit(i,t-2,t,{b[t-2],a,i},{i,0,d});
            if(t<k)visit(i,t-1,t+1,{a,0,i},{i,d,b[t+1]});
            if(t>1&&t<k)visit(i,t-2,t+1,{b[t-2],a,i},{i,d,b[t+1]});
        }
        if(t<k){
            visit(-d,t-1,t+1,{a,0,b[t+1]});
            if(t>1)visit(-d,t-2,t+1,{b[t-2],a,b[t+1]});
            if(t+1<k)visit(-d,t-1,t+2,{a,b[t+1],b[t+2]});
        }
    }
    if(!best.ok)return {};
    Result ans{true,best.value,best.fee,edit,std::vector<int>(n+1)};
    auto emit=[&](Tile x){
        int j=x.a;
        if(x.b)for(int i=x.b+1;i<=x.d;i++)ans.order[++j]=order[i];
        for(int i=x.a+1;i<=(x.b?x.b:x.d);i++)ans.order[++j]=order[i];
        assert(j==x.d);
    };
    emit(bestX);emit(bestY);
    while(a0){int t=L[a0][s0].type;a0-=1+s0;emit(old(a0,s0));s0=t;}
    while(d0<k){int t=R[d0][z0].type;emit(old(d0,z0));d0+=1+z0;z0=t;}
    return ans;
}
}
