namespace ForcedProjection {
constexpr int K=AffineLease::WIDE;
int atlases,arcs,reached,allowed,considered,won,over,largest;
double saving,peak;
struct Atlas {
 int k=0,from[K],at[K],next[K][K];
 double cost[K][K],d[K][K];
 bool init(const AffineLease::Problem&p,int mode,double Q,double stop){
    k=p.nK;if(k<=1||cpu()>=stop||!p.linear(from,Q,mode,stop))return false;
    ++atlases;
    constexpr double scales[]={0.,.31,1.,3.1,11.};
    const double wc=mode==0?1.:scales[mode]*Q*invB,wr=Q*.000002;
    for(int i=0;i<k;++i){at[from[i]]=i;for(int v=0;v<k;++v){
       const int j=from[v];
       if(!p.can[i][j]){cost[i][v]=d[i][v]=1.e90;next[i][v]=-1;continue;}
       ll f=p.F[i][j]-p.F[i][from[i]];
       cost[i][v]=mode==0?double(f):-(p.G[i][j]-p.G[i][from[i]])+wr*(p.R[i][j]-p.R[i][from[i]])+wc*f;
       d[i][v]=cost[i][v];next[i][v]=v;
    }}
    for(int b=0;b<k;++b){
       if(!(b&7)&&cpu()>=stop)return false;
       for(int i=0;i<k;++i)if(next[i][b]>=0)for(int j=0;j<k;++j)if(next[b][j]>=0){
          double a=d[i][b]+d[b][j];
          if(a<d[i][j]-1.e-8){d[i][j]=a;next[i][j]=next[i][b];}
       }
    }
    for(int i=0;i<k;++i)if(d[i][i]<-2.e-6)return false;
    return true;
 }
 bool force(int root,int column,int out[],double& regret,int& size)const{
    if(root<0||root>=k||column<0||column>=k)return false;
    copy(from,from+k,out);const int other=at[column];size=0;regret=0.;
    if(root==other)return true;
    if(cost[root][other]>1.e80||next[other][root]<0)return false;
    regret=cost[root][other]+d[other][root];
    if(regret<-2.e-6)return false;
    bitset<K> used;used.set(root);out[root]=column;size=1;int j=other;
    while(j!=root){
       if(j<0||j>=k||used[j])return false;
       used.set(j);++size;int v=next[j][root];
       if(v<0||v>=k||cost[j][v]>1.e80)return false;
       out[j]=from[v];j=v;
    }
    return true;
 }
};
bool run(Plan&out,const Plan&a,const MacroAffine::Lease& slot,double stop,double mark){
 const auto&h=slot.h;Atlas z;
 if(cpu()+.0007>=stop||!z.init(h,2,max(1,a.g),stop))return false;
 struct Unit{double key,loss;int row,column;};
 vector<Unit> entries;ll fc0=a.c;
 for(int i=0;i<h.nK;++i)fc0+=h.F[i][z.from[i]]-h.F[i][i];
 over+=fc0+h.lower>B;
 int to[K];double loss;int sz;
 for(int i=0;i<h.nK&&cpu()<stop;++i)for(int j=0;j<h.nK;++j){
    if(j==z.from[i])continue;
    ++arcs;if(!z.force(i,j,to,loss,sz))continue;
    ++reached;
    ll c=a.c;int g=a.g,r=a.e;
    for(int v=0;v<h.nK;++v){
       c+=h.F[v][to[v]]-h.F[v][v];g+=h.G[v][to[v]]-h.G[v][v];r+=h.R[v][to[v]]-h.R[v][v];
    }
    if(c+h.lower>B)continue;
    ++allowed;
    double ub=(g==0&&n>1?-60.:log(double(max(1,g))))-(c+h.lower)*invB-.000002*r;
    if(ub>mark+1.e-13)entries.push_back({ub,loss,i,j});
 }
 sort(entries.begin(),entries.end(),[](auto&x,auto&y){return x.key==y.key?x.loss<y.loss:x.key>y.key;});
 bool ok=false;Plan q;double best=mark;int work=0;
 for(const auto&e:entries){
    if(e.key<=best+1.e-13||work>=26||cpu()>=stop)break;
    if(!z.force(e.row,e.column,to,loss,sz))continue;
    ++work;++considered;
    if(slot.dispatch(q,a,to)&&q.value()>best+1.e-13){best=q.value();out=q;ok=true;largest=max(largest,sz);}
 }
 if(ok){++won;peak=max(peak,best-mark);}
 return ok;
}
}
