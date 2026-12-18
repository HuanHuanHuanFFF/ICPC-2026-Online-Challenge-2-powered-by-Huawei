int graph_cycles,graph_accepted,graph_max;
void graphPorts(Fixture&f,const Plan&a,int cap,double end,int flavor){
 struct Arc{int t;float price;};
 struct Word{int n;int t[10];float price;};
 int O[N]={},P[N]={},win[N]={},diff[N]={};const double G=max(1,a.g),R=G*.000002;
 const double c=G*invB*(flavor?.42:1.07);
 for(int i=1;i<=n;++i){int x=a.a[i];O[i]=O[i-1]+V[x].o;P[i]=P[i-1]+V[x].p;++diff[f.lo[x]];--diff[f.hi[x]+1];}
 for(int i=1,z=0;i<=n;++i)z+=diff[i],win[i]=z;
 vector<pair<float,int>> order;vector<Arc> arrows[N];
 auto choose=[](const Arc&a,const Arc&b){return a.price>b.price;};
 for(int i=1;i<=n;++i){
   if(!(i&7)&&cpu()+.005>=end)break;
   const int x=a.a[i];auto base=E[a.a[i-1]][x]+E[x][a.a[i+1]];
   auto& s=arrows[i];
   for(int j=max(V[x].l,i-148);j<=min(V[x].r,i+148);++j)if(j!=i){
      const int u=a.a[j-1],v=a.a[j+1];
      // Heuristic arc proposal only: the exact DP, not these merit tests, enforces precedence.
      auto now=E[u==x?0:u][x]+E[x][v==x?0:v];auto d=now-base;
      ll LEFT=O[j-1]-(i<j?V[x].o:0),RIGHT=P[n]-P[j]-(i>j?V[x].p:0);
      ll cost=ll(LEFT-O[i-1])*V[x].p+ll(RIGHT-P[n]+P[i])*V[x].o;
      double r=d.g-R*d.e-c*cost+190.*min(19,abs(i-j));
      if(r>-60000.)s.push_back({j,float(r)});
   }
   const int K=12;if(s.size()>K){nth_element(s.begin(),s.begin()+K,s.end(),choose);s.resize(K);}
   if(!s.empty()){sort(s.begin(),s.end(),choose);order.emplace_back(-s[0].price,i);}
 }
 int K=min(34,int(order.size()));if(K<int(order.size()))nth_element(order.begin(),order.begin()+K,order.end());order.resize(K);sort(order.begin(),order.end());
 auto rank=[](const Word&a,const Word&b){return a.price>b.price;};
 vector<Word> result,cur,next;vector<uint64_t> seen;
 for(auto [_,v]:order){
   if(cpu()+.0005>=end)break;
   cur={{1,{v},0.}};
   for(int k=1;k<=8&&!cur.empty();++k){
      next.clear();
      for(const auto& a:cur)for(auto [x,value]:arrows[a.t[k-1]]){
         if(x==v&&k>=3){
            Word w=a;w.price=(w.price+value)/k+520.f*k;
            auto i=min_element(w.t,w.t+k);rotate(w.t,i,w.t+k);
            uint64_t key=0xa740932458ac09bULL;
            for(int j=0;j<k;++j)key=(key^w.t[j])*0x9E3779B185EBCA83ULL;
            if(find(seen.begin(),seen.end(),key)==seen.end())seen.push_back(key),result.push_back(w);
         }else if(k<8&&a.price+value>-100000.&&find(a.t,a.t+k,x)==a.t+k){
            Word w=a;w.t[k]=x;w.n=k+1;w.price+=value;next.push_back(w);
         }
      }
      if(next.size()>10){nth_element(next.begin(),next.begin()+10,next.end(),rank);next.resize(10);}
      cur.swap(next);
   }
 }
 graph_cycles+=result.size();
 const int N0=min(44,int(result.size()));if(N0<int(result.size()))nth_element(result.begin(),result.begin()+N0,result.end(),rank);result.resize(N0);sort(result.begin(),result.end(),rank);
 int employed=0;
 for(const auto&w:result){
    if(employed>=11||cpu()>=end)break;
    int d[N]={},newslots=0;bool merge=true;
    for(int i=0;i<w.n;++i){
       const int x=a.a[w.t[i]],j=w.t[(i+1)%w.n];
       if(find(f.slots[j],f.slots[j]+f.count[j],x)==f.slots[j]+f.count[j]){
          if(f.count[j]>=H){merge=false;break;}++newslots;
       }
       if(j<f.lo[x])++d[j],--d[f.lo[x]];
       if(j>f.hi[x])++d[f.hi[x]+1],--d[j+1];
    }
    if(!merge||!newslots)continue;
    for(int i=1,z=0;i<=n;++i){z+=d[i];if(win[i]+z>cap){merge=false;break;}}
    if(!merge)continue;
    for(int i=1,z=0;i<=n;++i)z+=d[i],win[i]+=z;
    for(int i=0;i<w.n;++i){
       const int x=a.a[w.t[i]],j=w.t[(i+1)%w.n];
       if(find(f.slots[j],f.slots[j]+f.count[j],x)==f.slots[j]+f.count[j])f.slots[j][f.count[j]++]=x,++countExtra;
       f.lo[x]=min(f.lo[x],j);f.hi[x]=max(f.hi[x],j);
    }
    ++employed;++graph_accepted;graph_max=max(graph_max,w.n);
 }
}
