// T89. Certify that every directly priced noncrossing improvement is impossible.
namespace Zero{
using namespace Junction;
using Weave::ab;
using Weave::ba;
using Weave::arc;
constexpr L bound=100000000000LL;
L mu[N],pfx[N];
int sgn[N],clipped,points,phase,iter,plain,allowed,worst,hole[N];
double current[N];
H firstMax,gateMax,lastMax,block,other;
struct Row{double intercept;vector<pair<int,int>> v;};
vector<Row> rows;
void tighten(){
    ShiftBox::make();Weave::costs();points=0;
    for(int i=1;i<=n;i++){
        bool l=ShiftBox::left0[i]==i,r=ShiftBox::right0[i]==i;
        sgn[i]=l?(r?2:1):(r?-1:0);
        if(sgn[i])points++;
        current[i]=mu[i]=0;leftwin[i]=-n;rightwin[i]=n;
    }
}
bool legalPort(int a,int b){
    if(a==b)return true;
    if(!a)return b<n&&ShiftBox::left0[b+1]==1;
    if(b==n)return ShiftBox::right0[a]==n;
    if(a==b+1)return false;
    using namespace ShiftBox;
    return max(left0[a]+1,left0[b+1])<=min(right0[a]+1,right0[b+1]);
}
void setPrice(bool gate){
    for(int i=1;i<=n;i++){
        assert(abs(mu[i])<=bound);
        assert(sgn[i]==2||sgn[i]*mu[i]==abs(mu[i]));
        pfx[i]=pfx[i-1]+mu[i];
    }
    for(int i=0;i<=n;i++)for(int j=0;j<=n;j++){
        H w=arc[i][j]+H(cap)*(H(pfx[i])*j-H(pfx[j])*i);
        if(gate&&!legalPort(i,j))w=-INF;
        ab[i][j]=ba[j][i]=w;
    }
}
H separation(bool save,int &num){
    H best=0;num=0;
    for(int h=1;h<n;h++){
        H val=Weave::solve<false>(h);best=max(best,val);
        if(!val)continue;
        ++num;
        if(!save)continue;
        H act=Weave::solve<true>(h);assert(act==val);
        Solution u;Weave::unfold(h,u);
        H z=u.delta;bool hopeless=u.delta>0;
        Row row;row.intercept=double(u.delta)/(double(cap)*500000.);
        for(int t=1;t<=n;t++){
            int i=pos[u.plan[t]],shift=t-i;
            z+=H(cap)*mu[i]*shift;
            if(shift&&sgn[i]){
                row.v.emplace_back(i,shift);
                if(sgn[i]==2||shift*sgn[i]<0)hopeless=false;
            }
            int a=pos[u.plan[t-1]],b=i-1;assert(legalPort(a,b));
        }
        assert(legalPort(pos[u.plan[n]],n));
        assert(z==val);
        if(hopeless&&u.delta>block){
            block=u.delta;copy_n(u.plan+1,n,hole+1);
        }
        rows.push_back(std::move(row));
    }
    return best;
}
double clip(int i,double v){
    double b=bound/500000.;
    return clamp(v,sgn[i]==1?0.:-b,sgn[i]==-1?0.:b);
}
void train(int loops){
    for(int k=0;k<loops;k++){
        bool changed=false;
        for(auto &a:rows){
            double z=a.intercept,ss=0;
            for(auto [i,v]:a.v){
                z+=current[i]*v;
                if(current[i]!=0||sgn[i]==2||sgn[i]*v<0)ss+=v*v;
            }
            if(z<=-.001||!ss)continue;
            changed=true;double h=1.18*(z+.0025)/ss;
            for(auto [i,v]:a.v)current[i]=clip(i,current[i]-h*v);
        }
        if(!changed)break;
    }
    clipped=0;
    for(int i=1;i<=n;i++){
        mu[i]=llround(current[i]*500000.);clipped+=abs(mu[i])==bound;
    }
}
// Independent one-column update from the previous row of X-end and the
// current row of Y-end. Recompute availability from raw predecessors.
H secondCheck(){
    H high=0,A[N],C[N];
    for(int m=1;m<n;m++){
        int p[N]={};
        for(int y=m+1;y<=n;y++)for(int t:pre0[y])if(t<=m)p[y]=max(p[y],t);
        fill(A+m,A+n+1,-INF);A[m]=0;
        for(int i=0;i<=m;i++){
            C[m]=-INF;
            for(int j=m+1;j<=n;j++){
                if(i)A[j]=max(A[j],C[j]+ab[j][i-1]);
                C[j]=p[j]>i?-INF:max(C[j-1],A[j-1]+ab[i][j-1]);
                if(i==m)high=max(high,A[j]+ab[m][j]);
            }
        }
    }
    return high;
}
void decide(int iterations,int loops){
    rows.clear();clipped=phase=iter=0;block=0;
    tighten();setPrice(false);
    firstMax=separation(false,plain);
    setPrice(true);
    gateMax=lastMax=separation(true,allowed);
    worst=allowed;
    for(int k=1;k<=iterations&&lastMax>0&&!block;k++){
        train(loops);setPrice(true);iter=k;
        lastMax=separation(true,worst);
    }
    phase=!firstMax?0:!gateMax?1:!lastMax?2:block?3:4;
    other=secondCheck();assert(other==lastMax);
}
}
