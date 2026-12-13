// Outside arm h fixed. In oriented coordinates i=d+k the kth job in B
// must move d slots towards h. It cannot have a predecessor in A, i.e.
// it must have no predecessor with coordinate in [1,d]. Cache its last
// admissible d, once. For k=1 a witness can reject a whole row at once.
int hintOutside[2][N];
template<bool rev,class Visit>
inline void outside(int h,int radius,Visit &visit) {
    constexpr int step=rev?-1:1;
    const auto &a=cur.a;
    const int space=rev?h:n-h;
    int thin=abs(radius);
    int extent=radius<0?space:radius;
    int high=min(space-1,extent),room=extent,seen=1;
    int cap[N];
    auto &hint=hintOutside[rev];
    for(int d=1;d<=high;++d) {
        int j=h+step*d,t=j+int(rev),x=a[t];
        room=min(room,rev?t-lo[x]:hi[x]-t);
        if(!room)break;
        if(d>=seen){
            int y=a[t+step];
            if(rev?hi[y]<h:lo[y]>h+1)continue;
            int z=hint[y];
            if(z&&(rev?pos[z]<=h:pos[z]>h))continue;
            for(int k:(rev?succ[y]:pred[y]))
                if(rev?pos[k]<=h:pos[k]>h){hint[y]=k;goto reject;}
        }else if(cap[d+1]<d)continue;
        {
            auto row=visit.line(rev?j:h,rev?h:j,false);
            row(j+step);
            int last=min(room,space-d);
            if(d>thin)last=min(last,thin);
            for(int k=2;k<=last;++k){
                int i=d+k,f=j+step*k;
                if(i>seen){
                    int s=f+int(rev),y=a[s];
                    int limit=rev?hi[y]-s:s-lo[y];
                    for(int w:(rev?succ[y]:pred[y])){
                        int b=rev?h-pos[w]:pos[w]-h-1;
                        if(b>=0)limit=min(limit,b);
                    }
                    cap[i]=limit;
                    seen=i;
                }
                if(cap[i]<d)break;
                row(f);
            }
        }
        reject:;
    }
}
