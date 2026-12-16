// Executed only during offline exact clock replay, after the parent's rollback decision.
namespace Fork {
FILE *f;
int draw=0,skip=1;
constexpr int H=6,D=38;
uint64_t random0=20467317339522707ULL;
uint64_t bits(){
    random0^=random0<<7;random0^=random0>>9;
    return random0;
}
void open(){
    f=fopen(getenv("FORK_OUT"),"wb");assert(f);skip=max(1,atoi(getenv("FORK_SKIP")));
}
void finish(){if(fclose(f))abort();}
struct Sample{
    double data[D]={};
    double val[2][H+1]={};
};
void runone(Repair source,Pend::Hold wait,int k,int depth,double progress,int which,
            uint64_t key,int rep,Sample &r){
    auto before=cur;
    uint64_t rng0=seed;
    ll st=scanned;
    int oldhist=arcHistory,level=Ledger::now,b0=Ledger::balance[0],b1=Ledger::balance[1];
    double original=cur.value(),unit=price/edgeScale;
    Ledger::Book book;
    seed=key;
    Move q=which?source.backup:source.move;
    int pivot=which?source.alternate:source.next;
    double mx=-1.e20;
    auto cut=[&](int i){
        int x=cur.a[i],y=cur.a[i+1];
        book.mark(W[x][y],-Ledger::S*(1+Ledger::now));
    };
    auto pay=[&](int i){
        int x=cur.a[i],y=cur.a[i+1];book.post(W[x][y]);oldW[x]=W[x][y];
    };
    int taken=0;
    for(int t=0;t<=H;t++){
        if(k+t>=depth)break;
        Ledger::now=k+t;
        if(t>0){
            Repair z{};z.pivot=pivot;
            z.beta=(k+t+1==depth)?0.:wide+uni()*(wPeak-wide);
            z.temp=edgeScale*gumb*(1.-roll*progress)*uni();z.coeff=cur.g*invB;
            z.prepare(wait,k+t+2<depth,k+t);z.scan();
            if(rescueMode&&q.b==q.c&&Ledger::balance[0]&&pick(100)<rescueProb){
                if(rescueMode>1){cross<1>(z,&q);cross<-1>(z,&q);}
                else if(rng()&1)cross<1>(z,&q);else cross<-1>(z,&q);
            }
            if(pick(100)<probChord){if(rng()&1)cross<1>(z);else cross<-1>(z);}
            if(z.highest< -1.e10)break;
            q=z.move;pivot=z.next;
        }
        q.eval();
        cut(q.a);cut(q.b);cut(q.d);if(q.b!=q.c)cut(q.c);
        q.apply();
        pay(q.a);pay(q.d);pay(q.a+q.d-q.c);if(q.b!=q.c)pay(q.a+q.d-q.b);
        int weakpos=pivot;
        if((Pend::mode&1)&&k+t+1<depth)wait.apply(q,pivot);
        double val=(cur.value()-original)*unit;
        mx=max(mx,val);r.val[rep][t]=mx;taken=t+1;
        if(!t&&!rep){
            const int *p=cur.a;
            auto debt=[&](int i){return -oldW[p[i]]/edgeScale;};
            double edges[]={debt(q.a),debt(q.d),debt(q.a+q.d-q.c),
                        q.b==q.c?-1.e8:debt(q.a+q.d-q.b)};
            sort(edges,edges+4,greater<double>());
            int x=p[weakpos],y=p[weakpos+1],a=weakpos,b=weakpos+1;
            int u=x?a-le(x):0,v=x?ri(x)-a:0,w=y?b-le(y):0,z=y?ri(y)-b:0;
            int len1=q.b-q.a,len2=q.c-q.b,len3=q.d-q.c;
            double h=(which?source.second:source.highest)/edgeScale;
            double jitter0=(which?source.altpert:source.maxpert)/edgeScale;
            double dc=q.dc*before.g*invB/edgeScale;
            double j=price*.000002*q.dx.e/edgeScale;
            double div=1./edgeScale;
            int ox=before.a[source.pivot],oy=before.a[source.pivot+1];
            double lag=double(V[x].o)*V[y].p-double(V[y].o)*V[x].p;
            double gap=(max(0.,(before.value()-cur.value())*unit));
            double list[D]={
                h,val,jitter0,edges[0],edges[1],edges[2],dc,j,
                double(len2!=0),double(len1==1&&len3==1&&len2!=0),double(len1==1||len3==1),
                log1p(q.d-q.a),log1p(abs(source.pivot-weakpos)),log1p(double(len1)*len3),
                Site::bonus(weakpos)*div,wait.rebate()*div,double(pivot!=weakpos),
                log1p(u),log1p(v),log1p(w),log1p(z),log1p(u+v),log1p(w+z),double(x&&y&&desc[x][y]),
                log1p(x?V[x].pre.size()+V[x].suc.size():0),log1p(y?V[y].pre.size()+V[y].suc.size():0),
                double(x==ox),double(y==oy),double(x==0||y==0),lag*price*invB*div,
                log1p(x?a-V[x].l:0),log1p(y?V[y].r-b:0),
                Learn::out[x]*div,Learn::in[y]*div,max(0.,edges[0]),max(0.,edges[1]),
                log1p(u+v+w+z),gap};
            copy_n(list,D,r.data);
            assert(abs(debt(weakpos)-edges[0])<1.e-8);
        }
    }
    for(int j=taken;j<=H;j++)r.val[rep][j]=mx;
    book.undo();cur=before;reset();
    for(int i=0;i<=n;i++)oldW[cur.a[i]]=W[cur.a[i]][cur.a[i+1]];
    seed=rng0;arcHistory=oldhist;scanned=st;Ledger::now=level;
    assert(Ledger::balance[0]==b0&&Ledger::balance[1]==b1);
}
void choose(const Repair &z,const Pend::Hold &group,int k,int depth,double f,double temp,
            double orig,double incumbent,bool rewound){
    if(z.second< -1.e10||k+1>=depth||bits()%skip!=0)return;
    if(z.move.a==z.backup.a&&z.move.b==z.backup.b&&z.move.c==z.backup.c&&z.move.d==z.backup.d)return;
    double u=price/edgeScale;
    double first[]={double(chains),double(steps),f,double(k),double(depth-k),temp/edgeScale,
        (cur.value()-orig)*u,max(-100.,(incumbent-orig)*u),z.beta,z.temp/edgeScale,
        double(rewound),double(group.count),double(arcHistory),-oldW[cur.a[z.pivot]]/edgeScale};
    Sample item[2]{};
    for(int t=0;t<2;t++){
        auto h=bits();
        for(int w=0;w<2;w++)runone(z,group,k,depth,f,w,h,t,item[w]);
    }
    fwrite(first,8,14,Fork::f);fwrite(item,sizeof(Sample),2,Fork::f);++draw;
}
}
