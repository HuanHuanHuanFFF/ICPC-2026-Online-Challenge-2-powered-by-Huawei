// Three cuts h,i,j in cyclic order: h -> i+1, i -> j+1, j -> h+1.
// With one outstanding edge it is sufficient that the other two look
// attractive. Enumerate all three choices of the omitted edge with score-
// ordered ports. Filter by displacement before checking dependency arcs.
inline bool permits(int p,int q,int r){
    const auto &a=cur.a;
    int d=q-p,e=r-q;
    if(lo[a[q+1]]>p+1||hi[a[q]]<r||hi[a[p+1]]<p+1+e||lo[a[r]]>r-d)
        return false;
    for(int k=p+2;k<q;++k)if(k+e>hi[a[k]])return false;
    for(int k=q+2;k<r;++k)if(k-d<lo[a[k]])return false;
    if(d<e) {
        for(int k=q;k>p;--k)
            for(int x:succ[a[k]])if(q<pos[x]&&pos[x]<=r)return false;
    } else {
        for(int k=q+1;k<=r;++k)
            for(int x:pred[a[k]])if(p<pos[x]&&pos[x]<=q)return false;
    }
    return true;
}
template<class Visit>
void arcpair(int h,int width,int omit,Visit &visit) {
    const auto &a=cur.a;
    int one[N],two[N];
    auto list=[&](int p,bool rev,int* out){
        int id=rev?a[p+1]:a[p];
        const auto &ns=rev?goodPrev[id]:goodNext[id];
        int count=0;
        for(int v:ns){
            int z=pos[v]-int(!rev);
            if(z!=p && z!=h){
                out[count++]=z;
                if(count==width)break;
            }
        }
        return count;
    };
    auto tryPair=[&](int i,int j) {
        int p=h,q=i,r=j;
        if(i<j && j<h)p=i,q=j,r=h;
        else if(j<h && h<i)p=j,q=h,r=i;
        else if(!(h<i&&i<j))return;
        if(omit>0 && min(q-p,r-q)<=omit)return;
        if(omit<0 && max(q-p,r-q)<=-omit)return;
        if(permits(p,q,r))visit(p,q,r);
    };
    int u=list(h,false,one),v=list(h,true,two);
    int ext[N];
    for(int z=0;z<u;++z){
        int i=one[z];
        for(int k=0;k<v;++k)tryPair(i,two[k]);
        int t=list(i,false,ext);
        for(int k=0;k<t;++k)tryPair(i,ext[k]);
    }
    for(int z=0;z<v;++z){
        int j=two[z];
        int t=list(j,true,ext);
        for(int k=0;k<t;++k)tryPair(ext[k],j);
    }
}
