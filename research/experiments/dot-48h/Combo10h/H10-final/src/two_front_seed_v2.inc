namespace TwoFrontSeed {
using Bits=bitset<N>;
int rounds,legal,novel,lowerSeed,beats,switched,lag,rootChanged,laid;
long long scans,blockedFee,blockedTime,minFloor;
double initialDelta,meanGain,paid;
struct Model{
 ll fee[N][N]{},left[N]{},right[N]{};
 ll floor=Cbase;
 bool setup(double stop){
    for(int i=1;i<=n;++i){
       if(!(i&15)&&cpu()>=stop)return false;
       for(int j=i+1;j<=n;++j){
          ll a=ll(V[i].o)*V[j].p,b=ll(V[j].o)*V[i].p;
          ll low=desc[i][j]||V[i].r<V[j].l?a:(anc[i][j]||V[j].r<V[i].l?b:min(a,b));
          floor+=low;fee[i][j]=max(0LL,a-low);fee[j][i]=max(0LL,b-low);
          left[i]+=fee[i][j];right[j]+=fee[i][j];right[i]+=fee[j][i];left[j]+=fee[j][i];
       }
    }
    minFloor=floor;return floor<=B;
 }
 bool make(Plan& out,int mode,double stop){
    if(cpu()+.0011>=stop)return false;
    ++rounds;
    int l=1,r=n,pred[N],succ[N],early[N]{},due[N]{};
    ll f[N],b[N],lower=floor;
    Bits live;
    for(int x=1;x<=n;++x){
       live.set(x);pred[x]=V[x].pre.size();succ[x]=V[x].suc.size();
       ++early[V[x].l];++due[V[x].r];f[x]=left[x];b[x]=right[x];
    }
    Plan q;
    const double mass=max(1,Q+n*82000),risk=.000002*mass;
    double price=mass*invB*(mode==0?1.:mode==1?2.2:mode==2?.65:mode==3?3.4:mode==4?6.:1.25);
    uint64_t random=893477122337451291ULL^uint64_t(mode+1)*756107473421ULL;
    auto noise=[&](){random^=random<<7;random^=random>>9;return int(random%2777)-1388;};
    while(l<=r){
       if(!((n-r+l)&15)&&cpu()>=stop)return false;
       // Only an actual tight proper prefix/suffix imposes a deadline/release cutoff.
       // The remaining unconstrained extreme already fits all live tasks by count.
       int dl=n,el=1,cl=0,cr=0;
       for(int i=1;i<l;++i)cl+=due[i];if(cl)return false;
       for(int i=n;i>r;--i)cr+=early[i];if(cr)return false;
       for(int i=l;i<=r;++i){
          cl+=due[i];if(cl>i-l+1){++blockedTime;return false;}
          if(cl==i-l+1){dl=i;break;}
       }
       for(int i=r;i>=l;--i){
          cr+=early[i];if(cr>r-i+1){++blockedTime;return false;}
          if(cr==r-i+1){el=i;break;}
       }
       int f0=0,dir=0;double rank=-1e100;
       const bool hardRoom=B-lower < max(1LL,(B-floor)/5);
       const int k=mode%3;
       for(size_t x=live._Find_first();x<=size_t(n);x=live._Find_next(x)){
          if(!pred[x]&&V[x].l<=l&&V[x].r>=l&&V[x].r<=dl){
             ++scans;
             if(f[x]+lower<=B){
                const Edge e=E[q.a[l-1]][x];double z=e.g-risk*e.e-price*f[x];
                z-=((V[x].r-l)/(double)max(1,r-l))*5600.;
                z+=k==0?9000:k==2?-10000:0;
                z+=mode?noise()*(mode==4?4.:1.7):0.;
                if(hardRoom)z-=price*f[x]*1.5;
                if(z>rank)rank=z,f0=x,dir=1;
             }else ++blockedFee;
          }
          if(!succ[x]&&V[x].l<=r&&V[x].r>=r&&V[x].l>=el){
             ++scans;
             if(b[x]+lower<=B){
                const Edge e=E[x][q.a[r+1]];double z=e.g-risk*e.e-price*b[x];
                z-=((r-V[x].l)/(double)max(1,r-l))*5600.;
                z+=k==2?9000:k==0?-10000:0;
                z+=mode?noise()*(mode==4?4.:1.7):0.;
                if(hardRoom)z-=price*b[x]*1.5;
                if(z>rank)rank=z,f0=x,dir=0;
             }else ++blockedFee;
          }
       }
       if(!f0)return false;
       if(dir)q.a[l++]=f0,lower+=f[f0];
       else q.a[r--]=f0,lower+=b[f0];
       live.reset(f0);--early[V[f0].l];--due[V[f0].r];
       for(int y:V[f0].pre)if(live[y])--succ[y];
       for(int y:V[f0].suc)if(live[y])--pred[y];
       for(size_t x=live._Find_first();x<=size_t(n);x=live._Find_next(x)){
          f[x]-=fee[x][f0];b[x]-=fee[f0][x];
       }
    }
    q.assess();if(q.c!=lower||q.c>B)return false;
    Bits seen;
    for(int p=1;p<=n;++p){int x=q.a[p];if(p<V[x].l||p>V[x].r||(anc[x]&~seen).any())return false;seen.set(x);}
    ++legal;out=q;return true;
 }
};
bool roots(Plan& out,const Plan& current,double stop){
 if(n<24||cpu()+.008>=stop)return false;
 auto M=make_unique<Model>();if(!M->setup(min(stop,cpu()+.018)))return false;
 double rank=-1e90;bool got=false;
 for(int k=0;k<8&&cpu()+.0015<stop;++k){Plan q;
    if(!M->make(q,k,stop))continue;
    int dist=0;for(int p=1;p<=n;++p)dist+=q.a[p]!=current.a[p];
    if(dist<n/15)continue;
    ++novel;laid=max(laid,dist);
    double z=q.value()+.002*dist/n;
    if(z>rank){rank=z;out=q;got=true;}
 }
 return got;
}
void lane(const Plan&root,double allot){
 cur=best=root;bestVal=root.value();reset();
 double t=cpu();anneal(t,t+allot,false);
}
void offer(double stop){
 const double start=cpu();
 if(!feasible||start+.52>=stop||n<40)return;
 Plan old=best,root;
 if(!roots(root,old,min(stop-.39,start+.075)))return;
 initialDelta=min(initialDelta,root.value()-old.value());lowerSeed+=root.value()<old.value();
 const double span=min(.236,(stop-cpu()-.23)*.44);
 if(span<.060)return;
 const auto s0=seed;
 lane(old,span);Plan ctrl=best;
 const auto s1=seed;seed=s0;
#ifdef TWO_FRONT_HOLD
 lane(old,span);
#else
 lane(root,span);
#endif
 const double z=bestVal-ctrl.value();
 if(z>1.e-13){++beats;meanGain=max(meanGain,z);}
 else best=ctrl,bestVal=ctrl.value(),seed=s1;
 cur=best;reset();paid+=cpu()-start;
}
}
