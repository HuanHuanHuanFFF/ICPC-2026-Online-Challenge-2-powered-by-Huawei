// T77. Two frozen logit models, one history. Emphasize the gap in predictions.
namespace Disagree{
int mode,built,active,applied,size0,rounds;
double spent,credit0,peak,oldTime;
struct Item{int x,y;double q;};
vector<Item> scratch;
struct Visit{int x,y,d;};
vector<Visit> issued;
struct BestTwo{
    double a=-1.e10,b=-1.e10;
    void put(double z){if(z>=a)b=a,a=z;else b=max(b,z);}
    double other(double z)const{return max(-10.,z==a?b:a);}
};
int original[N][N],stored[N][N],count0[N][N],freq[N][N],latest[N][N];
inline double clip(double a){return clamp(a,-4.,4.);}
const double params[2][16]={PARAMS_HERE};
double bounded(double *x,int i){
    double a=params[i][0];for(int j=1;j<=15;j++)a+=params[i][j]*x[j];
    return 1./(1.+exp(clamp(-a,-35.,35.)));
}
void apply(Visit a,int s){
    W[a.x][a.y]+=s*a.d;Learn::prior[a.x][a.y]+=s*a.d;
}
inline void rebuild0(){
    int *p=cur.a;for(int i=0;i<=n;i++)oldW[p[i]]=W[p[i]][p[i+1]];
}
void build(){
    double start=cpu();++built;
    Plan remember=cur;double old=price;
    for(int x=0;x<=n;x++)copy_n(W[x],n+1,stored[x]);
    cur=best;reset();initW();
    int *p=cur.a;
    BestTwo row[N],col[N];
    for(int x=0;x<=n;x++)copy_n(W[x],n+1,original[x]);
    auto prior=[&](int x,int y){return original[x][y]/edgeScale;};
    for(int x=1;x<=n;x++)for(int k=0;k<topK[x];k++){
        int y=nbr[x][k];if(ix[y]==ix[x]+1)continue;
        double z=prior(x,y);row[x].put(z);col[y].put(z);
    }
    int r=Stitch::r,m=max(0,min(r-1,Stitch::K-1));
    for(int l=0;l<m;l++){
        auto a=Stitch::h[(r-2-l)%Stitch::K];
        for(int i=1;i<n;i++){
            int x=a[i],y=a[i+1];
            ++count0[x][y];freq[x][y]+=l<4?8:1;
            if(!latest[x][y])latest[x][y]=l+1;
        }
    }
    Odds::mode=4;Odds::patch();
    auto set=[&](int x,int y,double q){
        int v=lround(edgeScale*clamp(q,-.65,.65));
        if(v!=0){issued.push_back({x,y,v});credit0+=abs(q);}
    };
    if(mode==15||mode==16){
        for(int x=0;x<=n;x++)for(int y=0;y<=n;y++){
            double z=(W[x][y]-original[x][y])/edgeScale;
            if(mode==15||x&&y&&ix[y]!=ix[x]+1)set(x,y,z);
        }
    }else{
        for(int i=1;i<=n;i++){
            int x=p[i];
            for(int k=0;k<min(10,topK[x]);k++){
                int y=nbr[x][k],j=ix[y],h=j-1;
                if(i==h)continue;
                double g=prior(x,y);
                double o=po[h]-po[i],a=pp[h]-pp[i];
                double dist=Odds::mu[y]-Odds::mu[x]-1;
                double prob=Odds::edge[x][y];
                double hist=max(1,m);
                double vec[16]={1.,clip(g),clip(.5*(prior(x,p[i+1])+prior(p[h],y))),
                    clip(g-.5*(row[x].other(g)+col[y].other(g))),clip(prob),clip(wk[x][y]/edgeScale),
                    min(4.,abs(dist)/sqrt(100.+Odds::var[x]+Odds::var[y])),sqrt(abs(h-i)*1./n),
                    clip((o*V[x].p-a*V[x].o)*price*invB/edgeScale),clip((a*V[y].o-o*V[y].p)*price*invB/edgeScale),
                    count0[x][y]/hist,latest[x][y]?1./latest[x][y]:0.,
                    (count0[x][p[i+1]]+count0[p[h]][y])/(2.*hist),min(1.,freq[x][y]/12.),
                    clip(-price*.000002*E[x][y].e/edgeScale),1./(1+k*.2)};
                double L=bounded(vec,0),S=bounded(vec,1),q=L-S;
                if(mode==1||mode==12)q=L;
                if(mode==3)q=L-.5*S;
                if(mode==4)q=S;
                if(mode==5)q=S-L;
                if(mode==6)q=prob;
                if(mode==7)q=vec[10]+.1*g;
                if(mode==8)q=L*(1.-S);
                if(mode==9)q=g;
                peak=max(peak,q);++size0;
                if(mode==11)set(x,y,.6*(L-S));
                else if(mode==12)set(x,y,.32*L);
                else if(mode==13)set(x,y,.8*max(0.,L-S));
                else scratch.push_back({x,y,q});
            }
        }
        int limit=min(int(scratch.size()),mode==17?24:mode==18?128:64);
        if(limit<int(scratch.size()))nth_element(scratch.begin(),scratch.begin()+limit,scratch.end(),[](auto a,auto b){return a.q>b.q;});
        for(int i=0;i<limit;i++)set(scratch[i].x,scratch[i].y,mode==10?-.26:mode==14?.12:.26);
    }
    for(int x=0;x<=n;x++)copy_n(stored[x],n+1,W[x]);
    cur=remember;reset();price=old;active=1;
    if(mode!=19)for(auto a:issued)apply(a,1);
    applied=issued.size();rebuild0();
    spent=cpu()-start;oldTime=Odds::sec;
}
void tick(double f){
    if(!mode||f<.24)return;
    if(!built)build();
    if(active&&f>=(mode==2||mode==11||mode==12||mode==15||mode==16?.82:.42)){
        if(mode!=19)for(auto a:issued)apply(a,-1);
        rebuild0();active=0;++rounds;
    }
}
}
