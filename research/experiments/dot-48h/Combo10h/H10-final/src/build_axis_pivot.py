"""Compile AxisPivot from CollinearSwitch's verified chain DP with exact fixed-pivot fees."""
from pathlib import Path
import re
S=Path('src')
x=(S/'collinear_switch.inc').read_text().replace('CollinearSwitch','AxisPivot')
def rep(a,b):
 global x
 assert x.count(a)==1,a
 x=x.replace(a,b)
rep('long long states;', '''long long states;
int seenMasks,subComplete,closedBanks,maxPivot,farSolved;
pair<ll,ll> ray(ll x,ll y){
 if(!x&&!y)return {0,0};
 ll d=std::gcd(abs(x),abs(y));if(x<0||(!x&&y<0))d=-d;
 return {x/d,y/d};
}
struct Far{int i,j,mask;};''')
rep('ll O[N]{},P[N]{},cost[K]{},carry[K]{},floor;', '''ll O[N]{},P[N]{},cost[K]{},carry[K]{},base[K]{},DX[K]{},DY[K]{},floor;
 vector<Far> far;''')
rep('    ll u=0,v=0;\n','')
rep('       if(u||v){if(u*dy-v*dx)return false;}else{u=dx;v=dy;}','       DX[i]=dx;DY[i]=dy;')
rep('       cost[i]=dx*','       base[i]=dx*')
rep('       carry[i]=min(0LL,cost[i]);floor+=carry[i];\n','')
rep('    if(floor>B)return false;\n','')
rep('''          for(int f=0;f<2;++f)for(int g=0;g<2;++g){
             if((f?other[x]:pos[x])<(g?other[y]:pos[y]))continue;
             if(p)p[swapSide?g+2*f:f+2*g]=1;
             else if((f==1&&unary[i])||(g==1&&unary[j]))continue;
             else {++extraEdges;return false;}
          }''','''          int mask=0;
          for(int f=0;f<2;++f)for(int g=0;g<2;++g){
             if((f?other[x]:pos[x])<(g?other[y]:pos[y]))continue;
             if(p)p[swapSide?g+2*f:f+2*g]=1;
             else mask|=1<<(f+2*g);
          }
          if(mask)far.push_back({i,j,mask});''')
rep(''' bool solve(Plan&out,double stop){
    if(!prepare(stop))return false;''',''' ll product(int i,int j)const{
    if(j<i)swap(i,j);
    return DX[i]*DY[j]-DX[j]*DY[i];
 }
 bool solveModel(Plan&out,double stop,const array<int,K>&allow){
    if(floor>B){++subComplete;return false;}''')
