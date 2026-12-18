namespace ZoneFront {
struct Record{Plan p;ll c;int g,r;};
int attempts,legal,accepted,proven,kept,overs,join,paired,solved,oldSolo;
double time,maxGain;
bool beats(const Record&a,const Record&b){return a.c<=b.c&&a.g>=b.g&&a.r<=b.r;}
bool check(const Plan&q){
 if(q.c>B)return false;bitset<N> used;
 for(int i=1;i<=n;++i){int x=q.a[i];if(x<1||x>n||used[x]||i<V[x].l||i>V[x].r||(anc[x]&~used).any())return false;used.set(x);}
 return true;
}
double metric(ll c,int g,int r){return (g==0&&n>1?-60.:log(double(max(1,g))))-c*invB-.000002*r;}
void add(vector<Record>&a,const Plan&root,const Plan&p,int cap){
 Record q{p,p.c-root.c,p.g-root.g,p.e-root.e};
 for(const auto& e:a)if(beats(e,q))return;
 size_t j=0;for(size_t i=0;i<a.size();++i)if(!beats(q,a[i]))a[j++]=a[i];a.resize(j);a.push_back(q);++proven;
 if(a.size()<=size_t(cap*2))return;
 const double G=max(1,root.g),P=G*invB,R=.000002*G;
 vector<vector<pair<double,int>>> rank(4);vector<Record> v;
 vector<unsigned char> saw(a.size());
 for(int k=0;k<4;++k){
   for(int i=0;i<int(a.size());++i){auto& q=a[i];double p=k==0?1.:k==1?.38:k==2?1.95:3.12;
      rank[k].emplace_back(-(q.g-p*P*q.c-R*q.r),i);}
   sort(rank[k].begin(),rank[k].end());
   for(int i=0,j=0;i<int(rank[k].size())&&j<max(2,cap/4);++i){int x=rank[k][i].second;if(!saw[x])saw[x]=1,v.push_back(a[x]),++j;}
 }
 int b=0;for(int i=1;i<int(a.size());++i)if(a[i].c<a[b].c)b=i;
 if(!saw[b])v.push_back(a[b]);a.swap(v);
}
bool move(Move&m,int l,int r){
 int h=r-l+1,i=l+pick(h),j=l+pick(h);if(i==j)return false;int mode=pick(7);
 if(mode>=5&&topK[cur.a[i]]){
    int y=nbr[cur.a[i]][pick(min(20,topK[cur.a[i]]))];int t=ix[y];if(t>=l&&t<=r&&t!=i)j=t;
 }
 if(i>j)swap(i,j);if(j-i>25&&mode==1)j=i+1+pick(min(j-i,30));
 m.a=i-1;m.d=j;m.b=m.c=i;
 if(mode==0)m.b=m.c=j-1;
 if(mode==2)m.b=m.c=i+pick(j-i);
 if(mode==3&&j-i>1)m.c=j-1;
 if(mode==4&&j-i>3){m.b=i+pick(min(3,j-i-1));m.c=j-1;}
 return m.ok();
}
void profile(vector<Record>&v,const Plan&seed,int l,int r,double end,int policy){
 if(r-l<1||end-cpu()<.004)return;
 const double start=cpu();cur=seed;reset();
 add(v,seed,seed,18);
 const ll more=policy?ll(B*.012):0;
 double run=-1e90;int cnt=0;
 for(int t=0;cpu()<end;++t){
    const double f=clamp((cpu()-start)/(end-start),0.,1.);const double p=policy?(t%18<9?.58:1.6):1.;
    const double T=(.24*(1.-f)+.028)*edgeScale;
    for(int i=0;i<384;++i){Move q;++attempts;if(!move(q,l,r))continue;++legal;q.eval();
       if(cur.c+q.dc>B+more)continue;
       const double d=q.dx.g-max(1,cur.g)*(p*q.dc*invB+.000002*q.dx.e);
       if(d<0&&d<T*logt[rng()&65535])continue;q.apply();++accepted;
       double z=cur.value()+(1.-p)*cur.c*invB;
       if(z>run+1.e-10){run=z;add(v,seed,cur,18);}
       else if((++cnt&31)==0)add(v,seed,cur,18);
    }
 }
 add(v,seed,cur,18);kept+=v.size();
 for(auto& q:v)overs+=q.p.c>B;
}
bool run(Plan& out,const Plan& root,int k,int policy,double end){
 const double begin=cpu();if(k<2||n-k-2<2||begin+.020>=end)return false;
 vector<Record> L,R;
 profile(L,root,1,k,begin+.49*(end-begin),policy);
 profile(R,root,k+3,n,end,policy);
 double best=root.value();int a=-1,b=-1;ll C=0;int G=0,P=0;
 for(int i=0;i<int(L.size());++i)for(int j=0;j<int(R.size());++j){
    auto& l=L[i];auto& r=R[j];ll c=root.c+l.c+r.c;if(c>B)continue;++join;
    int g=root.g+l.g+r.g,e=root.e+l.r+r.r;
    const double z=metric(c,g,e);if(z>best+1.e-13){best=z;a=i;b=j;C=c;G=g;P=e;}
 }
 time+=cpu()-begin;
 if(a<0)return false;
 out=L[a].p;for(int i=k+3;i<=n;++i)out.a[i]=R[b].p.a[i];out.assess();
 if(out.c!=C||out.g!=G||out.e!=P||!check(out)||out.a[k+1]!=root.a[k+1]||out.a[k+2]!=root.a[k+2])return false;
 ++solved;paired+=L[a].p.c>B||R[b].p.c>B;maxGain=max(maxGain,best-root.value());return true;
}
}
