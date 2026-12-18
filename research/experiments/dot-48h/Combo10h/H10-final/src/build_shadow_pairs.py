"""Replace isolated long proposals by pairs accounting all remote fees and seams."""
from pathlib import Path
import re
p=Path('src')
def run(a):
 i=a.index('vector<Proposal> suggest(');j=a.index('bool run(Plan& q,',i)
 a=a[:i]+r'''struct PairGuide{int x=0,y=0,i=0,j=0;ll fee=0;double v=-1e9;};
vector<Proposal> suggest(const Plan&a,const Plan&s,double until,int half){
 int pos[N],spos[N];ll O[N]{},P[N]{};
 for(int t=1;t<=n;++t){
    int x=a.a[t];pos[x]=t;spos[s.a[t]]=t;
    O[t]=O[t-1]+V[x].o;P[t]=P[t-1]+V[x].p;
 }
 const double mass=max(1,a.g);
 vector<PairGuide> pool;
 for(int i=1;i<=n;++i){
   if(!(i&15)&&cpu()>=until)break;
   int x=a.a[i];const Edge former=E[a.a[i-1]][x]+E[x][a.a[i+1]];
   PairGuide first,last;
   for(int j=i+max(8,n/28);j<=n;++j){
      int y=a.a[j];
      if(V[x].l>j||V[x].r<j||V[y].l>i||V[y].r<i||anc[x][y]||desc[x][y])continue;
      Edge g=E[a.a[i-1]][y]+E[y][a.a[i+1]]+E[a.a[j-1]][x]+E[x][a.a[j+1]]
         -former-E[a.a[j-1]][y]-E[y][a.a[j+1]];
      ll fee=ll(V[y].o-V[x].o)*(P[j-1]-P[i])+ll(V[x].p-V[y].p)*(O[j-1]-O[i])
                       +ll(V[y].o)*V[x].p-ll(V[x].o)*V[y].p;
      double sg=.00008*(abs(i-spos[x])+abs(j-spos[y])-abs(j-spos[x])-abs(i-spos[y]));
      double w=(g.g-.000002*mass*g.e)/mass-fee*invB+sg+.003*(j-i)/n;
      if(w>first.v)first={x,y,i,j,fee,w};
      double wf=w-2.*fee*invB;
      if(wf>last.v)last={x,y,i,j,fee,wf};
   }
   if(first.x)pool.push_back(first);
   if(last.x&&first.y!=last.y)pool.push_back(last);
 }
 ranked+=pool.size();
 vector<PairGuide> pick;
 for(int k=0;k<2;++k){
    PairGuide v;double w=-1e90;
    for(auto z:pool){
       bool good=true;double score=z.v;
       for(auto y:pick){
          if((z.x==y.x||z.x==y.y)||(z.y==y.x||z.y==y.y))good=false;
          if((z.i>y.j||z.j<y.i))score+=.0008;
          if((z.fee<0)!=(y.fee<0))score+=.0008;
       }
       if(good&&score>w)w=score,v=z;
    }
    if(v.x)pick.push_back(v);
 }
 vector<Proposal> ans;
 for(auto v:pick){
    ans.push_back({v.x,v.i,v.j,v.v,v.fee});
    ans.push_back({v.y,v.j,v.i,v.v,v.fee});
 }
 return ans;
}
'''+a[j:]
 return a
for kind in ('live','replay'):
 a=run((p/('ShadowFrontier-'+kind+'.cpp')).read_text())
 (p/('ShadowPairs-'+kind+'.cpp')).write_text(a)
 if kind=='live':
    b,c=re.subn(r'^#ifdef TRACE_CWEIR\n.*?^#endif\n','',a,flags=re.M|re.S);assert c==1
    (p/'ShadowPairs-clean.cpp').write_text(b)
