namespace SignatureIdeal {
using Bset=bitset<N>;
struct Lit{int task,mask;bool in;double rank;};
struct Suggestion{Bset L,U;int p,num;double rank;bool forcedMixed,noSingle;};
int gates,signedPairs,compoundOnly,nobranch,geometric,returned,selectedMulti,kept;
double epoch,delta;
Bset members(const Plan&a,int p){Bset s;for(int i=1;i<=p;++i)if(a.a[i]>0&&a.a[i]<=n)s.set(a.a[i]);return s;}
bool fits(const Plan&q){
 Bset seen; if(q.c>B)return false;
 for(int i=1;i<=n;++i){int x=q.a[i];if(x<1||x>n||seen[x]||V[x].l>i||V[x].r<i||(anc[x]&~seen).any())return false;seen.set(x);}
 return true;
}
bool balanced(Bset&t,const Bset& old,const Bset&L,const Bset&U,const Plan&a,int p,int style){
 if((L&U).any()||int(L.count())>p||n-int(U.count())<p)return false;
 t=(old|L)&~U;const int num=int(t.count());
 for(int i=num;i>p;--i){
    int found=0;double best=-1e90;
    for(int j=p;j>=1;--j){int x=a.a[j];if(!t[x]||L[x]||(desc[x]&t).any())continue;
       double v=j;
       if(style){
          int low=a.a[j-1],high=a.a[j+1];
          v+=.009*(V[x].r-p)*(n-j+1)+.000003*(E[low][high].g-E[low][x].g-E[x][high].g);
       }
       if(v>best)best=v,found=x;
    }
    if(!found)return false;
    t.reset(found);
 }
 for(int i=num;i<p;++i){
    int found=0;double best=-1e90;
    for(int j=p+1;j<=n;++j){int x=a.a[j];if(t[x]||U[x]||(anc[x]&~t).any())continue;
       double v=-j;
       if(style)v+=.009*(p-V[x].l)*(j-1)+.000003*max(E[a.a[p]][x].g,E[x][a.a[p+1]].g);
       if(v>best)best=v,found=x;
    }
    if(!found)return false;
    t.set(found);
 }
 return true;
}
bool draw(Plan&out,int&cut,int&width,const Plan&a,const Plan&b,const Plan&c,double end,int fixed=0){
 if(n<26||cpu()+.006>=end)return false;
 const double start=cpu();++gates;
 vector<int>P;
 for(double f:{.18,.27,.38,.46,.50,.54,.62,.73,.81}){
   int p=clamp(int(lround(n*f)),1,n-1);if(find(P.begin(),P.end(),p)==P.end())P.push_back(p);
 }
 if(fixed>0&&fixed<n)P={fixed};
 else {
    // Interior centers of room shared by locally tight windows. No parental target is given.
    int diff[N]={},room[N]={};
    for(int x=1;x<=n;++x)if(V[x].l<V[x].r&&V[x].r-V[x].l<=n/5){
       ++diff[V[x].l];--diff[V[x].r];
    }
    vector<pair<int,int>> events;
    for(int i=1;i<n;++i)room[i]=room[i-1]+diff[i];
    for(int l=1,r;l<n;l=r+1){r=l;while(r+1<n&&room[r+1]==room[l])++r;
       if(room[l]>=2&&room[l]>=room[l-1]&&room[l]>=room[r+1])events.push_back({room[l],(l+r)/2});
    }
    sort(events.rbegin(),events.rend());int picked=0;
    for(auto [w,k]:events)if(find(P.begin(),P.end(),k)==P.end()){
       P.push_back(k);if(++picked==4)break;
    }
 }
 vector<Suggestion> options;
 for(int p:P){
    if(cpu()+.002>=end)break;
    const Bset A=members(a,p),D=members(b,p),C=members(c,p);
    Bset M,F;
    for(int x=1;x<=n;++x){
       if(V[x].r<=p){M.set(x);M|=anc[x];}
       if(V[x].l>p){F.set(x);F|=desc[x];}
    }
    vector<Lit> bank[2][8];
    for(int j=1;j<=n;++j){
       int x=a.a[j];
       for(int flag=0;flag<2;++flag){
          if((flag?F:M)[x])continue;
          int mask=(flag!=A[x])|(int(flag!=D[x])<<1)|(int(flag!=C[x])<<2);
          if(!mask)continue;
          int moved=flag?int((anc[x]&~A).count())+!A[x]:int((desc[x]&A).count())+A[x];
          if(moved>min(44,max(3,n/9)))continue;
          double adj=max(E[a.a[p]][x].g,E[x][a.a[p+1]].g)*1.e-5;
          if(!flag)adj=(E[a.a[j-1]][a.a[j+1]].g-E[a.a[j-1]][x].g-E[x][a.a[j+1]].g)*1.e-5;
          const double v=.15*log1p(abs(j-p))+.67*adj+.09*__builtin_popcount(unsigned(mask))-.025*moved;
          bank[flag][mask].push_back({x,mask,bool(flag),v});
       }
    }
    vector<Lit> cand;
    for(int flag=0;flag<2;++flag)for(int mask=1;mask<8;++mask){
       auto& k=bank[flag][mask];sort(k.begin(),k.end(),[](auto&x,auto&y){return x.rank>y.rank;});
       int count=min(3,int(k.size()));for(int i=0;i<count;++i)cand.push_back(k[i]);
    }
    const bool noSingle=bank[0][7].empty()&&bank[1][7].empty();
    auto offer=[&](const Lit*x,const Lit*y,const Lit*z){
       const int k=(y?2:1)+(z!=nullptr);
       const bool different=(y&&x->in!=y->in)||(z&&x->in!=z->in);
       Bset L=M,U=F;double vv=0;
       for(const Lit*u:{x,y,z})if(u){const int q=u->task;vv+=u->rank;
          if(u->in)L|=anc[q],L.set(q);else U|=desc[q],U.set(q);
       }
       if((L&U).any()||int(L.count())>p||n-int(U.count())<p)return;
       const int d=max((L&~A).count(),(U&A).count());
       if(d<=0||d>min(54,max(4,n/8)))return;
       double rank=vv/k+.071*min(d,10)-.024*max(d-10,0)+.15*(k>1)+.11*different+.07*noSingle;
       options.push_back({L,U,p,k,rank,different,noSingle});
    };
    for(size_t i=0;i<cand.size();++i){
       auto&x=cand[i];if(x.mask==7){offer(&x,nullptr,nullptr);continue;}
       for(size_t j=0;j<i;++j){
          auto&y=cand[j];if(y.mask==7||x.mask==y.mask||x.task==y.task)continue;
          if((x.mask|y.mask)==7){offer(&x,&y,nullptr);continue;}
          if(!noSingle)continue;
          for(size_t k=0;k<j;++k){auto&z=cand[k];
             if(z.mask==7||z.task==x.task||z.task==y.task)continue;
             if((x.mask|z.mask)==7||(y.mask|z.mask)==7)continue;
             if((x.mask|y.mask|z.mask)==7)offer(&x,&y,&z);
          }
       }
    }
 }
 sort(options.begin(),options.end(),[](const auto&x,const auto&y){return x.rank>y.rank;});
 vector<pair<int,Bset>> seen;
 int used[N]={};int evaluated=0;double incumbent=-1e90;
 for(const Suggestion& opt:options){
    if(evaluated>=12||cpu()+.0044>=end)break;
    const int p=opt.p;if(used[p]>=(fixed?12:3))continue;
#ifdef SINGLE_SIGNATURE
    if(opt.num>1)continue;
#endif
    const Bset A=members(a,p),D=members(b,p),C=members(c,p);
    Bset t;
    for(int style=0;style<2;++style){
       if(!balanced(t,A,opt.L,opt.U,a,p,style)||t==A||t==D||t==C)continue;
       if(find(seen.begin(),seen.end(),pair<int,Bset>{p,t})!=seen.end())continue;
       if(evaluated>=12||used[p]>=(fixed?12:3)||cpu()+.0042>=end)break;
       seen.emplace_back(p,t);++evaluated;++used[p];
       signedPairs+=opt.forcedMixed;compoundOnly+=opt.noSingle;
       Plan w;
       if(!IdealInterleave::run(w,a,t,p,min(end,cpu()+.0093))||!fits(w)||members(w,p)!=t)continue;
       ++geometric;double z=w.value();
       if(z>incumbent){incumbent=z;out=w;cut=p;width=opt.num;}
    }
 }
 returned+=cut>0;epoch+=cpu()-start;return cut>0;
}
void place(double start,double baseEnd){
 const double finish=min(LIMIT-.52,baseEnd+.27);
 if(finish<start+.208||n<50){anneal(start,baseEnd,false);return;}
 const Plan primary=best,low=cheap;
 anneal(start,min(start+.087,baseEnd),false);
 const Plan alternate=cur;
 Plan ordinary=best,seed;int cut=0,gw=0;
 double now=cpu();
 if(!draw(seed,cut,gw,ordinary,low,alternate,min(now+.079,finish-.12))){
    ++nobranch;anneal(cpu(),max(cpu(),baseEnd),false);return;
 }
 selectedMulti+=gw>=2;
 now=cpu();
 cur=best;reset();anneal(now,now+(finish-now)*.42,false);
 ordinary=best;
 const Bset newSet=members(seed,cut);
 cur=best=seed;bestVal=seed.value();reset();
 anneal(cpu(),max(cpu(),finish-.025),false);
 kept+=members(best,cut)==newSet;
 if(bestVal<ordinary.value())best=ordinary,bestVal=ordinary.value();
 delta=max(delta,bestVal-primary.value());
 cur=best;reset();
}
}
