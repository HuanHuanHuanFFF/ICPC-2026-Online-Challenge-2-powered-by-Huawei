// Each direction supplies an ordered fan of discounted ports. In addition to
// short-arm triangles and two consecutive residual arcs, enumerate every pair
// of opposing rays through the open seam. The latter two arcs are both paid.
int rayMode;
namespace rays {
template<bool rev>
inline int fan(int h,int *save,int degree,int limit,float jitter,float move){
    auto &a=cur.a;
    int x=a[h+int(rev)],z=a[h+int(!rev)];
    int k=0,it=0,s=rnd(16384);
    float rank[20];
    for(int y:rev?goodPrev[x]:goodNext[x]){
        if(y==z)continue;
        if(it++>=limit)break;
        auto e=rev?tab[y][x]:tab[x][y];
        if(e.credit<0)continue;
        int q=pos[y]-int(!rev);
        float val=tab[a[q]][a[q+1]].credit-e.credit+jitter*rolls[(s+it)&16383];
        if(move){
            int t1=h+(rev?1:-1),t2=q+(rev?-1:1);
            ll dl=sumLen[q]-sumLen[h],dp=sumPrice[q]-sumPrice[h];
            auto delta=[&](int t){
                ll dc=dp*(sumLen[t]-sumLen[h])-dl*(sumPrice[t]-sumPrice[h]);
                return float((rev?-dc:dc)*unitCost);
            };
            float impact=min(delta(t1),delta(t2));
            val-=move*max(-.35f,impact)+.00075f*abs(q-h);
        }else val-=.0024f*abs(q-h);
        if(k==degree&&val<=rank[k-1])continue;
        int j=min(k,degree-1);
        while(j&&rank[j-1]<val)rank[j]=rank[j-1],save[j]=save[j-1],--j;
        rank[j]=val;save[j]=q;k+=k<degree;
    }
    return k;
}
void pass(int h,Selector &take,int at){
    int out[20],in[20];
    int D=rayMode==51?6:rayMode==52?10:rayMode==53?7:5;
    int cap=rayMode==51?18:32;
    int b=rayMode==52?6:4;
    float m=rayMode==53?.33f:rayMode==54?.70f:0;
    int l=fan<false>(h,out,D,cap,.125,m),r=fan<true>(h,in,D,cap,.125,m);
    auto &a=cur.a;
    neighbors(h,4,take);
    auto walk=[&](int u,int v,bool rev){
        auto row=take.line(u,v,true);
        lens::complete(u,v,b,row);
        auto test=[&](int t){
            if(u<v?(t>v+b||t<u-b):(v+b<t&&t<u-b))row(t);
        };
        int quota=rayMode==51?5:rayMode==52?8:rayMode==53?6:4;
        if(rev){
            for(int y:goodPrev[a[u+1]]){if(!--quota)break;test(pos[y]);}
        }else{
            for(int y:goodNext[a[v]]){if(!--quota)break;test(pos[y]-1);}
            for(int j=0;j<r;++j)test(in[j]);
        }
    };
    for(int i=0;i<l;++i)walk(h,out[i],false);
    for(int j=0;j<r;++j)walk(in[j],h,true);
}
}
