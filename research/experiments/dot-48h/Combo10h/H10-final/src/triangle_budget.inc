namespace TriangleBudget {
using Bits=bitset<N>;
int tested,applied,tupleCount,newEdges,extraBounds,edfWithin,noCycles,certShrink;
long long baseFee,mandatoryFee,packedFee,remaining,maxRemaining;
double gain,cpuUsed;
struct Model {
 array<array<ll,N>,N> res{};
 Bits fixed[N];
 vector<int> rank;
 ll low=0,original=0,strained=0,pack=0,left=0;
 int count=0;
 bool build(double stop){
    if(n<3||cpu()+.0024>=stop)return false;
    ++tested;rank.resize(n);iota(rank.begin(),rank.end(),1);
    sort(rank.begin(),rank.end(),[](int x,int y){
       ll a=ll(V[x].o)*V[y].p,b=ll(V[y].o)*V[x].p;return a==b?x<y:a<b;
    });
    Plan best;for(int t=1;t<=n;++t)best.a[t]=rank[t-1];best.assess();original=best.c;baseFee=original;
    if(original>B)return false;
    for(int x=1;x<=n;++x){
       fixed[x]=desc[x];
       for(int y=1;y<=n;++y)if(V[x].r<V[y].l)fixed[x].set(y);
    }
    for(int i=0;i<n;++i){
       if(!(i&15)&&cpu()>=stop)return false;
       int x=rank[i];
       for(int j=i+1;j<n;++j){
          int y=rank[j];ll d=ll(V[y].o)*V[x].p-ll(V[x].o)*V[y].p;
          if(fixed[y][x])strained+=d;else if(!fixed[x][y])res[i][j]=d;
       }
    }
    mandatoryFee=strained;
    if(original+strained>B)return false;
    // Fractional packing of cost-paid optional edges, not independent charges
    // for all triangles. A fixed backward edge closes every surviving path.
    for(int span=2;span<n&&cpu()+.0012<stop;++span){
       for(int lo=0;lo+span<n;++lo){
          int hi=lo+span;if(!fixed[rank[hi]][rank[lo]])continue;
          for(int x=lo+1;x<hi;++x){
             ll f=min(res[lo][x],res[x][hi]);if(f<=0)continue;
             pack+=f;res[lo][x]-=f;res[x][hi]-=f;++count;
          }
       }
    }
    tupleCount=count;packedFee=pack;low=original+strained+pack;left=B-low;remaining=left;
    return left>=0;
 }
 bool constraints(SmithFence::Law& z,double stop){
    if(cpu()+.0011>=stop)return false;
    vector<ll> along[N],against[N];
    int pos[N]={};ll biggest=0;
    for(int x=1;x<=n;++x){z.l[x]=V[x].l;z.r[x]=V[x].r;for(int y:V[x].pre)z.arc(y,x);}
    for(int i=0;i<n;++i)pos[rank[i]]=i+1;
    for(int i=0;i<n;++i){
       if(!(i&15)&&cpu()>=stop)return false;
       int x=rank[i];
       for(int j=i+1;j<n;++j){
          int y=rank[j];if(fixed[y][x]){++pos[x];--pos[y];continue;}
          if(fixed[x][y])continue;
          ll w=res[i][j];biggest=max(biggest,w);
          if(w>left){z.arc(x,y);++newEdges;}
          else{along[x].push_back(w);against[y].push_back(w);}
       }
    }
    maxRemaining=biggest;
    if(!newEdges&&left>=ll(n-1)*biggest)return false;
    auto fit=[&](vector<ll>& fees){
       sort(fees.begin(),fees.end());int k=0;ll s=0;
       for(ll x:fees){s+=x;if(s>left)break;++k;}
       return k;
    };
    for(int x=1;x<=n;++x){
       if(!(x&15)&&cpu()>=stop)return false;
       int l=pos[x]-fit(against[x]),r=pos[x]+fit(along[x]);
       extraBounds+=l>z.l[x]||r<z.r[x];z.l[x]=max(l,z.l[x]);z.r[x]=min(r,z.r[x]);
       if(z.l[x]>z.r[x])return false;
    }
    if(!newEdges&&extraBounds<n/9)return false;
    for(int x=1;x<=n;++x)if(!(z.deg[x]=z.pre0[x].count()))z.Q.push_back(x);
    for(size_t i=0;i<z.Q.size();++i){
       int x=z.Q[i];
       for(size_t j=z.next[x]._Find_first();j<=size_t(n);j=z.next[x]._Find_next(j)){
          z.l[j]=max(z.l[j],z.l[x]+1);if(!--z.deg[j])z.Q.push_back(j);
       }
    }
    if(int(z.Q.size())!=n)return false;
    for(int i=n-1;i>=0;--i){
       int x=z.Q[i];
       for(size_t y=z.next[x]._Find_first();y<=size_t(n);y=z.next[x]._Find_next(y))z.r[x]=min(z.r[x],z.r[y]-1);
       if(z.l[x]>z.r[x])return false;
    }
    z.may=true;z.same=B==original+strained;z.smith=rank;z.minFee=original;z.need=strained;z.slack=B-original-strained;
    ++noCycles;return true;
 }
};
bool run(double end,bool adopt){
 const double start=cpu();
 if(n<3)return false;
 auto x=make_unique<Model>();
 if(!x->build(end))return false;
 SmithFence::Law expanded;
 if(!x->constraints(expanded,end))return false;
 int ncut=0;
 for(int i=1;i<=n;++i)ncut+=expanded.l[i]>V[i].l||expanded.r[i]<V[i].r;
 certShrink+=ncut;
 if(adopt){
    fill(dl,dl+N,0);
    for(int i=1;i<=n;++i){V[i].l=expanded.l[i];V[i].r=expanded.r[i];++dl[V[i].r];}
    ++applied;
 }
 Plan q;double base=0;
 for(int k=0;k<3&&cpu()+.0007<end;++k)if(expanded.edf(q,k,end)&&q.c<=B){
    ++edfWithin;if(!k)base=q.value();else if(base)gain=max(gain,q.value()-base);
    if(adopt){cur=q;retain();}
 }
 cpuUsed+=cpu()-start;return true;
}
}
