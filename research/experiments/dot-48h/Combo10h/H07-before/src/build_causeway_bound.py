from pathlib import Path

p=Path('src')
core=p.joinpath('causeway_bound.inc').read_text()
s=p.joinpath('Causeway-live.cpp').read_text()
i=s.index('bool run(Plan&out,const Plan& base,int starts,int support,int strength,double end){')
s=s[:i]+'}\n'+core+'\nnamespace Causeway {\n'+s[i:]
a='''    ++prepared;
    for(const auto& left:shortlist(s,7,clock)){'''
assert s.count(a)==1
s=s.replace(a,r'''    ++prepared;
    CutTangency::Abacus eval;bool bounded=false;
    if(attempted<=4&&cpu()+.012<end){
      double aim=min(end-.008,cpu()+.012);
      bounded=CutTangency::prepare(eval,s,base,aim);
      if(bounded){auto [ok,upper]=CutTangency::upper(eval,6,aim);
        if(ok && upper<=base.value())++CutTangency::strict;
      }
    }
    for(const auto& left:shortlist(s,7,min(end-.004,max(clock,cpu()+.006)))){''')
a='''       for(int i=0;i<4&&cpu()<end;++i){
          Plan v;'''
assert s.count(a)==1
s=s.replace(a,r'''       const bool skip=bounded&&CutTangency::fixed(eval,left)<=base.value();
       for(int i=0;i<4&&cpu()<end;++i){
          if(skip&&(i==0||i==3)){++CutTangency::approx;continue;}
          Plan v;''')
s=s.replace('Causeway::topMoved,Causeway::paid);','Causeway::topMoved,Causeway::paid);\nfprintf(stderr,"CUT CERT tested %d finite %d strict %d skip %d cpu %.7f\\n", CutTangency::examined,CutTangency::finite,CutTangency::strict,CutTangency::approx,CutTangency::spent);')
p.joinpath('CausewayBound-live.cpp').write_text(s)
a=p.joinpath('Causeway-scope.cpp').read_text().split('int main(){',1)[0]+core
p.joinpath('CausewayBound-scope.cpp').write_text(a+r'''
int main(){
 read();Plan root;for(int i=1;i<=n;++i)root.a[i]=Input::read();root.assess();
 int k=Input::read(),x=Input::read(),y=Input::read();
 double stop=cpu()+2.;Causeway::Shape S;CutTangency::Abacus q;
 if(!Causeway::classify(S,root,k,x,y,n,stop)||!Causeway::price(S,root,0,stop)||!CutTangency::prepare(q,S,root,stop)){puts("NO");return 0;}
 auto [ok,upper]=CutTangency::upper(q,17,stop);if(!ok){puts("NO");return 0;}printf("%.18Lf\n",upper);
 int m=Input::read();for(int i=0;i<m;++i){Causeway::Set z;for(int j=0;j<k;++j)z.set(Input::read());printf("%.18Lf\n",CutTangency::fixed(q,z));}
}
''')
