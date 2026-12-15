// Arc on a seam graph: i -> j means the tail in slot i is followed by
// the old head of slot j. A directed triangle can be spliced iff its
// three seams are in cyclic order. Explore the two paid arcs first.
int ray;
long long raySeen,rayUsed,rayDepth,rayHit;
template<bool rev>
inline int gather(int h,int d,int *out,int size,float scale){
    auto &a=cur.a;
    int mark=rev?a[h+1]:a[h];
    const auto &cand=rev?goodPrev[mark]:goodNext[mark];
    float score[20];
    int k=0;
    for(int z:cand){
        int p=pos[z]-int(!rev);
        if(p==h)continue;
        if(--size<0)break;
        int i=rev?p:h,j=rev?h:p;
        int x=a[i],y=a[j+1];
        Arc e=tab[x][y];
        if(e.credit<0)continue;
        auto from=tab[a[p]][a[p+1]];
        float key=.88f*from.credit-e.credit;
        // Extra cost for bringing the two endpoints together if only
        // one of them were moved. Both expressions use the same chord.
        ll l=sumLen[j]-sumLen[i],m=sumPrice[j]-sumPrice[i];
        float cx=float(unitCost*(l*price[x]-m*len[x]));
        float cy=float(unitCost*(m*len[y]-l*price[y]));
        key-=scale*clamp(min(cx,cy),-.16f,2.f);
        key-=(lens::style?.0012f:.007f)*abs(i-j);
        key+=.12f*float(globalSearch::gumbel[rnd(16384)]);
        if(k==d&&key<=score[d-1])continue;
        int b=min(k,d-1);
        while(b>0&&score[b-1]<key){
            score[b]=score[b-1];out[b]=out[b-1];--b;
        }
        score[b]=key;out[b]=p;k=min(d,k+1);
    }
    return k;
}
template<class Visit>
inline void shine(int h,Visit &take,int d,int width,int q,float scale,bool more){
    int a[20],b[20];
    int ka=gather<false>(h,d,a,d*3,scale);
    int kb=gather<true>(h,d,b,d*3,scale);
    auto loop=[&](int j,int k) {
        if(h<j){
            if(j<k)take.template trial<true>(h,j,k);
            else if(k<h)take.template trial<true>(k,h,j);
        }else if(j<k&&k<h)take.template trial<true>(j,k,h);
    };
    for(int i=0;i<ka;++i){
        int j=a[i];
        lens::complete(h,j,width,take);
        for(int t=0;t<kb;++t)loop(j,b[t]);
        if(more){
            int c[20];
            int z=gather<false>(j,q,c,2*q,scale);
            for(int u=0;u<z;++u)loop(j,c[u]);
        }else{
            int left=q;
            for(int x:goodNext[cur.a[j]]){
                if(!left--)break;
                loop(j,pos[x]-1);
            }
        }
    }
    for(int i=0;i<kb;++i){
        int k=b[i];
        lens::complete(k,h,width,take);
        if(more){
            int c[20];
            int z=gather<true>(k,q,c,2*q,scale);
            for(int u=0;u<z;++u)loop(c[u],k);
        }else{
            int left=q;
            for(int x:goodPrev[cur.a[k+1]]){
                if(!left--)break;
                loop(pos[x],k);
            }
        }
    }
}
