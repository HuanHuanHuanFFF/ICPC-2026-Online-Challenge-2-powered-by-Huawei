namespace EscortFront {
struct Trial{int x=0,at=0,how=0;ll c=0;Edge e{};double mark=-1e90;};
int calls,plans,changed,above,seeded,paidWin,farLift,choices,shifted,swapped,denied;
double seedGap,gain,seconds;
struct State{
  const Plan& base;
  Plan p;
  int pos[N],first[N],last[N],lo=1,hi;
  ll sumO[N]{},sumP[N]{};
  State(const Plan&a):base(a),p(a),hi(n){}
  void form(){
    for(int t=1;t<=n;++t){
       int x=p.a[t];pos[x]=t;sumO[t]=sumO[t-1]+V[x].o;sumP[t]=sumP[t-1]+V[x].p;
    }
    for(int x=1;x<=n;++x){
      first[x]=0;last[x]=n+1;
      for(int y:V[x].pre)first[x]=max(first[x],pos[y]);
      for(int y:V[x].suc)last[x]=min(last[x],pos[y]);
    }
  }
  Trial swapCost(int i,int j)const{
    if(i>j)swap(i,j);
    int x=p.a[i],y=p.a[j];
    ll c=ll(V[y].o-V[x].o)*(sumP[j-1]-sumP[i])+ll(V[x].p-V[y].p)*(sumO[j-1]-sumO[i])
                    +ll(V[y].o)*V[x].p-ll(V[x].o)*V[y].p;
    const Edge e=E[p.a[i-1]][y]+E[y][p.a[i+1]]+E[p.a[j-1]][x]+E[x][p.a[j+1]]
                -E[p.a[i-1]][x]-E[x][p.a[i+1]]-E[p.a[j-1]][y]-E[y][p.a[j+1]];
    return {0,0,2,c,e};
  }
  Trial slideCost(int l,int r,bool back)const{
    int x=back?p.a[l]:p.a[r],u=p.a[l-1],v=p.a[r+1];
    if(back){
       int y=p.a[l+1],w=p.a[r];ll c=ll(V[x].p)*(sumO[r]-sumO[l])-ll(V[x].o)*(sumP[r]-sumP[l]);
       Edge e=E[u][y]+E[w][x]+E[x][v]-E[u][x]-E[x][y]-E[w][v];
       return {0,0,1,c,e};
    }else{
       int y=p.a[l],w=p.a[r-1];ll c=ll(V[x].o)*(sumP[r-1]-sumP[l-1])-ll(V[x].p)*(sumO[r-1]-sumO[l-1]);
       Edge e=E[u][x]+E[x][y]+E[w][v]-E[u][y]-E[w][x]-E[x][v];
       return {0,0,1,c,e};
    }
  }
  bool solve(Plan&out,int mode,double stop){
    const double mass=max(1,p.g),risk=.000002*mass,fee=mass*invB;
    unsigned u=962249701u+mode*3113767u;
    auto jitter=[&](){u^=u<<13;u^=u>>17;u^=u<<5;return int(u%2047)-1023;};
    for(;lo<hi;){
       if(!((lo+n-hi)&7)&&cpu()+.00072>=stop)break;
       form();
       Trial best;
       int maxL=hi,minR=lo;
       for(int i=lo;i<hi;++i)if(V[p.a[i]].r==i){maxL=i;break;}
       for(int i=hi;i>lo;--i)if(V[p.a[i]].l==i){minR=i;break;}
       for(int side=0;side<2;++side){
          const int at=side?hi:lo;
          auto weigh=[&](int k,Trial q){
             int x=p.a[k];q.x=k;q.at=at;
             if(p.c+q.c>B){++denied;return;}
             const Edge seam=side?E[x][p.a[hi+1]]:E[p.a[lo-1]][x];
             double w=(mode==0?.9:mode==1?1.6:mode==2?.42:1.12)*(q.e.g-risk*q.e.e-fee*q.c)
                +(mode==2?1.2:.48)*(seam.g-risk*seam.e)+920.*sqrt(abs(at-k))
                +(mode%2==side?4200:-3800)+jitter()*(mode==3?5:1);
             q.mark=w;
             if(w>best.mark)best=q;
          };
          weigh(at,{});
          for(int k=lo;k<=hi;++k){
             if(k==at)continue;
             int x=p.a[k],y=p.a[at];++choices;
             if(V[x].l>at||V[x].r<at)continue;
             if(side?last[x]<=at:first[x]>=at)continue;
             if(side?k>=minR:k<=maxL)weigh(k,side?slideCost(k,at,true):slideCost(at,k,false));
             if(abs(k-at)<2||V[y].l>k||V[y].r<k||(side?first[y]>=k:last[y]<=k))continue;
             weigh(k,swapCost(k,at));
          }
       }
       if(!best.at)return false;
       if(best.how==2)swap(p.a[best.at],p.a[best.x]),++swapped;
       if(best.how==1){
          int x=p.a[best.x];
          if(best.at<best.x)copy_backward(p.a+best.at,p.a+best.x,p.a+best.x+1);
          else copy(p.a+best.x+1,p.a+best.at+1,p.a+best.x);
          p.a[best.at]=x;++shifted;
       }
       farLift=max(farLift,abs(best.at-best.x));
       p.c+=best.c;p.g+=best.e.g;p.e+=best.e.e;
       if(best.at==lo)++lo;else --hi;
    }
    const ll c=p.c;const int g=p.g,e=p.e;p.assess();
    if(p.c!=c||p.g!=g||p.e!=e||p.c>B)return false;
    bitset<N> seen;int dist=0;
    for(int i=1;i<=n;++i){
       int x=p.a[i];if(i<V[x].l||i>V[x].r||(anc[x]&~seen).any())return false;seen.set(x);
       dist+=x!=base.a[i];
    }
    ++plans;changed=max(changed,dist);
    int origin[N];for(int i=1;i<=n;++i)origin[base.a[i]]=i;
    int displacement=0;for(int i=1;i<=n;++i)displacement=max(displacement,abs(i-origin[p.a[i]]));
    // A long cross-pin swap can alter only two slots and is still a different shape.
    if(dist<n/10&&displacement<max(8,n/16))return false;
    out=p;return true;
  }
};
bool draw(Plan&q,const Plan&root,double stop){
 if(cpu()+.007>=stop||n<30)return false;
 ++calls;bool got=false;double top=-1e90;
 for(int k:{0,2,1,3}){
    if(cpu()+.004>=stop)break;
    State S(root);Plan a;
    if(!S.solve(a,k,min(stop,cpu()+.035)))continue;
    double v=a.value();
    if(v>top){
       got=true;top=v;q=a;
    }
 }
 return got;
}
void lane(const Plan&a,double d){
 cur=best=a;bestVal=a.value();reset();double t=cpu();
 anneal(t,t+d,false);
}
void use(double end){
 const double t=cpu();
 if(t+.61>=end||!feasible||n<40)return;
 Plan save=best,p;
 if(!draw(p,save,min(end-.46,t+.095)))return;
 ++seeded;above+=p.value()>save.value();seedGap=min(seedGap,p.value()-save.value());
 const double d=min(.246,(end-cpu()-.24)*.45);
 if(d<.055)return;
 auto rnd=seed;
 lane(save,d);Plan ctl=best;auto rnd2=seed;seed=rnd;
#ifdef ESCORT_FRONT_HOLD
 lane(save,d);
#else
 lane(p,d);
#endif
 double v=bestVal-ctl.value();
 if(v>1.e-13)++paidWin,gain=max(gain,v);
 else best=ctl,bestVal=ctl.value(),seed=rnd2;
 cur=best;reset();seconds+=cpu()-t;
}
}
