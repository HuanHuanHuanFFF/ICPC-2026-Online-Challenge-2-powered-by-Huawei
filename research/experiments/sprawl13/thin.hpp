// Sparse residual proposal. Pick an oriented consecutive pair of paid links;
// at least one is incident to the anchor. Also try completing using a thin arm.
int thinMode;
template<bool rev>
inline void sparseWing(int h, Selector& take,int limit,int b,int quota) {
    const auto &a=cur.a;
    int x=rev?a[h+1]:a[h],z=rev?a[h]:a[h+1];
    const auto &ports=rev?goodPrev[x]:goodNext[x];
    int high=int(ports.size());
    unsigned p=rnd(16384);
    for(int k=0,i=0;k<limit && i<high;++i){
        int y=ports[i];
        if(y==z)continue;
        if constexpr(rev){if(tab[y][x].credit<0)continue;}
        else if(tab[x][y].credit<0)continue;
        if(i>0&&i<16+limit && rolls[(p+i)&16383]<.30f)continue;
        ++k;
        int q=pos[y]-int(!rev);
        int u=rev?q:h,v=rev?h:q;
        auto row=take.line(u,v,true);
        lens::complete(u,v,b,row);
        if(!quota)continue;
        auto link=[&](int j){
            if(u<v?(j>v+b || j<u-b):(j>v+b && j<u-b))row(j);
        };
        const auto &out=goodNext[a[v]], &in=goodPrev[a[u+1]];
        for(int j=0;j<quota&&j<int(out.size());++j)link(pos[out[j]]-1);
        for(int j=0;j<quota&&j<int(in.size());++j)link(pos[in[j]]);
    }
}
void sparse(int h,Selector& take,int at){
    int type=thinMode%10;
    unsigned draw=rnd(8);
    if(type==1) {
        if(!at || draw<2)neighbors(h,3,take);
        sparseWing<false>(h,take,3,3,2);
        sparseWing<true>(h,take,3,3,2);
    }else if(type==2){
        if(!at || draw<1)neighbors(h,4,take);
        if(draw&1)sparseWing<false>(h,take,4,3,2);
        else sparseWing<true>(h,take,4,3,2);
    }else if(type==3){
        if(draw<4)neighbors(h,4,take);
        sparseWing<false>(h,take,5,4,4);
        sparseWing<true>(h,take,5,4,4);
    }else{
        if(draw==0)neighbors(h,7,take);
        sparseWing<false>(h,take,4,4,0);
        sparseWing<true>(h,take,4,4,0);
    }
}
