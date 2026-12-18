namespace AffineLease {
constexpr int WIDE=34;
int offered,duals,sifted,complete,legal,strict,improved,shape,provedCost,changed[N];ll vtris;
double gain,seconds;
struct Cursor{
 int p[N]={},lo[N]={},hi[N]={};
 Cursor(const Plan&a){
    for(int i=1;i<=n;++i)p[a.a[i]]=i;
    for(int x=1;x<=n;++x){lo[x]=V[x].l;hi[x]=V[x].r;
       for(int q:V[x].pre)lo[x]=max(lo[x],p[q]+1);
       for(int q:V[x].suc)hi[x]=min(hi[x],p[q]-1);
    }
 }
};
ll det(int a,int b){return ll(V[a].o)*V[b].p-ll(V[b].o)*V[a].p;}
bool validate(const Plan&q){
 if(q.c>B)return false;
 bitset<N> was;
 for(int i=1;i<=n;++i){int x=q.a[i];if(x<1||x>n||was[x]||V[x].l>i||V[x].r<i||(anc[x]&~was).any())return false;was.set(x);}
 return true;
}
struct Problem {
 int nK=0,pos[WIDE],job[WIDE],last[WIDE];
 bool can[WIDE][WIDE]={};
 ll F[WIDE][WIDE]={},ex[WIDE][WIDE]={},lower=0,upper=0;
 int G[WIDE][WIDE]={},R[WIDE][WIDE]={};
 double bound;
 bool make(const Plan&a,const Cursor& layout,vector<int> slots){
    nK=slots.size();if(nK<2||nK>WIDE)return false;
    sort(slots.begin(),slots.end());
    bitset<N> moving,which;
    for(int j=0;j<nK;++j){
       const int p=slots[j];if(p<1||p>n||(j&&p-slots[j-1]<2))return false;
       const int x=a.a[p];if((moving&(anc[x]|desc[x])).any())return false;
       moving.set(x);which.set(p);pos[j]=p;job[j]=x;last[j]=j;
    }
    ll fp[N]={},fo[N]={};
    for(int j=1;j<=n;++j){const int x=a.a[j];fp[j]=fp[j-1];fo[j]=fo[j-1];if(!which[j])fp[j]+=V[x].p,fo[j]+=V[x].o;}
    const int anchor=job[0];
    ll u[WIDE];for(int i=0;i<nK;++i)u[i]=det(job[i],anchor);
    for(int i=0;i<nK;++i)for(int j=0;j<nK;++j){
       const int x=job[i],q=pos[j],prev=q>1?a.a[q-1]:0,next=q<n?a.a[q+1]:0;
       can[i][j]=layout.lo[x]<=q&&q<=layout.hi[x];
       F[i][j]=fo[q-1]*V[x].p+(fp[n]-fp[q])*V[x].o-j*u[i];
       auto e=E[prev][x]+E[x][next];G[i][j]=e.g;R[i][j]=e.e;
       ex[i][j]=det(x,job[j])-u[i]+u[j];
    }
    lower=upper=0;
    for(int i=0;i<nK;++i)for(int j=i+1;j<nK;++j){
       int firsti=nK,firstj=nK,lasti=-1,lastj=-1;
       for(int q=0;q<nK;++q){
          if(can[i][q])firsti=min(firsti,q),lasti=q;
          if(can[j][q])firstj=min(firstj,q),lastj=q;
       }
       if(firstj>=lasti)continue;
       lower+=min(0LL,-ex[i][j]);upper+=max(0LL,-ex[i][j]);
    }
    return true;
 }
 bool exact()const{return lower==0&&upper==0;}
 bool linear(int out[],double baseQ,int mode,double stop,const int* about=nullptr) const{
    if(cpu()>=stop)return false;
    double c[WIDE][WIDE];
    constexpr double scales[]={0.,.31,1.,3.1,11.};
    const double wc=mode==0?1.:scales[mode]*baseQ*invB,wr=baseQ*.000002;
    for(int i=0;i<nK;++i)for(int j=0;j<nK;++j){
       ll f=F[i][j]-F[i][i];
       if(about){
          ll m=0;
          for(int x=0;x<nK;++x)if(x!=i){
             int k=(about[x]<j)||(about[x]==j&&x>i);
             int k0=(about[x]<i)||(about[x]==i&&x>i);
             m+=(k0-k)*ex[i][x];
          }
          f+=m/2;
       }
       c[i][j]=mode==0?double(f):-(G[i][j]-G[i][i])+wr*(R[i][j]-R[i][i])+wc*f;
    }
    double u[WIDE+1]={},v[WIDE+1]={};int p[WIDE+1]={},way[WIDE+1];
    for(int i=1;i<=nK;++i){
       if(!(i&7)&&cpu()>=stop)return false;
       p[0]=i;int j0=0;double val[WIDE+1];bool used[WIDE+1]={};
       fill(val,val+nK+1,1.e90);
       do{
          used[j0]=true;const int id=p[j0]-1;int j1=-1;double dd=1.e90;
          for(int j=1;j<=nK;++j)if(!used[j]){
             if(can[id][j-1]){
                double d=c[id][j-1]-u[id+1]-v[j];
                if(d<val[j])val[j]=d,way[j]=j0;
             }
             if(val[j]<dd)dd=val[j],j1=j;
          }
          if(j1<0||dd>1.e89)return false;
          for(int j=0;j<=nK;++j)if(used[j])u[p[j]]+=dd,v[j]-=dd;
                                 else val[j]-=dd;
          j0=j1;
       }while(p[j0]);
       do{int j1=way[j0];p[j0]=p[j1];j0=j1;}while(j0);
    }
    for(int j=1;j<=nK;++j){
       if(!p[j]||!can[p[j]-1][j-1])return false;
       out[p[j]-1]=j-1;
    }
    return true;
 }
 bool candidate(Plan&out,const Plan&a,const int to[],bool mustBudget=true)const{
    Plan q=a;ll fc=0;int gs=0,rs=0,moved=0;bitset<WIDE> used;
    for(int i=0;i<nK;++i){
       const int j=to[i];if(j<0||j>=nK||!can[i][j]||used[j])return false;used.set(j);
       q.a[pos[j]]=job[i];fc+=F[i][j]-F[i][i];gs+=G[i][j]-G[i][i];rs+=R[i][j]-R[i][i];moved+=j!=i;
    }
    if(mustBudget&&a.c+fc+lower>B)return false;
    q.assess();
    if(q.g-a.g!=gs||q.e-a.e!=rs||q.c-a.c-fc<lower||q.c-a.c-fc>upper)return false;
    if(mustBudget&&!validate(q))return false;
    out=q;
    if(moved)++sifted,shape=max(shape,moved);
    if(exact())++provedCost;
    return true;
 }
};
vector<int> group(const Plan&a,const Cursor&C,int pass){
 const int centers[]={18,31,46,54,69,83,49,37,62,50};
 int middle=max(1,min(n,n*centers[pass%10]/100));
 int pin0=middle,pin1=min(n,pin0+max(2,n/9));
 auto seek=[&](int at){int r=at,best=-1;for(int i=max(1,at-n/13);i<=min(n,at+n/13);++i){
     int x=a.a[i],v=min(i-C.lo[x],C.hi[x]-i)+max(0,C.hi[x]-C.lo[x])/6;
     if(v>best)best=v,r=i;
 }return a.a[r];};
 const int x0=seek(pin0),x1=seek(pin1);
 const double dy=(V[x1].p-V[x0].p)/10000.,dx=(V[x1].o-V[x0].o)/50000.;
 const double norm=max(.025,hypot(dy,dx));
 vector<pair<double,int>> z;
 const int span=pass%3==0?n:max(28,n/4+pass*n/60);
 for(int i=max(1,middle-span);i<=min(n,middle+span);++i){
    int x=a.a[i],avail=C.hi[x]-C.lo[x];if(avail<3)continue;
    double t=abs(((V[x].o-V[x0].o)/50000.)*dy-((V[x].p-V[x0].p)/10000.)*dx)/norm;
    double merit=log1p(avail)+.18*log1p(min(C.hi[x]-i,i-C.lo[x]))
          -.012*abs(i-middle)*(pass%3==0?.20:1.)-(pass%4==1?0.:4.+.65*(pass%3))*log1p(8*t);
    z.push_back({merit,i});
 }
 sort(z.rbegin(),z.rend());
 vector<int> res;bitset<N> taken,locked;
 const int target=pass%2?26:32;
 for(auto [rank,at]:z){
    const int x=a.a[at];
    if(locked[at]||(taken&(anc[x]|desc[x])).any())continue;
    if(!res.empty()&&pass%3!=0){
       bool overlap=false;
       for(int t:res){int y=a.a[t];if((C.lo[x]<=t&&t<=C.hi[x])||(C.lo[y]<=at&&at<=C.hi[y])){overlap=true;break;}}
       if(!overlap)continue;
    }
    taken.set(x);locked.set(at);if(at>1)locked.set(at-1);if(at<n)locked.set(at+1);
    res.push_back(at);if(int(res.size())>=target)break;
 }
 return res;
}
bool run(Plan&out,const Plan&a,double stop){
 if(n<30||cpu()+.0018>=stop)return false;
 const double begin=cpu();++offered;Cursor layout(a);Plan topP=a;
 for(int e=0;e<9&&cpu()+.0008<stop;++e){
    Problem p;auto sites=group(a,layout,e);
    if(!p.make(a,layout,move(sites))||p.nK<5)continue;
    ++duals;strict+=p.exact();vtris=max(vtris,max(-p.lower,p.upper));
    int sol[WIDE],prev[WIDE];
    for(int f=1;f<=5&&cpu()+.0006<stop;++f){
       int mode=f%5;
       if(!p.linear(sol,max(1,a.g),mode,stop))continue;
       Plan q;++complete;
       if(p.candidate(q,a,sol)){
          ++legal;
          if(q.value()>topP.value()+1.e-13)topP=q;
       }
       if(f==2&&!p.exact()&&cpu()+.0013<stop){
          copy(sol,sol+p.nK,prev);
          if(p.linear(sol,max(1,a.g),mode,stop,prev)&&p.candidate(q,a,sol)){
             ++legal;
             if(q.value()>topP.value()+1.e-13)topP=q;
          }
       }
    }
 }
 seconds+=cpu()-begin;
 if(topP.value()<=a.value()+1.e-13)return false;
 out=topP;++improved;gain=max(gain,out.value()-a.value());return true;
}
}
