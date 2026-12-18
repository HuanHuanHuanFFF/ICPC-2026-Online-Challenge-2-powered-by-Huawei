namespace BudgetSmith {
using Bits=bitset<N>;
long long fullStates,transition,maxUnit,maxGapCost;
int tested,blocks,completed,rounds,certs,withStart,withoutStart;
double gain,upperGap;
struct Scope{
 vector<vector<int>> groups;
 ll floor=0,unit=0;
 int H=0;
 ll needs[N][N]={};
 bool make(const SmithFence::Law& law,double stop){
    if(!law.may||law.same||cpu()+.002>=stop)return false;
    ExactSmithBands::Geometry G;if(!G.make(law,stop))return false;
    groups=move(G.bands);blocks=groups.size();
    Bits after[N];int block[N];
    for(size_t i=0;i<groups.size();++i)for(int x:groups[i])block[x]=i;
    for(int i=n-1;i>=0;--i){
       int x=law.Q[i];after[x]=law.next[x];
       for(size_t y=law.next[x]._Find_first();y<=size_t(n);y=law.next[x]._Find_next(y))after[x]|=after[y];
    }
    floor=law.minFee;
    for(int i=0;i<n;++i){
       if(!(i&15)&&cpu()>=stop)return false;
       int x=law.smith[i];
       for(int j=i+1;j<n;++j){
          int y=law.smith[j];ll d=ll(V[y].o)*V[x].p-ll(V[x].o)*V[y].p;
          if(!d)continue;
          if(block[x]>block[y]||(block[x]==block[y]&&(after[y][x]||law.r[y]<law.l[x])))floor+=d;
          else if(block[x]==block[y]&&!after[x][y]&&law.r[x]>=law.l[y])needs[x][y]=d,unit=gcd(unit,d);
       }
    }
    if(floor>B)return false;
    if(!unit)unit=1,H=1;
    else{
       ll budget=(B-floor)/unit;
       if(budget>52)return false;
       H=int(budget)+1;
    }
    long long cells=0;
    for(auto&g:groups)cells+=ll(g.size())*(1u<<g.size())*H;
    if(cells>3500000LL)return false;
    fullStates=max(fullStates,cells);maxUnit=max(maxUnit,unit);maxGapCost=max(maxGapCost,B-floor);
    return true;
 }
};
struct History{vector<unsigned char> parent;vector<unsigned short> seed;};
bool affine(Plan&out,const Scope&S,const SmithFence::Law& law,double w,double until,double& bound){
 const int H=S.H;const double risk=.000002*w;
 vector<double> old(N*H,-1e90),next(N*H,-1e90);old[0]=0.;
 vector<int> prior{0};
 vector<History> trace;
 int t=0;
 for(auto&A:S.groups){
    if(cpu()+.0009>=until)return false;
    const int k=A.size(),L=1<<k;
    vector<double> value(ll(L)*k*H,-1e90);
    History mem;mem.parent.assign(ll(L)*k*H,255);mem.seed.resize(k*H,0);
    int needed[14]={},room[14]={};unsigned char addBy[14][14];
    vector<unsigned char> add(ll(L)*k,0);
    for(int i=0;i<k;++i){
       int x=A[i];
       for(int j=0;j<k;++j){
          if(law.pre0[x][A[j]])needed[i]|=1<<j;
          addBy[i][j]=min(ll(H),S.needs[x][A[j]]/S.unit);
       }
       for(int j=0;j<k;++j)if(law.l[x]<=t+j+1&&law.r[x]>=t+j+1)room[j]|=1<<i;
    }
    for(int m=1;m<L;++m){
       int j=__builtin_ctz(unsigned(m)),last=m^(1<<j);
       for(int i=0;i<k;++i)add[m*k+i]=min(H,int(add[last*k+i])+int(addBy[i][j]));
    }
    auto key=[&](int m,int x){return (m*k+x)*H;};
    for(int i=0;i<k;++i)if((room[0]>>i&1)&&!needed[i]){
       const int dest=key(1<<i,i),x=A[i];
       for(int p:prior){
          Edge a=E[p][x];const double d=a.g-risk*a.e;
          for(int r=0;r<H;++r){
             double z=old[p*H+r]+d;if(z>value[dest+r]+1.e-9){
                value[dest+r]=z;mem.seed[i*H+r]=p;
             }
          }
       }
    }
    for(int m=1;m<L;++m){
       if(!(m&127)&&cpu()>=until)return false;
       const int at=__builtin_popcount(unsigned(m));if(at==k)continue;
       const int dest=room[at]&~m;
       for(int q=m;q;q&=q-1){
          int last=__builtin_ctz(unsigned(q)),z0=key(m,last),x=A[last];
          for(int y=dest;y;y&=y-1){
             int head=__builtin_ctz(unsigned(y));if(needed[head]&~m)continue;
             int d=add[m*k+head];if(d>=H)continue;
             int z=key(m|1<<head,head);auto a=E[x][A[head]];
             double shift=a.g-risk*a.e;
             for(int r=0;r+d<H;++r)if(value[z0+r]>-1.e80){
                double b=value[z0+r]+shift;++transition;
                if(b>value[z+r+d]+1.e-9){value[z+r+d]=b;mem.parent[z+r+d]=last;}
             }
          }
       }
    }
    prior.clear();fill(next.begin(),next.end(),-1e90);
    for(int x=0;x<k;++x){
       bool active=false;
       for(int q=0;q<H;++q){
          double v=value[key(L-1,x)+q];next[A[x]*H+q]=v;active|=v>-1.e80;
       }
       if(active)prior.push_back(A[x]);
    }
    if(prior.empty())return false;
    old.swap(next);trace.push_back(move(mem));t+=k;
 }
 int chosen=0,fee=0;bound=-1e90;
 for(int x:prior)for(int r=0;r<H;++r){
    double z=old[x*H+r]-w*invB*(S.floor+S.unit*r);
    if(z>bound+1.e-9){bound=z;chosen=x;fee=r;}
 }
 if(!chosen)return false;
 const ll real=S.floor+S.unit*fee;
 Plan q;int t0=n;
 for(int i=int(S.groups.size())-1;i>=0;--i){
    const auto&A=S.groups[i];const auto&mem=trace[i];
    int k=A.size(),L=(1<<k)-1,last=find(A.begin(),A.end(),chosen)-A.begin();
    while(L){
       if(last<0||last>=k||!(L>>last&1)||fee<0||fee>=H)return false;
       q.a[t0--]=A[last];
       const int key=(L*k+last)*H+fee;
       L^=1<<last;
       if(!L){chosen=mem.seed[last*H+fee];break;}
       const int prev=mem.parent[key];ll charge=0;
       for(int p=0;p<k;++p)if(L>>p&1)charge+=S.needs[A[last]][A[p]]/S.unit;
       if(charge>fee)return false;
       fee-=int(charge);last=prev;
    }
 }
 if(t0!=0||fee!=0||chosen!=0)return false;
 q.assess();
 if(q.c!=real||q.c>B)return false;
 Bits seen;
 for(int i=1;i<=n;++i){
    int x=q.a[i];if(x<1||x>n||seen[x]||i<law.l[x]||i>law.r[x]||(law.pre0[x]&~seen).any())return false;
    seen.set(x);
 }
 out=q;return true;
}
bool run(Plan&out,const SmithFence::Law&law,const Plan*seed,double stop){
 if(!law.may||law.same||cpu()+.0018>=stop)return false;
 ++tested;auto S=make_unique<Scope>();
 if(!S->make(law,stop))return false;
 bool result=false;Plan top;if(seed)top=*seed;
 for(double f:{1.,.89,1.11,1.}){
    if(cpu()+.0016>=stop)break;
    double w=max(1.,f*(seed||result?top.g:Q+n*85000));double bound;Plan q;
    if(!affine(q,*S,law,w,stop,bound))break;
    ++rounds;
    if((!result&&!seed)||q.value()>top.value()+1.e-13)top=q;
    result=true;
    if(top.g>0){
       const double error=log(w)+(Q+bound-w)/w-top.value();
       if(error>=-1.e-9&&error<=2.e-9){++certs;break;}
       if(error>=0.)upperGap=max(upperGap,error);
    }
 }
 if(!result)return false;
 ++completed;withStart+=seed!=nullptr;withoutStart+=seed==nullptr;
 if(seed)gain=max(gain,top.value()-seed->value());out=top;return true;
}
}
