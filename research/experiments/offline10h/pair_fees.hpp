// T79. Conditional distribution after removing two jobs. Caller supplies the root.
namespace PairFees{
struct PairExtreme {
    int a,b;
    void add(int t){if(t>=a){b=a;a=t;}else if(t>b)b=t;}
    int rest(int t)const{return t==a?b:a;}
};
struct Table{
    int pos[N],stop[N][3],ord[N];
    PairExtreme in[N],out[N];
    double f[N][N],scale;
    int clipped;
    void prepare(const int *p,double c){
        scale=c;clipped=0;ll sumO[N]={},sumP[N]={};
        for(int i=1;i<=n;i++){
            int x=p[i];pos[x]=i;ord[i]=x;
            sumO[i]=sumO[i-1]+V[x].o;sumP[i]=sumP[i-1]+V[x].p;
            for(int h=0;h<=2;h++)stop[i][h]=(i+h<=V[x].r?stop[i-1][h]:i);
        }
        for(int x=1;x<=n;x++){
            in[x]=out[x]={};
            for(int y:V[x].pre)in[x].add(pos[y]);
            for(int y:V[x].suc)out[x].add(n+1-pos[y]);
            double best=0;
            for(int k=0;k<=n;k++){
                f[x][k]=(V[x].o*sumP[k]-V[x].p*sumO[k])*c;
                best=max(best,f[x][k]);
            }
            for(int k=0;k<=n;k++){
                double a=f[x][k]-best;clipped+=a< -200.;
                f[x][k]=exp(max(a,-200.));
            }
        }
    }
    // loose=1 releases only the stationary jobs' windows. loose=2 also drops cross-DAG.
    struct Result{double xy,yx,all;int ways,joined;};
    Result query(int x,int y,int loose)const{
        int i=pos[x],j=pos[y],a=min(i,j),b=max(i,j);
        int lx=loose>=2?0:in[x].rest(j),rx=loose>=2?n+1:n+1-out[x].rest(n+1-j);
        int ly=loose>=2?0:in[y].rest(i),ry=loose>=2?n+1:n+1-out[y].rest(n+1-i);
        bool allowXY=loose>=2||!anc[x][y],allowYX=loose>=2||!anc[y][x];
        double d=scale*(ll(V[x].p)*V[y].o-ll(V[y].p)*V[x].o);
        double q=exp(clamp(d,-80.,80.));
        // After a removed job, undo its contribution to a different job's insertion price.
        double u=0,v=0,cx=1.,cy=1.;int kx=0,ky=0,t=0;bool open=true;
        int last=loose?0:max(stop[a-1][2],stop[b-1][1]>a?stop[b-1][1]:0);
        Result r{};
        for(int k=0;k<=n;k++){
            if(k==i){cy=1./q;continue;}
            if(k==j){cx=q;continue;}
            if(k){
                ++t;
                if(!loose){
                    auto &h=V[ord[k]];
                    open&=t>=h.l;
                    if(t+1<h.l||t+1>h.r){u=v=0.;kx=ky=0;}
                }
            }
            bool gx=k>=lx&&k<rx,gy=k>=ly&&k<ry;
            bool ex=gx&&V[x].l<=t+1&&t+1<=V[x].r&&open&&allowXY;
            bool ey=gy&&V[y].l<=t+1&&t+1<=V[y].r&&open&&allowYX;
            double X=cx*f[x][k],Y=cy*f[y][k];
            if(ex){u+=X;++kx;}
            if(ey){v+=Y;++ky;}
            if(k<last)continue;
            if(gy&&V[y].l<=t+2&&t+2<=V[y].r){
                r.all+=u*Y;r.ways+=kx;
                if(ex){r.xy+=X*Y;++r.joined;}
            }
            if(gx&&V[x].l<=t+2&&t+2<=V[x].r){
                r.all+=v*X/q;r.ways+=ky;
                if(ey)r.yx+=X*Y/q;
            }
        }
        return r;
    }
};
}
