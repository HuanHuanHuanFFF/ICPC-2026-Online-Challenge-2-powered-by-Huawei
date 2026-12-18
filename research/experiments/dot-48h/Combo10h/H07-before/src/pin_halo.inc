namespace PinHalo {
int calls,attempted,windows,won,oldWin,newWin;double maxGain,spent;
vector<int> choose(const Plan&a,const Plan&b,int pin,int mode){
 int rank[N],origin[N]={};bool owner[N]={};
 for(int i=1;i<=n;++i){rank[a.a[i]]=i;origin[b.a[i]]=i;}
 vector<int> travelers[2];for(int i=1;i<=n;++i)if(i!=pin&&((i<pin)!=(rank[b.a[i]]<pin))){
    owner[i]=true;travelers[i>pin].push_back(i);
 }
 if(travelers[0].empty()||travelers[1].empty())return {};
 vector<int> out;
 const double G=max(1,b.g),R=G*.000002;
 auto value=[&](int u,int v){auto e=E[u][v];return e.g-R*e.e;};
 for(int side=0;side<2;++side){
   vector<int> seat;vector<pair<double,int>> w;
   const int l=side?pin+1:1,h=side?n:pin-1;
   for(int i=l;i<=h;++i){
      int x=b.a[i];if(V[x].l==V[x].r)continue;
      int old=rank[x];
      int d=n;double z=-1e90;
      for(int k:travelers[side]){
         d=min(d,abs(k-i));
         const int y=b.a[k];
         if(V[x].l<=k&&V[x].r>=k&&V[y].l<=i&&V[y].r>=i)
            z=max({z,value(x,y),value(y,x)});
      }
      if(!owner[i]&&z<-1.e80&&d>2)continue;
      const auto current=value(b.a[i-1],x)+value(x,b.a[i+1]);
      const auto before=value(a.a[old-1],x)+value(x,a.a[old+1]);
      bool neighbor=(origin[a.a[old-1]]==i-1||origin[a.a[old+1]]==i+1);
      double t=(z<-1.e80?0.:z)*.53-current*.26+max(0.,before-current)*.31;
      t-=(mode==1?630.:1900.)*d;
      if(mode==2)t=.035*t+((i*7967+(i/7)*983+pin*1071)%709)*98.-570.*d;
      if(owner[i])t+=(mode==1?24500.:60000.);
      if(!neighbor)t+=7000.;
      w.emplace_back(-t,i);
   }
   sort(w.begin(),w.end());
   const int k=min<int>(4+(side==mode%2),w.size());
   if(k<2)return {};
   for(int j=0;j<k;++j)out.push_back(w[j].second);
 }
 sort(out.begin(),out.end());return out;
}
bool run(Plan&out,const Plan&a,const Plan&b,int pin,double end){
 const double start=cpu();if(pin<3||pin>n-2||end-start<.009)return false;
 ++calls;Plan best=b;bool good=false;
 for(int i=0;i<3&&cpu()+.003<end;++i){
   auto places=choose(a,b,pin,i);if(places.size()<4)continue;
   ++attempted;++windows;Plan v;
   if(PairIsland::solve(v,b,places,min(end,cpu()+.016),20,1,pin)&&v.value()>best.value()+1.e-13){
      best=v;++won;good=true;
   }
 }
 spent+=cpu()-start;
 if(!good)return false;
 out=best;maxGain=max(maxGain,best.value()-b.value());return true;
}
}
