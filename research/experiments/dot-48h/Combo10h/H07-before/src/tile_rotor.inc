namespace TileRotor {
struct Shape{int a[3];ll fee;Edge inside;};
struct Tile{int s,w,n;Shape t[6];};
struct Label{ll c;int g,e,tag;};
struct Parent{int tag,word;};
int tries,tiles,alternatives,states,capped,beats,aborted,ticks;double elapsed,peak;
bool at(Tile&d,const Plan&a,int s,int w){
 if(s<1||s+w-1>n||w<2||w>3)return false;d={};d.s=s;d.w=w;
 int p[3]={0,1,2};
 do {
    bool ok=true;Shape q{};ll O=0;
    for(int j=0;j<w;++j){
       const int x=a.a[s+p[j]];q.a[j]=x;
       if(V[x].l>s+j||V[x].r<s+j){ok=false;break;}
       for(int k=0;k<j;++k)if(desc[x][q.a[k]]){ok=false;break;}
       if(!ok)break;q.fee+=O*V[x].p;O+=V[x].o;
       if(j)q.inside=q.inside+E[q.a[j-1]][x];
    }
    if(ok)d.t[d.n++]=q;
 }while(next_permutation(p,p+w));
 return d.n>1;
}
vector<Tile> choose(const Plan&a,int flavor){
 Tile opt[N][2];double dp[N]={};int pick[N]={};double G=max(1,a.g);const bool prefer=flavor>=2;
 auto merit=[&](const Tile&r){
    const int s=r.s,w=r.w;auto edge=[&](int i){auto&v=r.t[i];return v.inside+E[a.a[s-1]][v.a[0]]+E[v.a[w-1]][a.a[s+w]];};
    auto before=edge(0);double best=-1e80;
    for(int i=1;i<r.n;++i){auto t=edge(i)-before;const ll c=r.t[i].fee-r.t[0].fee;
       double z=t.g-G*(invB*c+.000002*t.e);
       if(z>best)best=z;
    }
    if(prefer)return (w==3?28500.:8700.)+clamp(.3*best,-6600.,19000.);
    if(flavor==1)return (w==3?18500.:15500.)+clamp(.8*best,-12500.,30000.);
    return(w==3?29500.:12500.)+clamp(best,-16400.,30000.)+.9*(r.n-2)*1000;
 };
 for(int i=n;i>=1;--i){
   dp[i]=dp[i+1];for(int w=2;w<=3;++w)if(at(opt[i][w-2],a,i,w)){
      double a0=dp[i+w]+merit(opt[i][w-2]);if(a0>dp[i])dp[i]=a0,pick[i]=w;
   }
 }
 vector<Tile> r;
 for(int i=1;i<=n;i+=max(1,pick[i]))if(pick[i])r.push_back(opt[i][pick[i]-2]);return r;
}
bool dominates(Label a,Label b){return a.c<=b.c&&a.g>=b.g&&a.e<=b.e;}
void push(vector<Label>&c,Label v){
 for(auto a:c)if(dominates(a,v))return;
 size_t w=0;for(auto a:c)if(!dominates(v,a))c[w++]=a;c.resize(w);c.push_back(v);
}
void clip(vector<Label>&c,int cap,int G){
 if(!cap||int(c.size())<=cap)return;
 vector<Label> a;vector<bool> used(c.size());vector<int> ix(c.size());iota(ix.begin(),ix.end(),0);
 for(int k=0;k<5;++k){
   const double mul=k==0?.48:k==1?1.:k==2?2.4:k==3?8.:610.;const double risk=G*.000002*(k==2?.51:1.);
   auto fit=[&](int i){auto x=c[i];return x.g-G*invB*mul*x.c-risk*x.e;};
   const int p=min<int>(ix.size(),a.size()+(cap+4)/5);
   if(p<int(ix.size()))nth_element(ix.begin(),ix.begin()+p,ix.end(),[&](int x,int y){return fit(x)>fit(y);});
   sort(ix.begin(),ix.begin()+p,[&](int x,int y){return fit(x)>fit(y);});
   for(int i=0,j=0;i<p&&j<(cap+4)/5&&int(a.size())<cap;++i)if(!used[ix[i]])a.push_back(c[ix[i]]),used[ix[i]]=true,++j;
 }
 capped+=int(c.size())-a.size();c.swap(a);
}
double val(Label a){return (a.g==0&&n>1?-60.:log(double(max(1,a.g))))-invB*a.c-.000002*a.e;}
bool optimize(Plan&out,const Plan&a,const vector<Tile>&t,int cap,double deadline){
 const double begin=cpu();const int m=t.size();if(m<=0||m>=N-1)return false;
 vector<array<Edge,6>> gain(m);vector<ll> rem(m+1);
 vector<char> adjacent(m,false);int G=a.g,E0=a.e;
 for(int j=0;j<m;++j){
    auto&b=t[j];if(j&&t[j-1].s+t[j-1].w>b.s)return false;
    adjacent[j]=j&&t[j-1].s+t[j-1].w==b.s;
 }
 for(int j=m;j--;){
    const auto&b=t[j];const int s=b.s,w=b.w;
    if(!b.n)return false;
    ll q=0;
    for(int i=0;i<b.n;++i){
       const auto&p=b.t[i];Edge e=p.inside;
       if(!adjacent[j])e=e+E[a.a[s-1]][p.a[0]];
       if(j+1==m||!adjacent[j+1])e=e+E[p.a[w-1]][a.a[s+w]];
       gain[j][i]=e;q=min(q,p.fee-b.t[0].fee);
    }
    auto e=gain[j][0];if(adjacent[j])e=e+E[a.a[s-1]][a.a[s]];G-=e.g;E0-=e.e;rem[j]=rem[j+1]+q;
 }
 ++tries;tiles+=m;for(auto&b:t)alternatives+=b.n;
 vector<Parent> path{{0,-1}};path.reserve(16384);vector<Label> A[6],B[6];A[0].push_back({a.c,G,E0,0});
 int tag=0;Label last{};double best=a.value();
 for(int j=0;j<m;++j){
   if(cpu()+.00035>=deadline||path.size()>219000){++aborted;return false;}
   const auto&b=t[j];for(auto&w:B)w.clear();
   for(int i=0;i<b.n;++i){
      auto&p=b.t[i];const ll c=p.fee-b.t[0].fee;
      for(int k=0;k<(j?t[j-1].n:1);++k){
         auto e=gain[j][i];if(adjacent[j]){const auto&h=t[j-1];e=e+E[h.t[k].a[h.w-1]][p.a[0]];}
         for(auto d:A[k]){
            d.c+=c;if(d.c+rem[j+1]>::B)continue;
            d.g+=e.g;d.e+=e.e;++states;
            if(j+1==m){double v=val(d);if(v>best+1.e-13){best=v;tag=path.size();path.push_back({d.tag,i});last=d;}}
            else push(B[i],d);
         }
      }
      clip(B[i],cap,max(1,a.g));
      for(auto& q:B[i]){path.push_back({q.tag,i});q.tag=path.size()-1;}
   }
   for(int k=0;k<6;++k)A[k].swap(B[k]);++ticks;
 }
 elapsed+=cpu()-begin;if(!tag)return false;out=a;
 for(int j=m;j--;){
   if(!tag)return false;auto q=path[tag];const auto& b=t[j];const auto& v=b.t[q.word];tag=q.tag;
   for(int k=0;k<b.w;++k)out.a[b.s+k]=v.a[k];
 }
 out.assess();
 if(tag||out.c>::B||out.c!=last.c||out.g!=last.g||out.e!=last.e)return false;
 bitset<N> seen;
 for(int j=1;j<=n;++j){const int x=out.a[j];if(x<1||x>n||V[x].l>j||V[x].r<j||seen[x]||(anc[x]&~seen).any())return false;seen.set(x);}
 ++beats;peak=max(peak,best-a.value());return true;
}
bool run(Plan&out,const Plan&a,int flavor,double end){
 if(n<13||cpu()+.006>=end)return false;auto r=choose(a,flavor);return !r.empty()&&optimize(out,a,r,23,end);
}
}
