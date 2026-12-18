from pathlib import Path

p=Path('src');core=Path('paired_cuts/mincutface104.inc').read_text()+p.joinpath('cutface_axis.inc').read_text()
s=p.joinpath('Causeway-live.cpp').read_text()
i=s.index('bool run(Plan&out,const Plan& base,int starts,int support,int strength,double end){')
s=s[:i]+'}\n'+core+'\nnamespace Causeway {\n'+s[i:]
a='for(const auto& left:shortlist(s,7,clock))';assert s.count(a)==1
s=s.replace(a,'for(const auto& left:CutFaceAxis::shortlist(s,7,clock))')
s=s.replace('Causeway::topMoved,Causeway::paid);','Causeway::topMoved,Causeway::paid);\nfprintf(stderr,"FACE flows %d exact %d gaps %d limited %d noExact %d pivots %d cpu %.7f\\n", CutFaceAxis::flowCount,CutFaceAxis::exactCount,CutFaceAxis::falseGap,CutFaceAxis::limited,CutFaceAxis::missing,CutFaceAxis::changed,CutFaceAxis::paid);')
p.joinpath('CutFace-live.cpp').write_text(s)
a=p.joinpath('Causeway-scope.cpp').read_text().split('int main(){',1)[0]+core
p.joinpath('CutFace-scope.cpp').write_text(a+r'''
int main(){
 read();Plan a;for(int i=1;i<=n;++i)a.a[i]=Input::read();a.assess();int k=Input::read(),x=Input::read(),y=Input::read(),mode=Input::read();
 Causeway::Shape s;const double e=cpu()+.32;
 if(!Causeway::classify(s,a,k,x,y,n,e)||!Causeway::price(s,a,mode,e)){puts("NO");return 0;}
 for(int i=1;i<=n;++i)printf("%d %d %d %d ",V[i].l,V[i].r,int(s.req[i]),int(s.forbid[i]));puts("");
 auto z=CutFaceAxis::shortlist(s,16,e);
 printf("%d %d %d\n",int(z.size()),CutFaceAxis::exactCount,CutFaceAxis::falseGap);
 for(const auto& q:z){printf("%lld ",Causeway::value(s,q,false));for(int i=1;i<=n;++i)printf("%d",int(q[i]));puts("");}
}
''')
