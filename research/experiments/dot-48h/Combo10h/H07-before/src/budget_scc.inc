namespace BudgetSCC {
using Set=bitset<N>;
struct Fenwick{
 int n=0,c[N]={};ll s[N]={},v[N]={};
 void add(int i,int qty){for(int j=i;j<=n;j+=j&-j){c[j]+=qty;s[j]+=v[i]*qty;}}
 ll low(int k){int at=0;ll sum=0;if(k==0)return 0;
   for(int stride=512;stride;stride>>=1){int j=at+stride;if(j<=n&&c[j]<k)at=j,k-=c[j],sum+=s[j];}
   return sum+k*v[at+1];
 }
};
struct Domain{
 Set slot[N];int comp[N]={},size[N]={},components=0,scatter=0,largest=0;
 int windows=0,kept=0,shock=0,conflicting=0,obvious=0,complete=0;
};
int counts,removed,big,small,sup,pathLabels,globalScc,spaceOriginal,spaceRemaining,maxPacked,moneyRest;
double paid;
bool project(Domain&s,const Plan&base,double end,int mode){
 const double st=cpu();ll global=Cbase,incident[N]={};
 for(int x=1;x<=n;++x){
    if(!(x&15)&&cpu()>=end)return false;
    for(int y=x+1;y<=n;++y){
       const ll a=ll(V[x].o)*V[y].p,b=ll(V[y].o)*V[x].p;
       const ll c=anc[y][x]||V[x].r<V[y].l?a:anc[x][y]||V[y].r<V[x].l?b:min(a,b);
       global+=c;incident[x]+=c;incident[y]+=c;
    }
 }
 for(int x=1;x<=n;++x){
    if(cpu()>=end)return false;
    int lo=V[x].l,hi=V[x].r;
    s.windows+=hi-lo+1;
    if(lo==hi){s.slot[x].set(lo);++s.kept;continue;}
    if(!mode){for(int t=lo;t<=hi;++t)s.slot[x].set(t);s.kept+=hi-lo+1;continue;}
    vector<pair<ll,int>> terms;
    int record[N]={},which[N]={};Fenwick F;F.n=n-1;
    ll baseFee=global-incident[x];
    for(int y=1;y<=n;++y)if(y!=x){
       const ll first=ll(V[y].o)*V[x].p,second=ll(V[x].o)*V[y].p;
       baseFee+=second;terms.emplace_back(first-second,y);
    }
    sort(terms.begin(),terms.end());for(int i=0;i<n-1;++i){record[terms[i].second]=i+1;F.v[i+1]=terms[i].first;}
    int fixed=0,opt=0,conflict=0;ll sumFixed=0;
    auto calc=[&](int y,int t){
       int a=anc[x][y]||V[y].r<=t,b=desc[x][y]||V[y].l>=t;
       return a&&b?3:a?1:b?2:0;
    };
    auto update=[&](int z,int y,int d){
       int i=record[y];if(z==0){F.add(i,d);opt+=d;}else if(z==1){fixed+=d;sumFixed+=d*F.v[i];}else if(z==3)conflict+=d;
    };
    int events[N]={},linked[2*N]={},person[2*N]={},num=0,mark[N]={};
    auto event=[&](int t,int y){if(t<=lo||t>hi)return;person[++num]=y;linked[num]=events[t];events[t]=num;};
    for(int y=1;y<=n;++y)if(y!=x){int z=calc(y,lo);which[y]=z;update(z,y,1);event(V[y].l+1,y);event(V[y].r,y);}
    for(int t=lo;t<=hi;++t){
       for(int at=events[t];at;at=linked[at]){
          int y=person[at];if(mark[y]==t)continue;mark[y]=t;const int z=calc(y,t);
          if(z!=which[y]){update(which[y],y,-1);update(z,y,1);which[y]=z;}
       }
       const int want=t-1-fixed;
       if(conflict||want<0||want>opt){++s.conflicting;continue;}
       if(baseFee+sumFixed+F.low(want)>B){++s.shock;continue;}
       s.slot[x].set(t);++s.kept;
    }
 }
 for(int i=1;i<=n;++i)if(!s.slot[base.a[i]][i])return false;
 s.complete=1;paid+=cpu()-st;return true;
}
bool components(Domain&d,const Plan&base,double end){
 int id[N]={},low[N]={},stack[N]={},in[N]={},seq=0,cnt=0;
 auto tarjan=[&](auto&&self,int x)->void{
   id[x]=low[x]=++seq;in[x]=1;stack[cnt++]=x;
   const auto& neighbors=d.slot[base.a[x]];
   for(int i=1;i<=n;++i)if(i!=x&&neighbors[i]){
      if(!id[i]){self(self,i);low[x]=min(low[x],low[i]);}
      else if(in[i])low[x]=min(low[x],id[i]);
   }
   if(low[x]==id[x]){int i=0,group=++d.components;
       do{i=stack[--cnt];in[i]=0;d.comp[i]=group;++d.size[group];}while(i!=x);
   }
 };
 for(int i=1;i<=n;++i){if(cpu()>=end)return false;if(!id[i])tarjan(tarjan,i);}
 vector<Set> allowed(d.components+1);
 int start[N]={},finish[N]={};
 for(int i=1;i<=n;++i){int g=d.comp[i];allowed[g].set(i);if(!start[g])start[g]=i;finish[g]=i;}
 int rest=0;
 for(int i=1;i<=d.components;++i){d.largest=max(d.largest,d.size[i]);d.scatter+=finish[i]-start[i]+1!=d.size[i];}
 for(int i=1;i<=n;++i){auto& z=d.slot[base.a[i]];z&=allowed[d.comp[i]];rest+=z.count();}
 d.obvious=d.kept-rest;d.kept=rest;
 return cpu()<end;
}
}
