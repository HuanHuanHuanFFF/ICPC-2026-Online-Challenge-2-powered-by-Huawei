// Input-only CF2291A arc calibrator, paid controls and deterministic original-schedule search.
namespace cal {
using namespace duplex;using Bits=bitset<500>;
constexpr int D=22;
struct Dictionary{
 const Ins&I;int n;vector<int>lo,hi,top,srank;vector<Bits>an,de;array<vector<int>,3> clocks;vector<unsigned char>ok;vector<double>h,sink;vector<float>F;vector<vector<int>> dict;
 int id(int u,int v)const{return u*n+v;}float& at(int z,int feature){return F[(size_t)z*D+feature];}
 vector<int> clockrank(bool rev,const vector<double>&priority){
   const auto&pr=rev?I.suc:I.pre;const auto&su=rev?I.pre:I.suc;vector<int>l(n),r(n),use(n),cnt(n),deg(n),w(n);
   for(int i=0;i<n;i++){l[i]=rev?n-1-hi[i]:lo[i];r[i]=rev?n-1-lo[i]:hi[i];cnt[r[i]]++;deg[i]=pr[i].size();}
   for(int t=0;t<n;t++){int due=0,crit=n-1;for(int j=t;j<n;j++){due+=cnt[j];if(due==j-t+1){crit=j;break;}}int b=-1;for(int x=0;x<n;x++)if(!use[x]&&!deg[x]&&l[x]<=t&&r[x]<=crit&&(b<0||priority[x]<priority[b]))b=x;
     if(b<0)throw runtime_error("Hall clock unavailable");w[b]=rev?n-1-t:t;cnt[r[b]]--;use[b]=1;for(int y:su[b])deg[y]--;}
   return w;
 }
 Dictionary(const Ins&input,int arm,int k):I(input),n(input.n),lo(I.l),hi(I.r),srank(n),an(n),de(n),ok(n*n),h(n*n),sink(n*n),F((size_t)n*n*D),dict(n){
   vector<int>deg(n);queue<int>Q0;for(int i=0;i<n;i++){deg[i]=I.pre[i].size();if(!deg[i])Q0.push(i);}while(!Q0.empty()){int u=Q0.front();Q0.pop();top.push_back(u);for(int v:I.suc[u]){lo[v]=max(lo[v],lo[u]+1);an[v]|=an[u];an[v].set(u);if(!--deg[v])Q0.push(v);}}for(int t=n-1;t>=0;t--){int u=top[t];for(int v:I.suc[u]){hi[u]=min(hi[u],hi[v]-1);de[u]|=de[v];de[u].set(v);}}
   vector<int>so(n);iota(so.begin(),so.end(),0);stable_sort(so.begin(),so.end(),[&](int a,int b){return (ll)I.o[a]*I.p[b]<(ll)I.o[b]*I.p[a];});
   vector<double>pri(n);for(int i=0;i<n;i++){srank[so[i]]=i;pri[i]=double(I.o[i])/I.p[i];}
   clocks[0]=clockrank(false,pri);for(int i=0;i<n;i++)pri[i]=(lo[i]+hi[i])*.5+.08*srank[i];clocks[1]=clockrank(false,pri);
   for(int i=0;i<n;i++)pri[i]=-(double)I.o[i]/I.p[i];clocks[2]=clockrank(true,pri);
   vector<ll>op(n+1),pp(n+1),H1(n);ll minfee=0;for(int r=0;r<n;r++){int u=so[r];minfee+=(I.L+op[r])*I.p[u]+(ll)I.o[u]*I.q[u];op[r+1]=op[r]+I.o[u];pp[r+1]=pp[r]+I.p[u];}
   auto H=[&](ll o,ll p){int l=0,r=n;while(l<r){int m=(l+r)/2;int x=so[m];if((ll)I.o[x]*p<=o*I.p[x])l=m+1;else r=m;}return p*op[l]+o*(pp[n]-pp[l]);};
   for(int u=0;u<n;u++)H1[u]=H(I.o[u],I.p[u]);double ln=log1p(n);vector<vector<int>> tail(n),head(n);
   for(int u=0;u<n;u++)for(int v=0;v<n;v++){int z=id(u,v);double base=n*(I.S[z]/double(max<ll>(1,I.Q+85000LL*(n-1)))-I.R[z]/500000.);h[z]=base;
     if(u==v||an[u][v]||(de[u]&an[v]).any())continue;int vl=max({lo[u],lo[v]-1,int((an[u]|an[v]).count())-int(an[v][u])});int vh=min({hi[u],hi[v]-1,n-2-int((de[u]|de[v]).count())+int(de[u][v])});if(vl>vh)continue;
     ll orig=(ll)I.o[u]*I.p[v],rev=(ll)I.o[v]*I.p[u];ll dj=H((ll)I.o[u]+I.o[v],(ll)I.p[u]+I.p[v])-H1[u]-H1[v]+max(0LL,orig-rev);if(dj<0)throw runtime_error("negative join regret");if(minfee+dj>I.B)continue;
     ok[z]=1;tail[u].push_back(v);head[v].push_back(u);at(z,0)=I.S[z]/100000.;at(z,1)=I.R[z]/1000.;at(z,2)=base;at(z,8)=log1p((double)dj*n/I.B);
     Bits extraA=an[v]&~an[u],extraZ=de[u]&~de[v];extraA.reset(u);extraZ.reset(v);ll r1=0,r2=0;
     for(size_t w=extraA._Find_first();w<500;w=extraA._Find_next(w))r1+=max(0LL,(ll)I.o[w]*I.p[u]-(ll)I.o[u]*I.p[w]);
     for(size_t w=extraZ._Find_first();w<500;w=extraZ._Find_next(w))r2+=max(0LL,(ll)I.o[v]*I.p[w]-(ll)I.o[w]*I.p[v]);
     at(z,9)=log1p((double)r1*n/I.B);at(z,10)=log1p((double)r2*n/I.B);at(z,11)=fabs(double(srank[v]-srank[u])/n);at(z,12)=double(srank[v]-srank[u])/n;at(z,13)=double(vh-vl+1)/n;at(z,14)=double(extraA.count())/n;at(z,15)=double(extraZ.count())/n;at(z,16)=de[u][v];
     int vote=0;for(int j=0;j<3;j++){int diff=clocks[j][v]-clocks[j][u]-1;at(z,17+j)=log1p(abs(diff))/ln;vote+=diff>=0;}at(z,20)=double(vote)/3;
   }
   for(int u=0;u<n;u++){stable_sort(tail[u].begin(),tail[u].end(),[&](int v,int w){return h[id(u,v)]>h[id(u,w)];});stable_sort(head[u].begin(),head[u].end(),[&](int a,int b){return h[id(a,u)]>h[id(b,u)];});
    for(int i=0;i<(int)tail[u].size();i++){int v=tail[u][i],z=id(u,v);at(z,3)=log1p(i)/ln;at(z,5)=h[z]-h[id(u,tail[u][0])];}
    for(int i=0;i<(int)head[u].size();i++){int a=head[u][i],z=id(a,u);at(z,4)=log1p(i)/ln;at(z,6)=h[z]-h[id(head[u][0],u)];}}
   // Positive dummy edges to and from every real job, no dummy self-loop.
   vector<double>m((size_t)n*n),x(n+1),y(n+1,1);for(int u=0;u<n;u++)for(int v:tail[u]){int z=id(u,v);m[z]=exp(clamp(7*h[z],-50.,50.));}
   for(int r=0;r<12;r++){double totaly=0;for(int u=0;u<n;u++){double b=y[n];totaly+=y[u];for(int v:tail[u])b+=m[id(u,v)]*y[v];x[u]=1/max(1.e-30,b);}x[n]=1/max(1.e-30,totaly);
    double totalx=0;for(int v=0;v<n;v++){double b=x[n];totalx+=x[v];for(int u:head[v])b+=m[id(u,v)]*x[u];y[v]=1/max(1.e-30,b);}y[n]=1/max(1.e-30,totalx);}
   vector<double>score(n*n,-1e100);for(int u=0;u<n;u++){for(int v:tail[u]){int z=id(u,v);sink[z]=7*h[z]+log(x[u])+log(y[v]);at(z,7)=sink[z]/ln;at(z,21)=h[z]*(2.-log1p(head[v].size())/ln-log1p(tail[u].size())/ln);
     if(arm==0)score[z]=h[z];else if(arm==1)score[z]=sink[z];else{double s=0;for(int q=0;q<D;q++)s+=at(z,q)*CAL_WEIGHTS[arm-2][q];score[z]=s;}}
    auto& a=dict[u];a=tail[u];sort(a.begin(),a.end(),[&](int v,int w){double x=score[id(u,v)],y=score[id(u,w)];return x!=y?x>y:v<w;});if((int)a.size()>k)a.resize(k);}
 }
};
struct State{
 const Root&t;vector<int>l,r;State(const Root&root):t(root),l(t.I.n),r(t.I.n){int n=t.I.n;vector<int>sl(n),sr(n);int z=-1;for(int i=0;i<n;i++){if(i>=t.I.r[t.order[i]])z=i;sl[i]=z;}z=n;for(int i=n-1;i>=0;i--){if(i<=t.I.l[t.order[i]])z=i;sr[i]=z;}
   for(int i=0;i<n;i++){int x=t.order[i];l[i]=t.I.l[x];r[i]=t.I.r[x];if(i)l[i]=max(l[i],sl[i-1]+1);if(i+1<n)r[i]=min(r[i],sr[i+1]-1);for(int p:t.I.pre[x])l[i]=max(l[i],t.pos[p]+1);for(int s:t.I.suc[x])r[i]=min(r[i],t.pos[s]-1);}
 }
 bool ok(int i,int j)const{return i!=j&&j>=l[i]&&j<=r[i];}
 Val step(int i,int j)const{int x=t.order[i];Val v=t.base;auto&I=t.I;if(i<j)v.c+=(ll)I.p[x]*(t.O[j+1]-t.O[i+1])-(ll)I.o[x]*(t.P[j+1]-t.P[i+1]);else v.c+=(ll)I.o[x]*(t.P[i]-t.P[j])-(ll)I.p[x]*(t.O[i]-t.O[j]);
   auto add=[&](const vector<int>&E){return i<j?t.ed(E,i-1,i+1)+t.ed(E,j,i)+t.ed(E,i,j+1)-t.ed(E,i-1,i)-t.ed(E,i,i+1)-t.ed(E,j,j+1):
    t.ed(E,j-1,i)+t.ed(E,i,j)+t.ed(E,i-1,i+1)-t.ed(E,j-1,j)-t.ed(E,i-1,i)-t.ed(E,i,i+1);};v.g+=add(I.S);v.r+=add(I.R);return v;
 }
};
static void insert(vector<int>&t,int i,int j){int x=t[i];t.erase(t.begin()+i);t.insert(t.begin()+j,x);}
int cli(int argc,char**argv){ios::sync_with_stdio(false);cin.tie(nullptr);int arm=4,k=8,sweeps=24;bool ranks=false;for(int i=1;i<argc;i++){string a=argv[i];if(a=="--arm")arm=stoi(argv[++i]);else if(a=="--k")k=stoi(argv[++i]);else if(a=="--sweeps")sweeps=stoi(argv[++i]);else if(a=="--ranks")ranks=true;else throw runtime_error("argument");}if(arm<0||arm>4||k<1||k>500||sweeps<0||sweeps>1000)throw runtime_error("settings");Ins I(cin);Dictionary d(I,arm,k);if(ranks){for(auto&row:d.dict){for(int v:row)cout<<v+1<<' ';cout<<'\n';}return 0;}
 vector<int>word;Val score;auto save=[&](vector<int>q){Val v=I.measure(q);if(!I.geom(q))throw runtime_error("seed geometry");if(word.empty()||I.better(v,score)){word=move(q);score=v;}};
 for(auto&pos:d.clocks){vector<int>w(I.n);for(int i=0;i<I.n;i++)w[pos[i]]=i;save(move(w));}for(double beta:{0.55,1.8,6.5,1e6})save(I.seed(beta));
 int rescue=0;for(int r=0;r<12&&score.c>I.B;r++){Root t(I,word);State st(t);int a=-1,b=-1;Val val=score;for(int i=0;i<I.n;i++)for(int j=st.l[i];j<=st.r[i];j++)if(i!=j){auto v=st.step(i,j);if(v.c<val.c){val=v;a=i;b=j;}}if(a<0)break;insert(word,a,b);score=val;rescue++;}
 vector<int>initial=word;Val start=score;long long attempts=0,geom=0,legal=0;int moves=0;signed long long proposedArcWins=0;
 for(int round=0;round<sweeps;round++){Root t(I,word);State st(t);int a=-1,b=-1,U=-1,V=-1;Val best=t.base;
   for(int u=0;u<I.n;u++)for(int v:d.dict[u]){int i=t.pos[u],j=t.pos[v];for(auto [x,y]:{pair<int,int>{j,i+(j>i)},pair<int,int>{i,j-(i<j)}}){attempts++;if(!st.ok(x,y))continue;geom++;auto val=st.step(x,y);if(val.c<=I.B)legal++;if(I.better(val,best)){best=val;a=x;b=y;U=u;V=v;}}}
   if(a>=0){insert(word,a,b);moves++;score=best;auto j=find(word.begin(),word.end(),U);if(j+1==word.end()||*(j+1)!=V)throw runtime_error("arc not built");proposedArcWins++;
    auto verify=I.measure(word);if(!I.geom(word)||verify.c!=best.c||verify.g!=best.g||verify.r!=best.r)throw runtime_error("adopted mismatch");}
 }
 vector<int>pos(I.n);for(int i=0;i<I.n;i++)pos[initial[i]]=i;int novel=0;for(int j=1;j<I.n;j++)novel+=pos[word[j-1]]+1!=pos[word[j]];
 cerr<<setprecision(15)<<"{\"arm\":"<<arm<<",\"dense_paid_all_features\":true,\"k\":"<<k<<",\"sweeps\":"<<sweeps<<",\"budget_repair_rounds\":"<<rescue<<",\"initial\":"<<I.score(start)<<",\"initial_C\":"<<start.c<<",\"final\":"<<I.score(score)<<",\"final_C\":"<<score.c<<",\"proposals\":"<<attempts<<",\"geometry\":"<<geom<<",\"legal\":"<<legal<<",\"adopted_physical_arcs\":"<<proposedArcWins<<",\"final_novel_arcs\":"<<novel<<"}\n";for(int j=0;j<I.n;j++)cout<<word[j]+1<<(j+1==I.n?'\n':' ');return 0;
}
}
int main(int argc,char**argv){try{return cal::cli(argc,argv);}catch(const exception&e){cerr<<"calibrator: "<<e.what()<<"\n";return 2;}}