rep('       if(unary[0]&&f)continue;','       if(!(allow[0]&(1<<f)))continue;')
rep('             if(t&&unary[i])continue;','             if(!(allow[i]&(1<<t)))continue;')
rep('    complete+=perfect;', '    subComplete+=perfect;')
rep('''    changed=max(changed,count);closed+=count==b.m;++fired;out=q;return true;
 }
};''','''    changed=max(changed,count);closed+=count==b.m;++fired;out=q;return true;
 }
 bool solve(Plan&out,double stop){
    if(!prepare(stop))return false;
    map<pair<ll,ll>,int> hist;
    int good=0,nonzero=0;
    for(int i=0;i<b.m;++i)if(!unary[i]){
       ++good;auto key=ray(DX[i],DY[i]);if(key.first||key.second)++nonzero,++hist[key];
    }
    pair<ll,ll> axis{};int majority=0;
    for(auto [dir,count]:hist)if(count>majority)axis=dir,majority=count;
    if(good<3||nonzero-majority>4)return false;
    vector<int> special;
    for(int i=0;i<b.m;++i)if(!unary[i]&&(DX[i]||DY[i])&&ray(DX[i],DY[i])!=axis)special.push_back(i);
    maxPivot=max(maxPivot,(int)special.size());
    int before=subComplete;const int cases=1<<special.size();
    bool did=false;double top=a.value();
    for(int z=0;z<cases;++z){
       if(cpu()+.001>stop)break;
       ++seenMasks;
       array<int,K> allow;
       for(int i=0;i<b.m;++i)allow[i]=unary[i]?1:3;
       vector<int> enabled;
       for(int j=0;j<(int)special.size();++j){
          bool on=z>>j&1;allow[special[j]]=1<<on;
          if(on)enabled.push_back(special[j]);
       }
       bool progress=true,valid=true;
       while(progress&&valid){
          if(cpu()+.001>stop){valid=false;break;}
          progress=false;
          for(auto [i,j,mask]:far){
             int a=0,b=0;
             for(int f=0;f<2;++f)for(int g=0;g<2;++g)
                if((allow[i]&(1<<f))&&(allow[j]&(1<<g))&&!(mask&(1<<(f+2*g))))a|=1<<f,b|=1<<g;
             if(!a||!b){valid=false;++subComplete;break;}
             if(a!=allow[i]||b!=allow[j])++farSolved,progress=true;
             allow[i]=a;allow[j]=b;
          }
       }
       if(!valid)continue;
       bool bounded=true;
       for(auto[i,j,mask]:far)for(int f=0;f<2;++f)for(int g=0;g<2;++g)
          if((allow[i]&(1<<f))&&(allow[j]&(1<<g))&&(mask&(1<<(f+2*g))))bounded=false;
       if(!bounded){++extraEdges;continue;}
       floor=a.c;
       for(int j=0;j<(int)enabled.size();++j){
          floor+=base[enabled[j]];
          for(int i=0;i<j;++i)floor+=product(enabled[i],enabled[j]);
       }
       for(int i=0;i<b.m;++i){
          bool pivot=find(special.begin(),special.end(),i)!=special.end();
          cost[i]=pivot||!(allow[i]&2)?0:base[i];
          if(!pivot&&(allow[i]&2))for(int j:enabled)cost[i]+=product(i,j);
          carry[i]=(allow[i]&1)?min(0LL,cost[i]):cost[i];floor+=carry[i];
       }
       Plan q;
       if(solveModel(q,stop,allow)&&q.value()>top+1.e-13){
          out=q;top=q.value();did=true;
       }
    }
    bool all=subComplete-before==cases;complete+=all;
    if(all&&!special.empty())++closedBanks;
    return did;
 }
};''')
i=x.index('          ll u=0,v=0;bool ok=true;');j=x.index('          if(z>best.key)',i)
x=x[:i]+'''          int good=0,nonzero=0,most=0;
          map<pair<ll,ll>,int> hist;
          for(int i=0;i<m;++i){bool legal=true;
             for(int j=0;j<k;++j){
                int x=l+i*k+j,y=r+i*k+j,u=a.a[x],v=a.a[y];
                legal&=y>=V[u].l&&y<=V[u].r&&x>=V[v].l&&x<=V[v].r;
             }
             if(!legal)continue;
             ++good;
             int x=l+i*k,y=r+i*k;
             ll dx=O[y+k-1]-O[y-1]-O[x+k-1]+O[x-1],dy=P[y+k-1]-P[y-1]-P[x+k-1]+P[x-1];
             if(dx||dy)most=max(most,++hist[ray(dx,dy)]),++nonzero;
             if(nonzero-most>4)break;
          }
          if(good<9||nonzero-most>4)continue;
          double z=good*1.4+(r-l)*.005+.016*(nonzero-most);
'''+x[j:]
x=x.replace('cpu()+.033','cpu()+.041')
(S/'axis_pivot.inc').write_text(x)
a='#include <map>\n'+(S/'CycleWeirFlex-live.cpp').read_text()
i=a.index('void chained(double end)');a=a[:i]+x+'\n'+a[i:]
q=' Flux::capture(progress);if(Flux::rounds&&progress>=Flux::late){'
assert a.count(q)==1
a=a.replace(q,r''' static bool axisOnce=false;
 if(!axisOnce&&progress>.55&&n>=50&&end-now>.31){
    axisOnce=true;Plan q;bool got=AxisPivot::run(q,best,min(end-.20,now+.121));
#ifndef AXIS_KEEP
    if(got&&q.value()>bestVal+1.e-13){
       cur=q;retain();++AxisPivot::visited;reset();
       for(int j=0;j<=n;++j)oldW[cur.a[j]]=W[cur.a[j]][cur.a[j+1]];
    }
#endif
    now=cpu();if(now>=end)return;progress=(now-start)/(end-start);
 }
'''+q)
a=a.replace('#ifdef TRACE_CWEIR',r'''#ifdef TRACE_CWEIR
fprintf(stderr,"AXISPIVOT offered %d complete %d flips %d direct %d adopted %d pivot %d masks %d complete_nonparallel %d exact_masks %d states %lld rejected_far %d propagated_far %d gain %.9f cpu %.8f\n",
 AxisPivot::offered,AxisPivot::complete,AxisPivot::changed,AxisPivot::fired,AxisPivot::visited,AxisPivot::maxPivot,
 AxisPivot::seenMasks,AxisPivot::closedBanks,AxisPivot::subComplete,AxisPivot::states,AxisPivot::extraEdges,AxisPivot::farSolved,
 AxisPivot::gain,AxisPivot::paid);''')
(S/'AxisPivot-live.cpp').write_text(a)
s,c=re.subn(r'^#ifdef TRACE_CWEIR\n.*?^#endif\n','',a,flags=re.M|re.S);assert c==1
(S/'AxisPivot-clean.cpp').write_text(s)
r=a.split('int main(){',1)[0]+r'''
int main(){read();Plan a,q;
 for(int i=1;i<=n;++i){int x=Input::read();a.a[i]=x?x:i;}
 a.assess();
 int l=Input::read(),r=Input::read(),k=Input::read(),m=Input::read();
 bool ok;
 if(l){if(k<1||m<1||m>250||r<l+k*m||r+k*m-1>n)return 2;
    AxisPivot::Game t(a,{l,r,k,m,0.});ok=t.solve(q,cpu()+.54);
 }else ok=AxisPivot::run(q,a,cpu()+.3);
 if(!ok)q=a;
 for(int j=1;j<=n;++j)printf("%d%c",q.a[j]," \n"[j==n]);
 fprintf(stderr,"AXISCASE %d %d %d %d %d %d %d %d %d %lld %d %d %.9f %.8f\n",ok,AxisPivot::offered,
 AxisPivot::complete,AxisPivot::changed,AxisPivot::closed,AxisPivot::maxPivot,AxisPivot::seenMasks,AxisPivot::subComplete,
 AxisPivot::closedBanks,AxisPivot::states,AxisPivot::extraEdges,AxisPivot::farSolved,q.value()-a.value(),AxisPivot::paid);
}
'''
(S/'AxisPivot-replay.cpp').write_text(r)
