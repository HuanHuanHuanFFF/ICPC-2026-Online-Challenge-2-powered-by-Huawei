from pathlib import Path
p=Path('src');src=(p/'MacroDraft-live.cpp').read_text().split('int main(){',1)[0]
src+=r'''
int main(){read();Plan a;for(int i=1;i<=n;++i)a.a[i]=Input::read();a.assess();
int k=Input::read(),len=Input::read(),checks=Input::read();
vector<int> slots(k);for(int&q:slots)q=Input::read();
AffineLease::Cursor C(a);auto raw=MacroAffine::extract(a,len,C);vector<MacroAffine::Slab> m;
for(int q:slots)for(auto&p:raw)if(p.p==q){m.push_back(p);break;}
MacroAffine::Lease lp;
if(!lp.make(a,m)||int(m.size())!=k)return 3;
for(int t=0;t<checks;++t){
   array<int,MacroAffine::K>x{},y{};bitset<MacroAffine::K> diff;
   for(int i=0;i<k;++i)x[i]=Input::read();
   for(int i=0;i<k;++i){y[i]=Input::read();if(y[i]!=x[i])diff.set(i);}
   MacroDraft::Grad h;Plan A,B0;
   if(!MacroDraft::delta(lp,x,y,diff,h)||!lp.dispatch(A,a,x.data(),false)||!lp.dispatch(B0,a,y.data(),false))return 4;
   if(h.c!=B0.c-A.c||h.g!=B0.g-A.g||h.r!=B0.e-A.e)return 5;
   printf("%lld %d %d\n",h.c,h.g,h.r);
}
}
'''
(p/'MacroDraftDelta-replay.cpp').write_text(src)
