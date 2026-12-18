namespace SlidingFees {
constexpr int K=13;
int tried,solved,width,anchored,passed,states,bandsMade,loose;
long long baseCharge,budgetUnits,lattice,edges;
double duration,lift;
struct Frame{
 int number=0,active[N]{},drop[N]{},slot[N]{};
 int ids[N][K]{};
 ll fee[N][N]{},gone[N][N]{};
 ll floor=0,unit=0,h=0;
 bool easy=false;
 bool prepare(double until){
   int d[N]{},first[N]{},next[N]{};
   for(int x=1;x<=n;++x){
      if(V[x].l>=1&&V[x].r<=n&&V[x].l<=V[x].r){
         int t=V[x].l;next[x]=first[t];first[t]=x;
         ++d[t];--d[V[x].r+1];
      }else return false;
   }
   for(int i=1,u=0;i<=n;++i){u+=d[i];number=max(number,u);}
   width=max(width,number);if(number>K||number<2)return false;
   int in=0,current[K]{};
   for(int t=1;t<=n;++t){
      for(int x=first[t];x;x=next[x]){
         int p=__builtin_ctz(~unsigned(in));slot[x]=p;current[p]=x;in|=1<<p;
      }
      active[t]=in;
      for(int a=in;a;a&=a-1){
         int k=__builtin_ctz(unsigned(a)),x=current[k];ids[t][k]=x;
         if(V[x].r==t)drop[t]|=1<<k;
      }
      in&=~drop[t];
   }
   int rank[N];iota(rank,rank+n,1);
   sort(rank,rank+n,[&](int x,int y){
      ll a=ll(V[x].o)*V[y].p,b=ll(V[y].o)*V[x].p;return a==b?x<y:a<b;});
   Plan a;for(int i=1;i<=n;++i)a.a[i]=rank[i-1];a.assess();floor=a.c;
   ll rest=0;
   for(int i=0;i<n;++i){
      if(!(i&15)&&cpu()>=until)return false;
      const int x=rank[i];
      for(int j=i+1;j<n;++j){
         int y=rank[j];ll q=ll(V[y].o)*V[x].p-ll(V[x].o)*V[y].p;
         if(anc[x][y]||V[y].r<V[x].l)floor+=q;
         else if(!desc[x][y]&&V[x].r>=V[y].l){
            fee[x][y]=q;unit=gcd(unit,q);gone[x][V[y].r+1]+=q;rest+=q;
         }
      }
      for(int t=1;t<=n;++t)gone[x][t]+=gone[x][t-1];
   }
   if(floor>B)return false;
   baseCharge=floor;if(!unit)unit=1;lattice=unit;
   easy=rest<=B-floor;loose+=easy;h=easy?0:(B-floor)/unit;budgetUnits=h;
   if(h>52)return false;
   ++bandsMade;return true;
 }
};
struct Node {ll value,paid;uint32_t key,prev;};
__int128 priced(const Node& x,int w){return __int128(B)*x.value-__int128(500000LL)*w*x.paid;}
bool step(Plan&out,const Frame&A,int w,double until,__int128&bound){
 vector<vector<Node>> table(n+1);table[0].push_back({});
 vector<int> bank(1<<17);
 const unsigned rowMask=bank.size()-1;
 int visits=0,count=1;
 for(int t=1;t<=n;++t){
    if(cpu()+.00065>=until)return false;
    fill(bank.begin(),bank.end(),0);
    auto& last=table[t-1];auto& next=table[t];
    next.reserve(min(size_t(57000),last.size()*2+16));
    const int in=A.active[t],out=A.drop[t];
    int pre[K]={};ll locals[K][K];
    for(int a=in;a;a&=a-1){
       int p=__builtin_ctz(unsigned(a)),x=A.ids[t][p];
       for(int y:V[x].pre)if(V[y].r>=t)pre[p]|=1<<(V[y].l<=t?A.slot[y]:K);
       for(int b=in;b;b&=b-1){
          int q=__builtin_ctz(unsigned(b));locals[p][q]=A.fee[x][A.ids[t][q]];
       }
    }
    vector<ll> cost(size_t(A.number)*(1<<A.number),-1);
    for(int h=0;h<int(last.size());++h){
       const Node P=last[h];const int s=int(P.key>>15),previous=(P.key>>6)&511;
       int u=in&~s,must=u&out;if(must& (must-1))continue;
       if(must)u=must;
       for(int b=u;b;b&=b-1){
          if(!(++visits&8191)&&cpu()+.0005>=until)return false;
          int p=__builtin_ctz(unsigned(b));if(pre[p]&~s)continue;
          int x=A.ids[t][p],remain=(s|1<<p)&~out;
          ll& extra=cost[s*A.number+p];
          if(extra<0){
              extra=A.gone[x][t];
              for(int a=s;a;a&=a-1)extra+=locals[p][__builtin_ctz(unsigned(a))];
          }
          const ll real=P.paid+extra;
          if(real>B-A.floor)continue;
          ++edges;
          unsigned k=(unsigned(remain)<<15)|(unsigned(x)<<6)|(A.easy?0:unsigned(real/A.unit));
          unsigned b0=(k*2654435761u)>>15;
          while(bank[b0]&&next[bank[b0]-1].key!=k)b0=(b0+1)&rowMask;
          const Edge e=E[previous][x];
          Node q{P.value+500000LL*e.g-ll(w)*e.e,real,k,unsigned(h)};
          if(!bank[b0]){
             if(next.size()>=57000||++count>1450000)return false;
             next.push_back(q);bank[b0]=next.size();
          }else{
             auto& o=next[bank[b0]-1];
             if(A.easy?priced(q,w)>priced(o,w):q.value>o.value)o=q;
          }
       }
    }
    if(next.empty())return false;
 }
 int k=-1;bound=0;
 for(int i=0;i<int(table[n].size());++i){
    const Node&v=table[n][i];
    const __int128 p=priced(v,w)-__int128(500000LL)*w*A.floor;
    if(k<0||p>bound)bound=p,k=i;
 }
 if(k<0)return false;
 const ll cost=A.floor+table[n][k].paid;
 Plan v;
 for(int t=n;t>0;--t){v.a[t]=(table[t][k].key>>6)&511;k=table[t][k].prev;}
 v.assess();
 if(v.c!=cost||v.c>B)return false;
 bitset<N> seen;
 for(int i=1;i<=n;++i){
    int x=v.a[i];if(x<1||x>n||seen[x]||V[x].l>i||V[x].r<i||(anc[x]&~seen).any())return false;
    seen.set(x);
 }
 states=max(states,count);++passed;out=v;return true;
}
bool compute(Plan&out,const Plan*seed,double stop){
 if(n<2||cpu()+.0015>=stop)return false;
 int d[N]{};for(int x=1;x<=n;++x)++d[V[x].l],--d[V[x].r+1];
 for(int t=1,s=0;t<=n;++t)if((s+=d[t])>K)return false;
 const double now=cpu();
 ++tried;auto F=make_unique<Frame>();
 if(!F->prepare(min(stop,now+.065)))return false;
 Plan top;if(seed)top=*seed;
 int slopes[5]{},cnt=0;bool got=false;
 for(int r=0;r<4&&cpu()+.0017<stop;++r){
    int w=max(1,(seed||got)?top.g:Q+n*85000);
    if(find(slopes,slopes+cnt,w)!=slopes+cnt){
       w=max(1,int(ll(w)*(r%2?100-8*r:100+8*r)/100));
       if(find(slopes,slopes+cnt,w)!=slopes+cnt)continue;
    }
    slopes[cnt++]=w;Plan q;__int128 bound;
    if(!step(q,*F,w,stop,bound))break;
    if((!seed&&!got)||q.value()>top.value())top=q;
    got=true;
    if(q.g==w){top=q;++anchored;break;}
    if(top.g==w&&__int128(B)*(500000LL*(top.g-Q)-ll(w)*top.e)-__int128(500000LL)*w*top.c==bound){
       ++anchored;break;
    }
 }
 duration+=cpu()-now;
 if(!got)return false;
 if(seed)lift=max(lift,top.value()-seed->value());
 ++solved;out=top;return true;
}
}
