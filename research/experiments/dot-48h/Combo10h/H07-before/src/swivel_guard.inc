namespace Swivel {
using DimerEngine::Bowl;
using DimerEngine::Patch;
struct Field{
 Bowl f;int L[N][2],H[N][2];ll rotateFee[N];bool flip[N];
};
struct Label{ll c;int g,e;uint64_t set;};
int scopes,abstracts,walks,forced,got,records,retunes,tries,discard;double paid,peak;
bool setup(Field&s,const Plan&a,int off){
 if(!DimerEngine::setup(s.f,a,off,2))return false;auto&f=s.f;
 for(int i=1;i<=f.t;++i){
    auto&x=f.v[i];const int u=x.x,v=x.y;
    s.L[i][0]=x.L;s.H[i][0]=x.R;
    const int l=max(V[v].l,V[u].l-1),r=min(V[v].r,V[u].r-1);
    s.L[i][1]=1+max(0,l-off)/2;s.H[i][1]=r>=off+1?min(f.t,1+(r-off-1)/2):0;
    s.flip[i]=!desc[u][v]&&s.L[i][1]<=s.H[i][1];
    // A physical start-bound endpoint moves by at most one slot under reversal.
    // The relaxed union only screens candidates; per-orientation windows are checked below.
    if(s.flip[i])x.L=min(x.L,s.L[i][1]),x.R=max(x.R,s.H[i][1]);
    s.rotateFee[i]=ll(V[v].o)*V[u].p-ll(V[u].o)*V[v].p;
 }
 DimerEngine::rebuild(f,1,f.t);return true;
}
bool dominates(Label a,Label b){return a.c<=b.c&&a.g>=b.g&&a.e<=b.e;}
bool push(vector<Label>&v,Label z,int cap,int scale){
 for(auto a:v)if(dominates(a,z))return false;
 size_t j=0;for(auto a:v)if(!dominates(z,a))v[j++]=a;v.resize(j);
 if(cap&&int(j)>=cap){
    auto merit=[&](Label a){return a.g-scale*(invB*a.c+.000002*a.e);};
    auto r=min_element(v.begin(),v.end(),[&](Label a,Label b){return merit(a)<merit(b);});
    if(merit(*r)>=merit(z)){++discard;return false;}*r=v.back();v.pop_back();++discard;
 }
 v.push_back(z);return true;
}
bool solve(Plan& out,const Plan&a,const Field&s,Patch q,int cap,bool limited,bool mustRaise,double deadline=1.e80){
 const auto&f=s.f;int p=q.l,d=q.r,m=d-p;if(m<2||m>62)return false;
 if(!DimerEngine::permits(f,q))return false;++abstracts;
 DimerEngine::evaluate(f,q);int seq[65]={},z=0;
 for(int i=q.j+1;i<=q.r;++i)seq[z++]=f.a[i];
 for(int i=q.i+1;i<=q.j;++i)seq[z++]=f.a[i];
 for(int i=q.l+1;i<=q.i;++i)seq[z++]=f.a[i];
 if(z!=m)return false;
 int flags[65]={};bool touches[65]={};ll lower[66]={};
 if(limited){
    int a0=q.r-q.j,b0=q.j-q.i;
    touches[0]=touches[1]=touches[m-1]=touches[m-2]=true;
    touches[a0-1]=touches[a0]=touches[a0+b0-1]=touches[a0+b0]=true;
 }
 bool movedOrientation=false;
 for(int j=m;j--;){
   const int x=seq[j],i=p+j+1;
   bool x0=s.L[x][0]<=i&&i<=s.H[x][0],x1=s.flip[x]&&s.L[x][1]<=i&&i<=s.H[x][1];
   if(!x0&&!x1)return false;
   if(!x0||!limited||touches[j])flags[j]=int(x0)|(int(x1)<<1);
   else flags[j]=1;
   lower[j]=lower[j+1]+(flags[j]==2?s.rotateFee[x]:flags[j]==3?min(0LL,s.rotateFee[x]):0LL);
   movedOrientation|=flags[j]==2;
 }
 const ll fee=a.c+q.cost;if(fee+lower[0]>B)return false;
 int g=a.g,r=a.e;
 for(int t=p;t<=d;++t){g-=f.seam[t].g;r-=f.seam[t].e;}
 for(int i=0;i<m;++i){auto b=f.v[seq[i]];auto e=E[b.x][b.y];g-=e.g;r-=e.e;}
 auto first=[&](int s0,int o){return o?f.v[s0].y:f.v[s0].x;};
 auto last=[&](int s0,int o){return o?f.v[s0].x:f.v[s0].y;};
 int prev=p?f.v[f.a[p]].y:f.pre,post=d<f.t?f.v[f.a[d+1]].x:f.post,scale=max(1,a.g);
 vector<Label> A[2],V[2];A[0].reserve(10);A[1].reserve(10);V[0].reserve(10);V[1].reserve(10);
 A[0].push_back({fee,g,r,0});Label finish{};bool found=false;
 double best=mustRaise?a.value():-1.e90;
 for(int j=0;j<m;++j){
    if(!(j&3)&&cpu()+.00022>=deadline)return false;
    V[0].clear();V[1].clear();int id=seq[j];
    for(int x=0;x<2;++x)if(flags[j]&(1<<x)){
      const int fst=first(id,x),lst=last(id,x);auto inside=E[fst][lst];
      if(j+1==m)inside=inside+E[lst][post];
      for(int p=0;p<2;++p){
        auto e=inside+E[j?last(seq[j-1],p):prev][fst];
        for(auto h:A[p]){
           if(x)h.c+=s.rotateFee[id],h.set|=1ULL<<j;
           if(h.c+lower[j+1]>B)continue;
           h.g+=e.g;h.e+=e.e;
           if(j+1==m){
              const double score=DimerEngine::value(h.c,h.g,h.e);
              if(score>best+1.e-13){best=score;finish=h;found=true;}
           }else push(V[x],h,cap,scale);
        }
      }
    }
    A[0].swap(V[0]);A[1].swap(V[1]);if(j+1<m&&A[0].empty()&&A[1].empty())return false;
 }
 ++walks;forced+=movedOrientation;
 if(!found)return false;
 Plan out0=a;
 for(int j=0;j<m;++j){
   const int pos=f.off+2*(p+j)+1,o=(finish.set>>j)&1;
   out0.a[pos]=first(seq[j],o);out0.a[pos+1]=last(seq[j],o);
 }
 out0.assess();
 if(out0.c!=finish.c||out0.g!=finish.g||out0.e!=finish.e||!DimerEngine::verified(out0))return false;
 ++got;out=out0;return true;
}
bool run(Plan& out,const Plan&a,int off,double end){
 const double start=cpu();if(n<22||end-start<.015)return false;Field s{};if(!setup(s,a,off))return false;
 ++scopes;const auto&f=s.f;const int m=f.t;const double G=max(1,a.g);vector<pair<double,int>> rank;
 int peer[N][12]={},count[N]={};
 for(int p=1;p<=m;++p){
    if(!(p&7)&&cpu()+.004>=end)return false;rank.clear();
    const auto&u=f.v[p];
    for(int q=max(1,p-61);q<=min(m,p+61);++q)if(q!=p&&!u.parent[q]){
       const auto&v=f.v[q];double best=-1e70;
       for(int i=0;i<=int(s.flip[p]);++i)for(int j=0;j<=int(s.flip[q]);++j){
          const auto e=E[i?u.x:u.y][j?v.y:v.x];double adv=e.g-G*.000002*e.e;
          adv-=G*invB*(i*s.rotateFee[p]+j*s.rotateFee[q]);
          if(adv>best)best=adv;
       }
       rank.emplace_back(-best,q);
    }
    count[p]=min<int>(rank.size(),12);if(int(rank.size())>count[p])nth_element(rank.begin(),rank.begin()+count[p],rank.end());sort(rank.begin(),rank.begin()+count[p]);
    for(int j=0;j<count[p];++j)peer[p][j]=rank[j].second;
 }
 Plan best=a;bool yes=false;
 for(int t=0;cpu()+.0009<end;++t){
   for(int q=0;q<68;++q){
     if(!(q&3)&&cpu()+.0003>=end)break;
     int x=1+pick(m),y=(count[x]&&(q&3))?peer[x][pick(count[x])]:1+pick(m);
     if(abs(x-y)>=60||x==y)continue;if(x>y)swap(x,y);
     Patch v{x-1,x,x,y};int k=(q+t)%5;
     if(k==0)v.i=v.j=y-1;
     if(k==2)v.i=v.j=x+pick(y-x);
     if(k==3){v.j=y-1;v.i=x+pick(v.j-x+1);}
     if(k==4){v.j=y-1;v.i=x;}
     ++tries;Plan l;
     if(solve(l,a,s,v,7,true,true,end)&&l.value()>best.value()+1.e-13){
        ++records;best=l;yes=true;
     }
   }
 }
 paid+=cpu()-start;if(!yes)return false;
 out=best;peak=max(peak,best.value()-a.value());return true;
}
}
