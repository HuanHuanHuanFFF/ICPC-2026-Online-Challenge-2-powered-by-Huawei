namespace FarAntichain {
int pos[N],lo[N],hi[N],slot[N],member[N];
double el[N][N];
struct Jump{int to;double g;};
bool apply(const Plan& root,const int* cycle,int k,Plan& out){
  out=root;
  for(int j=0;j<k;++j){
    int x=member[cycle[j]],t=slot[cycle[(j+1)%k]];
    if(t<lo[x]||t>hi[x])return false;
    out.a[t]=x;
  }
  out.assess();if(out.c>B)return false;
  int ptr[N]={};
  for(int i=1;i<=n;++i){int x=out.a[i];if(!x||ptr[x]||i<V[x].l||i>V[x].r)return false;
    for(int p:V[x].pre)if(!ptr[p])return false;ptr[x]=i;}
  return true;
}
bool search(const Plan& root,Plan& out,double stop,int rep){
  for(int i=1;i<=n;++i)pos[root.a[i]]=i;
  vector<pair<double,int>> support;
  for(int x=1;x<=n;++x){
    lo[x]=V[x].l;hi[x]=V[x].r;
    for(int u:V[x].pre)lo[x]=max(lo[x],pos[u]+1);
    for(int u:V[x].suc)hi[x]=min(hi[x],pos[u]-1);
    if(hi[x]-lo[x]<max(2,n/12))continue;
    double len=hi[x]-lo[x];
    double shape=rep==0? len:rep==1?min(pos[x]-lo[x],hi[x]-pos[x])*2.:max(pos[x]-lo[x],hi[x]-pos[x]);
    support.emplace_back(shape,x);
  }
  sort(support.rbegin(),support.rend());
  bitset<N> ban;
  int k=0;
  for(auto [w,x]:support)if(!ban[x]){
    ban|=anc[x]|desc[x];ban.set(x);
    int t=pos[x];if(t>1)ban.set(root.a[t-1]);if(t<n)ban.set(root.a[t+1]);
    slot[k]=t;member[k++]=x;if(k==72)break;
  }
  if(k<3)return false;
  vector<Jump> jump[72];
  for(int i=0;i<k&&cpu()<stop;++i){
    int x=member[i],from=slot[i];ll fee[N]={};
    ll p=0,o=0;
    for(int t=1;t<=n;++t){
      fee[t]=ll(V[x].o)*p-o*V[x].p;
      int y=root.a[t];p+=V[y].p;o+=V[y].o;
    }
    const double risk=max(1,root.g)*.000002,price=max(1,root.g)*invB;
    for(int j=0;j<k;++j)if(i!=j&&lo[x]<=slot[j]&&slot[j]<=hi[x]){
      int to=slot[j],y=member[j],u=root.a[to-1],v=to==n?0:root.a[to+1];
      auto a=E[u][x]+E[x][v], b=E[u][y]+E[y][v];
      double z=a.g-b.g-risk*(a.e-b.e)+price*(fee[to]-fee[from]);
      el[i][j]=z;jump[i].push_back({j,z});
    }
    sort(jump[i].begin(),jump[i].end(),[](auto a,auto b){return a.g>b.g;});
  }
  double val=root.value();
  struct Beam{int a[9]={},n=0;double v=0;bitset<72> used;};
  vector<Beam> A,Bb;
  for(int z=0;z<k&&cpu()+.001<stop;++z){
    Beam s;s.a[0]=z;s.n=1;s.used[z]=true;
    A.assign(1,s);
    for(int depth=1;depth<=7&&!A.empty()&&cpu()<stop;++depth){
      Bb.clear();
      for(auto st:A){
        int u=st.a[st.n-1],visited=0;
        for(auto [v,g]:jump[u]){
          if(v==z&&st.n>=3){
            Plan cand;
            if(apply(root,st.a,st.n,cand)&&cand.value()>val){
              val=cand.value();out=cand;
#ifdef TRACE_FAR
              fprintf(stderr,"FAR win len %d gain %.9f\n",st.n,val-root.value());
#endif
            }
          }
          if(st.used[v]||visited++>=7)continue;
          auto q=st;q.a[q.n++]=v;q.used[v]=true;q.v+=g;
          Bb.push_back(q);
        }
      }
      if(Bb.size()>12){
        nth_element(Bb.begin(),Bb.begin()+12,Bb.end(),[](auto a,auto b){return a.v>b.v;});
        Bb.resize(12);
      }
      A.swap(Bb);
    }
  }
  return val>root.value()+1e-12;
}
}
