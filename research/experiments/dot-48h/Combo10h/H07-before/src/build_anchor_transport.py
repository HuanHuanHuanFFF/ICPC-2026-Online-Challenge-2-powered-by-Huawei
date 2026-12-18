from pathlib import Path
import sys

p=Path('src');core=p.joinpath('anchor_transport.inc').read_text()
s=p.joinpath('Causeway-live.cpp').read_text().replace('#include <tuple>','#include <tuple>\n#include <queue>')
i=s.index('bool run(Plan&out,const Plan& base,int starts,int support,int strength,double end){')
s=s[:i]+'}\n'+core+'\nnamespace Causeway {\n'+s[i:]
a='''       branchDiversity=max(branchDiversity,int((original^left).count()/2));
       for(int i=0;i<4&&cpu()<end;++i){'''
assert s.count(a)==1
s=s.replace(a,r'''       branchDiversity=max(branchDiversity,int((original^left).count()/2));
       bool got=false;
       if(cpu()+.004<end){
          for(int j=0;j<2&&cpu()+.003<end;++j){
             Plan u;
#ifdef SQUARE_TRANSPORT
             auto z=j==0?AnchorTransport::square(u,base,s,left,min(end-.002,cpu()+.016)):
                          AnchorTransport::run(u,base,s,left,j,min(end-.002,cpu()+.008));
#else
             auto z=AnchorTransport::run(u,base,s,left,j,min(end-.002,cpu()+.011));
#endif
             if(z!=AnchorTransport::Status::legal)continue;
             got=true;
             if(u.value()>best){best=u.value();out=u;++adopted;}
             if(double((original^left).count())>3&&u.value()>topMoved)topMoved=u.value(),bridge=u;
          }
       }
       for(int i=0;i<4&&cpu()<end;++i){
          if(got&&(i==0||i==3))continue;
''')
s=s.replace('Causeway::topMoved,Causeway::paid);','Causeway::topMoved,Causeway::paid);\nfprintf(stderr,"TRANSPORT calls %d windows %d paths %d repairs %d kept %d feeMiss %d valid %d move %d square %d fit %d time %.7f\\n",AnchorTransport::calls,AnchorTransport::ranges,AnchorTransport::walks,AnchorTransport::repairs,AnchorTransport::preserved,AnchorTransport::budgetMiss,AnchorTransport::accept,AnchorTransport::peakDiff,AnchorTransport::squareCalls,AnchorTransport::squareFits,AnchorTransport::paid);')
p.joinpath('CausewaySquare-live.cpp'if '--square' in sys.argv else'CausewayTransport-live.cpp').write_text(s)
a=p.joinpath('Causeway-scope.cpp').read_text().split('int main(){',1)[0].replace('#include <tuple>','#include <tuple>\n#include <queue>')+core
p.joinpath('CausewayTransport-scope.cpp').write_text(a+r'''
int main(){read();Plan root;for(int i=1;i<=n;++i)root.a[i]=Input::read();root.assess();
 int t=Input::read(),x=Input::read(),y=Input::read(),k=Input::read(),mode=Input::read();Causeway::Shape a;a.x=x;a.y=y;a.left=t;
 for(int i=0;i<k;++i){Causeway::Set b;for(int j=0;j<t;++j)b.set(Input::read());Plan v;
   auto z=mode?AnchorTransport::square(v,root,a,b,cpu()+.22):AnchorTransport::run(v,root,a,b,0,cpu()+.13);printf("%d ",int(z));if(z!=AnchorTransport::Status::no)for(int h=1;h<=n;++h)printf("%d ",v.a[h]);puts("");}
}
''')
