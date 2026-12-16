// Requires AL262 data. All values in five times cost units before conversion.
// No use of this floating-point diagnostic for feasibility or pruning.
namespace Locks {
struct X {
    double a,m;
    X operator+(X y) const {return {a+y.a,m+y.m};}
    X operator-(X y) const {return {a-y.a,m-y.m};}
    double det(X y) const {return a*y.m-m*y.a;}
};
struct Flow{int u,v;double f;};
X base[N],blk[2*N],bit[2*N];
int cnt,ind[2*N],invp[2*N],lc[2*N],rc[2*N],beg[2*N],last[2*N],startAt[N],endAt[N],cut[N];
double rat[2*N],lag[N],oneLag[N],dense[N],oneDense[N],partial[N],partialwt[N];
uint64_t randomState;
vector<Flow> flow;
void init(int it=128){
    flow.clear();
    static bitset<N> pred[N];
    for(int i=1;i<=n;i++){
        int x=cur.a[i];base[x]={double(V[x].o),V[x].o+5.*V[x].p};
        pred[x]=anc[x];
        for(int j=1;j<i;j++){
            int y=cur.a[j];if(V[y].r<=V[x].l)pred[x][y]=true;
        }
        auto mask=pred[x];
        for(int j=i-1;j>0;j--){
            int y=cur.a[j];if(!mask[y])continue;
            mask&=~pred[y];pred[x]|=pred[y];flow.push_back({y,x,0.});
        }
    }
    for(int k=0;k<it;k++){
        double maxd=0;
        for(auto &edge:flow){
            auto& x=base[edge.u];auto& y=base[edge.v];
            double d=max(-edge.f,x.det(y)/(x.m+y.m));
            x.a-=d;y.a+=d;edge.f+=d;
            maxd=max(maxd,abs(d));
        }
        if(maxd<1.e-6)break;
    }
    erase_if(flow,[](Flow e){return e.f<=0;});
}
inline double mass(int k){return base[cur.a[k]].m;}
void gaps(){
    fill_n(lag,n+1,0.);fill_n(oneLag,n+1,0.);
    double inv[N]={};for(int i=1;i<=n;i++)inv[i]=1./i;
    for(auto [x,y,f]:flow){
        int p=ix[x],q=ix[y];assert(q>p);
        if(p+1==q)continue;
        oneLag[p]+=mass(p+1)*f;
        oneLag[q-1]+=mass(q-1)*f;
        double s=0;
        for(int k=p+1;k<q;k++)s+=mass(k)*(inv[k-p]-inv[q-p]);
        lag[p]+=s*f;
        for(int e=p+1;e<q;e++){
            s+=mass(e)*(inv[q-e]-inv[e-p]);
            lag[e]+=s*f;
        }
    }
}
inline void add(int k,X x){for(int p=invp[k];p<=cnt;p+=p&-p)bit[p]=bit[p]+x;}
inline double h(int k,X total){
    X below={};
    for(int p=invp[k];p>0;p-=p&-p)below=below+bit[p];
    return blk[k].det(below+below-total);
}
void sample(double scale){
    for(int i=1;i<=n;i++){
        beg[i]=last[i]=startAt[i]=endAt[i]=i;
        blk[i]=base[cur.a[i]];cut[i]=i;
    }
    cnt=2*n-1;
    for(int e=1;e<n;e++){
        randomState^=randomState<<7;randomState^=randomState>>9;
        int j=e+int((uint64_t(uint32_t(randomState))*(n-e))>>32);
        swap(cut[e],cut[j]);
        int k=n+e,a=lc[k]=endAt[cut[e]],b=rc[k]=startAt[cut[e]+1];
        blk[k]=blk[a]+blk[b];
        beg[k]=beg[a];last[k]=last[b];
        startAt[beg[k]]=endAt[last[k]]=k;
    }
    for(int k=1;k<=cnt;k++){ind[k]=k;rat[k]=blk[k].a/blk[k].m;bit[k]={};}
    sort(ind+1,ind+1+cnt,[](int a,int b){return rat[a]<rat[b];});
    for(int p=1;p<=cnt;p++)invp[ind[p]]=p;
    for(int i=1;i<=n;i++)add(i,blk[i]);
    X total=blk[cnt];
    for(int e=1;e<n;e++){
        int k=n+e,a=lc[k],b=rc[k];
        double d=max(0.,blk[a].det(blk[b]))+max(0.,.5*(h(a,total)+h(b,total)-h(k,total)));
        dense[cut[e]]+=d*scale;
        if(e*4<=3*n){partial[cut[e]]+=d;partialwt[cut[e]]+=1.;}
        add(a,X{}-blk[a]);add(b,X{}-blk[b]);add(k,blk[k]);
    }
}
void project(int k,uint64_t seed0=287329597293715ULL){
    gaps();fill_n(dense,n+1,0.);fill_n(partial,n+1,0.);fill_n(partialwt,n+1,0.);
    randomState=seed0;
    for(int rep=0;rep<k;rep++)sample(1./k);
}
void audit(){
    double c=0,d=0,f=0;
    for(int i=1;i<=n;i++)for(int j=i+1;j<=n;j++){
        auto a=base[cur.a[i]],b=base[cur.a[j]];
        c+=min(a.a*b.m,b.a*a.m)-double(V[cur.a[i]].o)*V[cur.a[j]].o;
        d+=max(0.,a.det(b));
    }
    for(auto [x,y,z]:flow){
        c+=z*base[y].m;
        for(int k=ix[x]+1;k<ix[y];k++)f+=z*mass(k);
    }
    assert(abs(d-accumulate(dense+1,dense+n,0.))<max(.05,1.e-9*d));
    assert(abs(f-accumulate(lag+1,lag+n,0.))<max(.05,1.e-9*f));
    assert(abs(c+d+f-5.*(cur.c-Cbase))<max(.1,1.e-9*cur.c));
    for(int i=1;i<n;i++){
        auto a=base[cur.a[i]],b=base[cur.a[i+1]];
        double s=max(0.,a.det(b));
        for(int j=1;j<=n;j++){
            auto x=base[j];
            s+=.5*(abs(a.det(x))+abs(b.det(x))-abs((a+b).det(x)));
        }
        oneDense[i]=s;
    }
}
}
