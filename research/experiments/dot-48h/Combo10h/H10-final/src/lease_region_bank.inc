namespace LeaseBank {
constexpr int GMAX=6;
struct Mode{ll fee=0;int qual=0,risk=0;vector<pair<int,int>> edit;};
int groups,options,setsChecked,nodes,pruned,feasibleEnd,combined,overNeeded,cheapUsed,usedModes,maxChanged;
double gain,paid;
bool dominated(const Mode&a,const Mode&b){return a.fee<=b.fee&&a.qual>=b.qual&&a.risk<=b.risk;}
void keep(vector<Mode>&s,Mode m){
 for(auto&v:s)if(dominated(v,m))return;
 s.erase(remove_if(s.begin(),s.end(),[&](const Mode&v){return dominated(m,v);}),s.end());
 s.push_back(move(m));
}
vector<int> select(const Plan&a,const AffineLease::Cursor&C,int l,int r,int flavor){
 vector<pair<double,int>> pick;
 bitset<N> cover;
 if(l>=r)return {};
 int x0=a.a[l],x1=a.a[r];double fo=(V[x1].o-V[x0].o)*2.e-5,fp=(V[x1].p-V[x0].p)*1.e-4,norm=max(.02,hypot(fo,fp));
 for(int k=l;k<=r;++k){
    int x=a.a[k],sl=max(l,C.lo[x]),sr=min(r,C.hi[x]);if(sl>=sr)continue;
    double u=(V[x].o-V[x0].o)*2.e-5,v=(V[x].p-V[x0].p)*1.e-4;
    double line=abs(fo*v-fp*u)/norm;
    double q=log1p(sr-sl)+.24*log1p(min(k-sl,sr-k))-(flavor?2.7*log1p(6*line):0.);
    if(flavor==2)q+=.012*abs(k-(l+r)/2);
    pick.push_back({q,k});
 }
 sort(pick.rbegin(),pick.rend());
 vector<int> out;bitset<N> blocked;
 const size_t cap=flavor==2?15:22;
 for(auto [q,s]:pick){
    int x=a.a[s];
    if(blocked[s]||((anc[x]|desc[x])&cover).any())continue;
    cover.set(x);blocked.set(s);if(s>1)blocked.set(s-1);if(s<n)blocked.set(s+1);
    out.push_back(s);if(out.size()>=cap)break;
 }
 return out;
}
vector<Mode> alternatives(const Plan&a,const AffineLease::Cursor&C,int l,int r,double until){
 vector<Mode> res(1);
 for(int m=0;m<3&&cpu()+.0008<until;++m){
    auto slots=select(a,C,l,r,m);AffineLease::Problem p;
    if(!p.make(a,C,move(slots)))continue;
    int to[AffineLease::WIDE];int count=0;
    for(int f:{0,1,2,4})if(cpu()+.00038<until&&p.linear(to,max(1,a.g),f,until)){
       Plan q;if(!p.candidate(q,a,to,false))continue;
       Mode v;v.fee=q.c-a.c;v.qual=q.g-a.g;v.risk=q.e-a.e;
       for(int j=0;j<p.nK;++j)if(to[j]!=j)v.edit.emplace_back(p.pos[to[j]],p.job[j]);
       if(v.edit.empty())continue;
       maxChanged=max(maxChanged,int(v.edit.size()));++count;keep(res,move(v));
    }
    groups+=count>0;
 }
 for(auto&v:res)options+=!v.edit.empty();
 return res;
}
struct Pick{
 const Plan& a;const vector<vector<Mode>>& menu;double stop;
 ll low[GMAX+1]={};int topQ[GMAX+1]={},lowR[GMAX+1]={};
 int path[GMAX]={},bestPath[GMAX]={},visits=0;
 ll bestC;int bestG,bestR;
 double v;bool any=false;
 Pick(const Plan&q,const vector<vector<Mode>>&m,double end,double mark):a(q),menu(m),stop(end),bestC(0),bestG(0),bestR(0),v(mark){
   for(int i=int(menu.size())-1;i>=0;--i){
      ll c=1LL<<60;int g=-1000000000,r=1000000000;
      for(auto&x:menu[i])c=min(c,x.fee),g=max(g,x.qual),r=min(r,x.risk);
      low[i]=low[i+1]+c;topQ[i]=topQ[i+1]+g;lowR[i]=lowR[i+1]+r;
   }
 }
 static double value(ll c,int g,int r){return (g==0&&n>1?-60.:log(double(max(1,g))))-c*invB-.000002*r;}
 void visit(int i,ll c,int g,int r){
    ++nodes;
    if((++visits&31)==0&&cpu()>=stop)return;
    if(c+low[i]>B||value(c+low[i],g+topQ[i],r+lowR[i])<=v+1.e-13){++pruned;return;}
    if(i==int(menu.size())){
       ++feasibleEnd;
       auto s=value(c,g,r);if(s>v+1.e-13){
          v=s;copy(path,path+i,bestPath);bestC=c;bestG=g;bestR=r;any=true;
       }
    }else{
       int k=0;
       for(auto&w:menu[i]){path[i]=k++;visit(i+1,c+w.fee,g+w.qual,r+w.risk);if(!(visits&31)&&cpu()>=stop)return;}
    }
 }
 bool run(Plan&out){
    visit(0,a.c,a.g,a.e);if(!any)return false;
    out=a;bool over=false,cheap=false;int cnt=0;
    for(size_t i=0;i<menu.size();++i){
       const auto&x=menu[i][bestPath[i]];if(x.edit.empty())continue;
       ++cnt;over|=a.c+x.fee>B;cheap|=x.fee<0;
       for(auto [s,j]:x.edit)out.a[s]=j;
    }
    out.assess();
    if(out.c!=bestC||out.g!=bestG||out.e!=bestR||!AffineLease::validate(out))return false;
    usedModes=max(usedModes,cnt);combined+=cnt>1;overNeeded+=over;cheapUsed+=cheap;
    return true;
 }
};
bool run(Plan&out,const Plan&a,double stop){
 if(n<16||cpu()+.002>=stop)return false;
 const double start=cpu();AffineLease::Cursor P(a);Plan top=a;
 for(int total:{2,3,4,5})for(int skew:{0,1}){
    if(cpu()+.0022>=stop)break;
    vector<vector<Mode>> menu;
    int low=1;++setsChecked;
    for(int k=1;k<=total;++k){
       if(cpu()+.0011>=stop)break;
       int cut=k==total?n:max(low,min(n,k*n/total+(skew?(k%2?1:-1)*n/(total*7):0)))-1;
       if(cut<low)continue;
       auto g=alternatives(a,P,low,cut,min(stop-.0007,cpu()+.0049));
       if(g.size()>1)menu.push_back(move(g));
       low=cut+2;
    }
    if(menu.empty())continue;
    if(cpu()+.00022>=stop)break;
    Pick solve(a,menu,min(stop,cpu()+.0055),top.value());
    Plan q;if(solve.run(q)&&q.value()>top.value()+1.e-13)top=q;
 }
 paid+=cpu()-start;
 if(top.value()<=a.value()+1.e-13)return false;
 gain=max(gain,top.value()-a.value());out=top;return true;
}
}
