// For x=a[u] and y=a[v+1], force x->y. The missing two arcs form a
// length-two path from a[v] to a[u+1] in the assignment residual graph.
// Complement the short-end sweep with expensive-to-reach good ports.
int dispatch;
template<class Visit>
void chase(int u,int v,int width,int quota,Visit &take){
    lens::complete(u,v,width,take);
    if(!quota)return;
    auto &a=cur.a;
    auto tryCut=[&](int t){
        if(u<v){
            if(t>v+width)take.template trial<true>(u,v,t);
            else if(t<u-width)take.template trial<true>(t,u,v);
        }else if(v+width<t&&t<u-width)take.template trial<true>(v,t,u);
    };
    int used=0;
    for(int z:goodNext[a[v]]){
        if(used++==quota)break;
        tryCut(pos[z]-1);
    }
    used=0;
    for(int z:goodPrev[a[u+1]]){
        if(used++==quota)break;
        tryCut(pos[z]);
    }
}
template<class Visit>
void fillPorts(int h,Visit &take,int degree,int width,int quota){
    int t[16];
    int k=selectPorts<false>(h,degree,t);
    for(int j=0;j<k;++j)chase(h,pos[t[j]]-1,width,quota,take);
    k=selectPorts<true>(h,degree,t);
    for(int j=0;j<k;++j)chase(pos[t[j]],h,width,quota,take);
}
