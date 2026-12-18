namespace ShadowSwaps {
struct Swap{int i,j;ll dc;int g,e;bool early;double order;};
int calls,scanned,legal,invalid,profiles,over,geometries,taken,reused;
double paid,peak;
bool okay(const Plan& q){
 bitset<N> s;
 for(int i=1;i<=n;++i){int x=q.a[i];if(x<1||x>n||s[x]||V[x].l>i||V[x].r<i||(anc[x]&~s).any())return false;s.set(x);}
 return true;
}
bool run(Plan&out,const Plan&a,double end){
 const double start=cpu();if(n<40||start+.013>=end||a.c>B)return false;++calls;
 const Plan keep=cur;cur=a;reset();
 array<vector<Swap>,4> shelf;
 const double g0=max(1,a.g);
 const double scout=min(end-.007,start+.0115);
 int count=0;
 for(int i=1;i<=n;++i){
    if(cpu()>=scout)break;
    const int x=a.a[i];
    for(int j=i+1;j<=min(n,V[x].r);++j){
       if(!(++count&127)&&cpu()>=scout)goto finish;
       const int y=a.a[j];if(i<V[y].l||i>V[y].r||anc[y][x])continue;
       ++scanned;
       Move m{i-1,i,j-1,j};m.eval();
       const double q=m.dx.g-g0*.000002*m.dx.e;
       const double c=g0*m.dc*invB;
       const double keys[]={q-c,q-.22*c,q-2.8*c, -c+.27*q};
       const bool geometry=m.ok();
#ifdef SHADOW_STRICT
       if(!geometry||a.c+m.dc>B)continue;
#endif
       if(geometry)++legal;else ++invalid;
       for(int k=0;k<4;++k){
          auto& list=shelf[k];
          if(list.size()>=46&&keys[k]<=list.front().order)continue;
          if(list.size()>=46){pop_heap(list.begin(),list.end(),[](auto& a,auto& b){return a.order>b.order;});list.pop_back();}
          list.push_back({i,j,m.dc,m.dx.g,m.dx.e,geometry,keys[k]});
          push_heap(list.begin(),list.end(),[](auto&a,auto&b){return a.order>b.order;});
       }
    }
 }
 finish:
 cur=keep;reset();
 bool hit=false;double top=a.value();
 for(int k=0;k<4&&cpu()+.0038<end;++k){
    auto& list=shelf[k];
    sort(list.begin(),list.end(),[](auto&a,auto&b){return a.order>b.order;});
    Plan sh=a;bitset<N> involved;int count=0,notAlone=0;
    // Each swap is its own relative circle. Preserve multiple currency/quality orientations.
    for(const auto& r:list)if(!involved[r.i]&&!involved[r.j]){
       swap(sh.a[r.i],sh.a[r.j]);involved.set(r.i);involved.set(r.j);notAlone+=!r.early;
       if(++count>=12)break;
    }
    if(count<2)continue;sh.assess();++profiles;over+=sh.c>B;const bool geo=okay(sh);geometries+=!geo;
#ifdef SHADOW_STRICT
    if(!geo||sh.c>B)continue;
#endif
    Plan q;
    if(ShadowQuotient::run(q,a,sh,min(end,cpu()+.013),true)&&q.value()>top+1.e-13){
       top=q.value();out=q;hit=true;++taken;reused+=!geo||sh.c>B||notAlone;
    }
 }
 paid+=cpu()-start;if(hit)peak=max(peak,top-a.value());return hit;
}
}
