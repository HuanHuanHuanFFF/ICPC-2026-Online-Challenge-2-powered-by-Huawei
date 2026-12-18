namespace SparseIsland {
constexpr int K=16;
using U=uint32_t;
struct Scope{int m,p[K],item[K],pushO[K],pushP[K],need[K];U can[K];
             ll c0,un[K][K],cheap[K+1][K];Edge step[K][K];int G0,R0,upperG[K+1][K+1],lowerR[K+1][K+1];bool joint[K];};
struct Value{ll c;int g,r,parent;};
struct Step{int parent,job;};
struct Key{U state,mask;int last;};
int runs,complete,flow,drop,visited,top,added,wins,opened,certified;double paid,largest;
bool build(Scope&d,const Plan&a,const vector<int>&places,const vector<pair<int,int>>& hints,int density){
 const int m=d.m=places.size();if(m<3||m>K)return false;
 int owner[N],rank[N],O[N]={},P[N]={};fill(owner,owner+N,-1);
 for(int i=0;i<m;++i){
    const int t=places[i];if(t<=0||t>n||(i&&t<=places[i-1]))return false;
    const int x=a.a[t];d.p[i]=t;d.item[i]=x;owner[x]=i;d.pushO[i]=V[x].o;d.pushP[i]=V[x].p;d.joint[i]=i&&places[i-1]+1==t;
 }
 for(int i=1;i<=n;++i){const int x=a.a[i];rank[x]=i;O[i]=O[i-1]+(owner[x]<0?V[x].o:0);P[i]=P[i-1]+(owner[x]<0?V[x].p:0);}
 d.c0=a.c;d.G0=a.g;d.R0=a.e;
 U windows[K]={};const int G=max(1,a.g);
 for(int i=0;i<m;++i){
    const int x=d.item[i];int L=V[x].l,R=V[x].r;
    for(int y=1;y<=n;++y)if(owner[y]<0){
       if(desc[x][y])R=min(R,rank[y]-1);
       if(anc[x][y])L=max(L,rank[y]+1);
    }else if(anc[x][y])d.need[i]|=U(1)<<owner[y];
    for(int j=0;j<m;++j){
       const int t=places[j];d.un[j][i]=ll(O[t-1])*V[x].p+ll(P[n]-P[t])*V[x].o;
       auto& e=d.step[j][i];
       e={0,0};if(!d.joint[j])e=e+E[a.a[t-1]][x];
       if(j==m-1||!d.joint[j+1])e=e+E[x][a.a[t+1]];
       if(L<=t&&t<=R)windows[j]|=U(1)<<i;
    }
    d.c0-=d.un[i][i];d.G0-=d.step[i][i].g;d.R0-=d.step[i][i].e;
    if(d.joint[i]){auto e=E[d.item[i-1]][x];d.G0-=e.g;d.R0-=e.e;}
    for(int j=0;j<i;++j)d.c0-=ll(d.pushO[j])*V[x].p;
 }
 for(int j=0;j<m;++j){
    if(!(windows[j]&(1u<<j)))return false;
    d.can[j]=density?U(1)<<j:windows[j];
 }
 for(auto [to,from]:hints){
    if(to<1||to>n||from<1||from>n)continue;
    const int j=owner[a.a[to]],i=owner[a.a[from]];
    if(j>=0&&i>=0&&(windows[j]&(1u<<i)))d.can[j]|=U(1)<<i;
 }
 if(density)for(int j=0;j<m;++j){
    vector<pair<double,int>> v;int cheap=-1;
    const int t=d.p[j];
    for(int i=0;i<m;++i)if(windows[j]>>i&1&&!(d.can[j]>>i&1)){
       auto e=d.step[j][i];
       if(d.joint[j]){auto el=E[a.a[t-1]][d.item[i]];e=e+el;}
       if(j+1<m&&d.joint[j+1])e=e+E[d.item[i]][a.a[t+1]];
       const double h=e.g-G*.000002*e.e-G*invB*.42*(d.un[j][i]-d.un[j][j]);
       v.emplace_back(-h,i);
       if(cheap<0||d.un[j][i]<d.un[j][cheap])cheap=i;
    }
    if(cheap>=0)d.can[j]|=1u<<cheap;
    sort(v.begin(),v.end());
    for(auto [_,x]:v){if(__builtin_popcount(d.can[j])>=density)break;d.can[j]|=U(1)<<x;}
 }
 for(int i=0;i<m;++i){
    d.cheap[m][i]=1LL<<55;
    for(int j=m;j--;)d.cheap[j][i]=(d.can[j]>>i&1)?min(d.un[j][i],d.cheap[j+1][i]):d.cheap[j+1][i];
 }
 for(int j=m;j--;)for(int x=0;x<=m;++x){
    int gain=-200000000,rs=100000000;
    for(U z=d.can[j];z;z&=z-1){
       const int i=__builtin_ctz(z);auto e=d.step[j][i];
       if(d.joint[j]&&x<m)e=e+E[d.item[x]][d.item[i]];
       gain=max(gain,e.g+d.upperG[j+1][i]);rs=min(rs,e.e+d.lowerR[j+1][i]);
    }
    d.upperG[j][x]=gain;d.lowerR[j][x]=rs;
 }
 return d.c0>=0;
}
bool dominated(const Value&a,const Value&b){return a.c<=b.c&&a.g>=b.g&&a.r<=b.r;}
bool take(vector<Value>&d,const Value&v,int cap,int g){
 for(const auto&w:d)if(dominated(w,v))return false;
 size_t n0=0;
 for(const auto&w:d)if(!dominated(v,w))d[n0++]=w;
 d.resize(n0);
 if(cap&&int(n0)>=cap){
    auto value=[&](const Value& a){return a.g-g*(a.c*invB+.000002*a.r);};
    auto i=min_element(d.begin(),d.end(),[&](const Value&a,const Value&b){return value(a)<value(b);});
    ++drop;if(value(*i)>=value(v))return false;*i=d.back();d.pop_back();
 }
 return true;
}
bool run(Plan&out,const Plan&a,const vector<int>&places,const vector<pair<int,int>>& hints,int density,int cap,double end){
 const double start=cpu();if(end-start<.0043)return false;Scope d{};
 if(!build(d,a,places,hints,density))return false;++runs;
 std::unordered_map<U,vector<Value>> per,next;per.reserve(80);next.reserve(80);
 per[31].push_back({d.c0,d.G0,d.R0,0});vector<Step> path{{0,31}};path.reserve(8192);
 ll simple[K][K]={};const int m=d.m;const U all=(U(1)<<m)-1;
 for(int i=1;i<m;++i)for(int j=0;j<i;++j)simple[i][j]=simple[j][i]=min(ll(d.pushO[i])*d.pushP[j],ll(d.pushO[j])*d.pushP[i]);
 vector<ll> lower(size_t(all)+1,-1);lower[0]=0;
 auto get=[&](auto&&self,U v)->ll{
    auto& q=lower[v];if(q>=0)return q;
    int i=__builtin_ctz(v);U b=v&(v-1);q=self(self,b);
    for(U j=b;j;j&=j-1)q+=simple[i][__builtin_ctz(j)];
    return q;
 };
 int sumP=accumulate(d.pushP,d.pushP+m,0),winner=0,v0=0,scale=max(1,a.g);double best=a.value();Value ans{},ruler{a.c,a.g,a.e,0};
 bool ended=true;
 for(int j=0;j<m;++j){
     if(per.empty()||cpu()>=end){ended=false;break;}
     next.clear();
     for(const auto& [k,x]:per){
        if(!(++v0&15)&&(cpu()+.00038>=end||path.size()>184000||next.size()>28000)){ended=false;break;}
        const U used=k>>5;const int from=k&31;
        int O0=0,P0=0;
        for(U z=used;z;z&=z-1){const int p=__builtin_ctz(z);O0+=d.pushO[p];P0+=d.pushP[p];}
        ++visited;
        for(U z=d.can[j]&~used;z;z&=z-1){
            const int i=__builtin_ctz(z);if(d.need[i]&~used)continue;
            const U newMask=used|(U(1)<<i),left=all^newMask;
            auto e=d.step[j][i];if(d.joint[j])e=e+E[d.item[from]][d.item[i]];
            ll tail=get(get,left)+ll(O0+d.pushO[i])*(sumP-P0-d.pushP[i]);
            for(U v=left;v;v&=v-1)tail+=d.cheap[j+1][__builtin_ctz(v)];
            for(const auto& u:x){
               Value q{u.c+d.un[j][i]+ll(O0)*d.pushP[i],u.g+e.g,u.r+e.e,u.parent};
               if(q.c+tail>B)continue;
               if(left&&ruler.g>0){
                   using I=__int128_t;
                   const ll C=max(Cbase,q.c+tail),G=q.g+d.upperG[j+1][i],R=max(0,q.r+d.lowerR[j+1][i]);
                   const I leftSide=I(B)*500000*(G-ruler.g);
                   const I rightSide=I(ruler.g)*(500000*I(C-ruler.c)+I(B)*(R-ruler.r));
                   if(leftSide<=rightSide){++certified;continue;}
               }
               ++flow;
               if(!left){
                  const double v=(q.g==0&&n>1?-60.:log(double(max(1,q.g))))-q.c*invB-.000002*q.r;
                  if(v>best+1.e-13){best=v;winner=path.size();path.push_back({q.parent,i});ans=q;ruler=q;}
               }else{
                  auto& row=next[(newMask<<5)|U(i)];
                  if(!take(row,q,cap,scale))continue;
                  const int w=path.size();path.push_back({q.parent,i});q.parent=w;row.push_back(q);++added;
               }
            }
        }
     }
     if(!ended)break;
     top=max(top,int(next.size()));per.swap(next);
 }
 complete+=ended;paid+=cpu()-start;
 if(!winner)return false;out=a;
 for(int j=m;j--;){if(!winner)return false;const auto t=path[winner];
    out.a[places[j]]=d.item[t.job];winner=t.parent;}
 out.assess();
 if(winner||out.c!=ans.c||out.g!=ans.g||out.e!=ans.r||!DimerEngine::verified(out))return false;
 largest=max(largest,out.value()-a.value());++wins;return true;
}
}
