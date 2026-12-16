void State::search(int depth){
    using namespace Price;
    if(timeout||cheap.c<=goal)return;
    if(depth>288||cpu()>=end){timeout=true;return;}
    dive=max(dive,depth);++nodes;
    I lb=value(*this),bestCut=-1;
    if(lb>=cheap.c)return;
    int x=0,y=0;bool bad=false;
    for(auto e:edges){
        int i=e.x,j=e.y;
        if(l[i]>=r[j])return;
        int need=max(0,l[j]-r[i]-1),diff=pos[i]+1-pos[j];
        lb+=e.val*need;
        I key=diff>0?(I(1)<<55)+(e.val+1)*diff:e.val*(-diff-need);
        if(key>bestCut&&key>0)bestCut=key,x=i,y=j,bad=diff>0;
    }
    if(lb>=cheap.c)return;
    if(!bad||depth<6)candidate(*this);
    if(cheap.c<=goal||lb>=cheap.c||!x)return;
    // Two disjoint children. At least one matched endpoint loses its slot in one of them.
    int a=pos[x],b=pos[y],z=x,t=0;
    bool lowFirst=true;
    if(bad){
        t=(a+b)/2;
        if(t<l[x])t=l[x];
        lowFirst=(t-b>=a-t);
    }else{
        int f=min(r[x],b-1)-a,g=b-max(l[y],a+1);
        if(f>=g){z=x;t=a+(f+1)/2;lowFirst=false;}
        else{z=y;t=b-g/2;lowFirst=true;}
    }
    for(int pass=0;pass<2;pass++){
        auto w=make_unique<State>(*this);
        if(lowFirst^pass)w->r[z]=min(r[z],t-1);
        else w->l[z]=max(l[z],t);
        w->l[y]=max(w->l[y],w->l[x]+1);
        w->r[x]=min(w->r[x],w->r[y]-1);
        ++ways;
        if(w->refresh(x,y))w->search(depth+1);
        if(timeout||cheap.c<=goal)return;
    }
}
