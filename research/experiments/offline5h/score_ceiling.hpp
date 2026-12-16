// Independent scorer ceiling for the reference corpus. The solver prefix supplies the input reader.
namespace Ceiling {
using W=__int128_t;
constexpr ll Z=1000000000000LL,Inf=1LL<<58;
ll D,base,d[N][N],arc[N][N],v[N],u[N],p[N],jump[N];
int x0[N],at[N],prev[N],made,calls;
bool order[N][N];
struct EdgeBound {int l,r,t;bool done;ll c,b;vector<ll> z;};
EdgeBound P[N][N];
ll scaled(ll c){return ll(W(c)*Z/(4*B));}
void init(){
    base=Cbase;
    for(int i=1;i<=n;i++)for(int j=1;j<=n;j++)if(i!=j)
        order[i][j]=anc[j][i]||V[i].r<=V[j].l;
    for(int i=1;i<=n;i++)for(int j=1;j<i;j++){
        ll a=ll(V[i].o)*V[j].p,b=ll(V[j].o)*V[i].p;
        ll s=order[i][j]?a:order[j][i]?b:min(a,b);
        base+=s;
        d[i][j]=max(0LL,a-s);d[j][i]=max(0LL,b-s);
    }
    for(int i=0;i<=n;i++)for(int j=0;j<=n;j++){
        EdgeBound &e=P[i][j];
        e.l=1;e.r=0;
        if(i==j||order[j][i])continue;
        e.c=ll(E[i][j].e)*(Z/500000)-ll((W(E[i][j].g)*Z+D-1)/D);
        e.b=scaled(2*d[i][j]);
        if(i&&j){
            e.l=max(V[i].l,V[j].l-1);e.r=min(V[i].r,V[j].r-1);
        }else{
            ll a=0;bool ok=true;
            if(!i){
                if(V[j].l!=1)continue;
                for(int k=1;k<=n;k++)if(k!=j){if(order[k][j])ok=false;a+=d[j][k];}
            }else{
                if(V[i].r!=n)continue;
                for(int k=1;k<=n;k++)if(k!=i){if(order[i][k])ok=false;a+=d[k][i];}
            }
            if(!ok)continue;
            e.l=e.r=i?n:0;e.b=scaled(a);e.z.push_back(e.b);e.done=true;
        }
    }
}
void price(int x,int y){
    auto &f=P[x][y];f.done=true;made++;
    ll delta[N];int a=0,c=0;ll bias=2*d[x][y],raw=bias;
    for(int k=1;k<=n;k++)if(k!=x&&k!=y){
        ll L=d[k][x]+d[k][y],R=d[x][k]+d[y][k];
        bool left=order[k][x]||order[k][y],right=order[x][k]||order[y][k];
        if(left&&right){f.r=-1;return;}
        if(left){++a;bias+=L;raw+=L;f.l=max(f.l,V[k].l+1);}
        else if(right){bias+=R;raw+=R;f.r=min(f.r,V[k].r-2);}
        else {delta[c++]=L-R;bias+=R;raw+=min(L,R);}
    }
    f.l=max(f.l,a+1);f.r=min(f.r,a+1+c);
    if(f.l>f.r)return;
    f.b=scaled(raw);
    int i=f.l-a-1,j=f.r-a-1;
    if(i)nth_element(delta,delta+i,delta+c);
    if(j<c&&i!=j)nth_element(delta+i,delta+j,delta+c);
    sort(delta+i,delta+j);
    for(int q=0;q<i;q++)bias+=delta[q];
    f.z.resize(j-i+1);
    for(int q=i;q<=j;q++){
        f.z[q-i]=scaled(bias);
        if(q<j)bias+=delta[q];
    }
}
ll match(int mode){
    ++calls;
    for(int x=0;x<=n;x++)for(int y=0;y<=n;y++){
        auto &e=P[x][y];
        if(e.l>e.r){arc[x][y]=Inf;continue;}
        ll s=p[x]-p[y];
        int t=s<0?e.r:e.l;ll z0=e.b+s*t;
        if(mode&&e.done){
            z0=Inf;
            for(int h=e.l;h<=e.r;h++){
                ll v=e.z[h-e.l]+s*h;
                if(v<z0)z0=v,t=h;
            }
        }
        e.t=t;
        arc[x][y]=z0+e.c-p[y];
    }
    fill_n(at,n+1,-1);fill_n(u,n+1,0LL);fill_n(v,n+1,0LL);
    for(int i=0;i<=n;i++){
        int j=n+1;at[j]=i;bool seen[N]={};ll slack[N];fill_n(slack,n+1,Inf);
        while(at[j]>=0){
            seen[j]=true;
            int x=at[j],next=-1;ll h=Inf;
            for(int k=0;k<=n;k++)if(!seen[k]){
                if(arc[x][k]!=Inf){
                    ll w=arc[x][k]-u[x]-v[k];
                    if(w<slack[k])slack[k]=w,prev[k]=j;
                }
                if(slack[k]<h||(slack[k]==h&&at[k]<0))h=slack[k],next=k;
            }
            assert(h!=Inf&&next>=0);
            u[i]+=h;
            for(int k=0;k<=n;k++)if(seen[k])u[at[k]]+=h,v[k]-=h;
            else if(slack[k]<Inf)slack[k]-=h;
            j=next;
        }
        do{int k=prev[j];at[j]=at[k];x0[at[j]]=j;j=k;}while(j<=n);
    }
    ll sum=0;
    for(int i=0;i<=n;i++){
        sum+=u[i]+v[i];assert(u[i]+v[x0[i]]==arc[i][x0[i]]);
        for(int j=0;j<=n;j++)assert(u[i]+v[j]<=arc[i][j]);
    }
    return sum;
}
ll complete(int mode){
    for(;;){
        ll val=match(mode);bool full=true;
        for(int i=0;i<=n;i++)if(!P[i][x0[i]].done){
            price(i,x0[i]);full=false;
        }
        if(full)return val;
    }
}
void run(int rounds){
    read();for(int i=1;i<=n;i++)cur.a[i]=int(Input::read());
    cur.assess();D=cur.g;assert(D>1000000&&B>1000000000LL&&cur.c<=B);init();
    long double incumbent=Z*((long double)(cur.c-base)/B+(long double)cur.e/500000-(long double)(D-Q)/D);
    ll plain=complete(0),single=complete(1),best=-Inf,saved[N][3];int bestI=0;
    assert(plain<=single);
    for(int t=0;t<=rounds;t++){
        ll val=t?match(1):single;
        assert(val<=incumbent+1);
        if(val>best){
            best=val;bestI=t;
            for(int i=0;i<=n;i++)saved[i][0]=u[i],saved[i][1]=v[i],saved[i][2]=p[i];
        }
        if(t==rounds)break;
        ll norm=0;bool ready=true;
        for(int i=0;i<=n;i++){
            int j=x0[i];auto&e=P[i][j];
            if(!e.done){price(i,j);ready=false;}
        }
        if(!ready)continue;
        for(int i=1;i<=n;i++){
            jump[i]=P[i][x0[i]].t-P[at[i]][i].t-1;
            norm+=jump[i]*jump[i];
        }
        if(!norm)break;
        double rate=.26*pow(.07,double(t)/rounds);
        double step=min(12000.,rate*double(incumbent-val)/norm);
        for(int i=1;i<=n;i++)p[i]=clamp(p[i]+llround(step*jump[i]),-2000000LL,2000000LL);
    }
    printf("%d %lld %d %lld %lld %d %lld %lld %lld %d %d %d %.6f\n",n,base,Q,D,cur.c,cur.e,plain,single,best,bestI,made,calls,cpu());
    for(int i=0;i<=n;i++)printf("%lld %lld %lld\n",saved[i][0],saved[i][1],saved[i][2]);
}
}
int main(){Ceiling::run(atoi(getenv("BOUND_ROUNDS")));}
