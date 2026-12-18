from pathlib import Path
p=Path('src')
base=p.joinpath('CycleWeirFlex-live.cpp').read_text()
util=base[base.index('namespace DimerEngine {'):base.index('namespace PairIsland {')]
c=p.joinpath('cycle_weir_flex.inc').read_text().split('bool run(Plan&out',1)[0]+'}\n'
c=c.replace('namespace CycleWeir {','namespace SpanWeir {')
c=c.replace('struct SetMark{vector<int> at;double merit;};','struct SetMark{vector<int> at;double merit;vector<pair<int,int>> wants;};')
a='''    for(auto&u:old)if(u.at==at){u.merit=max(u.merit,score);return;}
    old.push_back({move(at),score});'''
b='''    vector<pair<int,int>> ports;for(int i=0;i<b.n;++i)ports.emplace_back(b.a[(i+1)%b.n],b.a[i]);
    for(auto&u:old)if(u.at==at){if(score>u.merit)u.merit=score,u.wants=ports;return;}
    old.push_back({move(at),score,move(ports)});'''
assert c.count(a)==1;c=c.replace(a,b)
c=c.replace("PairIsland::M","SparseIsland::K")
a='''       if(!dup)out.push_back({move(v),.56*(old[i].merit+old[j].merit)+2500.});''';assert c.count(a)==1
c=c.replace(a,'''       if(!dup){auto both=old[i].wants;both.insert(both.end(),old[j].wants.begin(),old[j].wants.end());
          out.push_back({move(v),.56*(old[i].merit+old[j].merit)+2500.,move(both)});
       }''')
code=p.joinpath('sparse_island.inc').read_text()+c
trace=r'''fprintf(stderr,"WEIRSPAN attempts %d full %d states %d flow %d paths %d caps %d peak %d in %d wins %d gain %.8f cpu %.8f\n",
 SparseIsland::runs,SparseIsland::complete,SparseIsland::visited,SparseIsland::flow,SparseIsland::added,SparseIsland::drop,
 SparseIsland::top,SparseIsland::opened,SparseIsland::wins,SparseIsland::largest,SparseIsland::paid);'''
s='#include <unordered_map>\n'+p.joinpath('AL262-Quay.reference.cpp').read_text().split('int main(){',1)[0]+util+code
p.joinpath('WeirSpan-replay.cpp').write_text(s+r'''
int main(){read();Plan a,b;for(int i=1;i<=n;++i)a.a[i]=Input::read();a.assess();
 int scope=Input::read(),density=Input::read(),cap=Input::read(),ms=Input::read(),kind=Input::read();vector<int> at;
 for(int i=0;i<scope;++i)at.push_back(Input::read());const double end=cpu()+.001*ms;
 bool yes=false;
 if(scope)yes=SparseIsland::run(b,a,at,{},density,cap,end);
 else{
   auto states=SpanWeir::choose(a,kind,min(end-.006,cpu()+.055));Plan best=a;
   for(auto&z:states)if(z.at.size()>=6&&cpu()+.004<end){
     Plan c;if(SparseIsland::run(c,a,z.at,z.wants,density,cap,min(end,cpu()+.043))&&c.value()>best.value()+1.e-13){best=c;yes=true;}
   }
   b=best;
 }
 if(!yes)b=a;'''+trace+r'''
 for(int i=1;i<=n;++i)printf("%d%c",b.a[i]," \n"[i==n]);}
''')
s='#include <unordered_map>\n'+base;i=s.index('void chained(double end){');s=s[:i]+code+s[i:]
a=' Flux::capture(progress);if(Flux::rounds&&progress>=Flux::late){';assert s.count(a)==1
s=s.replace(a,r''' static bool extraSpan=false;
 if(!extraSpan&&progress>.625&&end-now>.41&&n>=39){
    extraSpan=true;Plan p,stay=best;const double stop=min(end-.110,now+.163);
    auto tasks=SpanWeir::choose(stay,1,min(stop-.015,now+.044));
    SparseIsland::opened+=tasks.size();int k=0;
    for(const auto& [at,_,hint]:tasks){
       if(cpu()+.004>=stop||k>=7)break;if(at.size()<8)continue;++k;
       if(SparseIsland::run(p,stay,at,hint,5,17,min(stop,cpu()+.033))&&p.value()>bestVal+1.e-13){
#ifndef WEIRSPAN_CONTROL
          cur=p;retain();reset();for(int j=0;j<=n;++j)oldW[cur.a[j]]=W[cur.a[j]][cur.a[j+1]];
#endif
       }
    }
    now=cpu();if(now>=end)return;progress=(now-start)/(end-start);
 }
 Flux::capture(progress);if(Flux::rounds&&progress>=Flux::late){''')
a='#ifdef TRACE_CWEIR';s=s.replace(a,a+'\n'+trace+'\n')
p.joinpath('WeirSpan-live.cpp').write_text(s)
