// Pair a seam with an attractive crossing chord, creating one temporary
// cycle. All legal ways of opening this cycle and exchanging its cut with
// a cut on the other side are considered in the same debt step.
template<bool rev,class Visit>
void chord(int root,int radius,Visit &visit){
    const auto &a=cur.a;
    auto id=[&](int i){return rev?a[n+1-i]:a[i];};
    auto val=[&](int i,int j)->const Arc& {
        return rev?tab[id(j+1)][id(i)]:tab[id(i)][id(j+1)];
    };
    auto low=[&](int x){return rev?n+1-hi[x]:lo[x];};
    auto up=[&](int x){return rev?n+1-lo[x]:hi[x];};
    auto index=[&](int x){return rev?n+1-pos[x]:pos[x];};
    int h=rev?n-root:root;
    if(h+3>n || up(id(h+1))<h+3)return;
    int end=min(n-1,h+radius);
    bool defer=rnd(2);
    float bestKey=-1.e30f;
    int r=-1;
    for(int i=h+2;i<=end;++i){
        int x=id(i+1);
        if(low(x)>h+1)continue;
        bool ok=true;
        for(int y:(rev?succ[x]:pred[x]))if(index(y)>h){ok=false;break;}
        if(!ok)continue;
        Arc u=val(h,i),v=val(i,h);
        if(min(u.credit,v.credit)<0)continue;
        float z=u.value+v.value-val(i,i).value;
        if(defer)z+=float(visit.discount)*max(u.credit,v.credit);
        z+=float((.09+visit.temperature)*globalSearch::gumbel[rnd(16384)]);
        if(z>bestKey)bestKey=z,r=i;
    }
    if(r<0)return;
    int limit=min(n,r+radius);
    for(int s=r+1;s<=limit;++s){
        int x=id(s);
        if(low(x)>s-r+h){limit=s-1;break;}
        for(int y:(rev?succ[x]:pred[x]))if(index(y)>h && index(y)<=r){
            limit=s-1;break;
        }
    }
    int lslack[N],rslack[N];
    lslack[r]=rslack[r]=n;
    for(int i=r;i>h+1;--i){
        lslack[i-1]=min(lslack[i],i-low(id(i)));
        rslack[i-1]=min(rslack[i],up(id(i))-i);
    }
    int last=h,room=n;
    for(int q=h+1;q<r;++q){
        int x=id(q);
        room=min(room,up(x)-q);
        for(int y:(rev?pred[x]:succ[x]))if(index(y)<=r)last=max(last,index(y));
        if(last>q)continue;
        int begin=max(r+1,r+q-h-lslack[q]);
        int stop=min({limit,q+room,r+q-h+rslack[q]});
        for(int s=begin;s<=stop;++s){
            if constexpr(rev)visit(n-s,n-r,n-q,n-h);
            else visit(h,q,r,s);
        }
    }
}
