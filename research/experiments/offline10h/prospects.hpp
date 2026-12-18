// T70. Candidate diagnostics from one supplied current order and its earlier records.
// This process receives no successor solution and emits no submission.
namespace Prospect{
using Field=SwitchField::Field;
constexpr int F=32;
struct Arc{
    int x,y;
    float v[F];
};
struct Top{
    double a=-1.e10,b=-1.e10;
    void put(double z){if(z>=a)b=a,a=z;else b=max(b,z);}
    double other(double z){return max(-10.,z==a?b:a);}
};
Field field;
int allowed[N][N],history[N][N],seen[N][N],freq[N][N],saved[N][N],last[N][N];
int sec0,runs;
double base[N][N],c0,mu0;
vector<Arc> choices;
void add(int h,const int *x){
    for(int i=0;i<n;i++){
        int a=x[i],b=x[i+1];seen[a][b]++;freq[a][b]+=h<4?8:1;
        if(!last[a][b])last[a][b]=h+1;
    }
}
void chart(int kind){
    auto &f=field;auto p=cur.a;
    f.clear(n);
    for(int i=1;i<=n;i++)f.pay[i]={double(V[p[i]].p),double(V[p[i]].o)};
    for(int i=0;i<=n;i++)for(int j=0;j<=n;j++){
        auto g=E[p[i]][p[j+1]];f.W[i][j]=g.g-c0*.000002*g.e;
    }
    struct Pair{int a,b;double val;};
    vector<Pair> pool;
    for(int i=0;i<=n;i++)for(int j=i+2;j<=n;j++){
        int a=p[i],b=p[j],x=p[i+1],y=p[j+1];
        if(i==0&&j==n)continue;
        if(kind!=1&&(!allowed[a][y]||!allowed[b][x]))continue;
        double val=(f.W[i][j]+f.W[j][i]-f.W[i][i]-f.W[j][j])/edgeScale;
        if(kind==1)val-=2.*(!allowed[a][y]+!allowed[b][x]);
        if(kind==2)val-=.005*min(1600,(j-i)*(j-i));
        pool.push_back({i,j,val});
    }
    int limit=min(12000,int(pool.size()));
    auto cmp=[](const Pair &a,const Pair &b){return a.val>b.val;};
    if(limit<int(pool.size()))nth_element(pool.begin(),pool.begin()+limit,pool.end(),cmp);
    pool.resize(limit);sort(pool.begin(),pool.end(),cmp);
    int max0=kind==0?min(80,n/4):min(168,n/2);
    for(auto [a,b,z]:pool){
        if(f.k==max0)break;
        if(f.id[a]<0&&f.id[b]<0)f.add(a,b,kind==0?9.:kind==1?3.:7.);
    }
    f.build();double bill=price*invB/edgeScale;
    for(auto &a:choices){
        int i=ix[a.x],j=ix[a.y];auto r=f.query(i,j);int o=17+kind*5;
        if(!r.ratio){
            for(int k=0;k<5;k++)a.v[o+k]=0;
            continue;
        }
        double g=(r.credit-f.base)/edgeScale,u=(r.bill-f.mean)*bill;
        a.v[o]=1.;
        a.v[o+1]=log1p(r.ratio);
        a.v[o+2]=clamp(g,-6.,6.);
        a.v[o+3]=clamp(-u,-6.,6.);
        a.v[o+4]=min(6.,sqrt(r.variance)*bill);
    }
}
void init(){
    c0=price;
    Top row[N],col[N];int *p=cur.a;
    for(int x=1;x<=n;x++){
        for(int j=0;j<topK[x];j++)allowed[x][nbr[x][j]]=1;
        if(V[x].l==1)allowed[0][x]=1;
        if(V[x].r==n)allowed[x][0]=1;
    }
    for(int x=0;x<=n;x++)for(int y=0;y<=n;y++){
        saved[x][y]=W[x][y];base[x][y]=double(W[x][y])/edgeScale;
        if(!x||!y||!allowed[x][y]||ix[y]==ix[x]+1)continue;
        row[x].put(base[x][y]);col[y].put(base[x][y]);
    }
    Odds::mode=4;Odds::patch();
    choices.clear();
    for(int i=1;i<=n;i++){
        int x=p[i];
        for(int d=0;d<topK[x];d++){
            int y=nbr[x][d],j=ix[y];if(i+1==j)continue;
            int a=p[i+1],b=p[j-1];
            double z=base[x][y],u=row[x].other(z),v=col[y].other(z);
            double g=double(E[x][y].g)/edgeScale,e=-price*.000002*E[x][y].e/edgeScale;
            double mean=(base[x][a]+base[b][y])*.5;
            // Pair replacement can be optimistic when a crossover is illegal.
            double flip=base[x][y]+base[b][a]-base[x][a]-base[b][y];
            if(!allowed[b][a])flip=-8;
            int h=j-1;
            double delta=double(po[h]-po[i])*(pp[i]-pp[i-1])-double(pp[h]-pp[i])*(po[i]-po[i-1]);
            double shift=double(pp[h]-pp[i])*V[y].o-double(po[h]-po[i])*V[y].p;
            // The signs above are only displacement coordinates, not feasibility claims.
            Arc q{x,y,{}};
            q.v[0]=g+e;q.v[1]=z;q.v[2]=mean;q.v[3]=clamp(z-.5*(u+v),-8.,8.);
            q.v[4]=Odds::edge[x][y];q.v[5]=double(wk[x][y])/edgeScale;
            double sep=Odds::mu[y]-Odds::mu[x]-1;
            q.v[6]=min(16.,sep*sep/(100.+Odds::var[x]+Odds::var[y]));
            q.v[7]=abs(h-i)*1./n;q.v[8]=clamp(flip,-8.,8.);
            q.v[9]=clamp(delta*price*invB/edgeScale,-8.,8.);
            q.v[10]=clamp(shift*price*invB/edgeScale,-8.,8.);
            q.v[11]=double(seen[x][y])/max(1,runs);
            q.v[12]=last[x][y]?1./last[x][y]:0.;
            q.v[13]=double(seen[x][a]+seen[b][y])/(2*max(1,runs));
            q.v[14]=min(1.,double(freq[x][y])/12.);
            q.v[15]=e;
            q.v[16]=min(1.,1./(1.+double(d)/5.));
            choices.push_back(q);
        }
    }
    for(int x=0;x<=n;x++)copy_n(saved[x],n+1,W[x]);
}
void output(){
    vector<int> idx(choices.size());iota(idx.begin(),idx.end(),0);
    vector<uint8_t> selected(choices.size());
    for(int k=0;k<=n;k++)history[k][0]=0;
    for(int j:idx){
        auto &a=choices[j];
        if(history[a.x][0]++<10||a.v[11]>0)selected[j]=1;
    }
    for(int t=0;t<14;t++){
        if(choices.size()<=256){fill(selected.begin(),selected.end(),1);break;}
        auto key=[&](int l){
            auto v=choices[l].v;
            if(t==0)return double(v[0]);
            if(t==1)return double(v[1]);
            if(t==2)return double(v[3]);
            if(t==3)return double(v[4]);
            if(t==4)return double(v[1]+v[4]-v[5]);
            if(t==5)return double(v[1]-v[2]);
            if(t==6)return double(v[8]);
            if(t==7)return double(v[1]+v[4]-.10*v[6]);
            int j=17+(t-8)%3*5;
            return v[j]?double(v[j+2]+v[j+3]+(t>=11?.45*v[1]:0.)):-100.;
        };
        nth_element(idx.begin(),idx.begin()+256,idx.end(),[&](int a,int b){return key(a)>key(b);});
        for(int i=0;i<256;i++)selected[idx[i]]=1;
    }
    auto path=fopen(getenv("PROPOSALS"),"wb");if(!path)abort();
    static_assert(sizeof(Arc)==(F+2)*4);
    for(int i=0;i<int(choices.size());i++)if(selected[i]){
        for(auto a:choices[i].v)assert(isfinite(a));
        fwrite(&choices[i],sizeof(Arc),1,path);
    }
    fclose(path);
}
}
