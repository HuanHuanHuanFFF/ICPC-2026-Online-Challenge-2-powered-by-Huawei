// T50. All ordered-pair conditional precedence and fusion areas from 2n one-sided profiles.
// Orientation: x-coordinate is total input price, ordinate is total generated volume.
namespace Shoulder{
using ll=long long;
struct Knot{int p,o;ll a;};
struct Chain{
    int h;Knot pt[N];
    inline void begin(int p=0,int o=0){h=0;pt[0]={p,o,0};}
    inline void append(int p,int o){
        Knot q=pt[h];
        pt[++h]={q.p+p,q.o+o,q.a+ll(p)*(2*q.o+o)};
    }
    inline int at(ll p,ll o) const{
        int l=0,r=h;
        while(l<r){
            int m=(l+r+1)>>1;
            if((pt[m].o-pt[m-1].o)*p<=(pt[m].p-pt[m-1].p)*o)l=m;
            else r=m-1;
        }
        return l;
    }
    inline ll support(ll p,ll o) const{
        auto t=pt[at(p,o)];return t.o*p-t.p*o;
    }
};
Chain left[N],right[N],initial;
int group[N],lab[N],stamp,inner,levels;
ll touched,tests,diag,calls;
inline ll join2(Knot a,Knot b,ll end){
    return a.a+(ll(b.p)-a.p)*(b.o+a.o)+end-b.a;
}
inline ll area0(){return initial.pt[initial.h].a;}
int limit(const Chain& line,const Chain& alt,bool useLeft){
    int l=0,r=line.h;
    while(l<r){
        int k=(l+r+1)>>1;
        auto &a=line.pt[k-1];auto &b=line.pt[k];
        ll p=b.p-a.p,o=b.o-a.o;
        ll v=a.o*p-a.p*o-alt.support(p,o);
        if(useLeft?v<=0:v>=0)l=k;
        else r=k-1;
    }
    return l;
}
ll merge(const Chain& a,const Chain& b){
    ++tests;
    auto x=a.pt[limit(a,b,true)],y=b.pt[limit(b,a,false)];
    assert(y.p>x.p);
    ll v=join2(x,y,b.pt[b.h].a);
    assert(v>=area0());return v;
}
void split(Chain &chain,const vector<int>& jobs,bool isBase=false){
    if(jobs.empty())return;
    auto &g=Density::net;int cur=++stamp;
    touched+=jobs.size();int p=0,o=0;
    for(int i:jobs)lab[i]=cur,p+=V[i].p,o+=V[i].o;
    if(jobs.size()>1){
        g.adj[0].clear();g.adj[N].clear();
        for(int i:jobs)g.adj[i].clear();
        for(int i:jobs){
            ll d=ll(V[i].p)*o-ll(V[i].o)*p;
            if(d>0)g.add(0,i,d);
            if(d<0)g.add(i,N,-d);
            for(int j:V[i].pre)if(lab[j]==cur)g.add(i,j,1LL<<58);
        }
        g.run();calls++;
        vector<int> l,r;
        for(int i:jobs)(g.lev[i]?l:r).push_back(i);
        if(l.size()&&r.size()){split(chain,l,isBase);split(chain,r,isBase);return;}
    }
    if(isBase)for(int i:jobs)group[i]=chain.h;
    chain.append(p,o);
}
void setup(bool all=true){
    touched=tests=calls=diag=0;
    vector<int> a(n);iota(a.begin(),a.end(),1);initial.begin();split(initial,a,true);
    for(int i=1;i<=n;i++)diag+=ll(V[i].o)*V[i].p;
    levels=initial.h;
    if(!all)return;
    for(int i=1;i<=n;i++){
        vector<int> l,r;int p=0,o=0;
        for(int j=1;j<=n;j++){
            if(i!=j&&!desc[i][j])l.push_back(j);
            if(i!=j&&!anc[i][j])r.push_back(j);else p+=V[j].p,o+=V[j].o;
        }
        left[i].begin();split(left[i],l);
        right[i].begin(p,o);split(right[i],r);
    }
}
ll fused(int x,int y){
    if(group[x]==group[y])return area0();
    if(group[x]>group[y])swap(x,y);
    return merge(left[x],right[y]);
}
inline ll directed(int x,int y,ll joint){
    return joint+ll(V[x].o)*V[y].p-ll(V[y].o)*V[x].p;
}
}
