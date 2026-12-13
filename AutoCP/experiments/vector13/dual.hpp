// Monotone legal rectangle with the centre cut fixed. On negative radii
// transpose the long tail out of the outer loop (no duplicated pairs).
template<bool rev,class Visit>
inline void centre(int h,int span,int thin,Visit &visit) {
    const auto &a=cur.a;
    constexpr int dir=rev?1:-1;
    int end=min(span,rev?h:n-h),skip=rev?thin:0;
    int bound=min(thin,rev?n-h:h);
    for(int d=1;d<=bound&&end>skip;++d){
        int t=h+d*dir,i=t+int(!rev),x=a[i];
        end=min(end,rev?i-lo[x]:hi[x]-i);
        for(int y:(rev?pred[x]:succ[x])){
            int gap=rev?h-pos[y]:pos[y]-h-1;
            if(gap>=0)end=min(end,gap);
        }
        auto row=visit.line(rev?h:t,rev?t:h,false);
        for(int k=1;k<=end;++k){
            int b=h-dir*k,j=b+int(rev),y=a[j];
            if(rev?hi[y]<j+d:lo[y]>j-d){
                end=k-1;
                break;
            }
            if(k>skip)row(b);
        }
    }
}
template<class Visit>
inline void neighbors(int h,int radius,Visit &visit) {
    outside<false>(h,radius,visit);
    outside<true>(h,radius,visit);
    centre<false>(h,radius<0?n:radius,abs(radius),visit);
    if(radius<0)centre<true>(h,n,-radius,visit);
}
