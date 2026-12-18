namespace CurveMoments {
using MomentPairs::View;using MomentPairs::Trio;using MomentPairs::Duo;
struct Bin{int l,r;};
int cuts,steps,valid,exactFar,exactCross,fitted,accepted,checkFail,maxSpan,widthO,widthP;
double gain,spend;
bool apply(Plan&best,const Plan&a,const View&v,int cut,const Duo&x,const Duo&y,ll P0,ll O0){
 const ll dO=y.O-x.O,dP=y.P-x.P;
 const bool same=(O0+dO)*(P0-dP)==O0*P0;
 ++steps;
 const array<int,4> p{x.i,x.j,y.i,y.j};
 if(!v.joint(p))return false;
 exactCross+=same;exactFar+=same&&(abs(dO)>2900||abs(dP)>600);
 bool changed=false;
 for(int f:{0,1})for(int g:{0,1}){
    const array<int,4> q{a.a[p[2+f]],a.a[p[3-f]],a.a[p[g]],a.a[p[1-g]]};
    if(!v.fit(p,q))continue;
    ++fitted;const Trio t=v.delta(p,q);
    if(a.c+t.c>B)continue;++valid;
    const double w=MomentPairs::val(a.c+t.c,a.g+t.g,a.e+t.r);
    if(w<=best.value()+1.e-13)continue;
    Plan z=a;for(int k=0;k<4;++k)z.a[p[k]]=q[k];z.assess();
    if(z.c!=a.c+t.c||z.g!=a.g+t.g||z.e!=a.e+t.r||!AffineLease::validate(z)){++checkFail;continue;}
    best=z;++accepted;changed=true;maxSpan=max(maxSpan,y.i-x.j);
    widthO=max(widthO,int(abs(dO)));widthP=max(widthP,int(abs(dP)));
 }
 return changed;
}
bool run(Plan&out,const Plan&a,double end){
 if(n<30||cpu()+.001>=end)return false;
 const View view(a);double start=cpu();Plan best=a;
 constexpr int RES=1950;
 for(double m:{.50,.37,.63,.24,.76,.45,.55}){
    if(cpu()+.001>=end)break;
    const int cut=clamp(int(round(m*n)),1,n-1);
    const ll O0=view.O[cut],P0=view.P[n]-view.P[cut],target=O0*P0;
    if(O0<=0||P0<=0)continue;
    auto L=MomentPairs::eligible(view,cut,true),R=MomentPairs::eligible(view,cut,false);
    if(L.size()<2||R.size()<2)continue;++cuts;
    auto A=MomentPairs::pairs(view,L,RES,300,false),B=MomentPairs::pairs(view,R,RES,300,false);
    sort(B.begin(),B.end(),[](const Duo&x,const Duo&y){
       if(x.O/RES!=y.O/RES)return x.O/RES<y.O/RES;
       if(x.P!=y.P)return x.P<y.P;
       return x.merit>y.merit;
    });
    vector<Bin> ranges;vector<int> live;
    for(int i=0,j;i<int(B.size());i=j){
       int k=B[i].O/RES;j=i+1;while(j<int(B.size())&&B[j].O/RES==k)++j;
       ranges.push_back({i,j});live.push_back(k);
    }
    if(live.empty())continue;
    int work=0;
    for(size_t i=0;i<A.size()&&work<1600&&cpu()+.0006<end;++i){
       const Duo&x=A[i];vector<int> bins;
       auto add=[&](int mode){if(mode<0||mode>=int(live.size()))return;if(find(bins.begin(),bins.end(),mode)==bins.end())bins.push_back(mode);};
       int near=lower_bound(live.begin(),live.end(),x.O/RES)-live.begin();
       add(near);add(near-1);add(near+1);add(near-2);
       add((i*13+4)%live.size());add((i*23+live.size()/2)%live.size());
       if(i<10){add(0);add(int(live.size())-1);add(int(live.size())/2);}
       for(int idx:bins){
          auto [l,r]=ranges[idx];
          int ref=B[(l+r-1)/2].O;long long weight=O0+ref-x.O;if(weight<=0)continue;
          const double goal=x.P+P0-double(target)/weight;
          auto got=lower_bound(B.begin()+l,B.begin()+r,goal,[](const auto&x,double p){return x.P<p;});
          int s=int(got-B.begin());
          for(int j=max(l,s-2);j<min(r,s+2)&&work<1600;++j){
             const auto&y=B[j];++work;
             if(O0+y.O-x.O<=0||P0-y.P+x.P<=0)continue;
             apply(best,a,view,cut,x,y,P0,O0);
          }
       }
    }
 }
 spend+=cpu()-start;if(best.value()<=a.value()+1.e-13)return false;
 out=best;gain=max(gain,out.value()-a.value());return true;
}
}
