// T101. Exact upper tangent centered at a feasible decoded order.
// Separable majorization is used only for the true quadratic interactions
// whose two arguments are not neighbors in the fixed permutation of heads.
namespace ExactCell{
using namespace Coarse;
int K[N][N];
L dp0[N][D],do0[N][D],bonus[N][D];
struct Edge2{int a,b,z;};
vector<Edge2> pool;
struct Stats{
    int found,arm,nstep,nodes,dead,splits,proved,settled,better,open,blocked,coarse;
    H max0;
    Response ref;
    Domain p;
} S0;
inline H price0(int a,int b,int gd){
    int x=root[a],y=root[b+1],v=root[a+1];
    return H(cap)*(500000LL*(S[x][y]-S[x][v])-L(gd)*(R[x][y]-R[x][v]));
}
inline L atom(int i,int r,int j,int s,int k0){
    return L(k0)*(do0[i][r]*dp0[j][s]-dp0[i][r]*do0[j][s]);
}
void prepare(){
    const auto &c=S0.p.x;
    gradients(c);
    int p[N]={};
    for(int i=0;i<k;i++)fill(K[i],K[i]+k,0);
    for(int t=0;t<k;t++){
        int a=Coarse::order[t],b=next0[a];
        for(int j=0;j<k;j++)K[a][j]+=p[j];
        p[a]++;
        for(int j=0;j<k;j++)K[b][j]-=p[j];
        p[b]--;
    }
    for(int i=0;i<k;i++)K[i][i]++;
    pool.clear();
    for(int i=0;i<k;i++){
        L x=0,y=0;
        for(int j=0;j<k;j++){
            int v=K[i][j];
            assert(abs(v)<=1&&v==-K[j][i]);
            x+=L(v)*sumP[c[j]];y+=L(v)*sumO[c[j]];
            if(v&&i<j&&next0[i]!=j&&next0[j]!=i&&low[i]<high[i]&&low[j]<high[j])pool.push_back({i,j,v});
        }
        assert(x==Vp[i]&&y==Vo[i]);
        for(int a=low[i];a<=high[i];a++){
            dp0[i][a-low[i]]=sumP[a]-sumP[c[i]];
            do0[i][a-low[i]]=sumO[a]-sumO[c[i]];
        }
    }
}
void rebuildWeights(const Domain &u){
    const auto &c=S0.p.x;
    int gd=S0.ref.g;
    for(int i=0;i<k;i++)fill(bonus[i],bonus[i]+w,0LL);
    constexpr L minus0=-(1LL<<60);
    for(auto [i,j,v]:pool){
        int a=u.l[i]-low[i],b=u.r[i]-low[i],l=u.l[j]-low[j],r=u.r[j]-low[j];
        if((a==b&&u.l[i]==c[i])||(l==r&&u.l[j]==c[j]))continue;
        L temp[D];fill(temp+l,temp+r+1,minus0);
        for(int t=a;t<=b;t++){
            L mx=minus0;
            for(int s=l;s<=r;s++){
                L z=atom(i,t,j,s,v);
                mx=max(mx,z);temp[s]=max(temp[s],z);
            }
            bonus[i][t]+=mx;
        }
        for(int s=l;s<=r;s++)bonus[j][s]+=temp[s];
    }
    for(int i=0;i<k;i++){
        int j=next0[i],own=(next0[j]!=i||i<j)?K[i][j]:0;
        H base=price0(c[i],c[j],gd);
        for(int a=u.l[i];a<=u.r[i];a++){
            int t=a-low[i];
            H linear=H(do0[i][t])*Vp[i]-H(dp0[i][t])*Vo[i];
            H fee=linear*2+bonus[i][t];
            for(int b=u.l[j];b<=u.r[j];b++){
                int s=b-low[j];H &value=mat[i][t][s];
                if((i<j?b-a<j-i:a-b<i-j)||!port[a][b]){value=bad;continue;}
                value=2*(price0(a,b,gd)-base)+H(500000)*gd*(fee+2*H(atom(i,t,j,s,own)));
            }
        }
    }
}
H trueDelta(const Response &r){
    auto &s=S0.ref;
    return 2*(H(cap)*(500000LL*(r.g-s.g)-L(s.g)*(r.e-s.e))-H(500000)*s.g*(r.c-s.c));
}
long long auditN,auditLegal;
H auditBest;
void direct(int t,const Domain &u,int *p){
    if(t<k){
        for(int a=u.l[t];a<=u.r[t];a++)if(!t||a>p[t-1]){
            p[t]=a;direct(t+1,u,p);
        }
        return;
    }
    ++auditN;auto h=rebuild(p);
    if(h.why)return;
    ++auditLegal;
    H bound=0;
    for(int i=0;i<k;i++){
        H v=link(i,p[i],p[next0[i]]);
        assert(v!=bad);bound+=v;
    }
    H val=trueDelta(h);assert(val<=bound);
    auditBest=max(auditBest,val);
}
bool evidence(int mode,int firstSteps,int cap0,bool audit){
    S0={};auditN=auditLegal=0;auditBest=bad;
    for(int i=0;i<4;i++)if(mode>>i&1){
        Coarse::solve(i,firstSteps);
        S0.nstep+=obs.steps;
        if(!obs.live)continue;
        auto r=rebuild(last.x);assert(!r.why);
        if(!S0.found||r.val>S0.ref.val)S0.found=1,S0.ref=r,S0.p=last,S0.arm=i;
    }
    if(!S0.found)return false;
    prepare();
    vector<Domain> stack;
    stack.push_back(seed);
    while(!stack.empty()&&S0.nodes<cap0){
        Domain q=stack.back();stack.pop_back();++S0.nodes;
        if(!tighten(q)){++S0.dead;continue;}
        rebuildWeights(q);
        if(audit){
            int p[N];
            direct(0,q,p);
        }
        if(!closed(q)){++S0.dead;continue;}
        if(S0.nodes==1){
            S0.max0=q.v;assert(q.v>=0);
            H value=0;for(int i=0;i<k;i++)value+=link(i,S0.p.x[i],S0.p.x[next0[i]]);
            assert(value==0);
        }
        if(q.v<=0){S0.settled++;continue;}
        int p=-1,at=-1;
        for(int i=1;i<k;i++)if(q.x[i-1]>=q.x[i]){
            p=i-1;at=(q.x[i-1]+q.x[i])/2-1;break;
        }
        if(p>=0){
            // Unlike a simple interval cut, also filter the next increasing position.
            Domain a=q,b=q;a.r[p]=min(a.r[p],at);
            b.l[p]=max(b.l[p],at+1);b.l[p+1]=max(b.l[p+1],at+2);
            stack.push_back(a);stack.push_back(b);S0.splits++;continue;
        }
        Response r=rebuild(q.x);
        assert(r.why||trueDelta(r)<=q.v);
        if(!r.why&&trueDelta(r)>0){
            S0.blocked=1;
            S0.better=int(r.g>0&&(log(double(r.g)/S0.ref.g)>(r.c-S0.ref.c)/double(cap)+.000002*(r.e-S0.ref.e)+1.e-13));
            break;
        }
        L merit=-1;
        for(int i=0;i<k;i++)if(q.r[i]>q.l[i]){
            L scale=1+abs(bonus[i][q.x[i]-low[i]]);
            if(r.why==2&&coef[block[r.i]][i])scale+=1LL<<53;
            if(r.why==1){
                int a=block[r.i],b=block[r.j];
                if(i==a||i==a-1||i==b||i==b-1)scale+=1LL<<53;
            }
            if(scale>merit)merit=scale,p=i;
        }
        if(p<0){assert(r.why||trueDelta(r)<=0);++S0.dead;continue;}
        at=(q.l[p]+q.r[p])/2;
        Domain a=q,b=q;a.r[p]=at;b.l[p]=at+1;
        stack.push_back(a);stack.push_back(b);S0.splits++;
    }
    S0.open=stack.size();
    S0.proved=!S0.open&&!S0.blocked;
    if(audit){
        assert(auditBest>=0);
        if(S0.proved)assert(auditBest==0);
        if(S0.blocked)assert(auditBest>0);
    }
    return true;
}
}
