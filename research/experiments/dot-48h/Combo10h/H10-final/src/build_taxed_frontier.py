"""Combine paid Smith triangles with a sliding absolute-window frontier, with no fixed block split."""
from pathlib import Path
import re
p=Path('src')
def change(a):
 def ed(q,r):
    nonlocal a
    assert a.count(q)==1,q
    a=a.replace(q,r)
 ed('long long baseCharge,budgetUnits,lattice,edges;', '''long long baseCharge,budgetUnits,lattice,edges,rawLayers,paid;
int packed;
struct Triad{int first,last;ll fee;};''')
 ed(' ll fee[N][N]{},gone[N][N]{};', ' ll fee[N][N]{},gone[N][N]{};vector<Triad> tri[N];')
 ed('   ll rest=0;','   vector<int> former[N],after[N];')
 ed('            fee[x][y]=q;unit=gcd(unit,q);gone[x][V[y].r+1]+=q;rest+=q;',
    '            if(q>0){fee[x][y]=q;unit=gcd(unit,q);former[y].push_back(x);after[x].push_back(y);}')
 ed('''      for(int t=1;t<=n;++t)gone[x][t]+=gone[x][t-1];
   }
   if(floor>B)return false;''',r'''   }
   if(floor>B)return false;
   rawLayers=unit?(B-floor)/unit+1:1;
   ll paidTotal=0,rest=0;unit=0;
   for(int z=1;z<=n;++z){
      if(!(z&15)&&cpu()>=until)return false;
      for(int x:former[z])if(fee[x][z])for(int y:after[z])if(fee[z][y]&&(anc[x][y]||V[y].r<V[x].l)){
         ll q=min(fee[x][z],fee[z][y]);if(!q)continue;
         fee[x][z]-=q;fee[z][y]-=q;tri[z].push_back({y,x,q});paidTotal+=q;unit=gcd(unit,q);++packed;
      }
   }
   // Remaining inversions and the extra true middle occurrences exactly reconstruct the fee.
   for(int x=1;x<=n;++x){
      if(!(x&15)&&cpu()>=until)return false;
      for(int y:after[x]){
         ll q=fee[x][y];rest+=q;unit=gcd(unit,q);gone[x][V[y].r+1]+=q;
      }
      for(int t=1;t<=n;++t)gone[x][t]+=gone[x][t-1];
   }
   paid=paidTotal;floor+=paidTotal;rest+=paidTotal;
   if(floor>B)return false;''')
 ed('''              for(int a=s;a;a&=a-1)extra+=locals[p][__builtin_ctz(unsigned(a))];
          }''','''              for(int a=s;a;a&=a-1)extra+=locals[p][__builtin_ctz(unsigned(a))];
              auto seen=[&](int y){return V[y].r<t||(V[y].l<=t&&(s>>A.slot[y]&1));};
              for(auto u:A.tri[x])if(seen(u.first)&&!seen(u.last))extra+=u.fee;
          }''')
 return a
for kind in ('live','replay'):
 a=change((p/('SlidingFeeLattice-'+kind+'.cpp')).read_text())
 if kind=='live':a=a.replace('#ifdef TRACE_CWEIR',r'''#ifdef TRACE_CWEIR
fprintf(stderr,"WINDOW_TAX pack %d fees %lld rawH %lld\n",SlidingFees::packed,SlidingFees::paid,SlidingFees::rawLayers);''')
 else:
    i=a.rindex('\n}')
    a=a[:i]+r'''
 fprintf(stderr,"TAXFRONTIER %d %lld %lld\n",SlidingFees::packed,SlidingFees::paid,SlidingFees::rawLayers);
'''+a[i:]
 (p/('TaxedFrontier-'+kind+'.cpp')).write_text(a)
 if kind=='live':
    b,c=re.subn(r'^#ifdef TRACE_CWEIR\n.*?^#endif\n','',a,flags=re.M|re.S);assert c==1
    (p/'TaxedFrontier-clean.cpp').write_text(b)
