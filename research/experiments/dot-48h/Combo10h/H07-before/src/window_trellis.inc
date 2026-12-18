namespace WindowTrellis {
int validSmall,packed,skipped,spaceCount,covered,collapsed,certKept,certWindows,compMax,improvement,whole,bandMode;
double prepPaid,findPaid;
bool run(Plan& out,const Plan& root,int w,int cap,int policy,double end){
 const double start=cpu();if(n<20||start+.014>end)return false;
 if(policy<0){
   SlotTrellis::Fixture f;const int band=min(4,-policy);
   if(2*band+1>w||2*band+1>SlotTrellis::H)return false;
   for(int t=1;t<=n;++t){int x=root.a[t];f.lo[x]=max({1,t-band,V[x].l});f.hi[x]=min({n,t+band,V[x].r});
      for(int j=f.lo[x];j<=f.hi[x];++j)f.slots[j][f.count[j]++]=x;
   }
   ++bandMode;bool ok=SlotTrellis::solve(out,root,f,w,cap,end);findPaid+=cpu()-start;if(ok)++improvement;return ok;
 }
 BudgetSCC::Domain d;
 if(!BudgetSCC::project(d,root,min(end-.004,start+.084),policy)||!BudgetSCC::components(d,root,min(end-.004,start+.087)))return false;
 prepPaid+=cpu()-start;
 certKept=d.kept;certWindows=d.windows;compMax=d.largest;
 SlotTrellis::Fixture f;
 int widths[N]={},left[N]={},right[N]={};vector<int> groups[N];
 for(int i=1;i<=n;++i){const int x=root.a[i];f.lo[x]=f.hi[x]=i;f.slots[i][0]=x;f.count[i]=1;widths[i]=1;
   groups[d.comp[i]].push_back(i);
   left[x]=d.slot[x]._Find_first();right[x]=left[x];
   for(size_t j=d.slot[x]._Find_next(left[x]);j<=size_t(n);j=d.slot[x]._Find_next(j))right[x]=int(j);
 }
 auto fits=[&](){
   int span[N]={},slot[N]={};
   for(int x=1;x<=n;++x){
     ++span[left[x]];--span[right[x]+1];
     for(size_t j=d.slot[x]._Find_first();j<=size_t(n);j=d.slot[x]._Find_next(j))++slot[j];
   }
   for(int i=1,q=0;i<=n;++i){q+=span[i];if(q>w||slot[i]>SlotTrellis::H)return false;}
   return true;
 };
 if(fits()){
    ++whole;covered=n;
    for(int t=1;t<=n;++t){
      int x=root.a[t];f.lo[x]=left[x];f.hi[x]=right[x];
      for(size_t j=d.slot[x]._Find_first();j<=size_t(n);j=d.slot[x]._Find_next(j))if(int(j)!=t)f.slots[j][f.count[j]++]=x,++spaceCount;
    }
    double k=cpu();bool v=SlotTrellis::solve(out,root,f,w,cap,end);findPaid+=cpu()-k;if(v)++improvement;return v;
 }
 vector<pair<double,int>> merit;
 for(int k=1;k<=d.components;++k){
   if(d.size[k]<2||d.size[k]>SlotTrellis::H)continue;++validSmall;
   ll span=0;int edges=0;double q=0.;
   for(int t:groups[k]){
     const int x=root.a[t];span+=right[x]-left[x];edges+=d.slot[x].count();
     auto old=E[root.a[t-1]][x]+E[x][root.a[t+1]];
     for(size_t j=d.slot[x]._Find_first();j<=size_t(n);j=d.slot[x]._Find_next(j))if(int(j)!=t){
       auto v=E[root.a[j-1]][x]+E[x][root.a[j+1]];q=max(q,double(v.g-old.g));
     }
   }
   merit.emplace_back(-1e-4*q-.31*edges+0.3*span/max(1,n),k);
 }
 sort(merit.begin(),merit.end());
 for(auto [_,k]:merit){
   if(cpu()>=end)break;
   int delta[N]={};
   for(int t:groups[k]){int x=root.a[t];++delta[left[x]];--delta[t];++delta[t+1];--delta[right[x]+1];}
   bool good=true;
   for(int i=1,z=0;i<=n;++i){z+=delta[i];if(widths[i]+z>w){good=false;break;}}
   if(!good){++skipped;continue;}
   ++packed;covered+=groups[k].size();
   for(int i=1,z=0;i<=n;++i){z+=delta[i];widths[i]+=z;}
   for(int t:groups[k]){
     int x=root.a[t];f.lo[x]=left[x];f.hi[x]=right[x];
     for(size_t j=d.slot[x]._Find_first();j<=size_t(n);j=d.slot[x]._Find_next(j))if(int(j)!=t){
        f.slots[j][f.count[j]++]=x;++spaceCount;
     }
   }
 }
 if(!packed||covered<n/14){
   ++bandMode;
   const int k=min(3,(w-1)/2);
   if(cpu()+.007>=end||k<1)return false;
   f=SlotTrellis::Fixture{};spaceCount=0;covered=n;
   for(int t=1;t<=n;++t){int x=root.a[t];f.lo[x]=n;f.hi[x]=0;
      for(int j=max(1,t-k);j<=min(n,t+k);++j)if(d.slot[x][j]){
         f.lo[x]=min(f.lo[x],j);f.hi[x]=max(f.hi[x],j);
         f.slots[j][f.count[j]++]=x;spaceCount+=j!=t;
      }
   }
 }
 const double ask=cpu();const bool ok=SlotTrellis::solve(out,root,f,w,cap,end);
 findPaid+=cpu()-ask;if(ok)++improvement;return ok;
}
}
