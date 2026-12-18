from pathlib import Path
p=Path('src');base=p.joinpath('Breakwater-live.cpp').read_text();fee=p.joinpath('book_currency.inc').read_text()
a='namespace Breakwater {'
i=base.index(a);base=base[:i]+fee+base[i:]
a='''took|=Matchbook::evaluate(best,f,a,v.data(),3,min(end,cpu()+.013));++good;'''
b=r'''const int count=Matchbook::paidValid;
      took|=Matchbook::evaluate(best,f,a,v.data(),3,min(end,cpu()+.013));++good;
      if((Matchbook::paidValid==count||solved==1)&&cpu()+.003<end){
         Matchbook::Field h{};const double deadline=min(end,cpu()+.016);
         if(Matchbook::setup(h,f,a,v.data(),deadline))for(int k=0;k<2&&cpu()+.0025<deadline;++k){
            Plan q;if(!BookCurrency::build(q,h,f,a,k,deadline))continue;
            if(Matchbook::paidValid==count)++BookCurrency::covered;
            if(q.value()>Matchbook::higher)Matchbook::higher=q.value(),Matchbook::alternate=q;
            if(q.value()>best.value()+1.e-13)best=q,took=true,++BookCurrency::productive;
         }
      }'''
assert base.count(a)==1;base=base.replace(a,b)
a='#ifdef TRACE_BOOK';base=base.replace(a,a+r'''
fprintf(stderr,"CURRENCY calls %d envelope %d rejected %d exact %d newGeom %d wins %d paid %.8f\n",BookCurrency::calls,BookCurrency::viable,BookCurrency::early,BookCurrency::outputs,BookCurrency::covered,BookCurrency::productive,BookCurrency::time);
''')
p.joinpath('FeeBook-live.cpp').write_text(base)
s=p.joinpath('AL262-Quay.reference.cpp').read_text().split('int main(){',1)[0]+p.joinpath('matchbook.inc').read_text()+fee
p.joinpath('FeeBook-replay.cpp').write_text(s+r'''
int main(){read();Plan root;for(int i=1;i<=n;++i)root.a[i]=Input::read();root.assess();int off=Input::read(),style=Input::read();
 Matchbook::Rates f;if(!Matchbook::matrix(f,root,off,style,cpu()+.28))return 2;
 int a[N]={};if(!Matchbook::hungarian(f,a,cpu()+.30))return 3;
 Matchbook::Field d{};Plan q;bool geometry=Matchbook::setup(d,f,root,a,cpu()+.23);
 printf("%d\n",geometry);if(!geometry)return 0;
 for(int i=0;i<6;++i){
    const double end=cpu()+.11;
    bool ok=i<3?Matchbook::schedule(q,d,f,root,i,end):BookCurrency::build(q,d,f,root,i-3,end);
    ok=ok&&Matchbook::verify(q);
    if(ok)for(int j=1;j<=n;++j)printf("%d%c",q.a[j]," \n"[j==n]);else puts("0");
 }
 for(int i=1;i<=f.m;++i)printf("%d%c",a[i]," \n"[i==f.m]);
}''')
