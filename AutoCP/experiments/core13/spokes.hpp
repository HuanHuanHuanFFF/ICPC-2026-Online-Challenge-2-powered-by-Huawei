// Inspect the third cut on an entire line after buying a promising port
// near the debt. Every anchored 3-cut with at least one selected arc
// incident to a debt endpoint is covered (apart from the old neighborhood).
template<bool rev,class Visit>
void spokes(int pivot,int degree,int omit,Visit &visit) {
    const auto &a=cur.a;
    auto at=[&](int i){return rev?a[n+1-i]:a[i];};
    auto early=[](int x){return rev?n+1-hi[x]:lo[x];};
    auto late=[](int x){return rev?n+1-lo[x]:hi[x];};
    auto ix=[](int x){return rev?n+1-pos[x]:pos[x];};
    auto valid=[&](int p,int q,int r){
        if(omit>0 && max(q-p,r-q)<=omit)return;
        if(omit<0 && min(q-p,r-q)<=-omit)return;
        if constexpr(rev)visit(n-r,n-q,n-p);
        else visit(p,q,r);
    };
    int h=rev?n-pivot:pivot;
    int x=at(h),z=at(h+1);
    const auto &cand=rev?goodPrev[x]:goodNext[x];
    if(cand.empty())return;
    for(int y:cand){
        if(y==z)continue;
        if(degree--<=0)break;
        int i=ix(y)-1;
        if(i>h){
            // h < i < j. The block (h,i] moves later by j-i positions.
            if(early(y)<=h+1 && late(z)>h+1 && i<n){
                int end=n;
                for(int k=h+1;k<=i&&end>i;++k){
                    int t=at(k);
                    end=min(end,i+late(t)-k);
                    for(int u:(rev?pred[t]:succ[t]))if(ix(u)>i)end=min(end,ix(u)-1);
                }
                for(int j=i+1;j<=end;++j){
                    if(early(at(j))>j-i+h)break;
                    valid(h,i,j);
                }
            }
            // j < h < i. The block (h,i] moves earlier by h-j positions.
            if(h && late(x)>=i && early(z)<=h){
                int start=0;
                for(int k=h+1;k<=i&&start<h;++k){
                    int t=at(k);
                    start=max(start,h+early(t)-k);
                    for(int u:(rev?succ[t]:pred[t]))if(ix(u)<=h)start=max(start,ix(u));
                }
                for(int j=h-1;j>=start;--j){
                    if(late(at(j+1))<j+1+i-h)break;
                    valid(j,h,i);
                }
            }
        } else if(i+1<h) {
            // i < j < h. Two outer cuts fixed; legal interior cuts need
            // no crossing DAG edge and two independent slack inequalities.
            int cap[N],bound=n;
            for(int k=h;k>i+1;--k){
                bound=min(bound,k-early(at(k)));
                cap[k-1]=bound;
            }
            int room=n,reach=i;
            for(int j=i+1;j<h;++j){
                int t=at(j);
                room=min(room,late(t)-j);
                for(int u:(rev?pred[t]:succ[t]))if(ix(u)<=h)reach=max(reach,ix(u));
                if(reach<=j && room>=h-j && cap[j]>=j-i)valid(i,j,h);
            }
        }
    }
}
