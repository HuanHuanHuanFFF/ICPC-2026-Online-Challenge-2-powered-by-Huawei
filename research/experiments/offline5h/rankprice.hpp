// Inside Sweep::RankCut, with the initial cost offset and rank assignment available.
namespace Price {
struct Arc{int x,y; I val=0;};
vector<Arc> edges;
I lower,initial,offset,peak,firstCheck;
int sweeps,updates,valid;
void candidate(const State& st){
    int p[N];copy_n(st.pos,m+1,p);
    for(int r=0;r<=8;r++){
        bool changed=false;
        for(auto e:edges)if(p[e.x]>p[e.y])swap(p[e.x],p[e.y]),changed=true;
        if(!changed){
            Plan z=cheap;
            for(int i=1;i<=m;i++)z.a[slot[p[i]]]=id[i];
            if(check(z)){z.assess();cur=z;retain();++valid;}
            return;
        }
    }
}
I value(const State& z){
    I c=zero+offset;
    for(int i=1;i<=m;i++)c+=z.U[i]+z.V0[i];
    return c;
}
void moveTo(State& z,Arc& e,I lambda){
    if(e.val==lambda)return;
    ++updates;I delta=lambda-e.val;
    offset+=delta;e.val=lambda;
    for(int i:{e.x,e.y}){
        z.col[z.pos[i]]=0;z.U[i]=INF;
        for(int j=z.l[i];j<=z.r[i];j++){
            a[i][j]+=delta*j;
            z.U[i]=min(z.U[i],a[i][j]-z.V0[j]);
        }
        delta=-delta;
    }
    if(!z.advance(e.x)||!z.advance(e.y))abort();
    lower=value(z);peak=max(peak,lower);
    candidate(z);
}
void adjust(State& z,Arc& e){
    int x=e.x,y=e.y;
    auto slope=[&](){return z.pos[x]+1-z.pos[y];};
    if((!e.val&&slope()<=0)||slope()==0)return;
    const I cap=4000000000LL;
    I top=e.val,high=lower;
    auto test=[&](I l){
        moveTo(z,e,l);
        if(lower>high)high=lower,top=l;
    };
    if(slope()<0)test(0);
    if(slope()<=0)return;
    I l=e.val,b=lower;int p=slope();
    for(int k=0;k<6&&slope()>0&&e.val<cap;k++){
        int s=z.pos[x],t=z.pos[y];
        I cross=a[x][t]+a[y][s]-a[x][s]-a[y][t];
        l=e.val;b=lower;p=slope();
        test(min(cap,l+max(1LL,(cross+s-t)/(2*(s-t)))));
    }
    for(int k=0;k<8&&slope()<0&&e.val>l+1;k++){
        I r=e.val,b1=lower;int q=slope();
        I t=clamp((b1-q*r-b+p*l+(p-q)/2)/(p-q),l+1,r-1);
        test(t);
        if(slope()>0){l=t;b=lower;p=slope();test(r);}
    }
    test(top);
}
void run(State& z,int limit){
    for(int i=1;i<=m;i++)for(int j:V[id[i]].suc)if(row[j])edges.push_back({i,row[j]});
    initial=peak=lower=value(z);
    candidate(z);firstCheck=cheap.c;
    for(int k=0;k<limit;k++){
        I before=lower;
        ++sweeps;
        for(auto &e:edges){
            if(cpu()>=end||cheap.c==lower||cheap.c<=goal)return;
            adjust(z,e);
        }
        if(lower<=before)return;
    }
}
}
