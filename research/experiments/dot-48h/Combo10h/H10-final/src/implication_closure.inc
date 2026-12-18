namespace ImplicationClosure {
constexpr int M=251;using Bits=bitset<M>;
int offered,complete,closures,confirmed,pairConfirmed,paired,applied,maxFlip,cycle,refused,examined;
double used,gain;
struct Bank{int l=0,r=0,k=0,m=0;double key=0;};
struct Logic{
 const Plan&a;Bank b;
 int role[N],old[N],next[N];
 Bits force[M],mutex[M],unavailable;
 explicit Logic(const Plan& x,Bank g):a(x),b(g){}
 bool prepare(double end){
    fill(role,role+N,-1);
    for(int i=1;i<=n;++i)old[a.a[i]]=next[a.a[i]]=i;
    for(int i=0;i<b.m;++i){
       force[i].set(i);
       int l=b.l+i*b.k,r=b.r+i*b.k;
       for(int j=0;j<b.k;++j){
          int x=a.a[l+j],y=a.a[r+j];
          role[x]=role[y]=i;next[x]=r+j;next[y]=l+j;
          if(V[x].l>r+j||V[x].r<r+j||V[y].l>l+j||V[y].r<l+j)unavailable.set(i);
       }
    }
    for(int x=1;x<=n;++x){
       if(!(x&15)&&cpu()+.0005>=end)return false;
       for(int y:V[x].suc){
          int i=role[x],j=role[y];
          if(i==j){if(i>=0&&next[x]>=next[y])unavailable.set(i);continue;}
          if(i<0){if(old[x]>=next[y])unavailable.set(j);continue;}
          if(j<0){if(next[x]>=old[y])unavailable.set(i);continue;}
          if(next[x]>=old[y])force[i].set(j);
          if(old[x]>=next[y])force[j].set(i);
          if(next[x]>=next[y])mutex[i].set(j),mutex[j].set(i);
       }
    }
    for(int k=0;k<b.m;++k){
       if(!(k&15)&&cpu()+.0006>=end)return false;
       for(int i=0;i<b.m;++i)if(force[i].test(k))force[i]|=force[k];
    }
    return true;
 }
 bool permitted(const Bits& f)const{
    if((f&unavailable).any())return false;
    for(size_t s=f._Find_first();s<(size_t)b.m;s=f._Find_next(s))
       if((mutex[s]&f).any())return false;
    return true;
 }
 Plan schedule(const Bits& f)const{
    Plan q=a;
    for(size_t s=f._Find_first();s<(size_t)b.m;s=f._Find_next(s))
       for(int t=0;t<b.k;++t)swap(q.a[b.l+s*b.k+t],q.a[b.r+s*b.k+t]);
    q.assess();return q;
 }
 struct Part{Bits f;ll c;int g,r;double key;};
 void inspect(const Bits& f,bool asPair,vector<Part>& old,Plan& out,double& high,bool& got){
    if(!permitted(f)){++refused;return;}
    ++examined;
    Plan q=schedule(f);double z=q.value();
    if(!asPair){++closures;old.push_back({f,q.c,q.g,q.e,z});}
    else ++paired;
    if(q.c>B||z<=high+1.e-13)return;
    bitset<N> v;
    for(int p=1;p<=n;++p){
       int x=q.a[p];if(V[x].l>p||V[x].r<p||(anc[x]&~v).any())return;
       v.set(x);
    }
    got=true;high=z;out=q;maxFlip=max(maxFlip,(int)f.count());
    if(asPair)++pairConfirmed;else ++confirmed;
 }
 bool search(Plan& out,double end){
    if(!prepare(end))return false;
    vector<Part> old;old.reserve(b.m);
    vector<Bits> seen;seen.reserve(512);
    double high=a.value();bool got=false;
    for(int i=0;i<b.m;++i){
       if(!(i&7)&&cpu()+.0005>=end)return got;
       const auto& f=force[i];
       if(find(seen.begin(),seen.end(),f)!=seen.end())continue;
       seen.push_back(f);
       if(f.count()>1)for(size_t j=f._Find_first();j<(size_t)b.m;j=f._Find_next(j))
          if((size_t)i!=j&&force[j].test(i)){++cycle;break;}
       inspect(f,false,old,out,high,got);
    }
    ++complete;
    vector<int> top(old.size()),cheap(old.size());
    iota(top.begin(),top.end(),0);cheap=top;
    auto best=[&](int i,int j){return old[i].key>old[j].key;};
    auto low=[&](int i,int j){return old[i].c<old[j].c;};
    sort(top.begin(),top.end(),best);sort(cheap.begin(),cheap.end(),low);
    if(top.size()>12)top.resize(12);if(cheap.size()>6)cheap.resize(6);
    for(int u:cheap)if(find(top.begin(),top.end(),u)==top.end())top.push_back(u);
    for(size_t i=0;i<top.size();++i){
       if(cpu()+.0009>=end)return got;
       for(size_t j=i+1;j<top.size();++j){
          Bits p=old[top[i]].f|old[top[j]].f;
          if(find(seen.begin(),seen.end(),p)!=seen.end())continue;
          seen.push_back(p);inspect(p,true,old,out,high,got);
       }
    }
    return got;
 }
};
vector<Bank> candidates(const Plan&a,double stop){
 vector<Bank> g;
 const int grid=max(1,n/18);
 for(int k:{1,2,3,4,7})for(int m:{n/(2*k),min(85,n/(2*k)),min(28,n/(2*k)),min(11,n/(2*k))}){
    if(m<3||cpu()>=stop)continue;
    int span=k*m;Bank chosen;
    for(int l=1;l+2*span-1<=n;l+=grid){
       if(cpu()>=stop)break;
       for(int r=l+span;r+span-1<=n;r+=grid){
          ll can=0,moves=0;
          for(int i=0;i<m;++i){
             bool okay=true;int x=l+i*k,y=r+i*k;
             for(int q=0;q<k;++q){
                int u=a.a[x+q],v=a.a[y+q];
                okay&=y+q>=V[u].l&&y+q<=V[u].r&&x+q>=V[v].l&&x+q<=V[v].r;
             }
             if(okay){
                ++can;
                moves+=!V[a.a[x]].suc.empty()||!V[a.a[y]].pre.empty();
             }
          }
          if(can<3)continue;
          double val=can*1.+moves*.3+.002*(r-l);
          if(val>chosen.key)chosen={l,r,k,m,val};
       }
    }
    if(chosen.l&&none_of(g.begin(),g.end(),[&](Bank x){return x.l==chosen.l&&x.r==chosen.r&&x.k==k&&x.m==m;}))
       g.push_back(chosen);
 }
 sort(g.begin(),g.end(),[](Bank x,Bank y){return x.key>y.key;});
 return g;
}
bool run(Plan& out,const Plan&a,double stop){
 double t=cpu();if(t+.016>=stop||n<40)return false;
 auto g=candidates(a,min(t+.030,stop-.006));
 bool got=false;double high=a.value();
 for(auto x:g){
    if(cpu()+.0015>=stop)break;
    ++offered;Logic model(a,x);Plan q;
    if(model.search(q,min(stop,cpu()+.018))&&q.value()>high+1.e-13){
       out=q;high=q.value();got=true;
    }
 }
 if(got)gain=max(gain,high-a.value());
 used+=cpu()-t;return got;
}
}
