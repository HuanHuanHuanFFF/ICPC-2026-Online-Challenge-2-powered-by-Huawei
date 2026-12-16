// Offline exact maximizing tangent for ordered rotations of arbitrary subsequences.
namespace Strip {
using I=__int128_t;
constexpr I NEG=-(I(1)<<120);
int x[N],l[N],r[N],o[N],p[N],P[N],O[N];
I into[N][N][2],out[N][N],dp[N][2],value=NEG,swapbest=NEG;
double count0,ways[N][2];
int par[N][2][2],direction;
vector<int> take;
template<int D> void run(){
    auto id=[](int i){return D==1?i:n+1-i;};
    for(int i=1;i<=n;i++){
        int a=x[i]=cur.a[id(i)];
        l[i]=D==1?max(V[a].l,le(a)-1):max(n+1-V[a].r,n-ri(a));
        r[i]=D==1?ri(a):n+1-le(a);
        o[i]=D==1?V[a].o:V[a].p;p[i]=D==1?V[a].p:V[a].o;
        O[i]=O[i-1]+o[i];P[i]=P[i-1]+p[i];
    }
    x[0]=x[n+1]=0;
    auto q=[](int i,int j){
        Edge e=D==1?E[x[i]][x[j]]:E[x[j]][x[i]];
        return (I(500000)*e.g-I(cur.g)*e.e)*B;
    };
    for(int i=1;i<=n;i++)for(int j=1;j<=n;j++)if(i!=j){
        I fee=I(cur.g)*500000*(ll(o[j]-o[i])*(P[n]-P[i])+ll(p[j]-p[i])*O[i]);
        out[i][j]=q(j,i+1)-q(i,i+1);
        for(int a=0;a<=1;a++)
            into[i][j][a]=q(i-1+a,j)-q(i-1,i)-fee;
    }
    for(int s=1;s<=n;s++)if(r[s]>s){
        for(int j=s;j<=r[s];j++)for(int a=0;a<2;a++)dp[j][a]=NEG,ways[j][a]=0.;
        dp[s][0]=0;ways[s][0]=1.;
        for(int j=s;j<=r[s];j++){
            for(int i=max(s,l[j]);i<j;i++){
                int b=j==i+1;
                for(int a=0;a<2;a++)if(dp[i][a]!=NEG){
                    I v=dp[i][a]+into[i][j][a]+(b?0:out[i][j]);
                    ways[j][b]+=ways[i][a];
                    if(v>dp[j][b]){
                        dp[j][b]=v;par[j][b][0]=i;par[j][b][1]=a;
                    }
                    if(i==s)swapbest=max(swapbest,v+into[j][s][b]+out[j][s]);
                }
            }
            if(j==s)continue;
            for(int a=0;a<2;a++)if(dp[j][a]!=NEG){
                count0+=ways[j][a];
                I v=dp[j][a]+into[j][s][a]+out[j][s];
                if(v>value){
                    value=v;direction=D;take.clear();
                    int pos=j,b=a;
                    while(pos!=s){
                        take.push_back(id(pos));
                        int last=par[pos][b][0];
                        b=par[pos][b][1];pos=last;
                    }
                    take.push_back(id(s));reverse(take.begin(),take.end());
                }
            }
        }
    }
}
void number(I w){
    if(w<0)putchar('-'),w=-w;
    if(w>=10)number(w/10);
    putchar('0'+int(w%10));
}
void solve(){
    value=swapbest=NEG;count0=0;take.clear();direction=0;
    run<1>();run<-1>();
    Plan q=cur;
    for(int j=0;j<int(take.size());j++)q.a[take[j]]=cur.a[take[(j+1)%take.size()]];
    q.assess();
    bool seen[N]={};
    for(int i=1;i<=n;i++){
        int x=q.a[i];assert(x>=1&&x<=n&&!seen[x]&&i>=V[x].l&&i<=V[x].r);
        for(int y:V[x].pre)assert(seen[y]);seen[x]=true;
    }
    I check=(I(500000)*(q.g-cur.g)-I(cur.g)*(q.e-cur.e))*B-I(cur.g)*500000*(q.c-cur.c);
    if(!take.empty())assert(value==check&&value>=swapbest);
    printf("%.17g %d ",count0,direction);
    number(value);putchar(' ');number(swapbest);
    printf(" %lld %d %d %d",q.c,q.g,q.e,(int)take.size());
    for(int i:take)printf(" %d",i);
    putchar('\n');
}
}
int main(){
    read();int num=Input::read();
    for(int t=0;t<num;t++){
        for(int i=1;i<=n;i++)cur.a[i]=Input::read();
        cur.assess();reset();Strip::solve();
    }
}
