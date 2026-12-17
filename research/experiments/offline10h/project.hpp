// T74. Empirical inverse-assignment prior. Weight literals are inserted by project.py.
namespace Project{
int mode,active,tries,kept,unit,restored,total;
double sec,reference,peak;
struct Top{
    double a=-1.e10,b=-1.e10;
    void put(double z){if(z>=a)b=a,a=z;else b=max(b,z);}
    double other(double z)const{return max(-10.,z==a?b:a);}
};
struct Bid {int x,y;double k,p;};
struct Use {int x,y,v;};
vector<Use> memo;
vector<Bid> bids;
void apply(Use x,int dir){
    W[x.x][x.y]+=x.v*dir;Learn::prior[x.x][x.y]+=x.v*dir;
}
inline void update(){
    for(int i=0;i<=n;i++)oldW[cur.a[i]]=W[cur.a[i]][cur.a[i+1]];
}
void build(){
    ++tries;
    // row and column alternatives are computed before any temporary bonus.
    double from[N],to[N],sum[N];
    Top row[N],col[N];
    int *p=cur.a;
    auto base=[&](int i,int j){return double(Learn::prior[i][j])/edgeScale;};
    for(int x=1;x<=n;x++)for(int k=0;k<topK[x];k++){
        int y=nbr[x][k];if(ix[y]==ix[x]+1)continue;
        double z=base(x,y);row[x].put(z);col[y].put(z);
    }
    // This table is fitted once on the development roots.
    static const double weight[5][8]={WEIGHTS_HERE};
    int model=mode==3?1:mode==4?2:mode==5?3:mode==6?4:0;
    const double *b=weight[model];
    double eps=.05/(n+1.);
    bids.clear();
    for(int i=1;i<=n;i++){
        int x=p[i];
        for(int k=0;k<min(10,topK[x]);k++){
            int y=nbr[x][k],j=ix[y],h=j-1;if(h==i)continue;
            double z=base(x,y);
            double old=.5*(base(x,p[i+1])+base(p[h],y));
            double rare=z-.5*(row[x].other(z)+col[y].other(z));
            double l=double(po[h]-po[i]),r=double(pp[h]-pp[i]);
            double a=(l*V[x].p-r*V[x].o)*(price*invB/edgeScale);
            double c=(r*V[y].o-l*V[y].p)*(price*invB/edgeScale);
            auto clip=[](double v){return clamp(v,-4.,4.);};
            double ell=b[0]+b[1]*clip(z)+b[2]*clip(old)+b[3]*clip(rare)+
                 b[4]*sqrt(abs(h-i)*1./n)+b[5]/(1.+k*.2)+b[6]*clip(a)+b[7]*clip(c);
            bids.push_back({x,y,exp(clamp(ell,-32.,24.)),0.});
        }
    }
    fill(to,to+n+1,1.);
    for(int k=0;k<(mode==7?1:14);k++){
        double v=eps*accumulate(to,to+n+1,0.);
        for(int i=0;i<=n;i++)from[p[i]]=v+(1.-eps)*to[p[i+1]];
        for(auto a:bids)from[a.x]+=(a.k-eps)*to[a.y];
        for(int i=0;i<=n;i++)from[i]=1./max(1.e-80,from[i]);
        if(mode==7)break;
        v=eps*accumulate(from,from+n+1,0.);
        for(int i=0;i<=n;i++)to[p[i+1]]=v+(1.-eps)*from[p[i]];
        for(auto a:bids)to[a.y]+=(a.k-eps)*from[a.x];
        for(int i=0;i<=n;i++)to[i]=1./max(1.e-80,to[i]);
    }
    peak=0.;
    for(auto &a:bids){
        a.p=a.k*from[a.x]*to[a.y];peak=max(peak,a.p);
        if(mode==8)a.p=base(a.x,a.y);
        if(mode==9)a.p=a.k;
    }
    total=bids.size();
#ifdef CHECK_PROJECT
    if(auto name=getenv("PROJECT_TEST")){
        FILE *out=fopen(name,"w");if(!out)abort();
        for(auto a:bids)fprintf(out,"%d %d %.15g %.15g\n",a.x,a.y,a.k,a.p);
        fclose(out);
    }
#endif
    auto save=[&](int x,int y,double v){
        int q=lround(edgeScale*v);unit+=abs(q);if(!q)return;
        Use a{x,y,q};memo.push_back(a);
        if(mode!=17)apply(a,1);
    };
    if(mode==2||mode==11||mode==12||mode==13||mode==16){
        auto give=[&](int x,int y,double prob){
            double v=-log(max(.01,1-prob));
            save(x,y,(mode==12?.32:mode==13?-.16:.16)*v);
        };
        for(auto &a:bids)give(a.x,a.y,a.p);
        if(mode==11)for(int i=0;i<=n;i++)give(p[i],p[i+1],from[p[i]]*to[p[i+1]]);
    }else{
        int k=min(int(bids.size()),mode==14?24:mode==15?128:64);
        if(k<int(bids.size()))nth_element(bids.begin(),bids.begin()+k,bids.end(),[](const Bid&a,const Bid&b){return a.p>b.p;});
        for(int i=0;i<k;i++)save(bids[i].x,bids[i].y,mode==10?-.26:mode==18?.12:.26);
    }
    kept=memo.size();update();
}
void tick(double f){
    if(!mode)return;
    double start=mode==16?.025:mode==19?.43:.24;
    if(!tries&&f>=start){
        double t=cpu();build();sec=cpu()-t;active=1;
    }
    if(active&&f>=(mode==1||mode==2?.80:mode==16?.68:start+.15)){
        for(auto x:memo)if(mode!=17)apply(x,-1);
        active=0;restored++;update();
    }
}
}
