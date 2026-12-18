namespace SutureArchive {
using U=uint64_t;
constexpr int K=18;
struct Mark{U h[2];ll c;int o,g,r;};
struct Word{Plan p;Mark pre[N];double v,t;U id;};
Word book[K];int next,feeds,wins,checks,same,stitch,shelved;
double saved,paid,last=-1e90;
U scramble(U a){a^=a>>30;a*=0xbf58476d1ce4e5b9ULL;a^=a>>27;a*=0x94d049bb133111ebULL;return a^(a>>31);}
U key(const Plan&p){U h=0xcbf29ce484222325ULL;for(int i=1;i<=n;++i)h=(h^p.a[i])*0x100000001b3ULL;return h;}
bool valid(const Plan&p){
 if(p.c>B)return false;bitset<N> a;
 for(int i=1;i<=n;++i){int x=p.a[i];if(x<1||x>n||a[x]||V[x].l>i||V[x].r<i||(anc[x]&~a).any())return false;a.set(x);}return true;
}
void store(Word& z,const Plan&a,double now){
 z.p=a;z.v=a.value();z.t=now;z.id=key(a);z.pre[0]={};
 for(int i=1;i<=n;++i){int v=a.a[i];auto p=z.pre[i-1];const auto e=E[a.a[i-1]][v];
   p.h[0]+=scramble(v*0x9e3779b97f4a7c15ULL);p.h[1]+=scramble(v*0xa24baed4963ee407ULL);
   p.c+=ll(p.o)*V[v].p;p.o+=V[v].o;p.g+=e.g;p.r+=e.e;z.pre[i]=p;
 }
}
struct Choice{const Word*a,*b;int k;ll c;int g,r;double score;};
inline bool candidate(const Word&a,const Word&b,int k,Choice& best,double& v){
 const auto x=a.pre[k],y=b.pre[k];
 const ll c=b.p.c+x.c-y.c;
 if(c>B)return false;
 auto e=E[a.p.a[k]][b.p.a[k+1]]-E[b.p.a[k]][b.p.a[k+1]];
 const int g=b.p.g+x.g-y.g+e.g,r=b.p.e+x.r-y.r+e.e;
 const double w=(g==0&&n>1?-60.:log((double)max(1,g)))-c*invB-.000002*r;
 if(w<=v+1.e-13)return false;
 v=w;best={&a,&b,k,c,g,r,w};return true;
}
bool build(Plan& out,const Choice& z){
 if(z.k<1||z.k>=n||!z.a||!z.b)return false;
 out=z.a->p;for(int i=z.k+1;i<=n;++i)out.a[i]=z.b->p.a[i];
 out.assess();return out.c==z.c&&out.g==z.g&&out.e==z.r&&valid(out);
}
bool add(Plan&out,const Plan&p,double baseValue,double now,double end,bool shelf){
 if(p.c>B||cpu()+.0003>=end)return false;
 const U id=key(p);for(auto& b:book)if(b.id==id&&equal(b.p.a+1,b.p.a+n+1,p.a+1))return false;
 Word f;store(f,p,now);double best=baseValue,proxy=baseValue-.017;Choice lead{},shadow{};
 for(const auto& a:book){
   if(!a.id||now-a.t>1.5||cpu()>=end)continue;
   ++checks;
   int dif=0;for(int i=1;i<=n;++i)dif+=a.p.a[i]!=p.a[i];if(dif<=2)continue;
   for(int i=1;i<n;++i){
     const auto c=f.pre[i],d=a.pre[i];
     if(c.h[0]!=d.h[0]||c.h[1]!=d.h[1])continue;
     ++same;
     const bool zz=candidate(a,f,i,lead,best);
     const bool yy=candidate(f,a,i,lead,best);
     if(!zz&&!yy&&shelf&&dif>=max(5,n/21)&&i>n/10&&i<n-n/10&&
        a.p.a[i]!=p.a[i]&&a.p.a[i+1]!=p.a[i+1]){
        candidate(a,f,i,shadow,proxy);candidate(f,a,i,shadow,proxy);
     }
   }
 }
 const bool found=build(out,lead);Plan lower;
 const bool offered=!found&&shelf&&cpu()+.00065<end&&shadow.k>0&&build(lower,shadow);
 book[next++%K]=f;++feeds;
 if(found){++stitch;saved=max(saved,best-baseValue);}
 else if(offered){
    auto k=key(lower);bool repeat=false;for(auto& b:book)if(b.id==k&&equal(b.p.a+1,b.p.a+n+1,lower.a+1))repeat=true;
    if(!repeat){store(book[next++%K],lower,now);++shelved;}
 }
 return found;
}
void live(double now,double end,double progress){
 if(n<25||end-now<.20||progress>.93||now<last+.073||paid>.040)return;
 const double start=cpu();last=now;Plan q;
 if(bestVal>-.1e90&&(feeds==0||feeds%4==1)){
   if(add(q,best,bestVal,now,min(end-.071,start+.0033),false)){
      cur=q;retain();reset();for(int j=0;j<=n;++j)oldW[cur.a[j]]=W[cur.a[j]][cur.a[j+1]];
   }
 }
 if(cur.c<=B&&cur.value()>bestVal-.064&&cpu()+.0004<start+.005){
    bool found=add(q,cur,bestVal,now,min(end-.071,start+.005),true);
    if(found){++wins;cur=q;retain();reset();for(int j=0;j<=n;++j)oldW[cur.a[j]]=W[cur.a[j]][cur.a[j+1]];}
 }
 paid+=cpu()-start;
}
}
