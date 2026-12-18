namespace OrbitEscrow {
using Bits=bitset<N>;
struct Cut{Plan p;Bits s;double key[5];};
int trials,cuts,kept,pairs,legal,win,pairWin,payments,hardWin,fully;
double peak,pay;
bool shape(const Plan&a){
 Bits seen;
 for(int i=1;i<=n;++i){int x=a.a[i];if(x<1||x>n||seen[x]||V[x].l>i||V[x].r<i||(anc[x]&~seen).any())return false;seen.set(x);}
 return true;
}
bool seek(Plan&out,const Plan&a,const Plan&b,double end,bool whole=false){
 const double start=cpu();
 if(start+.003>=end||n<4||a.c>B)return false;
 ++trials;
 int p[N]={};for(int i=1;i<=n;++i)p[a.a[i]]=i;
 OrbitSplinter::Fw init;for(int i=1;i<=n;++i)init.add(i,V[a.a[i]].o,V[a.a[i]].p);
 vector<vector<int>> orbit;
 Bits done;
 for(int i=1;i<=n;++i)if(!done[i]){
   vector<int> z;
   for(int j=i;!done[j];j=p[b.a[j]]){if(j<1||j>n)return false;done.set(j);z.push_back(j);}
   if(z.size()>2)orbit.push_back(move(z));
 }
 sort(orbit.begin(),orbit.end(),[](const auto&x,const auto&y){return x.size()>y.size();});
 vector<Cut> list;
 array<vector<Cut>,5> ladder;
 double best=max(a.value(),b.c<=B?b.value():-1e90),floor=best;
 bool found=false,paired=false;
 auto hold=[&](const Plan&q,const Bits&s){
    Cut r{q,s,{}};
    if(whole){list.push_back(r);return;}
    const double quality=(q.g-a.g)/double(max(1,a.g))-.000002*(q.e-a.e);
    const double cost=(q.c-a.c)*invB;
    r.key[0]=quality-cost;r.key[1]=-cost+.30*quality;r.key[2]=quality-.11*cost;
    r.key[3]=quality-.65*cost+.0003*min(size_t(60),s.count());
    r.key[4]=quality-1.85*cost-.00001*s.count();
    for(int k=0;k<5;++k){
       auto& z=ladder[k];
       int slot=z.size();
       if(slot>=7){
          slot=0;
          for(int i=1;i<7;++i)if(z[i].key[k]<z[slot].key[k])slot=i;
          if(z[slot].key[k]>=r.key[k])continue;
          z[slot]=r;
       }else z.push_back(r);
    }
 };
 const double section=whole?end-.003:start+(end-start)*.60;
 int m0=0;
 for(const auto& s:orbit)for(int u=0;u<int(s.size());u+=whole?1:(n>=180?2:1)){
    if(cpu()>section)goto review;
    Plan q=a;auto f=init;int ix[N];copy(p,p+N,ix);Bits mask;
    mask.set(s[u]);const int x=a.a[s[u]],m=s.size();
    for(int l=1;l<=m-2&&(whole||l<=90);++l){
       if(!(++m0&127)&&cpu()>section)goto review;
       int i=s[(u+l-1)%m],j=s[(u+l)%m];mask.set(j);
       OrbitSplinter::turn(q,f,ix,i,j);++cuts;
       if(j<V[x].l||j>V[x].r)continue;
       double value=q.value();
       if(q.c<=B&&value>best+1.e-13&&OrbitSplinter::legal(q,ix,s,u,l))out=q,best=value,found=true,paired=false;
       // A sector with poor direct fee or DAG fit may be compensated by a disjoint sector.
       if(whole||q.c<=B+max(B/14,a.c-Cbase))hold(q,mask);
    }
 }
 ++fully;
 review:
 for(auto& z:ladder)for(auto& r:z){
    if(none_of(list.begin(),list.end(),[&](const auto&v){
       if(v.s!=r.s)return false;
       for(size_t p=v.s._Find_first();p<=size_t(n);p=v.s._Find_next(p))if(v.p.a[p]!=r.p.a[p])return false;
       return true;
    }))list.push_back(move(r));
 }
 kept+=list.size();
 int loops=0;
 for(int i=0;i<int(list.size());++i)for(int j=0;j<i;++j){
    if(!(++loops&63)&&cpu()>=end)goto finish;
    if((list[i].s&list[j].s).any())continue;
    ++pairs;Plan q=list[i].p;
    for(size_t s=list[j].s._Find_first();s<=size_t(n);s=list[j].s._Find_next(s))q.a[s]=list[j].p.a[s];
    q.assess();const double value=q.value();
    if(q.c>B||value<=best+1.e-13)continue;
    ++legal;if(!shape(q))continue;
    ++pairWin;if(list[i].p.c>B||list[j].p.c>B){++payments;if(q.c==B)++hardWin;}
    out=q;best=value;found=true;paired=true;
 }
 finish:
 if(found){
    Plan fresh=out;fresh.assess();
    if(fresh.c!=out.c||fresh.g!=out.g||fresh.e!=out.e||fresh.c>B||!shape(out))return false;
    ++win;peak=max(peak,best-floor);
 }
 pay+=cpu()-start;
 return found;
}
}
