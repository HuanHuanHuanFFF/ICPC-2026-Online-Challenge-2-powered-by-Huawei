namespace NestedIdeal {
using B=bitset<N>;
struct Row{vector<int> t[3];int s[3],past,head,sum[3][N]={},need[3][N][3]={};};
struct Walk{ll c=1LL<<61;int g=0,r=0,path=-1,last=0;};
struct Link{int prev,x;};
int calls,built,hints,plans,valid,full,skips,earlyNone,steps,promoted,secondSaved;
double total,lift;
bool addB(const Plan&a,int q,int y,B fixed,B&out){
 B A=OrthogonalIdeal::prefix(a,q),required=anc[y];required.set(y);required|=fixed;
 for(int i=1;i<=q;++i){int x=a.a[i];if(V[x].r<=q)required.set(x),required|=anc[x];}
 if(required.count()>size_t(q))return false;
 B moved=required&~A;if(!moved.any())return false;
 for(auto x=moved._Find_first();x<=size_t(n);x=moved._Find_next(x))if(V[x].l>q)return false;
 out=A|required;auto count=moved.count();
 for(int i=q;i>=1&&count;--i){int x=a.a[i];if(!required[x]&&!(desc[x]&out).any()){out.reset(x);--count;}}
 if(count||out.count()!=size_t(q))return false;
 for(auto x=out._Find_first();x<=size_t(n);x=out._Find_next(x))if((anc[x]&~out).any())return false;
 return true;
}
bool frame(Row*rows,const Plan&a,const B&L,const B&H,int p,int q){
 if((L&~H).any()||L.count()!=size_t(p)||H.count()!=size_t(q))return false;
 int type[N]={},scope[N]={},at[N]={};int baseO[3]={};
 for(int i=1;i<=n;++i){
    const int x=a.a[i],old=(i>p)+(i>q),fresh=L[x]?0:H[x]?1:2;
    type[x]=old;scope[x]=fresh;auto& layer=rows[fresh];
    layer.t[old].push_back(x);at[x]=layer.t[old].size();baseO[fresh]+=V[x].o;
 }
 for(int u=0;u<3;++u){
    Row& g=rows[u];
    g.past=u==0?0:u==1?p:q;g.head=u==0?0:baseO[0]+(u==2?baseO[1]:0);
    ll state=1;for(int j=0;j<3;++j){g.s[j]=g.t[j].size();state*=g.s[j]+1;}
    if(state>84000){++skips;return false;}
    for(int k=0;k<3;++k)for(int i=1;i<=g.s[k];++i){
       const int x=g.t[k][i-1];g.sum[k][i]=g.sum[k][i-1]+V[x].o;
       for(int y:V[x].pre){
          if(scope[y]>u)return false;
          if(scope[y]==u){
             if(type[y]==k&&at[y]>=i)return false;
             if(type[y]!=k)g.need[k][i][type[y]]=max(g.need[k][i][type[y]],at[y]);
          }
       }
    }
 }
 return true;
}
bool shape(const Plan&q){
 B seen;
 for(int i=1;i<=n;++i){int x=q.a[i];if(x<1||x>n||seen[x]||V[x].l>i||V[x].r<i||(anc[x]&~seen).any())return false;seen.set(x);}
 return q.c<=::B;
}
bool solve(Plan&out,const Row* rows,const Plan&a,int kind,double end){
 vector<Link> trace;vector<Walk> entry{{Cbase,Q,0,-1,0}};
 const double quality=max(1,a.g),risk=quality*.000002,fee=quality*invB*(kind==1?.65:2.8);
 auto key=[&](const Walk&x){return x.g-risk*x.r-fee*x.c;};
 for(int u=0;u<3;++u){
    const auto&g=rows[u];int A=g.s[0],B0=g.s[1],C=g.s[2];
    const int stride[3]={(B0+1)*(C+1),C+1,1};
    vector<array<Walk,3>> d((A+1)*stride[0]);
    int moves=0;
    auto relax=[&](int i,int j,int k,int id,const Walk&a){
       const int pos[3]={i,j,k};const int slot=g.past+i+j+k+1;
       const ll prefix=ll(g.head)+g.sum[0][i]+g.sum[1][j]+g.sum[2][k];
       for(int s=0;s<3;++s)if(pos[s]<g.s[s]){
          int x=g.t[s][pos[s]],at=pos[s]+1;
          if(V[x].l>slot||V[x].r<slot||g.need[s][at][0]>i||g.need[s][at][1]>j||g.need[s][at][2]>k)continue;
          const auto e=E[a.last][x];Walk z{a.c+prefix*V[x].p,a.g+e.g,a.r+e.e,a.path,x};auto& b=d[id+stride[s]][s];
          if(b.c>=(1LL<<61)||(kind==0?(z.c<b.c||(z.c==b.c&&z.g-risk*z.r>b.g-risk*b.r)):key(z)>key(b)+1.e-9)){
             z.path=trace.size();trace.push_back({a.path,x});b=z;
          }
       }
    };
    for(const auto& h:entry)relax(0,0,0,0,h);
    for(int i=0;i<=A;++i)for(int j=0;j<=B0;++j)for(int k=0;k<=C;++k){
       int id=i*stride[0]+j*stride[1]+k;
       if(!(++moves&255)&&(cpu()>=end||trace.size()>300000))return false;
       if(!id)continue;
       for(const auto& t:d[id])if(t.c<(1LL<<61)){++steps;relax(i,j,k,id,t);}
    }
    entry.clear();for(const auto& z:d.back())if(z.c<(1LL<<61))entry.push_back(z);
    if(entry.empty())return false;
 }
 ++full;
 const Walk* ready=nullptr;double opt=-1e90;
 for(const auto& h:entry){
    if(h.c>::B)continue;
    const double z=(h.g==0&&n>1?-60.:log(double(max(1,h.g))))-h.c*invB-.000002*h.r;
    if(z>opt+1.e-13){opt=z;ready=&h;}
 }
 if(!ready)return false;
 for(int p=n,j=ready->path;p;--p){if(j<0)return false;out.a[p]=trace[j].x;j=trace[j].prev;}
 out.assess();return out.c==ready->c&&out.g==ready->g&&out.e==ready->r&&shape(out);
}
bool decode(Plan&out,const Plan&a,const B&L,const B&H,int p,int q,double end){
 const double start=cpu();if(start+.002>=end)return false;++calls;
 Row rows[3];
 if(!frame(rows,a,L,H,p,q))return false;++built;
 bool good=false;double top=-1e90;
 for(int arm=0;arm<3&&cpu()+.001<end;++arm){
   Plan r;
   if(solve(r,rows,a,arm,min(end,cpu()+.011))&&r.value()>top+1.e-13){
      ++valid;top=r.value();out=r;good=true;
   }
 }
 total+=cpu()-start;return good;
}
bool generate(Plan&out,const Plan&a,const Plan&other,double end,int&left,int&right){
 const double start=cpu();
 if(n<42||start+.017>=end)return false;
 vector<pair<int,int>> cuts;
 for(auto [f,g]:vector<pair<double,double>>{{.29,.66},{.22,.68},{.34,.72},{.32,.58}})cuts.emplace_back(lround(f*n),lround(g*n));
 for(int i=1;i<=n&&cuts.size()<8;++i)if(V[i].l==V[i].r&&V[i].l>=n*.18&&V[i].l<n*.45)
    for(int j=1;j<=n&&cuts.size()<8;++j)if(V[j].l==V[j].r&&V[j].l>=n*.55&&V[j].l<n*.82)cuts.emplace_back(V[i].l-1,V[j].l-1);
 bool found=false;double top=-1e90;
 for(auto [p,q]:cuts){
    if(cpu()+.009>=end)break;
    const B oldL=OrthogonalIdeal::prefix(a,p),refL=oldL|OrthogonalIdeal::prefix(other,p);
    const B oldH=OrthogonalIdeal::prefix(a,q),refH=oldH|OrthogonalIdeal::prefix(other,q);
    vector<pair<double,int>> low,high;
    auto fill=[&](auto& dest,int pos,int end,const B& now,const B& known){
       for(int i=pos+1;i<=end;++i){
          int x=a.a[i];if(known[x]||V[x].l>pos)continue;
          int k=(anc[x]&~now).count()+1;if(k>10)continue;
          double v=log1p(i-pos)+.93*max(E[a.a[pos]][x].g,E[x][a.a[pos+1]].g)/1e5+.14*k;
          dest.emplace_back(-v,x);
       }
       sort(dest.begin(),dest.end());if(dest.size()>3)dest.resize(3);
    };
    fill(low,p,q,oldL,refL);fill(high,q,n,oldH,refH);
    int tried=0;
    for(auto [unused,x]:low)for(auto [otherVal,y]:high){
       if(tried>=5||cpu()+.003>=end)break;
       B l,h;++hints;
       if(!OrthogonalIdeal::ideal(a,p,x,tried&1,l)||!addB(a,q,y,l|oldL,h))continue;
       ++tried;++plans;
       Plan z;if(!decode(z,a,l,h,p,q,min(end,cpu()+.009)))continue;
       const double aim=z.value()+.0013*min(20,int((l^oldL).count())+int((h^oldH).count()));
       if(aim>top){top=aim;out=z;found=true;left=p;right=q;}
    }
 }
 if(!found)++earlyNone;
 return found;
}
}
