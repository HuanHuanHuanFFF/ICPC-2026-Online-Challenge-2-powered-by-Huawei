// T31. At most K-1 unresolved earlier items. Relative offsets permit overwriting complete rows.
namespace Stream{
int mode,pref[N],pos[N],calls,wins,changes;
double total,saved,paid,next=.042;
template<int K> Plan optimize(const Plan& seed){
    constexpr int W=1<<(K-1),D=2*K,B=K+1;
    struct Node{double v[D];unsigned live;};
    static Node table[B][W];
    static double val[N][4*K+1];
    static unsigned char prev[N][W][D];
    auto &a=seed.a;double coef=seed.g*invB,fee=seed.g*.000002;
    for(int i=0;i<=n;i++){
        for(int j=max(1,i-2*K);j<=min(n,i+2*K);j++){
            Edge e=E[a[i]][a[j]];val[i][2*K+j-i]=e.g-fee*e.e;
        }
        if(i)pos[a[i]]=i,pref[i]=pref[i-1]+V[a[i]].o;
    }
    for(int v=0;v<B;v++)for(auto &x:table[v])x.live=0;
    auto &start=table[0][0];start.live=1u<<(K-1);start.v[K-1]=0;
    int mass[W];
    for(int b=0;b<n;b++){
        auto row=table[b%B];
        int s=min(n-b,K),lim=1<<(s-1),req[K]={};
        for(int i=0;i<s;i++)for(int w:V[a[b+i+1]].pre)if(pos[w]>b)req[i]|=1<<(pos[w]-b-1);
        mass[0]=pref[b];
        for(int f=0;f<lim;f++){
            int m=f<<1;
            if(f)mass[f]=mass[f&(f-1)]+V[a[b+1+__builtin_ctz(m)]].o;
            auto &u=row[f];unsigned q=u.live;if(!q)continue;u.live=0;
            int t=b+__builtin_popcount(f)+1;
            for(int p=((1<<s)-1)^m;p;p&=p-1){
                int i=__builtin_ctz(p),y=b+1+i;
                auto &e=V[a[y]];if(t<e.l||t>e.r||(req[i]&~m))continue;
                double v=-1e100;int from=0;
                for(unsigned k=q;k;k&=k-1){
                    int j=__builtin_ctz(k),z=j+b-K+1;
                    double h=u.v[j]+val[z][2*K+y-z];
                    if(h>v)v=h,from=j;
                }
                int r=i?b:b+1+__builtin_ctz(unsigned(~f)),g=(m|(1<<i))>>(r-b+1),j=y-r+K-1;
                auto &out=table[r%B][g];
                out.live|=1u<<j;out.v[j]=v-(coef*e.p)*mass[f];
                prev[r][g][j]=from;
            }
        }
    }
    auto &end=table[n%B][0];double v=-1e100;int h=-1;
    for(unsigned q=end.live;q;q&=q-1){
        int j=__builtin_ctz(q);if(end.v[j]>v)v=end.v[j],h=j;
    }
    if(h<0)return seed;
    Plan q;
    for(int t=n,b=n,f=0;t>0;t--){
        int y=h+b-K+1;q.a[t]=a[y];h=prev[b][f][h];
        if(y>b)f^=1<<(y-b-2);
        else{int r=b-y+1;f=(f<<r)|((1<<(r-1))-1);b=y-1;}
    }
    q.assess();
    return q;
}
void run(double p,double stop){
    if(!mode||p<next||p>.955||mode==7&&p<.52)return;
    double start=cpu();if(start+.03>stop)return;
    next=p+(mode==4?.017:mode==5?.165:.086);
    const Plan& seed=mode==6?best:cur;
    Plan q=mode==4?optimize<5>(seed):mode==5?optimize<9>(seed):optimize<7>(seed);
    double v=q.value(),x=seed.value();
    calls++;paid+=cpu()-start;
    if(q.c>B||v<=x+1.e-14)return;
    double d=100./(Q+100000.*(n-1));
    total+=d*(exp(v)-exp(x));changes++;
    if(mode==3)return;
    bool up=v>bestVal;
    if(up){wins++;saved+=d*(exp(v)-exp(bestVal));best=q;bestVal=v;}
    if(mode==1||mode==4||mode==5||mode==7&&up){
        cur=q;reset();for(int i=0;i<=n;++i)oldW[cur.a[i]]=W[cur.a[i]][cur.a[i+1]];
    }
}
}
