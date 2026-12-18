// T53. A tiny causal table keyed by the outstanding directed arc.
namespace Site{extern double value[N];}
namespace Reclaim{
int mode;
ll samples,lit,flips,pairs,used;
double mean,meanSq;
float table[N][N];
inline void record(int x,int y,double gap,double guess){
    if(!mode)return;
    double z=clamp(gap-guess,-3*edgeScale,3*edgeScale);
    double d=z-mean;
    mean+=.0016*d;meanSq+=.0016*(d*d-meanSq);
    float &a=table[x][y];
    a+=float((mode==4||mode==10?.045:.22)*(clamp(d,-1.8*edgeScale,1.8*edgeScale)-a));
    ++samples;
}
inline double site(int k){return clamp(.83*Site::value[k],-.65*edgeScale,.65*edgeScale);}
inline int arcId(int a,int b,int c,int d,int end){
    int *p=cur.a;
    if(end==a)return p[a]*N+p[c+1];
    if(end==d)return p[b]*N+p[d+1];
    if(end==a+d-c)return p[d]*N+p[(b<c?b:a)+1];
    return p[c]*N+p[a+1];
}
inline double val(int a,int b,int c,int d,int end){
    int e=arcId(a,b,c,d,end);float z=table[e/N][e%N];
    ++pairs;lit+=z!=0.;
    double v=mode==1||mode==9?.65*site(end):mode==3?.55*z+.35*site(end):mode==4?.4*z:.62*z;
    return clamp(v,-.35*edgeScale,.35*edgeScale);
}
inline bool all(){return mode>=8&&mode<=10;}
inline double offset(double beta){return all()&&beta>0?.35*edgeScale:0.;}
inline double cost(int a,int b,int c,int d,int next,double beta){
    return all()&&beta>0?val(a,b,c,d,next)-.35*edgeScale:0.;
}
inline double tail(int p){
    float z=table[cur.a[p]][cur.a[p+1]];
    if(mode==6)return site(p);
    if(mode==7)return -.68*z;
    return .68*z;
}
template<class T> inline void choice(T &r){
    if(!mode||!r.beta||r.highest< -1.e10)return;
    if(all()){
        r.highest+=offset(r.beta);r.second+=offset(r.beta);return;
    }
    if((mode>=5&&mode<=7)||r.second< -1.e10||r.highest-r.second>=.7*edgeScale)return;
    ++used;
    auto f=[](const Move &q,int p){return val(q.a,q.b,q.c,q.d,p);};
    double a=f(r.move,r.next),b=f(r.backup,r.alternate);
    if(mode==12)return;
    if(mode==11)a=-a,b=-b;
    if(mode==13){
        if(r.highest+a>=r.second+b)return;
    }else{
        r.highest+=a;r.second+=b;if(r.highest>=r.second)return;
    }
    ++flips;
    if(mode!=13)swap(r.highest,r.second);
    swap(r.move,r.backup);swap(r.next,r.alternate);
}
}
