// Add to the authenticated Survey source through bundle_build.py, not standalone.
struct Bundle:Survey{
 using Survey::Survey;
 //KERNEL_INSERT
 struct Miss{int u,v,z;Win win;II rel;BB ports;};
 struct Pair{int a,b;II sum;int cross;};
 struct Choice{int fee=99999;vector<int>release;};
 Choice choose(int u,int v,int x,int y){
  array<int,4>mark={u,v,x,y};for(int i=0;i<4;i++)for(int j=0;j<i;j++)if(pred[mark[j]][mark[i]])return {};BB inside;for(int z:mark)inside.set(z);vector<int> jobs;for(int z:a)if(!inside[z])jobs.push_back(z);
  const int m=jobs.size();struct D{int lost=9999;long long penalty=0;int prev=-1;bool drop=false;};
  vector<array<D,3>> dp(m+1);dp[0][0]={0,0,-1,false};
  auto best=[](D x,D y){return tie(x.lost,x.penalty,x.prev,x.drop)<tie(y.lost,y.penalty,y.prev,y.drop);};
  for(int i=0;i<m;i++){
   int z=jobs[i],l=0,h=2;if(suc[u][z]||suc[v][z])l=1;if(suc[x][z]||suc[y][z])l=2;if(pred[x][z]||pred[y][z])h=1;if(pred[u][z]||pred[v][z])h=0;if(l>h)return {};
   int pos=ix[z];auto quality=[&](int i,int j){return i<0||j>=n?0LL:(long long)(g.G[a[i]*n+a[j]]-X*g.R[a[i]*n+a[j]]/500000);};
   long long penalty=quality(pos-1,pos)+quality(pos,pos+1);
   for(int k=0;k<3;k++){auto b=dp[i][k];if(b.lost>=9999)continue;D d={b.lost+1,b.penalty+penalty,k,true};if(best(d,dp[i+1][k]))dp[i+1][k]=d;
    for(int j=max(k,l);j<=h;j++){D nd={b.lost,b.penalty,k,false};if(best(nd,dp[i+1][j]))dp[i+1][j]=nd;}}
  }
  int k=0;for(int j=1;j<3;j++)if(best(dp[m][j],dp[m][k]))k=j;Choice res;res.fee=dp[m][k].lost;for(int i=m;i>0;i--){auto z=dp[i][k];if(z.drop)res.release.push_back(jobs[i-1]);k=z.prev;}sort(res.release.begin(),res.release.end());return res;
 }
 vector<Miss> misses(){
  vector<vector<Miss>> tails(n),heads(n);
  auto cmp=[](Miss const&a,Miss const&b){return a.rel!=b.rel?a.rel>b.rel:tie(a.u,a.v,a.z)<tie(b.u,b.v,b.z);};
  auto keep=[&](vector<Miss>&pool,Miss m){pool.push_back(m);sort(pool.begin(),pool.end(),cmp);if(pool.size()>2)pool.resize(2);};
  for(int u=0;u<n;u++)for(int v=0;v<n;v++){if(u==v||ix[v]==ix[u]+1||pred[u][v]||(suc[u]&pred[v]).any()||max(g.lo[u],g.lo[v]-1)>min(g.hi[u],g.hi[v]-1))continue;auto gs=smallcovers(u,v);Miss best{u,v,-1,{},LOW,{}};for(int z:gs){auto r=calc(u,v,z,true);if(r.aff.rel<=best.rel)continue;best.rel=r.aff.rel;best.z=z;best.win=r.aff;}
   if(best.rel==LOW)continue;if(tails[u].size()==2&&heads[v].size()==2&&!cmp(best,tails[u].back())&&!cmp(best,heads[v].back()))continue;
   // Reconstruct actual touching identities; sentinel never becomes a contact. No third root.
   auto raw=calc(u,v,best.z,true);auto q=material(raw,best.win,u,v,best.z);int rp[NN];for(int j=0;j<n;j++)rp[q[j]]=j;
   for(int j=0;j<n;j++){int z=a[j],i=rp[z];int ap0=j?a[j-1]:-1,an=j+1<n?a[j+1]:-1,qp=i?q[i-1]:-1,qn=i+1<n?q[i+1]:-1;
    if(ap0!=qp||an!=qn)best.ports.set(z);}
   keep(tails[u],best);keep(heads[v],best);
  }map<pair<int,int>,Miss> uniq;for(auto &p:tails)for(auto &m:p)uniq[{m.u,m.v}]=m;for(auto&p:heads)for(auto&m:p)uniq[{m.u,m.v}]=m;vector<Miss>out;for(auto&[id,m]:uniq)out.push_back(m);return out;
 }
 void joint(string dst){makebits();auto pool=misses();vector<Pair> bin[2];for(int i=0;i<(int)pool.size();i++)for(int j=i+1;j<(int)pool.size();j++){auto &s=pool[i],&t=pool[j];if(s.u==t.u||s.u==t.v||s.v==t.u||s.v==t.v)continue;int k=(s.ports&t.ports).count();bin[k>0].push_back({i,j,s.rel+t.rel,k});}
  auto cmp=[](auto &a,auto &b){return a.sum!=b.sum?a.sum>b.sum:(a.cross!=b.cross?a.cross>b.cross:tie(a.a,a.b)<tie(b.a,b.b));};
  ofstream f(dst+".tsv"),ww(dst+".words");f<<setprecision(18)<<"arm\trank\torder\tu\tv\tx\ty\tshared_ports\tsolo_u_tangent\tsolo_x_tangent\tmin_collateral\tgeom\taff\tjoint_tangent\tstates\troot\tscore\texcused\n";for(int k=0;k<2;k++){
   auto &s=bin[k];if(s.size()>96){nth_element(s.begin(),s.begin()+96,s.end(),cmp);s.resize(96);}sort(s.begin(),s.end(),cmp);
   for(int j=0;j<(int)s.size();j++){auto pair=s[j];for(int rev=0;rev<=1;rev++){auto&A=pool[rev?pair.b:pair.a],&B=pool[rev?pair.a:pair.b];auto c=choose(A.u,A.v,B.u,B.v);Opt z;if(c.fee<=2)z=multi({A.u,A.v},{B.u,B.v},c.release);bool aff=z.geom&&z.z.c<=g.B;long double d=aff?g.score(z.z):-1;
    f<<k<<'\t'<<j<<'\t'<<rev<<'\t'<<A.u+1<<'\t'<<A.v+1<<'\t'<<B.u+1<<'\t'<<B.v+1<<'\t'<<pair.cross<<'\t'<<dec(A.rel)<<'\t'<<dec(B.rel)<<'\t'<<c.fee<<'\t'<<z.geom<<'\t'<<aff<<'\t'<<(z.geom?dec(z.rel):"NA")<<'\t'<<z.visits<<'\t'<<g.score(root)<<'\t'<<d<<'\t';for(int x:c.release)f<<x+1<<',';f<<'\n';
    if(aff&&z.rel>0){ww<<k<<' '<<j<<' '<<rev;for(int v:z.word)ww<<' '<<v+1;ww<<'\n';}
   }}
  }
 }
};
int main(int argc,char**argv){if(argc<4)return 2;ifstream f(argv[1]),p(argv[2]);Bundle b(f,p);string op=argv[3];if(op=="--query"){int u,v,x,y;while(cin>>u>>v>>x>>y){u--;v--;x--;y--;auto c=b.choose(u,v,x,y);cout<<c.fee<<' '<<c.release.size();for(int z:c.release)cout<<' '<<z+1;if(c.fee<=2){auto w=b.multi({u,v},{x,y},c.release);cout<<' '<<(w.geom?dec(w.rel):"NA");}cout<<'\n';}}else b.joint(op);return 0;}
