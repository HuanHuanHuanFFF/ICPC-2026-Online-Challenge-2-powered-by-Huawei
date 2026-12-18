"""Offline scope-vs-selector control over all cuts of fixed existing strong parent pairs."""
from pathlib import Path
p=Path('src');a=(p/'CompanionIdeals-replay.cpp').read_text().split('int main(){',1)[0]
a+=r'''
int main(){
 read();Plan a,b;
 for(int i=1;i<=n;++i)a.a[i]=Input::read();
 for(int i=1;i<=n;++i)b.a[i]=Input::read();
 a.assess();b.assess();if(b.value()>a.value())swap(a,b);
 using namespace CompanionIdeals;
 Bits have;int A[N],D[N];for(int t=1;t<=n;++t)A[a.a[t]]=t,D[b.a[t]]=t;
 const double stop=cpu()+67.;
 Plan final=a;int foundCut=0,foundOrder=0,attempts=0,phys=0,higher=0,worse=0,closed=0,empty=0,kinds[5]={};
 for(int t=1;t<n&&cpu()<stop;++t){
    have.set(a.a[t]);if(t<9||t>n-9)continue;
    int p[4],q[4],pa=0,qa=0;
    for(int i=1;i<=t&&pa<4;++i)if(A[b.a[i]]>t)p[pa++]=b.a[i];
    for(int i=t;i&&qa<4;--i)if(D[a.a[i]]>t)q[qa++]=a.a[i];
    Deal s;s.S=have;s.cut=t;
    for(int k=0;k<min(pa,qa)&&cpu()<stop;++k){
       int x=p[k],y=q[k];s.S.set(x);s.S.reset(y);s.k=k+1;++attempts;++kinds[k+1];
       bool ok=true;for(int v=1;v<=n;++v)if(s.S[v]&&(anc[v]&~s.S).any()){ok=false;break;}
       if(!ok){++empty;continue;}
       Plan z;bool made;
       const auto was=SlidingFees::anchored+SlidingFees::duals;
       {
          Lease L(a,b,s);
          made=SlidingFees::compute(z,nullptr,min(stop,cpu()+.039));
       }
       if(!made||!actual(z,s)||z.c>B)continue;
       ++phys;closed+=was<SlidingFees::anchored+SlidingFees::duals;
       if(z.value()>a.value()+1e-13)++higher;
       if(z.value()<a.value()-1e-13)++worse;
       if(z.value()>final.value()+1e-13){final=z;foundCut=t;foundOrder=k+1;}
    }
 }
 for(int i=1;i<=n;++i)printf("%d%c",final.a[i]," \n"[i==n]);
 fprintf(stderr,"SCOPE %d %d %d %d %d %d %d %.10f %d %d %d %d %.6f\n",attempts,phys,closed,higher,worse,foundCut,foundOrder,
    final.value()-a.value(),kinds[1],kinds[2],kinds[3],kinds[4],cpu());
}
'''
(p/'CompanionScopeAudit.cpp').write_text(a)
