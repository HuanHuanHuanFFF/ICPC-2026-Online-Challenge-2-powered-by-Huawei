namespace StableIdeal {
using Bits=bitset<N>;
struct Patch{int come,leave;double value;};
int tries,candidates,priced,verification,did,hardSaved,geometry,repaired;
double paid,lift;
bool search(Plan&out,const Plan&a,const Bits&S,int p,int anchor,double end,bool exact=false){
 const double start=cpu();if(p<1||p>=n||start+.002>=end)return false;++tries;
 Bits root,keep=anc[anchor];keep.set(anchor);
 for(int i=1;i<=p;++i){int x=a.a[i];root.set(x);if(V[x].r<=p)keep.set(x),keep|=anc[x];}
 vector<int> entry,leave;
 for(int i=p;i>=1;--i){
    int x=a.a[i];
    if(S[x]){
       if(!keep[x]&&V[x].r>p&&!(desc[x]&S).any())leave.push_back(x);
    }else if(!(anc[x]&~S).any())entry.push_back(x);
 }
 vector<Patch> pref[3];
 Plan q;const double scout=exact?end-.0015:start+(end-start)*.44;
 const double G=max(1,a.g);
 for(int x:entry)for(int y:leave){
    if(desc[y][x])continue;
    if(!(++candidates&15)&&cpu()>=scout)goto evaluate;
    Bits current=S;current.set(x);current.reset(y);int at=0;
    for(int i=1;i<=n;++i)if(current[a.a[i]])q.a[++at]=a.a[i];
    for(int i=1;i<=n;++i)if(!current[a.a[i]])q.a[++at]=a.a[i];
    if(at!=n)continue;++priced;
    q.assess();
    int wrong=0;
    for(int i=1;i<=n;++i){int t=q.a[i];wrong+=max(0,V[t].l-i)+max(0,i-V[t].r);}
    const double v[]={q.value(),-double(q.c)*invB+.10*q.g/G, q.value()-.00035*wrong};
    for(int k=0;k<3;++k){
       auto& u=pref[k];Patch z{x,y,v[k]};
       if(exact||u.size()<3)u.push_back(z);else{
          int j=0;for(int h=1;h<3;++h)if(u[h].value<u[j].value)j=h;
          if(z.value>u[j].value)u[j]=z;
       }
       if(exact)break;
    }
 }
 evaluate:
 vector<pair<int,int>> used;
 double best=-1e90;
 for(int k=0;k<3&&cpu()+.0009<end;++k){
    auto& row=pref[k];
    sort(row.begin(),row.end(),[](auto&a,auto&b){return a.value>b.value;});
    for(auto r:row){
       if(cpu()+.0007>=end)break;
       if(find(used.begin(),used.end(),make_pair(r.come,r.leave))!=used.end())continue;
       used.emplace_back(r.come,r.leave);
       Bits set=S;set.set(r.come);set.reset(r.leave);++verification;
       if(set.count()!=size_t(p)||!set[anchor])continue;
       Plan q;
       if(IdealInterleave::run(q,a,set,p,min(end,cpu()+(exact?.020:.0038)))&&q.value()>best+1.e-13){
           best=q.value();out=q;++geometry;
       }
    }
 }
 paid+=cpu()-start;
 if(best<-1e80)return false;
 ++did;return true;
}
}
