// Pairs of paid edges x->head(i),tail(i)->head(j) with an open third seam.
// The row potential of tail(j) replaces the open edge, leaving a ticket for
// endpoint x alone. Cache ranked tickets, then recheck exact cyclic order,
// true cost, feasibility, and the projected credit of the actual open edge.
int ticketMode,iteration;
namespace ticket {
struct Plan {float score;short u,v;};
constexpr int L=12;
Plan plan[2][N][L];
template<bool rev>
void build(int h){
    auto &a=cur.a;
    int x=a[h+int(rev)];
    Plan *top=plan[rev][x];
    for(int j=0;j<L;++j)top[j]={-1e9f,0,0};
    int limit=ticketMode==24?14:24;
    int count=0;
    unsigned off=rnd(16384);
    for(int target:rev?goodPrev[x]:goodNext[x]){
        int q=pos[target]-int(!rev);
        if(q==h)continue;
        if(count++>=limit)break;
        int u=rev?q:h,v=rev?h:q;
        int next=a[q+int(rev)];
        auto row=rev?tab[target][x]:tab[x][target];
        float f=tab[a[q]][a[q+1]].credit-row.credit;
        ll dl=sumLen[v]-sumLen[u],dp=sumPrice[v]-sumPrice[u];
        auto price=[&](int t){
            int z=a[t+int(!rev)];
            auto link=rev?tab[z][next]:tab[next][z];
            ll dc=dp*(sumLen[t]-sumLen[u])-dl*(sumPrice[t]-sumPrice[u]);
            float val=f-link.credit+tab[a[t]][a[t+1]].credit-float(dc*unitCost);
            if(val<top[L-1].score)return;
            if(!z)return;
            int i=L-1;
            while(i&&top[i-1].score<val){top[i]=top[i-1];--i;}
            top[i]={val,short(target),short(z)};
        };
        int span=6;
        lens::complete(u,v,span,price);
        int k=0;
        for(int z:rev?goodPrev[next]:goodNext[next]){
            if(k++>=limit)break;
            int t=pos[z]-int(!rev);
            if(u<v?(v+span<t||t<u-span):(v+span<t&&t<u-span))price(t);
        }
    }
}
void begin(){
    if(!ticketMode)return;
    if(iteration++%3)return;
    for(int h=0;h<=n;++h){build<false>(h);build<true>(h);}
}
template<bool rev>
void use(int h,Selector& take){
    Plan *p=plan[rev][cur.a[h+int(rev)]];
    for(int k=0;k<L && p[k].score>-1e8f;++k){
        int q=pos[p[k].u]-int(!rev),t=pos[p[k].v]-int(!rev);
        int u=rev?q:h,v=rev?h:q;
        if(u<v?(t>v||t<u):(t>v&&t<u))take.line(u,v,true)(t);
    }
}
void pass(int h,Selector&take,int at){
    int mode=ticketMode%10;
    if(mode!=3 || !at || !rnd(4))neighbors(h,4,take);
    use<false>(h,take);
    use<true>(h,take);
    if(mode==1||mode==4)fillPorts(h,take,5,4,4);
    else if(mode==2)fillPorts(h,take,3,3,3);
    else fillPorts(h,take,4,3,2);
}
} // ticket
