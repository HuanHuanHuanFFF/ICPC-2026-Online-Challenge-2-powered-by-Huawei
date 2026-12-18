namespace LocalPivot {
using Bits=bitset<N>;
struct Move{int i,j,w; ll c; int g,e; double v;};
struct View{
 const Plan& a; Bits pref[N];ll O[N]{},P[N]{};
 explicit View(const Plan& x):a(x){for(int k=1;k<=n;++k){
 int t=a.a[k];pref[k]=pref[k-1];pref[k].set(t);
 O[k]=O[k-1]+V[t].o;P[k]=P[k-1]+V[t].p;}}
 bool eval(int i,int j,int w,Move& out) const{
 const Bits ab=pref[j+w-1]^pref[i+w-1], ba=pref[j-1]^pref[i-1];
 for(int t=0;t<w;++t){
 int x=a.a[i+t],y=a.a[j+t];
 if(j+t<V[x].l||j+t>V[x].r||i+t<V[y].l||i+t>V[y].r||(desc[x]&ab).any()||(anc[y]&ba).any())return false;
 }
 const ll oa=O[i+w-1]-O[i-1],pa=P[i+w-1]-P[i-1];
 const ll ob=O[j+w-1]-O[j-1],pb=P[j+w-1]-P[j-1];
 const ll om=O[j-1]-O[i+w-1],pm=P[j-1]-P[i+w-1];
 const ll d=ob*pm-om*pb+om*pa-oa*pm+ob*pa-oa*pb;
 const int q[4]={i-1,i+w-1,j-1,j+w-1};
 const auto at=[&](int k){return a.a[k>=i&&k<i+w?k+j-i:k>=j&&k<j+w?k+i-j:k];};
 int g=0,e=0;for(int z=0;z<4;++z){int k=q[z];if(k<1||k>=n||(z&&q[z-1]==k))continue;
 const auto x=E[a.a[k]][a.a[k+1]],y=E[at(k)][at(k+1)];g+=y.g-x.g;e+=y.e-x.e;}
 out={i,j,w,d,g,e,double(g)/max(1,a.g)-.000002*e-d*invB};
 return true;
 }};
inline void apply(Plan& a,const Move& m){for(int i=0;i<m.w;++i)swap(a.a[m.i+i],a.a[m.j+i]);}
inline bool disjoint(const Move& a,const Move& b){
 for(int i:{a.i,a.j})for(int j:{b.i,b.j})if(max(i,j)<min(i+a.w,j+b.w))return false;
 return true;
}
int generated,farMoves,donors,improved,incrementalMismatch;
bool run(Plan& out,const Plan& base,double end){
 if(n<4||base.c>B)return false;
 View b(base);vector<Move> pool;pool.reserve(2048);
 for(int i=1;i<n;++i){if(cpu()+.003>=end)break;
 for(int j=max(i+1,V[base.a[i]].l);j<=V[base.a[i]].r;++j){
 if(V[base.a[j]].l>i||V[base.a[j]].r<i)continue;
 for(int w=1;w<=3&&i+w<=j&&j+w-1<=n;++w){Move q;if(b.eval(i,j,w,q))pool.push_back(q);}
 }}
 generated+=int(pool.size());
 if(pool.empty()||cpu()+.002>=end)return false;
 vector<int> qual(pool.size()),fee;
 iota(qual.begin(),qual.end(),0);fee=qual;
 auto cut=[&](auto& ids,int limit,auto pred){
 if((int)ids.size()>limit){nth_element(ids.begin(),ids.begin()+limit,ids.end(),pred);ids.resize(limit);}
 sort(ids.begin(),ids.end(),pred);};
 cut(qual,64,[&](int x,int y){const auto&a=pool[x],&b=pool[y];
 return pair{a.g-.000002*base.g*a.e,a.j-a.i}>pair{b.g-.000002*base.g*b.e,b.j-b.i};});
 cut(fee,64,[&](int x,int y){const auto&a=pool[x],&b=pool[y];return pair{a.c,-a.v}<pair{b.c,-b.v};});
 const ll slack=B-base.c;out=base;
 for(int arm=0;arm<5&&cpu()+.002<end;++arm){
 int primary=-1;for(int h:qual){const auto&m=pool[h];if((arm==1&&m.j-m.i<32)||(arm==2&&m.w<2)||(arm==3&&m.c<=slack)||(arm==4&&m.c>slack))continue;primary=h;break;}
 if(primary<0)continue;const auto a=pool[primary];
 Plan candidate=base;apply(candidate,a);candidate.assess();
 if(candidate.c!=base.c+a.c||candidate.g!=base.g+a.g||candidate.e!=base.e+a.e){++incrementalMismatch;continue;}
 View changed(candidate);Move comp{};bool have=false;
 for(int h:fee){const auto&c=pool[h];Move q;if(!disjoint(a,c)||!changed.eval(c.i,c.j,c.w,q)||q.c>=0||candidate.c+q.c>B)continue;
 if(!have||q.v>comp.v){comp=q;have=true;}}
 if(have){apply(candidate,comp);candidate.assess();}
 if(candidate.c>B)continue;
 if(arm<3){View patched(candidate);int k=0;for(int h:qual){
 if(k++>20)break;const auto&c=pool[h];Move q;
 if(!disjoint(a,c)||(have&&!disjoint(comp,c))||!patched.eval(c.i,c.j,c.w,q)||candidate.c+q.c>B)continue;
 apply(candidate,q);candidate.assess();break;}}
 ++donors;if(a.j-a.i>=32)++farMoves;
 if(candidate.value()>out.value())out=candidate;
 Plan hybrid;if(CycleQuotient::run(hybrid,base,candidate,end)&&hybrid.value()>out.value())out=hybrid;
 }
 if(out.value()>base.value()+1.e-13){++improved;return true;}return false;
}
}
