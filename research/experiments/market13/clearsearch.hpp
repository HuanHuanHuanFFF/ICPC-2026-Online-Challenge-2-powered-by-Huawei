namespace clearing {
template<class Visit>
inline void cross(int h,int omit,Visit &visit) {
    int a[16],b[16];
    const int mode=marketMode%10;
    int degree=mode==2?10:mode==4?4:6;
    const int w=mode==2?18:12;
    int u=selectPorts<false>(h,degree,a),v=selectPorts<true>(h,degree,b);
    visit.lazy=true;
    auto pay=[&](int i,int j){
        // h buys i, i buys j, j buys h. Directed cycle orientation matters.
        auto emit=[&](int x,int y,int z) {
            if(omit>0 && max(y-x,z-y)<=omit)return;
            if(omit<0 && min(y-x,z-y)<=-omit)return;
            visit(x,y,z);
        };
        if(h<i) {
            if(j>i)emit(h,i,j);
            if(j<h)emit(j,h,i);
        } else if(i<h && i<j && j<h)emit(i,j,h);
    };
    for(int q=0;q<u;++q){
        int i=pos[a[q]]-1;
        for(int k=0;k<v;++k)pay(i,pos[b[k]]);
        if(mode!=5){
            const auto &more=goodNext[cur.a[i]];
            for(int k=0;k<min(w,(int)more.size());++k)pay(i,pos[more[k]]-1);
        }
        if(mode>=3)for(int d=1;d<=5;++d){
            if(i+d<=n)pay(i,i+d);
            if(h-d>=0)pay(i,h-d);
        }
    }
    for(int q=0;q<v;++q){
        int j=pos[b[q]];
        if(mode!=5) {
            const auto &more=goodPrev[cur.a[j+1]];
            for(int k=0;k<min(w,(int)more.size());++k)pay(pos[more[k]],j);
        }
        if(mode>=3)for(int d=1;d<=5;++d){
            if(j-d>=0)pay(j-d,j);
            if(h+d<=n)pay(h+d,j);
        }
    }
    visit.lazy=false;
}
}
