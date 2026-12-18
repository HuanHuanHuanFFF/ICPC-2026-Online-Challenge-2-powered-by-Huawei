namespace IdealInterleave {
using Bit=bitset<N>;
struct Unit{ll fee=1LL<<61;int g=0,r=0,back=-1;};
struct Order{vector<int> line;ll fee;int g,r;};
int attempts,decoded,charges,states,geometric,shards,minFeasible,timeCut,disc;
double elapsed;
struct Layer{
 vector<int> tasks[2];int pre[2][N]={},output[2][N]={};int m0,m1,basePos,aO;
 bool make(const vector<int>& a,const vector<int>& b,int pos,int O){
    tasks[0]=a;tasks[1]=b;basePos=pos;aO=O;m0=a.size();m1=b.size();
    if(m0+m1==0)return false;
    int id[N]={},track[N]={};
    for(int s=0;s<2;++s)for(int i=0;i<int(tasks[s].size());++i){int x=tasks[s][i];id[x]=i+1;track[x]=s;output[s][i+1]=output[s][i]+V[x].o;}
    for(int s=0;s<2;++s)for(int i=0;i<int(tasks[s].size());++i){
       int x=tasks[s][i];
       for(int y:V[x].pre)if(id[y]){
          if(track[y]==s&&id[y]>i)return false;
          if(track[y]!=s)pre[s][i+1]=max(pre[s][i+1],id[y]);
       }
    }
    return true;
 }
 bool decode(vector<Order>&out,int first,double q,int kind,double end)const{
    if(cpu()>=end)return false;
    vector<array<Unit,2>> node((m0+1)*(m1+1));
    auto bin=[&](int i,int j)->array<Unit,2>&{return node[i*(m1+1)+j];};
    bin(0,0)[0].fee=0;
    const double fee=q*invB*(kind==1?.30:kind==2?1.0:3.7),rr=q*.000002;
    auto value=[&](Unit h){return h.g-rr*h.r-fee*h.fee;};
    for(int i=0;i<=m0;++i){
       if(!(i&7)&&cpu()>=end){++timeCut;return false;}
       for(int j=0;j<=m1;++j)for(int side=0;side<2;++side){
          const Unit h=bin(i,j)[side];if(h.fee>=(1LL<<61))continue;
          ++states;
          const int src=i+j?tasks[side][(side?j:i)-1]:0;
          for(int dest=0;dest<2;++dest){
             const int pos=dest?j:i;
             if(pos==int(tasks[dest].size())||pre[dest][pos+1]>(dest?i:j)||(!(i+j)&&first>=0&&first!=dest))continue;
             int x=tasks[dest][pos],at=basePos+i+j+1;
             if(V[x].l>at||V[x].r<at)continue;
             const auto w=E[src][x];const ll cost=ll(aO+output[0][i]+output[1][j])*V[x].p;
             const Unit z{h.fee+cost,h.g+w.g,h.r+w.e,side};
             auto& old=bin(i+(dest==0),j+(dest==1))[dest];
             if(old.fee>=(1LL<<61)||(kind==0?(z.fee<old.fee||(z.fee==old.fee&&z.g-rr*z.r>old.g-rr*old.r)):value(z)>value(old)+1.e-9))old=z;
          }
       }
    }
    bool done=false;
    for(int s=0;s<2;++s){
       auto z=bin(m0,m1)[s];if(z.fee>=(1LL<<61))continue;
       Order q{{},z.fee,z.g,z.r};
       int i=m0,j=m1,side=s;
       while(i+j){
          if((side?j:i)<=0)return false;
          int back=bin(i,j)[side].back;
          q.line.push_back(side?tasks[1][--j]:tasks[0][--i]);side=back;
       }
       reverse(q.line.begin(),q.line.end());out.push_back(move(q));done=true;
    }
    return done;
 }
};
bool run(Plan&out,const Plan&a,const Bit& A,int split,double end){
 const double start=cpu();
 if(start+.003>=end||split<=0||split>=n)return false;
 ++attempts;vector<int> a0,a1,b0,b1;int prefixO=0;
 for(int i=1;i<=n;++i){
    int x=a.a[i];
    if(A[x]){
       (i<=split?a0:a1).push_back(x);prefixO+=V[x].o;
    }else (i<=split?b1:b0).push_back(x);
 }
 Layer left,right;
 if(!left.make(a0,a1,0,0)||!right.make(b0,b1,split,prefixO))return false;
 vector<Order> u,v;
 const double G=max(1,a.g);
 for(int j=0;j<4&&cpu()+.00045<end;++j){
    if(j&&u.empty())break;
    left.decode(u,-1,G,j,end);
    if(j&&v.empty())break;
    right.decode(v,0,G,j,end);right.decode(v,1,G,j,end);
 }
 if(u.empty()||v.empty())return false;++geometric;
 ll lower=1LL<<61;
 for(const auto& x:u)for(const auto& y:v)lower=min(lower,Cbase+x.fee+y.fee);
 if(lower<=B)++minFeasible;else return false;
 double best=-1e90;Plan q;
 for(const auto& x:u)for(const auto& y:v){
    ++shards;const ll c=Cbase+x.fee+y.fee;if(c>B)continue;
    const auto edge=E[x.line.back()][y.line.front()];
    const int g=Q+x.g+y.g+edge.g,r=x.r+y.r+edge.e;
    const double z=CycleQuotient::measure({c,g,r});if(z<=best+1.e-13)continue;
    int at=0;for(int i:x.line)q.a[++at]=i;for(int i:y.line)q.a[++at]=i;
    q.assess();if(q.c!=c||q.g!=g||q.e!=r){++disc;continue;}
    best=z;out=q;
 }
 if(best<-1e80)return false;
 Bit seen;
 for(int i=1;i<=n;++i){int x=out.a[i];if(x<1||x>n||seen[x]||V[x].l>i||V[x].r<i||(anc[x]&~seen).any())return false;seen.set(x);}
 ++decoded;elapsed+=cpu()-start;return true;
}
}
