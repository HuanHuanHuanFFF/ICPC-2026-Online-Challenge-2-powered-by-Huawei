namespace Breakwater {
using F=Matchbook::Rates;
using Assignment=vector<int>;
struct Piece{vector<pair<int,int>> ban,keep;Assignment p;ll bound;};
struct Earlier{bool operator()(const Piece&a,const Piece&b)const{return a.bound!=b.bound?a.bound>b.bound:a.ban.size()>b.ban.size();}};
int auctions,cycles,hall,uncertain,cutsS,solved,good,layers;double paid,peak;
Assignment cycle(const F& f,const Assignment&p){
 const int m=f.m;int owner[N]={},parent[N]={};array<bitset<N>,N> out;for(int i=1;i<=m;++i)owner[f.L[i]]=owner[f.R[p[i]]]=i;
 for(int i=1;i<=n;++i)if(owner[i]){
   int u=owner[i];for(int z:V[i].suc){int v=owner[z];if(v&&u!=v)out[u].set(v);}
 }
 Assignment fail;
 int color[N]={};
 auto dfs=[&](auto&& self,int x)->bool{
   color[x]=1;
   for(size_t j=out[x]._Find_first();j<=size_t(m);j=out[x]._Find_next(j)){
     if(!color[j]){parent[j]=x;if(self(self,int(j)))return true;}
     else if(color[j]==1){
        for(int v=x;;v=parent[v]){fail.push_back(v);if(v==int(j))break;}
        return true;
     }
   }
   color[x]=2;return false;
 };
 for(int i=1;i<=m;++i)if(!color[i]&&dfs(dfs,i))break;
 return fail;
}
Assignment window(const F& f,const Assignment&p,double end){
 const int m=f.m;int L[N]={},R[N]={};
 for(int x=1;x<=m;++x)if(!Matchbook::endpoints(f.L[x],f.R[p[x]],L[x],R[x])||!Matchbook::slots(L[x],R[x],m,f.off))return {x};
 for(int l=1;l<=m;++l){
   if(!(l&7)&&cpu()>=end)break;
   int rcount[N]={};for(int x=1;x<=m;++x)if(L[x]>=l)++rcount[R[x]];
   for(int r=l,z=0;r<=m;++r)if((z+=rcount[r])>r-l+1){
      Assignment wit;for(int x=1;x<=m;++x)if(L[x]>=l&&R[x]<=r)wit.push_back(x);return wit;
   }
 }
 return {};
}
bool auction(F& f,Piece&p,double end){
 vector<ll> tmp;tmp.reserve(p.ban.size());
 for(auto [x,y]:p.ban){tmp.push_back(f.w[x][y]);f.w[x][y]=Matchbook::FAR;}
 
 int row[N]={},col[N]={};
 for(auto [x,y]:p.keep)row[x]=y,col[y]=x;
 p.p.resize(f.m+1);bool ok=Matchbook::hungarian(f,p.p.data(),end,row,col);p.bound=0;
 for(int i=1;ok&&i<=f.m;++i)p.bound+=f.w[i][p.p[i]];
 for(size_t i=0;i<p.ban.size();++i){auto [x,y]=p.ban[i];f.w[x][y]=tmp[i];}
 ++auctions;return ok;
}
bool explore(Plan& out,const Plan&a,F&f,int cap,int arity,double end,Assignment*opt=nullptr,ll* weight=nullptr){
 std::priority_queue<Piece,vector<Piece>,Earlier> q;
 Piece base{};if(!auction(f,base,min(end,cpu()+.047)))return false;
 q.push(move(base));int children=0;
 Plan best=a;bool took=false;int visited=0;
 while(!q.empty()&&visited<cap&&cpu()+.001<end){
   Piece here=q.top();q.pop();++visited;layers=max(layers,int(here.ban.size()));const auto&v=here.p;
   Assignment w=cycle(f,v);bool safe=true;
   if(!w.empty()){++cycles;safe=false;}
   else {
      Matchbook::Field z{};
      Plan test;
      if(!Matchbook::setup(z,f,a,v.data(),end)||!Matchbook::schedule(test,z,f,a,0,end)){
         w=window(f,v,end);safe=false;if(!w.empty())++hall;
      }
   }
   if(safe){
      ++solved;
      if(opt){*opt=v;if(weight)*weight=here.bound;return true;}
      took|=Matchbook::evaluate(best,f,a,v.data(),3,min(end,cpu()+.013));++good;
      // Structurally valid, but not necessarily the best nonlinear score. Sample its nearest distinct assignments.
   }
   auto regret=[&](int x){
      ll next=Matchbook::FAR;for(int y=1;y<=f.m;++y)if(y!=v[x])next=min(next,f.w[x][y]);
      return min(2000000LL,next-f.w[x][v[x]])+(v[x]==x?50000:0);
   };
   if(w.empty()){
      ++uncertain;for(int i=1;i<=f.m;++i)if(opt||v[i]!=i)w.push_back(i);
   }
   if(w.empty())continue;
   sort(w.begin(),w.end(),[&](int x,int y){return regret(x)<regret(y);});
   if(arity>0&&int(w.size())>arity)w.resize(arity);
   auto prefix=here.keep;bitset<N> fixed;for(auto [i,j]:prefix)fixed.set(i);
   for(int x:w){
      if(cpu()+.003>=end||children>cap*max(2,arity+1)+3)break;
      if(fixed[x])continue;
      Piece z;z.ban=here.ban;z.keep=prefix;pair<int,int> b{x,v[x]};
      z.ban.push_back(b);prefix.push_back(b);++children;++cutsS;
      if(auction(f,z,min(end,cpu()+.021)))q.push(move(z));
   }
 }
 if(took){peak=max(peak,best.value()-a.value());out=best;}
 return took;
}
bool run(Plan&out,const Plan&a,int off,int style,double end){
 const double start=cpu();if(n<30||end-start<.029)return false;
 F f;if(!Matchbook::matrix(f,a,off,style,min(end-.010,start+.024)))return false;
 const bool ok=explore(out,a,f,9,3,end);paid+=cpu()-start;return ok;
}
}
