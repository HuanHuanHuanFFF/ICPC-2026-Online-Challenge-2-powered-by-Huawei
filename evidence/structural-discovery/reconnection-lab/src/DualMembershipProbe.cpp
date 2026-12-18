#include "MembershipPipeline.hpp"
#include "ThresholdMembership.hpp"
#include "ThresholdFace.hpp"
#include <fstream>
using namespace std;
using namespace membership_pipeline;
int main(int argc,char**argv){
 if(argc<2||argc>3)return 2;string_view mode=argc==3?string_view(argv[2]):string_view();
 bool face=mode=="fixture-face"||mode=="face-audit";
 bool plant_cut=mode=="fixture-cuts"||mode=="fixture-face";
 bool cuts=mode=="cut-audit"||mode=="face-audit"||plant_cut;
 bool fixture=argc==3&&(plant_cut||!cuts);
 ownedprobe::Input g;g.load(cin);ifstream f(argv[1]);int p,id=0,n=g.n;
 while(f>>p){
  vector<int>A(n);for(int&x:A)f>>x;if(!f||ownedprobe::full(g,A).reason)return 3;
  auto old=ownedprobe::full(g,A);
  auto R=fixture?vector<Request>{}:ports(g,A,2);
  for(int size=fixture?0:1;size<=(fixture?0:2);++size){
   int proof=0;auto used=span<const Request>(R).first(min<int>(size,R.size()));
   auto T=support(g,A,used,proof,fixture);
   Menu W;if(!T.empty())W=menu(g,A,T,used,fixture);
   vector<int> ty;for(int j=0;j<int(T.size());++j)ty.push_back(p&&j<int(T.size())/4*4?(j/2)&1:j&1);
   for(int arm=fixture?(plant_cut?3:2):0;arm<4;++arm){
    if(fixture&&!plant_cut&&arm>2)break;
    dual_membership::Result q;threshold_membership::Stage cut;threshold_face::Log faceLog;
    if(W.ok){
     if(arm==0){if(!W.v.reason)q.ok=true,q.V=W.raw,q.U=A,q.u=old,q.v=W.v;}
     else{
      dual_membership::Frame F(g,A,T,ty,W.cost,fixture?0:1,fixture?0:1);
      assert(F.ok);
      if(arm==1&&!cuts)for(int j=0;j<int(T.size());++j)F.seed.colour[j]=1<<ty[j];
      clock_t end=clock()+clock_t(CLOCKS_PER_SEC*(fixture?1.20:cuts?.073:.050));
      if(face&&arm==3){
       clock_t faceEnd=std::min(end,clock()+clock_t(CLOCKS_PER_SEC*(fixture?.42:.031)));
       faceLog=threshold_face::prune(F,2,[&]{return clock()>=faceEnd;});
      }
      if(cuts&&arm==3&&faceLog.possible){
       cut=threshold_membership::generate(F,plant_cut?9:7,5,plant_cut?I(256)*old.g:max(1,old.g),[&]{return clock()>=end;});
       q=std::move(cut.out);
       if(!q.ok&&!cut.infeasibleFloor&&clock()<end)q=F.solve(88,6,13000,[&]{return clock()>=end;},true,true);
       if(!q.ok&&cut.exhausted)q.complete=false;
      }else if(faceLog.possible)q=F.solve(fixture?450:88,!cuts&&arm==3?1:6,fixture?26000:13000,[&]{return clock()>=end;},cuts&&arm==2);
     }
    }
    int U=0,V=0,newer=0;
    auto&k=q.log;
    if(q.ok){
     vector<int>s(n+1);
     for(int j=0;j<n;++j){if(j+1<n)s[A[j]]=A[j+1];U+=A[j]!=q.U[j];V+=A[j]!=q.V[j];}
     for(int j=0;j+1<n;++j)newer+=s[q.V[j]]!=q.V[j+1];
     for(auto[x,y,t,p]:used)assert(q.V[t-1]==x&&q.V[t]==y);
     for(int j=0;j<n;++j)cout<<q.V[j]<<(j+1==n?'\n':' ');
    }else cout<<"none\n";
    cerr<<setprecision(16)<<"DMF "<<id<<" "<<size<<" "<<arm<<" pool "<<T.size()<<" got "<<q.ok<<" exact "<<q.complete
      <<" request "<<used.size()<<" release "<<proof<<" rawReason "<<(W.ok?W.v.reason:9)
      <<" rawC "<<W.v.c<<" Cv "<<q.v.c<<" Cu "<<q.u.c<<" B "<<g.B<<" moves "<<V<<" Umoves "<<U<<" fresh "<<newer
      <<" sn "<<q.v.val(g)<<" su "<<q.u.val(g)<<" old "<<old.val(g)
      <<" nodes "<<k.nodes<<" aug "<<k.augment<<" climb "<<k.raisedLB<<" split "<<k.parts<<" rootClash "<<k.rootClash
      <<" rootFloor "<<k.firstLB<<" betterFloor "<<k.rootLB<<" uD "<<k.uDAG<<" vD "<<k.vDAG<<" ub "<<k.uMoney<<" vb "<<k.vMoney
      <<" planes "<<k.thresholdBuilt<<" shorter "<<k.thresholdBetter<<" planeInfeasible "<<k.thresholdInfeasible<<" releasedCells "<<k.thresholdCells
      <<" pricingPlanes "<<cut.learned<<" repriced "<<cut.recognized<<" inferredClosed "<<cut.whole<<" failedCuts "<<cut.failed.size()
      <<" faceAllowed "<<faceLog.possible<<" faceClosed "<<faceLog.complete<<" clipped "<<faceLog.blocked<<" trueArcs "<<faceLog.precedences
      <<" uSlack "<<faceLog.floatSlack[0]<<" vSlack "<<faceLog.floatSlack[1]<<"\n";
    cerr<<"DMFSLOTS";for(int j=0;j<int(T.size());++j)cerr<<" "<<T[j]<<":"<<ty[j];cerr<<"\n";
    for(auto[x,y,t,w]:used)cerr<<"DMFCONTACT "<<x<<" "<<y<<" "<<t<<"\n";
    if(q.ok){cerr<<"DMFIRST";for(int x:q.U)cerr<<" "<<x;cerr<<"\n";}
    if(fixture&&(!q.ok||!q.complete||V<245||U<120||q.v.c!=g.B||q.v.val(g)<old.val(g)+4))return 7;
    if(plant_cut&&(W.v.reason!=4||(face?!faceLog.blocked:(!cut.learned||cut.bestExcess<=0))))return 8;
   }
  }
  ++id;
 }
 return !id;
}
