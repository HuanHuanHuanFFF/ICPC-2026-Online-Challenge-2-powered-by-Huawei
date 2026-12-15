// Consecutive swaps, with a free seam: the last vertex of a prefix need
// not be the reference endpoint. Entries use the reference's positions.
namespace tiles {
struct Trace { short a,c,x; };
Trace back[N][N];
int L[N][N], R[N][N], pull[N][N], push[N][N];
double dp[N][N], W[N][N];
long long tested, joined;
// The reordering of each tile keeps exactly its set. No DAG constraint
// or interaction in the token cost can cross a tile boundary differently.
bool pass(int l, int h, int width, bool four, double temp, double priceFactor, double until) {
    auto &p=cur.a;
    int q=l-1, first=max(0,q);
    width=min(width,h-q);
    const double inv=1./max(1,cur.quality), fee=priceFactor/budget;
    for (int i=q;i<=h;++i) {
        for (int j=max(q+1,i-width);j<=min(h+1,i+2*width+1);++j) {
            const Edge e=edge[p[i]][p[j]];
            W[i][j]=inv*e.gain-2.e-6*e.risk;
            if(temp>0) W[i][j]+=temp*globalSearch::gumbel[rnd(16384)];
        }
        fill(dp[i]+max(first,i-width),dp[i]+i+1,-INF);
        int r=n, slack=n;
        for(int a=i-1;a>=max(first,i-width);--a){
            int x=p[a+1];
            slack=min(slack,hi[x]-(a+1));
            for(int y:succ[x]) if(pos[y]>i) r=min(r,pos[y]-1);
            R[a][i]=min(r,i+slack);
            push[a][i]=slack;
        }
        int t=0;
        slack=n;
        for(int d=i+1;d<=min(h,i+width);++d){
            int x=p[d];
            slack=min(slack,d-lo[x]);
            for(int y:pred[x]) if(pos[y]<=i) t=max(t,pos[y]);
            L[i][d]=max(t,i-slack);
            pull[i][d]=slack;
        }
    }
    dp[q][q]=0;
    auto entry=[&](int a,int c) {
        double win=-INF;
        int prev=-1;
        for (int x=max(first,a-width);x<=a;++x) {
            double val=dp[a][x]+W[x][c+1];
            if(val>win)win=val,prev=x;
        }
        return pair(win-W[a][a+1],prev);
    };
    for(int a=q;a<h;++a){
        if((a&15)==0 && elapsed()>=until) return false;
        auto [score,from]=entry(a,a);
        dp[a+1][a+1]=score;
        back[a+1][a+1]={short(a),short(a),short(from)};
        int end=min(h,a+width);
        for(int c=a+1;c<end;++c){
            if(L[c][c+1]>a)continue;
            auto [seam,x]=entry(a,c);
            const ll u=sumLen[c]-sumLen[a], v=sumPrice[c]-sumPrice[a];
            const double base=seam+W[c][a+1]-W[c][c+1];
            int last=c+1;
            while(last<end && L[c][last+1]<=a)++last;
            for(int b=c;b>=(four?a+1:c);--b){
                int start=c+1, stop=min(last,R[a][b]);
                if(b!=c){
                    int neutral=c+b-a;
                    start=max(start,neutral-pull[b][c]);
                    stop=min(stop,neutral+push[b][c]);
                }
                if(start>stop)continue;
                // Blocks A=(a,b], M=(b,c], B=(c,d].
                // Delta C = det(OM+OB,PM+PB ; OA+OM,PA+PM).
                tested+=stop-start+1;
                for(int d=start;d<=stop;++d){
                    ll dc=(sumLen[d]-sumLen[b])*v-(sumPrice[d]-sumPrice[b])*u;
                    double z=base-dc*fee;
                    if(b!=c) z+=W[d][b+1]-W[b][b+1];
                    else z+=W[d][a+1]-W[c][a+1];
                    if(z>dp[d][b]){
                        dp[d][b]=z;
                        back[d][b]={short(a),short(c),short(x)};
                    }
                }
            }
        }
    }
    auto [gain,b]=entry(h,h);
    if(gain<=1.e-14)return false;
    Route s=cur;
    for(int d=h;d>q;){
        auto [a,c,x]=back[d][b];
        if (d!=b) {
            int t=a+1;
            if(x!=a) ++joined;
            for(int i=c+1;i<=d;++i)s.a[t++]=p[i];
            for(int i=b+1;i<=c;++i)s.a[t++]=p[i];
            for(int i=a+1;i<=b;++i)s.a[t++]=p[i];
        }
        b=x;
        d=a;
    }
    s.measure();
#ifdef TILE_VERIFY
    int newPos[N]{};
    for(int i=1;i<=n;++i){
        int y=s.a[i];
        assert(y>0 && y<=n && !newPos[y] && lo[y]<=i && i<=hi[y]);
        for(int z:pred[y])assert(newPos[z]);
        newPos[y]=i;
    }
    double actual=-(s.cost-cur.cost)*fee;
    for(int i=q;i<=h;++i)actual+=W[pos[s.a[i]]][i==h?h+1:pos[s.a[i+1]]]-W[i][i+1];
    assert(abs(gain-actual)<1e-8);
#endif
    if(s.cost>budget)return false;
    if(!temp && s.value()<=cur.value()+1.e-14)return false;
    cur=s;
    record(cur);
    refresh(l,h);
    return true;
}
}
