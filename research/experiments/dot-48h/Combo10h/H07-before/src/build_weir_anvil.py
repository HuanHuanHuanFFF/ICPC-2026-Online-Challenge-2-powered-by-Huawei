from pathlib import Path
p=Path('src')
raw=p.joinpath('WeirSpan-live.cpp').read_text()
i=raw.index('namespace SparseIsland {');j=raw.index('void chained(double end){',i)
s=raw[:i]+raw[j:]
chooser=raw[raw.index('namespace SpanWeir {'):j]
d=p.joinpath('sparse_island.inc').read_text().replace('namespace SparseIsland {','namespace NovelIsland {')
d=d.replace('int density,int cap,double end){','int density,int cap,double end,int minimum=0){')
d=d.replace('const U used=k>>5;const int from=k&31;', 'const U used=k>>8;const int from=k&31,oldCount=(k>>5)&7;')
d=d.replace('double best=a.value();Value ans{};', 'double best=minimum?-1.e90:a.value();Value ans{};')
d=d.replace('const U newMask=used|(U(1)<<i),left=all^newMask;', 'const U newMask=used|(U(1)<<i),left=all^newMask;const int changed=min(minimum,oldCount+(i!=j));')
d=d.replace('if(!left){\n                  const double v=', 'if(!left){\n                  if(changed<minimum)continue;\n                  const double v=')
d=d.replace('next[(newMask<<5)|U(i)]','next[(newMask<<8)|(U(changed)<<5)|U(i)]')
d=d.replace('if(end-start<.0043)return false;Scope d{};','if(end-start<.0043||minimum<0||minimum>7)return false;Scope d{};')
assert 'changed<minimum' in d and 'k>>8' in d and 'oldCount' in d
chooser=chooser.replace('SparseIsland::K','NovelIsland::K')
batch=p.joinpath('cycle_quotient.inc').read_text()+d+chooser+p.joinpath('weir_anvil.inc').read_text()
a=s.index('void chained(double end){');s=s[:a]+batch+s[a:]
a=s.index(' static bool extraSpan=false;');b=s.index(' Flux::capture(progress);',a);
s=s[:a]+r''' static bool anvil=false;
 if(!anvil&&progress>.596&&end-now>.44){
    anvil=true;Plan q;const double stop=min(end-.111,now+.186);
    if(WeirAnvil::run(q,best,0,stop)&&q.value()>bestVal+1.e-13){
#ifndef WEIR_ANVIL_CONTROL
      cur=q;retain();reset();for(int j=0;j<=n;++j)oldW[cur.a[j]]=W[cur.a[j]][cur.a[j+1]];
#endif
    }
    now=cpu();if(now>=end)return;progress=(now-start)/(end-start);
 }
'''+s[b:]
status=r'''fprintf(stderr,"ANVIL waves %d offers %d new %d low %d failed %d pair %d wins %d same %d maxLoss %.8f gain %.8f paid %.8f\n",
WeirAnvil::wakes,WeirAnvil::prepared,WeirAnvil::seeds,WeirAnvil::lower,WeirAnvil::failed,WeirAnvil::queried,WeirAnvil::found,
WeirAnvil::same,WeirAnvil::loss,WeirAnvil::improved,WeirAnvil::spent);'''
a=s.index('fprintf(stderr,"WEIRSPAN');b=s.index('#endif',a)
s=s[:a]+status+"\n"+s[b:]
p.joinpath('WeirAnvil-live.cpp').write_text(s)
prefix=p.joinpath('AL262-Quay.reference.cpp').read_text().split('int main(){',1)[0]
util=raw[raw.index('namespace DimerEngine {'):raw.index('namespace PairIsland {')]
r='#include <unordered_map>\n'+prefix+util+batch
p.joinpath('WeirAnvil-replay.cpp').write_text(r+r'''
int main(){read();Plan a,x,y,z;for(int i=1;i<=n;++i)a.a[i]=Input::read();a.assess();
 int mode=Input::read();if(!mode){
    if(!WeirAnvil::run(z,a,0,cpu()+.350))z=a;
 }else{
    int s=Input::read(),t=Input::read();vector<int> p,q;
    for(int i=0;i<s;++i)p.push_back(Input::read());
    for(int i=0;i<t;++i)q.push_back(Input::read());
    if(!NovelIsland::run(x,a,p,{},0,0,cpu()+.190,3)||!NovelIsland::run(y,a,q,{},0,0,cpu()+.190,3))return 2;
    printf("%lld %d %d %lld %d %d\n",x.c,x.g,x.e,y.c,y.g,y.e);
    for(int k=1;k<=n;++k)printf("%d%c",x.a[k]," \n"[k==n]);
    for(int k=1;k<=n;++k)printf("%d%c",y.a[k]," \n"[k==n]);
    if(!CycleQuotient::run(z,x,y,cpu()+.170))z=a;
 }
 '''+status+r'''
 for(int k=1;k<=n;++k)printf("%d%c",z.a[k]," \n"[k==n]);}
''')
