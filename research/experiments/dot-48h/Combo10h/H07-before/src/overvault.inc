namespace Overvault {
int stages,walks,promoted,generated,overs,quotients,overAdopt,geometryDrop,splitRoots,takeovers;
double peak,elapsed,overrun;
bool geometry(const Plan&a){
 bitset<N> seen;
 for(int p=1;p<=n;++p){
    const int x=a.a[p];
    if(x<1||x>n||seen[x]||V[x].l>p||V[x].r<p||(anc[x]&~seen).any())return false;
    seen.set(x);
 }
 return true;
}
double tilt(const Plan&a,double fee){
 return (a.g==0&&n>1?-60.:log(double(max(1,a.g))))-fee*a.c*invB-.000002*a.e;
}
int dist(const Plan&a,const Plan&b){int d=0;for(int i=1;i<=n;++i)d+=a.a[i]!=b.a[i];return d;}
bool tryStage(Plan& out,const Plan&a,const Plan&thrift,double end){
 const double start=cpu();if(start+.019>=end||n<8||a.c>B)return false;
 Plan restore=cur;const auto preserve=seed;cur=a;reset();++stages;
 // The artificial budget is internal to proposal generation. Do not change the true B.
 ll roof=B;
#ifndef OVAULT_STRICT
 roof=B+B/9+1;
#endif
 Plan ar[4];double v[4]={-1e60,-1e60,-1e60,-1e60};
 const double until=min(end-.018,start+.06);
 const double fee[]={.19,.65,.42};
 for(int outer=0;outer<3&&cpu()<until;++outer){
    ++walks;
    if(outer==1&&thrift.c<=B&&dist(a,thrift)>3){cur=thrift;reset();++splitRoots;}
    else if(outer){cur=a;reset();}
    const double beg=cpu(),stop=beg+(until-beg)/(3-outer);
    for(int block=0;cpu()<stop;++block){
       const double frac=clamp((cpu()-beg)/max(1e-6,stop-beg),0.,1.);
       const double T=max(300.,edgeScale)*(.49-.41*frac);
       for(int z=0;z<256;++z){
          Move x;
          if(!suggest(x,pick(12))||!x.ok())continue;
          x.eval();const ll nc=cur.c+x.dc;
          if(nc>roof)continue;
          const double diff=x.dx.g-max(cur.g,1000)*(.000002*x.dx.e+fee[outer]*x.dc*invB);
          if(diff<0&&diff<T*logt[rng()&65535])continue;
          x.apply();
          if((z&3)!=0)continue;
          const double ax=tilt(cur,fee[outer]);const double av=cur.value();
          if(ax>v[outer]+1e-13){ar[outer]=cur;v[outer]=ax;}
          if(cur.c<=B&&av>v[3]+1e-13){ar[3]=cur;v[3]=av;}
       }
    }
 }
 seed=preserve;cur=restore;reset();
 bool hit=false;double m=a.value();Plan keep;vector<Plan> prior;
 for(int j=0;j<4&&cpu()+.0045<end;++j){
    if(v[j]<-1e50)continue;
    Plan z=ar[j];z.assess();
    if((j==3&&z.c>B)||!geometry(z)){++geometryDrop;continue;}
    if(dist(a,z)<3&&z.value()<=m+1.e-13)continue;
    if(any_of(prior.begin(),prior.end(),[&](const auto&p){return !dist(p,z);} ))continue;
    prior.push_back(z);++generated;
    if(z.c>B)++overs,overrun=max(overrun,(z.c-B)*invB);
    if(z.c<=B&&z.value()>m+1.e-13){keep=z;m=z.value();hit=true;++takeovers;}
    for(int k=0;k<2&&cpu()+.0045<end;++k){
       const Plan& parent=k?thrift:a;if(parent.c>B||(k&&dist(a,parent)<3))continue;
       Plan q;++quotients;
       if(CycleQuotient::run(q,parent,z,min(end,cpu()+.011),true)&&q.value()>m+1.e-13){
           hit=true;m=q.value();keep=q;if(z.c>B)++overAdopt;
       }
    }
 }
 if(hit){out=keep;peak=max(peak,m-a.value());++promoted;}
 elapsed+=cpu()-start;return hit;
}
}
