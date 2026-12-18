namespace MacroDraft {
constexpr int K=MacroAffine::K;
struct Seed{MacroAffine::Lease l;array<int,K> order{};Plan initial,origin;int anchor=-1,span=0,count=0;};
int offered,made,entered,below,tries,accepted,improved,heldShape,winning,novelWins,movedMax,depthMax,polished;
double initialLoss,preGain,afterGain,spent;
bool start(Seed&out,const Plan&a,double stop){
 if(n<32||cpu()+.001>=stop)return false;
 ++offered;AffineLease::Cursor C(a);double top=-1e90;bool yes=false;
 for(int len:{2,3,4,6,8,10}){
    if(cpu()+.0014>=stop)break;
    auto pool=MacroAffine::extract(a,len,C);
    for(int s=0;s<3&&cpu()+.0011<stop;++s){
       auto selected=MacroAffine::group(pool,len,(s+len)%7);MacroAffine::Lease box;
       if(!box.make(a,move(selected))||box.h.nK<3)continue;
       auto offer=[&](const int to[]){
          int pos=-1,bestDepth=0,moved=0;
          for(int j=0;j<box.h.nK;++j)if(to[j]!=j){
             ++moved;int d=abs(box.node[j].p-box.node[to[j]].p);
             if(d>bestDepth)bestDepth=d,pos=j;
          }
          if(moved<3||bestDepth<max(8,n/14))return;
          Plan q;if(!box.dispatch(q,a,to))return;
          const double z=q.value();
          if(z>top+1.e-13){
             top=z;yes=true;out.l=box;out.initial=q;out.origin=a;
             copy(to,to+box.h.nK,out.order.begin());out.anchor=pos;out.span=bestDepth;out.count=moved*len;
          }
       };
       int to[K];for(int mode:{1,2,0,4})if(cpu()+.00055<stop&&box.h.linear(to,max(1,a.g),mode,stop))offer(to);
       if((s+len)%2&&cpu()+.0016<stop){
          ForcedProjection::Atlas atlas;
          const double end=min(stop,cpu()+.0037);double regret;int size;
          if(atlas.init(box.h,2,max(1,a.g),end)){
             vector<pair<double,pair<int,int>>> arc;
             for(int i=0;i<box.h.nK;++i)for(int j=0;j<box.h.nK;++j)if(j!=atlas.from[i]&&box.h.can[i][j]
                       &&abs(box.node[i].p-box.node[j].p)>=max(8,n/14)){
                int k=atlas.at[j];
                if(atlas.cost[i][k]<1.e80&&atlas.next[k][i]>=0)
                   arc.push_back({atlas.cost[i][k]+atlas.d[k][i],{i,j}});
             }
             sort(arc.begin(),arc.end());
             for(int i=0;i<min(12,int(arc.size()))&&cpu()<end;++i){
                auto [x,y]=arc[i].second;
                if(atlas.force(x,y,to,regret,size))offer(to);
             }
          }
       }
    }
 }
 if(yes){++made;movedMax=max(movedMax,out.count);depthMax=max(depthMax,out.span);}
 return yes;
}
struct Grad{ll c;int g,r;};
double value(Grad x){return (x.g==0&&n>1?-60.:log(double(max(1,x.g))))-x.c*invB-.000002*x.r;}
bool delta(const MacroAffine::Lease& x,const array<int,K>& to,const array<int,K>& nxt,const bitset<K>& moved,Grad& d){
 d={};
 for(int i=0;i<x.h.nK;++i)if(moved[i]){
    const int j=nxt[i],q=to[i];if(!x.h.can[i][j])return false;
    d.c+=x.h.F[i][j]-x.h.F[i][q];d.g+=x.h.G[i][j]-x.h.G[i][q];d.r+=x.h.R[i][j]-x.h.R[i][q];
 }
 if(!x.h.exact())for(int i=0;i<x.h.nK;++i)for(int j=i+1;j<x.h.nK;++j){
    if(!(moved[i]||moved[j]))continue;
    d.c+=(int(to[i]>to[j])-int(nxt[i]>nxt[j]))*x.h.ex[i][j];
 }
 return true;
}
bool optimize(Plan&out,const Seed&s,double stop){
 out=s.initial;const double begin=cpu();
 vector<int> ids;for(int j=0;j<s.l.h.nK;++j)if(j!=s.anchor)ids.push_back(j);
 if(ids.size()<2||stop<=begin)return false;
 auto cur=s.order,champ=cur;
 Grad g{s.initial.c,s.initial.g,s.initial.e},win=g;
 double cv=value(g),mark=cv;
 for(int iteration=0;iteration<163840;++iteration){
    const double now=cpu();if((iteration&31)==0&&now>=stop)break;
    const double f=clamp((now-begin)/max(.0001,stop-begin),0.,1.);
    const double T=.0023*(1.-f)*(.98-f)+.000098;
    int a=ids[pick(ids.size())],b=ids[pick(ids.size())],c=ids[pick(ids.size())];
    if(a==b)continue;
    array<int,K> to=cur;bitset<K> changed;changed.set(a);changed.set(b);
    if(c!=a&&c!=b&&(rng()&7)==0){to[a]=cur[b];to[b]=cur[c];to[c]=cur[a];changed.set(c);}
    else swap(to[a],to[b]);
    Grad d;++tries;if(!delta(s.l,cur,to,changed,d)||g.c+d.c>B)continue;
    Grad h{g.c+d.c,g.g+d.g,g.r+d.r};
    double v=value(h);
    if(v<cv&&v-cv<T*logt[rng()&65535])continue;
    cur=to;g=h;cv=v;++accepted;
    if(cv>mark+1.e-13){mark=cv;win=g;champ=cur;}
 }
 if(mark<=s.initial.value()+1.e-13)return false;
 Plan q;if(!s.l.dispatch(q,s.origin,champ.data()))return false;
 if(q.c!=win.c||q.g!=win.g||q.e!=win.r)return false;
 out=q;++polished;preGain=max(preGain,mark-s.initial.value());return true;
}
void run(){
 const double begin=cpu(),end=min(LIMIT-.66,begin+.63);
 if(begin+.24>=end)return;
 Seed s;
 if(!start(s,best,min(begin+.057,end-.22)))return;
 Plan q;double now=cpu();optimize(q,s,min(now+.055,end-.19));
 now=cpu();
 cur=best;reset();anneal(now,now+.395*(end-now),false);
 const Plan parked=best;
 ++entered;below+=q.value()<parked.value();initialLoss=min(initialLoss,q.value()-parked.value());
#if defined MACRO_DRAFT_ORIGIN
 q=parked;
#elif defined MACRO_DRAFT_RAW
 q=s.initial;
#endif
 cur=best=q;bestVal=q.value();reset();
 anneal(cpu(),end,false);
 const int source=s.l.node[s.anchor].p,dest=s.l.node[s.order[s.anchor]].p;
 bool intact=true;
 for(int j=0;j<s.l.len;++j)intact&=best.a[dest+j]==s.origin.a[source+j];
 heldShape+=intact;
 if(bestVal>parked.value()+1.e-13){
    ++winning;novelWins+=intact;afterGain=max(afterGain,bestVal-parked.value());
 }else best=parked,bestVal=parked.value();
 cur=best;reset();
 spent+=cpu()-begin;
}
}
