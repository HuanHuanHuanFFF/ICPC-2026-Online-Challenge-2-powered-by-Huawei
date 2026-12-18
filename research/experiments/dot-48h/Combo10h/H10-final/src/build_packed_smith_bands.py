"""Move unavoidable triangle charges before the resource axis, preserving extra betweenness charge."""
from pathlib import Path
import re
p=Path('src');a=(p/'IntegerSmithBands-live.cpp').read_text()
def edit(q,r):
 global a
 assert a.count(q)==1,q
 a=a.replace(q,r)
edit('int tested,blocks,completed,rounds,certs,withStart,withoutStart;','''int tested,blocks,completed,rounds,certs,withStart,withoutStart,charged;
ll packedFees,rawLayers;
struct Triad{int first,last;ll fee;};''')
edit(' ll needs[N][N]={};',' ll needs[N][N]={};vector<Triad> tri[N];')
edit('    if(floor>B)return false;\n    if(!unit)unit=1,H=1;',r'''    if(floor>B)return false;
    if(unit)rawLayers=(B-floor)/unit+1;
    int position[N]={};for(int i=0;i<n;++i)position[law.smith[i]]=i;
    ll paid=0;unit=0;
    for(auto q:groups){
       sort(q.begin(),q.end(),[&](int x,int y){return position[x]<position[y];});
       int k=q.size();
       for(int width=2;width<k;++width)for(int i=0;i+width<k;++i){
          int j=i+width,x=q[i],y=q[j];
          if(!after[y][x]&&law.r[y]>=law.l[x])continue;
          for(int l=i+1;l<j;++l){
             int z=q[l];ll m=min(needs[x][z],needs[z][y]);if(!m)continue;
             needs[x][z]-=m;needs[z][y]-=m;paid+=m;
             tri[z].push_back({y,x,m});unit=gcd(unit,m);++charged;
          }
       }
       if(cpu()>=stop)return false;
       for(int x:q)for(int y:q)unit=gcd(unit,needs[x][y]);
    }
    packedFees=paid;floor+=paid;
    if(floor>B)return false;
    if(!unit)unit=1,H=1;''')
edit('    auto key=[&](int m,int x){return (m*k+x)*H;};','''    int at[N];for(int i=0;i<k;++i)at[A[i]]=i;
    for(int h=0;h<k;++h)for(auto& z:S.tri[A[h]]){
       int first=1<<at[z.first],last=1<<at[z.last],left=(L-1)^(first|last|(1<<h));
       int fee=min(ll(H),z.fee/S.unit);
       for(int t=left;;t=(t-1)&left){
          int i=(t|first)*k+h;add[i]=min(H,int(add[i])+fee);
          if(!t)break;
       }
    }
    auto key=[&](int m,int x){return (m*k+x)*H;};''')
edit('    int k=A.size(),L=(1<<k)-1,last=find(A.begin(),A.end(),chosen)-A.begin();','''    int k=A.size(),L=(1<<k)-1,last=find(A.begin(),A.end(),chosen)-A.begin();
    int at[N];for(int j=0;j<k;++j)at[A[j]]=j;''')
edit('       if(charge>fee)return false;','''       for(auto& z:S.tri[A[last]])if((L>>at[z.first]&1)&&!(L>>at[z.last]&1))charge+=z.fee/S.unit;
       if(charge>fee)return false;''')
# A topological order of only explicit arcs may interleave disjoint window bands.
# Earliest bounds strictly increase on every explicit arc and every nonoverlap edge.
edit('    for(int i=0;i<n;++i){\n       int x=law.Q[i];far[i]=i;', '''    vector<int> order=law.Q;
    stable_sort(order.begin(),order.end(),[&](int x,int y){return law.l[x]<law.l[y];});
    for(int i=0;i<n;++i){
       int x=order[i];far[i]=i;''')
edit('int y=law.Q[j];if(!closure[x][y]', 'int y=order[j];if(!closure[x][y]')
edit('bands.emplace_back(law.Q.begin()+prev,law.Q.begin()+i+1);','bands.emplace_back(order.begin()+prev,order.begin()+i+1);')
new=r'''#ifdef TRACE_CWEIR
fprintf(stderr,"TAX_PACK triads %d fees %lld rawLayers %lld\n",BudgetSmith::charged,BudgetSmith::packedFees,BudgetSmith::rawLayers);'''
edit('#ifdef TRACE_CWEIR',new)
(p/'PackedSmithBands-live.cpp').write_text(a)
b,c=re.subn(r'^#ifdef TRACE_CWEIR\n.*?^#endif\n','',a,flags=re.M|re.S);assert c==1
(p/'PackedSmithBands-clean.cpp').write_text(b)
u=(p/'IntegerSmithBands-replay.cpp').read_text().split('int main(){',1)[1]
u=u.replace(' BudgetSmith::certs,BudgetSmith::fullStates,BudgetSmith::maxUnit,BudgetSmith::maxGapCost,BudgetSmith::upperGap);',r''' BudgetSmith::certs,BudgetSmith::fullStates,BudgetSmith::maxUnit,BudgetSmith::maxGapCost,BudgetSmith::upperGap);
fprintf(stderr,"TAXCASE %d %lld %lld\n",BudgetSmith::charged,BudgetSmith::packedFees,BudgetSmith::rawLayers);''')
(p/'PackedSmithBands-replay.cpp').write_text(a.split('int main(){',1)[0]+'int main(){'+u)
