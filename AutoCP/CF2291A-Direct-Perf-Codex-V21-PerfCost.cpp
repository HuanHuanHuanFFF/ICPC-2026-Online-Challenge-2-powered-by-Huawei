// CF2291A | https://codeforces.com/contest/2291/problem/A | v21_perfcost
#pragma GCC optimize("O3")
#include <bits/stdc++.h>
#include <immintrin.h>
#define E int
#define F for
#define G double
#define J return
#define Q auto
#define R cur
#define S rnd
#define T max
#define U cost
#define V const
#define X min
#define Y size
#define Z until
#define Q0 continue
#define Q1 sumPrice
#define Q2 budget
#define Q3 elapsed
#define Q4 quality
#define Q5 credit
#define Q6 radius
#define Q7 sumLen
#define Q8 begin
#define Q9 float
#define Qa width
#define Qb globalSearch
#define Qc vector
#define Qd false
#define Qe count
#define Qf void
#define Qg value
#define Qh namespace
#define Qi struct
#define Qj left
#define Qk last
#define Ql price
#define Qm right
#define Qn start
#define Qo penalty
#define Qp best
#define Qq bool
#define Qr break
#define Qs prefix
#define Qt remaining
#define Qu edge
#define Qv constexpr
#define Qw push_back
#define Qx costOnly
#define Qy cheapest
#define Qz edgeScale
#define J0 unsigned
#define J1 gain
#define J2 inline
#define J3 temp
#define J4 chainPath
#define J5 else
#define J6 score
#define J7 slots
#define J8 temperature
#define J9 risk
#define Ja slack
#define Jb true
#define Jc while
#define Jd choices
#define Je Route
#define Jf clamp
#define Jg discount
#define Jh first
#define Ji priceEdges
#define Jj step
#define Jk target
#define Jl weight
#define Jm refresh
#define Jn span
#define Jo timeLimit
#define Jp Mask
#define Jq chains
#define Jr goodNext
#define Js priority
#define Jt rank
#define Ju take
#define Jv template
#define Jw degree
#define Jx live
#define Jy next
#define Jz parent
#define X0 rev
#define X1 softBudget
#define X2 pos
#define X3 end
#define X4 exchangeBlocks
#define X5 number
#define X6 reverseOrder
#define X7 states
#define X8 measure
#define X9 keep
#define Xa loss
#define Xb owner
#define Xc uint64_t
#define Xd chosen
#define Xe defect
#define Xf record
#define Xg used
#define Xh pred
#define Xi samples
#define Xj extra
#define Xk finish
#define Xl forced
#define Xm goodPrev
#define Xn shift
#define Xo static
#define Xp succ
#define Xq row
#define Xr pivot
#define Xs Change
#define Xt charge
#define Xu gumbel
#define Xv offset
#define Xw savedPressure
#define Xx deadline
#define Xy pairCost
#define Xz possible
using Qh std;using ll=long long;using Timer=chrono::steady_clock;Qv E N=505;Qv G INF=1e100;V Q startTime=Timer::now();G Q3(){J chrono::duration<G>(Timer::now()-startTime).Qe();}Xc seed=0x7fe32b81491a35d9ULL;E S(E range){seed^=seed<<7;seed^=seed>>9;J E(((seed>>32)*range)>>32);}Qi Edge{E J1,J9;}Qu[N][N];E n,qsum,lo[N],hi[N];ll Q2,fixedCost,len[N],Ql[N];
Qc<E>Xh[N],Xp[N],Jr[N],Xm[N];bitset<N>before[N],after[N];G Jo,Qz,costScale,noise[16384];Qi Je{array<J0 short,N>a{};ll U=LLONG_MAX;E Q4=0,J9=0;Qf X8(){U=fixedCost;Q4=qsum;J9=0;ll Qs=0;F(E i=1;i<=n;++i){E x=a[i];U+=Qs*Ql[x];Qs+=len[x];Edge e=Qu[a[i-1]][x];Q4+=e.J1;J9+=e.J9;}}G Qg()V{if(Q4==0)J-1e50;
J log(G(Q4))-U/G(Q2)-2e-6*J9;}}Qy,Qp,R;G bestValue=-INF;Qf Xf(V Je&s){if(s.U<Qy.U)Qy=s;if(s.U<=Q2&&s.Qg()>bestValue){bestValue=s.Qg();Qp=s;}}Qh input{Qv E bufferSize=65536;J0 char buf[bufferSize];E position,available;J2 E get(){if(position==available){available=E(fread(buf,1,bufferSize,stdin));position=0;if(!available)J-1;}J buf[position++];}
Jv<Qq decimal=Qd>
ll X5(){E c;do c=get();Jc(c>=0&&c<=32);ll x=0;Jc (c >= '0' && c <= '9') {x = 10 * x + c - '0';c=get();}if Qv(decimal){E scale=1000;if (c == '.') {F (c = get(); c >= '0' && c <= '9'; c = get()) {x = 10 * x + c - '0';scale/=10;}}x*=scale;}J x;}}Qf readInput(){using input::X5;n=E(X5());ll initial=X5();Q2=X5();F(E x=1;x<=n;++x){qsum+=E(X5<Jb>());len[x]=X5();Ql[x]=X5();
fixedCost+=initial*Ql[x]+X5()*len[x];}F(E x=1;x<=n;++x)
F(E y=1;y<=n;++y)Qu[x][y].J1=E(X5<Jb>());F(E x=1;x<=n;++x)
F(E y=1;y<=n;++y)Qu[x][y].J9=E(X5<Jb>());E m=E(X5());F(E i=0;i<m;++i){E x=E(X5()),y=E(X5());Xp[x].Qw(y);Xh[y].Qw(x);}F(E x=1;x<=n;++x){lo[x]=E(X5());hi[x]=E(X5());}}Qf enumerate(E i,E Xg,ll Qs,ll U,ll remainingPrice){if(U+Qs*remainingPrice>Q2)J;if(i>n){R.X8();Xf(R);J;}F(E x=1;x<=n;++x){if((Xg>>x&1)||i<lo[x]||i>hi[x])Q0;Qq ready=Jb;
F(E y:Xh[x])if(!(Xg>>y&1))ready=Qd;if(!ready)Q0;R.a[i]=x;enumerate(i+1,Xg|(1<<x),Qs+len[x],U+Qs*Ql[x],remainingPrice-Ql[x]);}}Qq unrestricted;Qf prepare(){unrestricted=Jb;F(E x=1;x<=n;++x)unrestricted&=lo[x]==1&&hi[x]==n;Qc<E>topo;E deg[N];F(E x=1;x<=n;++x){deg[x]=E(Xh[x].Y());if(!deg[x])topo.Qw(x);}F(E i=0;i<n;++i){E x=topo[i];F(E y:Xp[x]){before[y]|=before[x];before[y].set(x);
if(!--deg[y])topo.Qw(y);}}F(E i=n-1;i>=0;--i){E x=topo[i];F(E y:Xp[x]){after[x]|=after[y];after[x].set(y);}}F(E X0:{0,1}){F(E x:topo){Qc<E>releases;V Q&required=X0?after[x]:before[x];F(E y=1;y<=n;++y)
if(required[y])releases.Qw(X0?n+1-hi[y]:lo[y]);sort(releases.Q8(),releases.X3());E slot=1;F(E t:releases)slot=T(slot,t)+1;if(X0)hi[x]=X(hi[x],n+1-slot);J5 lo[x]=T(lo[x],slot);}reverse(topo.Q8(),topo.X3());}G base=qsum+80000.0*(n-1);Q Jl=[base](E x,E y){J Qu[x][y].J1/base-2e-6*Qu[x][y].J9;};G s=0,ss=0,c=0;E Qe=0;F(E x=1;x<=n;++x){F(E y=1;y<=n;++y){
if(x==y||before[x][y]||hi[x]+1<lo[y]||lo[x]+1>hi[y])Q0;if((after[x]&before[y]).any())Q0;Jr[x].Qw(y);Xm[y].Qw(x);G w=Jl(x,y);s+=w;ss+=w*w;c+=abs(len[x]*Ql[y]-len[y]*Ql[x]);++Qe;}}Qe=T(1,Qe);costScale=T(1e-15,c/Qe/Q2);Qz=T(4*costScale,sqrt(T(0.0,ss/Qe-(s/Qe)*(s/Qe))));F(E i=0;i<16384;++i)noise[i]=-log((i+0.5)/16384);}Qf construct(Qq X0,E mode){
E deg[N],release[N],Xx[N],cnt[N]{};Je s;G base=qsum+80000.0*(n-1);F(E x=1;x<=n;++x){deg[x]=E((X0?Xp[x]:Xh[x]).Y());release[x]=X0?n+1-hi[x]:lo[x];Xx[x]=X0?n+1-lo[x]:hi[x];++cnt[Xx[x]];}E Qk=0;F(E k=1;k<=n;++k){E t=k,Ja=0;F(;t<=n;++t){Ja+=1-cnt[t];if(!Ja)Qr;}E pick=0;G top=-INF;F(E x=1;x<=n;++x){if(deg[x]||release[x]>k||Xx[x]>t)Q0;G ratio=len[x]/G(Ql[x]);
G J6=(X0?1:-1)*ratio/(5+ratio);if(mode==1)J6=-Xx[x];if(mode==2)J6=X0?x:-x;if(mode>=3){Edge e=X0?Qu[x][Qk]:Qu[Qk][x];J6=J6*(mode==3?0.0:Qz*1.8)
+e.J1/base-2e-6*e.J9;}if(J6>top||(J6==top&&Xx[x]<Xx[pick])){top=J6;pick=x;}}if(!pick)J;s.a[X0?n+1-k:k]=Qk=pick;deg[pick]=-1;--cnt[Xx[pick]];F(E y:(X0?Xh[pick]:Xp[pick]))--deg[y];}s.X8();Xf(s);}Qf minimumCost(){E full=(1<<n)-1,need[N]{};Qc<ll>dp(full+1,LLONG_MAX);Qc<E>Qs(full+1);Qc<J0 char>Qk(full+1);F(E x=1;x<=n;++x)
F(E y:Xh[x])need[x]|=1<<(y-1);dp[0]=fixedCost;F(E mask=0;mask<full;++mask){if(dp[mask]>Q2)Q0;E i=__builtin_popcount(mask)+1;F(E bits=full^mask;bits;bits&=bits-1){E x=__builtin_ctz(bits)+1;if(i<lo[x]||i>hi[x]||(need[x]&~mask))Q0;E to=mask|(bits&-bits);ll U=dp[mask]+Ql[x]*Qs[mask];if(U<dp[to]){dp[to]=U;Qs[to]=E(Qs[mask]+len[x]);Qk[to]=x;}}}if(dp[full]>Q2)J;Je s;F(E i=n,mask=full;i;--i){
s.a[i]=Qk[mask];mask^=1<<(s.a[i]-1);}s.X8();Xf(s);}E X2[N];ll Q7[N],Q1[N];Qf Jm(E l,E r){F(E i=l;i<=r;++i){E x=R.a[i];X2[x]=i;Q7[i]=Q7[i-1]+len[x];Q1[i]=Q1[i-1]+Ql[x];}}Qf bandDP(Je s,E d,Qq Qx){if(Q3()>=Jo)J;V E w=2*d+1,stride=Qx?1:w,X7=(1<<(2*d))*stride;V E initial=(1<<d)-1;Qc<E>masks;F(E m=0;m<(1<<(2*d));++m)
if(__builtin_popcount(m)==d)masks.Qw(m);Qc<G>dp(X7,-INF),ndp(X7);Qc<J0 char>Jz((n+1)*X7);dp[initial*stride+(Qx?0:d)]=0;R=s;Jm(1,n);G unit=Qx?0:G(Q2)/T(1,s.Q4);G riskUnit=Qx?0:2e-6*Q2;F(E i=1;i<=n;++i){if((i&15)==0&&Q3()>=Jo)J;E l=i-d;E allowed=0,need[13]{};G bonus[13][13]{};ll lengths[13]{},prices[13]{};F(E t=0;t<w;++t){E j=l+t;
if(j<1||j>n)Q0;E x=s.a[j];lengths[t]=len[x];prices[t]=Ql[x];if(i<lo[x]||i>hi[x])Q0;allowed|=1<<t;F(E y:Xh[x])if(X2[y]>=l)need[t]|=1<<(X2[y]-l);if(!Qx)F(E h=0;h<w;++h){E k=l-1+h;if(k<0||k>n)Q0;Edge e=Qu[s.a[k]][x];bonus[t][h]=unit*e.J1-riskUnit*e.J9;}}fill(ndp.Q8(),ndp.X3(),-INF);F(E m:masks){E Jd=allowed&~m;if(!(m&1))Jd&=1;if(!Jd)Q0;ll Qs=Q7[T(0,l-1)];
F(E b=m;b;b&=b-1)Qs+=lengths[__builtin_ctz(b)];F(;Jd;Jd&=Jd-1){E t=__builtin_ctz(Jd);if(need[t]&~m)Q0;E to=((m|(1<<t))>>1)*stride+(Qx?0:t);G top=-INF;E from=0;F(E h=0;h<stride;++h){G v=dp[m*stride+h]+bonus[t][h];if(v>top)top=v,from=h;}if(top<=-INF/2)Q0;top-=Qs*prices[t];if(top>ndp[to]){ndp[to]=top;Jz[i*X7+to]=Qx?t:from;}}}dp.swap(ndp);}E m=initial,h=0;
F(E j=1;j<stride;++j)if(dp[m*stride+j]>dp[m*stride+h])h=j;if(dp[m*stride+h]<=-INF/2)J;F(E i=n;i>=1;--i){E prev=Jz[i*X7+m*stride+h];if(Qx){h=prev;prev=0;}R.a[i]=s.a[i-d+h];m=((m<<1)|1)^(1<<h);h=prev;}R.X8();Xf(R);}E moved;G X1;G Xw=1.;Qq flex;Qq X4(E l,E j,E k,E r,G J3,G Qo,Qq Qx){Q&a=R.a;if(hi[a[j]]<r||lo[a[k]]>l)J Qd;
E da=r-j,db=k-l,dm=(r-k)-(j-l);ll oa=Q7[j]-Q7[l-1],pa=Q1[j]-Q1[l-1];ll ob=Q7[r]-Q7[k-1],pb=Q1[r]-Q1[k-1];ll om=Q7[k-1]-Q7[j],pm=Q1[k-1]-Q1[j];ll dc=ob*(pa+pm)-pb*(oa+om)+om*pa-pm*oa;ll newCost=R.U+dc;if(Qo<0&&newCost>Q2)J Qd;E dg=0,dr=0;Q change=[&](E x,E y,E u,E v){dg+=Qu[u][v].J1-Qu[x][y].J1;dr+=Qu[u][v].J9-Qu[x][y].J9;};Q edges=[&]{
change(a[l-1],a[l],a[l-1],a[k]);change(a[r],a[r+1],a[j],a[r+1]);if(k==j+1){change(a[j],a[k],a[r],a[l]);}J5{change(a[j],a[j+1],a[r],a[j+1]);change(a[k-1],a[k],a[k-1],a[l]);}};G delta=-dc/X1;if(!Qx){edges();if(dg)delta+=log(G(T(1,R.Q4+dg))/T(1,R.Q4));delta-=2e-6*dr;if(Qo>0)
delta-=Qo*(T(0LL,newCost-Q2)-T(0LL,R.U-Q2))/X1;}if(delta<0&&delta<-J3*noise[S(16384)])J Qd;F(E i=l;i<=j;++i){E x=a[i];if(i+da>hi[x])J Qd;if(k>j+1||j-l<=r-k)
F(E y:Xp[x])if(X2[y]>j&&X2[y]<=r)J Qd;}F(E i=k;i<=r;++i){E x=a[i];if(i-db<lo[x])J Qd;if(k>j+1||j-l>r-k)
F(E y:Xh[x])if(X2[y]>=l&&X2[y]<k)J Qd;}if(dm!=0){F(E i=j+1;i<k;++i)
if(i+dm<lo[a[i]]||i+dm>hi[a[i]])J Qd;}if(Qx)edges();J0 short tmp[N];Q*p=copy(a.Q8()+k,a.Q8()+r+1,tmp);p=copy(a.Q8()+j+1,a.Q8()+k,p);p=copy(a.Q8()+l,a.Q8()+j+1,p);copy(tmp,p,a.Q8()+l);++moved;R.U=newCost;R.Q4+=dg;R.J9+=dr;Jm(l,r);Xf(R);J Jb;}Qf propose(G J3,G Qo,Qq Qx){V E i=1+S(n),x=R.a[i];E l,r,j,k;if(!Qx&&S(100)<42){Qq forward=S(2);
V Q&list=forward?Jr[x]:Xm[x];if(list.empty())J;E y=list[S(1+S(X(40,E(list.Y()))))];E u=forward?i:X2[y],v=forward?X2[y]:i;if(v==u+1)J;E type=S(6);if(type<2&&u<n&&v>1){E a=type==0?u+1:v-1,b=type==0?v:u;l=j=X(a,b);k=r=T(a,b);}J5 if(u<v){E Xj=type<4?0:S(6);if(S(2)){l=u+1;j=v-1;r=X(n,v+Xj);}J5{l=T(1,u-Xj);j=u;r=v-1;}k=j+1;}J5{l=v;r=u;j=type==2?l:type==3?r-1:l+S(r-l);k=j+1;}}J5{E reach=S(4);
E Q6=reach==0?4:reach==1?20:n;E a=T(lo[x],i-Q6),b=X(hi[x],i+Q6);if(b<=a)J;E y=a+S(b-a);if(y>=i)++y;l=X(i,y);r=T(i,y);E type=S(10);if(type<=2){j=l;k=r;}J5 if(type<=5){j=i==l?l:r-1;k=j+1;}J5 if(type<=7){j=l+S(r-l);k=j+1;}J5{E cap=X(6,(r-l+1)/2);E Y=1+S(cap);j=l+Y-1;k=r+1-(type==8?Y:1+S(cap));}}X4(l,j,k,r,J3,Qo,Qx);}Qf anneal(Je s,G Z,G heat,G Qo,Qq Qx){
R=s;Jm(1,n);G Q8=Q3();F(G now=Q8;now<Z;now=Q3()){G progress=(now-Q8)/(Z-Q8);G J3=heat*exp(-3.7*progress);F(E it=0;it<4096;++it){propose(J3,Qo,Qx);if(Qx&&Qp.U<=Q2)J;}}}Qi AssignmentDual{std::Qc<G>u,v;};Jv<class Cost>
std::pair<G,std::Qc<E>>minAssignment(E Y,Cost U,AssignmentDual*dual=nullptr){V G inf=std::numeric_limits<G>::infinity();V E root=Y;std::Qc<G>u(Y+1),v(Y+1),dist(Y);std::Qc<E>Xq(Y+1,-1),from(Y);std::Qc<char>Xg(Y+1);F(E i=0;i<Y;++i){Xq[root]=i;E j=root;std::fill(dist.Q8(),dist.X3(),inf);std::fill(Xg.Q8(),Xg.X3(),Qd);do{E x=Xq[j],to=-1;G Jj=inf;Xg[j]=Jb;
F(E y=0;y<Y;++y)if(!Xg[y]){G d=U(x,y)-u[x]-v[y];if(d<dist[y])dist[y]=d,from[y]=j;if(dist[y]<Jj)Jj=dist[y],to=y;}if (to == -1) throw std::runtime_error("no matching");F(E y=0;y<=root;++y){if(Xg[y])u[Xq[y]]+=Jj,v[y]-=Jj;J5 dist[y]-=Jj;}j=to;}Jc(Xq[j]!=-1);Jc(j!=root){Xq[j]=Xq[from[j]];j=from[j];}}Xq.pop_back();G Qg=-v[root];if(dual){u.pop_back();v.pop_back();*dual={std::move(u),std::move(v)};}J{Qg,std::move(Xq)};}
Qh Qb{G Xa[N][N],Xt[N][N],Xu[16384];E numArcs;Xc fingerprint[N];Qf priceArcs(){Qc<E>ids(n);iota(ids.Q8(),ids.X3(),1);sort(ids.Q8(),ids.X3(),[](E x,E y){J len[x]*Ql[y]<len[y]*Ql[x];});ll L[N]{},P[N]{},atHome[N]{};F(E k=1;k<=n;++k){E x=ids[k-1];L[k]=L[k-1]+len[x];P[k]=P[k-1]+Ql[x];}Q cut=[&](E x,E k){J Ql[x]*L[k]+len[x]*(P[n]-P[k]);};Xc key=3141592653ULL;F(E x=1;x<=n;++x){
atHome[ids[x-1]]=cut(ids[x-1],x);numArcs+=E(Jr[x].Y());key+=0x9e3779b97f4a7c15ULL;Xc h=(key^(key>>30))*0xbf58476d1ce4e5b9ULL;h=(h^(h>>27))*0x94d049bb133111ebULL;fingerprint[x]=h^(h>>31);}G factor=0.25*sqrt(G(numArcs)/n/(n-1))/Q2;G D=0.55*Qp.Q4+0.45*(qsum+90000.0*(n-1));F(E x=0;x<=n;++x)fill(Xa[x],Xa[x]+n+1,INF);F(E x=1;x<=n;++x){if(lo[x]==1)Xa[0][x]=Xt[0][x]=factor*(cut(x,0)-atHome[x]);
if(hi[x]==n)Xa[x][0]=Xt[x][0]=factor*(cut(x,n)-atHome[x]);F(E y:Jr[x]){ll o=len[x]+len[y],p=Ql[x]+Ql[y];E Qj=0,Qm=n;Jc(Qj<Qm){E mid=(Qj+Qm)>>1,z=ids[mid];if(len[z]*p<o*Ql[z])Qj=mid+1;J5 Qm=mid;}ll direct=T(0LL,len[x]*Ql[y]-len[y]*Ql[x]);ll diff=cut(x,Qj)-atHome[x]+cut(y,Qj)-atHome[y];Xt[x][y]=factor*(2*direct+diff);Xa[x][y]=Xt[x][y]+2e-6*Qu[x][y].J9-Qu[x][y].J1/D;}}AssignmentDual dual;
minAssignment(n+1,[&](E x,E y){J Xa[x][y];},&dual);F(E x=0;x<=n;++x)
F(E y=0;y<=n;++y)
Xa[x][y]-=dual.u[x]+dual.v[y];Q Jl=[&](E x,E y){J Xa[x][y]+0.30*(2e-6*Qu[x][y].J9-Qu[x][y].J1/D);};F(E x=1;x<=n;++x){sort(Jr[x].Q8(),Jr[x].X3(),[&](E u,E v){J Jl(x,u)<Jl(x,v);});sort(Xm[x].Q8(),Xm[x].X3(),[&](E u,E v){J Jl(u,x)<Jl(v,x);});}F(E i=0;i<16384;++i)Xu[i]=-log(noise[i]);}Qf relocate(G J3,G Qo){Q&a=R.a;E l=1+S(n),Y=1;
E kind=S(10);if(kind<4)Y+=S(kind<2?4:13);if(kind==4&&l>1){V Q&v=Jr[a[l-1]];if(!v.empty()){E y=X2[v[S(X(12,E(v.Y())))]];if(y>l&&y-l<=45)Y=y-l;}}if(kind>=7){F(E i=0;i<3;++i){E y=1+S(n);if(Xa[a[y-1]][a[y]]+Xa[a[y]][a[y+1]]
>Xa[a[l-1]][a[l]]+Xa[a[l]][a[l+1]])l=y;}}E r=X(n,l+Y-1);Y=r-l+1;E Qj=1-l,Qm=n-r;F(E k=l;k<=r;++k){Qj=T(Qj,lo[a[k]]-k);Qm=X(Qm,hi[a[k]]-k);}if(!Qj&&!Qm)J;ll o=Q7[r]-Q7[l-1],p=Q1[r]-Q1[l-1];G invQ=1.0/T(1,R.Q4);Q w=[&](E u,E v){J Qu[u][v].J1*invQ-Qu[u][v].J9*2e-6;};G common=w(a[l-1],a[r+1])-w(a[l-1],a[l])-w(a[r],a[r+1]);G top=J3*Xu[S(16384)];E gap=l-1;
Q test=[&](E i,ll dc){if(Qo<0&&R.U+dc>Q2)J;E x=a[i],y=a[i+1];G z=common+w(x,a[l])+w(a[r],y)-w(x,y)-dc/X1;if(Qo>0)
z-=Qo*(T(0LL,R.U+dc-Q2)-T(0LL,R.U-Q2))/X1;z+=J3*Xu[S(16384)];if(z>top)top=z,gap=i;};F(E i=r+1;i<=r+Qm;++i){if(i-Y<lo[a[i]])Qr;Qq blocked=Qd;F(E x:Xh[a[i]])if(l<=X2[x]&&X2[x]<=r){blocked=Jb;Qr;}if(blocked)Qr;test(i,(Q7[i]-Q7[r])*p-(Q1[i]-Q1[r])*o);}F(E i=l-1;i>=l+Qj;--i){if(i+Y>hi[a[i]])Qr;Qq blocked=Qd;
F(E x:Xp[a[i]])if(l<=X2[x]&&X2[x]<=r){blocked=Jb;Qr;}if(blocked)Qr;test(i-1,(Q1[l-1]-Q1[i-1])*o-(Q7[l-1]-Q7[i-1])*p);}if(gap<l-1)X4(gap+1,l-1,l,r,INF,Qo,Qd);if(gap>r)X4(l,r,r+1,gap,INF,Qo,Qd);}}Qh Xr{Qf sample(E j,E Q6,G J3,G Qo){V Q&a=R.a;E u=a[j],v=a[j+1];if(hi[u]==j||lo[v]==j+1)J;G q=1.0/T(1,R.Q4);V G rate=1.0/X1;
Q w=[&](E x,E y){V Q&e=Qu[x][y];J e.J1*q-e.J9*2e-6;};G top=w(u,v)+J3*Qb::Xu[S(16384)];E Qj=0,Qm=0;E Qk=X(n,j+Q6);G bonus[N];V ll free=Q2-R.U;F(E l=j,stop=T(1,j-Q6+1);l>=stop;--l){E x=a[l];Qk=X(Qk,j+hi[x]-l);F(E y:Xp[x])if(X2[y]>j)Qk=X(Qk,X2[y]-1);if(Qk==j||l<lo[v])Qr;ll o=Q7[j]-Q7[l-1],p=Q1[j]-Q1[l-1];
G Xn=w(a[l-1],v)-w(a[l-1],x);F(E r=j+1;r<=Qk;++r){E y=a[r];if(r-(j-l+1)<lo[y]){Qk=r-1;Qr;}if(l==j)bonus[r]=w(u,a[r+1])-w(y,a[r+1]);ll dc=(Q7[r]-Q7[j])*p-(Q1[r]-Q1[j])*o;if(dc>free&&Qo<0)Q0;G z=Xn+bonus[r]+w(y,x)-dc*rate;if(Qo>0&&(free<0||dc>free))
z-=Qo*rate*(T(0LL,dc-free)-T(0LL,-free));z+=J3*Qb::Xu[S(16384)];if(z>top)top=z,Qj=l,Qm=r;}}if(Qj)X4(Qj,j,j+1,Qm,INF,Qo,Qd);}Qf run(G Z,E phase,G Qn,G X3){Jm(1,n);Xo G Xv;Xo E Xi;if(!phase){moved=Xi=0;Xv=0;}E freq=3+X(11,Qb::numArcs/(n*30));G Q8=Q3();F(G t=Q8;t<Z;t=Q3()){
G progress=(t-Q8)/(Z-Q8);G Qo=(progress>0.86||phase==2)?-1:8+12*phase;G t0=(t-Qn)/(X3-Qn);if(Xi>=12288){G Jk=0.055*exp(-4.4*t0);G measured=(moved+1.0)/Xi;G Jj=Jf(0.14*log(Jk/measured),-0.11,0.11);Xv=Jf(Xv*0.965+Jj,-0.60,0.69);Xi=moved=0;}Xo V Qq active=Qp.U>0.984*Q2||Qy.U>0.96*Q2;if(active){Xo E tick;
Xo G pressure=Jf(0.08*Q2/T(1LL,Q2-Qy.U),1.,128.);if(t0<0.84){if((tick++&3)==0){G distance=(R.U-Q2)/G(T(1LL,Q2-Qy.U));pressure=Jf(pressure*exp(Jf(0.42*distance,-0.12,0.12)),1.,512.);Xw=pressure;X1=Q2/pressure;}Qo=0.35;}J5{X1=G(Q2);Qo=-1;if(R.U>Q2){R=Qp;Jm(1,n);}}}if(!active&&Qo<0&&R.U>Q2){R=Qp;Jm(1,n);}
Xi+=256;G J3=Qz*0.52*exp(Xv-1.65*t0-3.8*T(0.0,t0-0.89));F(E i=0;i<256;++i){if(!S(freq)){E j=1+S(n-1);E v=S(12);E r=v==0?64:v<5?26:11;sample(j,r,J3,Qo);}J5 if(!S(12))Qb::relocate(J3,Qo);J5 propose(J3,Qo,Qd);}}}}Qh slice{Qi Node{short x,l,r,via;ll fee;G val;};Node line[N][2*N];E Qk[N];Qf join(V Je&A,V Je&B){if(A.a==B.a)J;E pos0[N];F(E i=1;i<=n;++i){
E x=A.a[i];pos0[x]=i;line[i][Qk[i]=0]={short(x),0,0,0,0,0};}F(E i=1;i<=n;++i){E t=B.a[i];F(E j=pos0[t]-1;j>=i;--j){Q a=line[j][Qk[j]],b=line[j+1][Qk[j+1]];E u=a.x;++a.r;++b.l;a.fee+=len[t]*Ql[u]-len[u]*Ql[t];a.x=t;b.x=u;pos0[u]=j+1;line[j][++Qk[j]]=a;line[j+1][++Qk[j+1]]=b;}}G scale=1./T(1,A.Q4),rate=1./Q2;F(E i=1;i<=n;++i){E l=0;F(E j=0;j<=Qk[i];++j){Q&b=line[i][j];b.val=-INF;if(lo[b.x]>i||hi[b.x]<i)Q0;
Jc(l<=Qk[i-1]&&line[i-1][l].r<b.l)++l;F(E k=l;k<=Qk[i-1]&&line[i-1][k].r==b.l;++k){Q&a=line[i-1][k];Edge e=Qu[a.x][b.x];G z=a.val+scale*e.J1-2.e-6*e.J9;if(z>b.val)b.val=z,b.via=k;}b.val-=b.fee*rate;}}E j=0;F(E k=1;k<=Qk[n];++k)if(line[n][k].val>line[n][j].val)j=k;Je s;F(E i=n;i;--i){Q&p=line[i][j];s.a[i]=p.x;j=p.via;}s.X8();Xf(s);}}Qh Xe{Qi Arc{Q9 Qg,Q5;};Arc tab[N][N];G unitCost;
Q9 rolls[16384];Qf Ji(E Q4){J0 u0=233;F(E i=0;i<16384;++i){u0=u0*1664525+1013904223;rolls[i]=Q9(Qb::Xu[u0>>18]);}unitCost=1.0/(Q2*Qz);G u=1.0/(T(1,Q4)*Qz),v=2e-6/Qz;Q9 Xq[N],col[N];fill(Xq,Xq+n+1,-1e30f);fill(col,col+n+1,-1e30f);F(E x=0;x<=n;++x)F(E y=0;y<=n;++y){if(Qb::Xa[x][y]>1e20){tab[x][y]={-1e12f,1e12f};Q0;}
Q9 z=Q9(Qu[x][y].J1*u-Qu[x][y].J9*v);tab[x][y].Qg=z;Xq[x]=T(Xq[x],z);col[y]=T(col[y],z);}F(E x=0;x<=n;++x)F(E y=0;y<=n;++y){if(Qb::Xa[x][y]>1e20)Q0;Q9 regret=(Xq[x]+col[y])*0.5f-tab[x][y].Qg;Q9 dual=Q9(Qb::Xa[x][y]/Qz);tab[x][y].Q5=T(0.0f,0.75f*regret+0.25f*X(dual,regret+0.7f));}}E hintOutside[2][N];Jv<Qq X0,class Visit>
J2 Qf outside(E h,E Q6,Visit&visit){Qv E Jj=X0?-1:1;V Q&a=R.a;V E space=X0?h:n-h;E thin=abs(Q6);E extent=Q6<0?space:Q6;E high=X(space-1,extent),room=extent,seen=1;E cap[N];Q&hint=hintOutside[X0];F(E d=1;d<=high;++d){E j=h+Jj*d,t=j+E(X0),x=a[t];room=X(room,X0?t-lo[x]:hi[x]-t);if(!room)Qr;if(d>=seen){E y=a[t+Jj];if(X0?hi[y]<h:lo[y]>h+1)Q0;E z=hint[y];
if(z&&(X0?X2[z]<=h:X2[z]>h))Q0;F(E k:(X0?Xp[y]:Xh[y]))
if(X0?X2[k]<=h:X2[k]>h){hint[y]=k;goto reject;}}J5 if(cap[d+1]<d)Q0;{Q Xq=visit.line(X0?j:h,X0?h:j,Qd);Xq(j+Jj);E Qk=X(room,space-d);if(d>thin)Qk=X(Qk,thin);F(E k=2;k<=Qk;++k){E i=d+k,f=j+Jj*k;if(i>seen){E s=f+E(X0),y=a[s];E limit=X0?hi[y]-s:s-lo[y];F(E w:(X0?Xp[y]:Xh[y])){E b=X0?h-X2[w]:X2[w]-h-1;if(b>=0)limit=X(limit,b);}cap[i]=limit;seen=i;}if(cap[i]<d)Qr;Xq(f);}}reject:;}}Jv<class Visit>
J2 Qf neighbors(E h,E Q6,Visit&visit){outside<Qd>(h,Q6,visit);outside<Jb>(h,Q6,visit);V Q&a=R.a;E thin=abs(Q6);if(Q6<0)Q6=n;E X3=X(n,h+Q6);F(E p=h-1;p>=T(0,h-Q6)&&X3>h;--p){if(h-p>thin)X3=X(X3,h+thin);E x=a[p+1];X3=X(X3,h+hi[x]-p-1);F(E y:Xp[x])if(X2[y]>h)X3=X(X3,X2[y]-1);Q Xq=visit.line(p,h,Qd);F(E r=h+1;r<=X3;++r){if(r-(h-p)<lo[a[r]]){X3=r-1;Qr;}Xq(r);}}}
Qh lens{E style;J2 Qq legal(E p,E q,E r){V Q&a=R.a;if(unrestricted){if(q-p<=r-q){F(E i=q;i>p;--i)
F(E y:Xp[a[i]])if(X2[y]>q&&X2[y]<=r)J Qd;}J5{F(E i=q+1;i<=r;++i)
F(E y:Xh[a[i]])if(X2[y]>p&&X2[y]<=q)J Qd;}J Jb;}if(hi[a[q]]<r||lo[a[q+1]]>p+1)J Qd;F(E i=q;i>p;--i){E x=a[i];if(i+r-q>hi[x])J Qd;if(q-p<=r-q)F(E y:Xp[x])if(X2[y]>q&&X2[y]<=r)J Qd;}F(E i=q+1;i<=r;++i){E x=a[i];if(i-q+p<lo[x])J Qd;if(q-p>r-q)F(E y:Xh[x])if(X2[y]>p&&X2[y]<=q)J Qd;}J Jb;}Jv<class Visit>
J2 Qf complete(E u,E v,E b,Visit&Ju){if(u<v){F(E i=v+1;i<=X(n,v+b);++i)Ju(i);F(E i=u-1;i>=T(0,u-b);--i)Ju(i);}J5 if(u>v){E stop=X(u-1,v+b);F(E i=v+1;i<=stop;++i)Ju(i);F(E i=T(stop+1,u-b);i<u;++i)Ju(i);}}}Qi Move{G Jt=-INF;E p=0,q=0,r=0,h=0,gap=0;G plain=0;Qq apply()V{if(gap)J X4(p+1,q,q+gap+1,r,INF,flex?0:-1,Qd);Q&a=R.a;Q swapHead=[&](E i,E j){
Q u=Qu[a[i]][a[i+1]],v=Qu[a[i]][a[j+1]];R.J9+=v.J9-u.J9;R.Q4+=v.J1-u.J1;};R.U+=(Q7[r]-Q7[q])*(Q1[q]-Q1[p])
-(Q7[q]-Q7[p])*(Q1[r]-Q1[q]);swapHead(p,q);swapHead(q,r);swapHead(r,p);J0 short J3[N];Q*b=copy(a.Q8()+q+1,a.Q8()+r+1,J3);copy(a.Q8()+p+1,a.Q8()+q+1,b);ll u=Q7[p],v=Q1[p];F(E i=p+1;i<=r;++i){E x=J3[i-p-1];a[i]=x;X2[x]=i;Q7[i]=u+=len[x];Q1[i]=v+=Ql[x];}Xf(R);J Jb;}};Qi Selector{G Jg,J8,Qs;Move Jy,close;Move branch[4]{};J0 cursor=J0(S(16384));
J2 Qf X9(Move e){E i=3;Jc(i>0&&e.Jt>branch[i-1].Jt){branch[i]=branch[i-1];--i;}branch[i]=e;Jy.Jt=T(Jy.Jt,branch[3].Jt);}__attribute__((always_inline))J2 Qf submit(E p,E q,E r,G J1,G Js,E h,Qq filter){if(filter&&!lens::legal(p,q,r))J;if(J1>close.Jt)close={J1,p,q,r,0};if(Js>Jy.Jt)X9({Js,p,q,r,h,0,J1});}__attribute__((noinline))
Qf finalist(E u,E v,E t,G J1,G Js,Qq test){E p,q,r;if(u>v)p=v,q=t,r=u;J5 if(t<u)p=t,q=u,r=v;J5 p=u,q=v,r=t;V Q&a=R.a;Q9 A=tab[a[p]][a[q+1]].Q5,B=tab[a[r]][a[p+1]].Q5,C=tab[a[q]][a[r+1]].Q5;Q9 high=T({A,B,C});if(X({A,B,C})<0){if(J1<=T(close.Jt,1e-6)||high<0)J;Js=-INF;}E h=high==A?p:high==B?p+r-q:r;submit(p,q,r,J1,Js,h,test);}Qi Sweep{Selector&sel;E u,v,i,y;ll dL,dP,constant;
G base;Q9 Q5;Qq test;__attribute__((always_inline))J2 Qf operator()(E t)V{V Q&a=R.a;ll dc=dP*Q7[t]-dL*Q1[t]+constant;if(!flex&&dc>Q2-R.U)J;E x=a[t],j=a[t+1];Arc b=tab[y][j],c=tab[x][i];G J1=base-dc*unitCost+b.Qg+(c.Qg-tab[x][j].Qg);G Js=J1+sel.Jg*T(Q5,T(b.Q5,c.Q5))
+sel.J8*rolls[(sel.cursor++)&16383];if(__builtin_expect((J1>sel.close.Jt)|(Js>sel.Jy.Jt),Qd))
sel.finalist(u,v,t,J1,Js,test);}};__attribute__((always_inline))J2 Sweep line(E u,E v,Qq test){V Q&a=R.a;E x=a[u],i=a[u+1],y=a[v],j=a[v+1];ll dL=Q7[v]-Q7[u],dP=Q1[v]-Q1[u];Arc e=tab[x][j];J{*this,u,v,i,y,dL,dP,dL*Q1[u]-dP*Q7[u],Qs+(e.Qg-tab[x][i].Qg)-tab[y][j].Qg,e.Q5,test};}J2 Qf operator()(E p,E q,E r,E s){V Q&a=R.a;
ll la=Q7[q]-Q7[p],lb=Q7[s]-Q7[r],lm=Q7[r]-Q7[q];ll pa=Q1[q]-Q1[p],pb=Q1[s]-Q1[r],pm=Q1[r]-Q1[q];ll dc=lb*(pa+pm)-pb*(la+lm)+lm*pa-pm*la;if(!flex&&dc>Q2-R.U)J;E x=a[p],y=a[q],z=a[r],w=a[s];E i=a[p+1],j=a[q+1],k=a[r+1],m=a[s+1];Arc b=tab[x][k],c=tab[w][j],d=tab[z][i],e=tab[y][m];G J1=Qs-dc*unitCost+(b.Qg-tab[x][i].Qg)
+(c.Qg-tab[w][m].Qg)+(d.Qg-tab[z][k].Qg)
+(e.Qg-tab[y][j].Qg);Qq taboo=X({b.Q5,c.Q5,d.Q5,e.Q5})<0;if(J1>close.Jt&&(!taboo||(J1>1e-6&&
T({b.Q5,c.Q5,d.Q5,e.Q5})>=0)))
close={J1,p,q,s,0,r-q};if(taboo)J;Q9 Q5=T({b.Q5,c.Q5,d.Q5,e.Q5});G Js=J1+Jg*Q5+J8*Qb::Xu[S(16384)];if(Js>Jy.Jt){E h=Q5==b.Q5?p:Q5==c.Q5?p+s-r:Q5==d.Q5?p+s-q:s;X9({Js,p,q,s,h,r-q,J1});}}};Jv<class Visit>
J2 Qf bridges(E h,E Q6,E Qa,Visit&visit){V Q&a=R.a;F(E d=1;d<=Qa;++d)F(E u:{h,h-d}){if(u<0||u+d>n)Q0;E Qj=T(0,u-Q6),Qm=X(n-d,u+Q6);F(E i=u+1;i<=u+d;++i){E x=a[i];Qj=T(Qj,u+lo[x]-i);Qm=X(Qm,u+hi[x]-i);F(E y:Xh[x])if(X2[y]<=u)Qj=T(Qj,X2[y]);F(E y:Xp[x])if(X2[y]>u+d)Qm=X(Qm,X2[y]-d-1);}F(E v=Qj;v<=u-d-1;++v){Qq ok=Jb;F(E i=v+1;i<=v+d&&ok;++i){
E x=a[i];if(hi[x]<i+u-v)ok=Qd;J5 F(E y:Xp[x])if(X2[y]>v+d&&X2[y]<=u){ok=Qd;Qr;}}if(ok)visit(v,v+d,u,u+d);}F(E v=u+d+1;v<=Qm;++v){Qq ok=Jb;F(E i=v+1;i<=v+d&&ok;++i){E x=a[i];if(lo[x]>i+u-v)ok=Qd;J5 F(E y:Xh[x])if(X2[y]>u+d&&X2[y]<=v){ok=Qd;Qr;}}if(ok)visit(u,u+d,v,v+d);}}}Jv<class Visit>
J2 Qf others(E h,E Q6,E Qa,Visit&visit){if(Q6<0)Q6=n;if(Qa>0)bridges(h,Q6,Qa,visit);}Qi Removed{Arc*Qu;Q9 Q5;};Qi Schedule{G pivotShare;E bridgeWidth;};Jv<Qq X0>
J2 E selectPorts(E Xr,E Jw,E*list){V Q&a=R.a;E x=X0?a[Xr+1]:a[Xr],z=X0?a[Xr]:a[Xr+1];V Q&cand=X0?Xm[x]:Jr[x];Q9 U[16];E k=0;E c=0;E half=0;Qv E nlook=18;F(E y:cand){if(y==z)Q0;if(++c>nlook)Qr;E q=X2[y]-E(!X0),old=X0?a[q+1]:a[q];Q link=X0?tab[y][x]:tab[x][y];Q current=X0?tab[y][old]:tab[old][y];if(link.Q5<0)Q0;E Xn=abs(Xr-q);
Q9 key=current.Q5-link.Q5;key-=.0024f*Xn;key+=.13f*Q9(Qb::Xu[S(16384)]);if(k==Jw&&key<=U[k-1])Q0;E j=X(k,Jw-1);Jc(j>half&&U[j-1]<key){U[j]=U[j-1];list[j]=list[j-1];--j;}list[j]=y;U[j]=key;k=X(Jw,k+1);}J k;}Jv<class Visit>
Qf chase(E u,E v,E Qa,E quota,Visit&Ju){Q Xq=Ju.line(u,v,Jb);lens::complete(u,v,Qa,Xq);if(!quota)J;Q&a=R.a;Q tryCut=[&](E t){if(u<v){if(t>v+Qa)Xq(t);J5 if(t<u-Qa)Xq(t);}J5 if(v+Qa<t&&t<u-Qa)Xq(t);};E Xg=0;F(E z:Jr[a[v]]){if(Xg++==quota)Qr;tryCut(X2[z]-1);}Xg=0;F(E z:Xm[a[u+1]]){if(Xg++==quota)Qr;tryCut(X2[z]);}}Jv<class Visit>
Qf fillPorts(E h,Visit&Ju,E Jw,E Qa,E quota){E t[16];E k=selectPorts<Qd>(h,Jw,t);F(E j=0;j<k;++j)chase(h,X2[t[j]]-1,Qa,quota,Ju);k=selectPorts<Jb>(h,Jw,t);F(E j=0;j<k;++j)chase(X2[t[j]],h,Qa,quota,Ju);}Qv E maxNodes=36;Qi Node{Je s;E Jz,depth,h;Move edit;};Qi Pending{Move m;E from;};Xo Node tree[maxNodes];Jv<Qq tilted=Qd>
E descend(E h,E limit,E Q6,G Jg,G jitter,G J3,E Qa,E Xn=0){E style=lens::style;Xo Pending Jx[4*maxNodes];E Qe=0,current=0;Q restore=[&](E Jk){if(Jk==current)J;E a=current,b=Jk,l=n+1,r=0;Jc(a!=b){if(a<b)swap(a,b);Q&v=tree[a];l=X(l,v.edit.p+1);r=T(r,v.edit.r);a=v.Jz;}R=tree[Jk].s;Jm(l,r);current=Jk;};G initial=tilted?0:R.Qg(),cutoff=-J3*noise[S(16384)];
tree[0].s=R;tree[0].depth=0;tree[0].h=h;E tail=0;Move Xk;F(E at=0;at<limit;++at){V Node&node=tree[at];G Qs=tilted?node.edit.plain:(R.Qg()-initial)/Qz;Removed history[4*maxNodes];E Y=0;F(E p=at;p;p=tree[p].Jz){V Move&e=tree[p].edit;V Q&a=tree[tree[p].Jz].s.a;Q ban=[&](E j){Arc&x=tab[a[j]][a[j+1]];history[Y++]={&x,x.Q5};x.Q5=-1;};ban(e.p);ban(e.q);ban(e.r);if(e.gap)ban(e.q+e.gap);}
Selector Ju{Jg,jitter,Qs,{},{}};Ju.close.Jt=T(cutoff,Xk.Jt);Ju.Jy.Jt=Ju.close.Jt-.3500000001;E extent=Q6;if(at&&Xn&&!S(2))extent=Q6<0?(S(2)?22:11):-1-S(5);if(style==1){neighbors(node.h,4,Ju);fillPorts(node.h,Ju,5,4,4);}J5{if(!Qa&&extent>0&&at%4)extent=X(4,extent);neighbors(node.h,extent,Ju);if(Qa)others(node.h,extent,Qa,Ju);}Jc(Y){Q x=history[--Y];x.Qu->Q5=x.Q5;}
if(Ju.close.Jt>Xk.Jt){Xk=Ju.close;tail=at;}if(Xk.Jt>1e-6||at+1==limit)Qr;F(V Move&e:Ju.branch){if(e.Jt<T(cutoff,Xk.Jt)-0.35)Qr;Jx[Qe++]={e,at};}if(!Qe)Qr;E f=0;F(E j=1;j<Qe;++j)if(Jx[j].m.Jt>Jx[f].m.Jt)f=j;Q[m,from]=Jx[f];Jx[f]=Jx[--Qe];if(m.Jt<T(cutoff,Xk.Jt)-0.35)Qr;restore(from);if(!m.apply())Qr;current=at+1;tree[at+1]={R,from,tree[from].depth+1,m.h,m};}
if(Xk.Jt>cutoff){restore(tail);if(Xk.apply()){J tree[tail].depth+1;}}restore(0);J 0;}Qf campaign(G Z,E Qa){if(Q3()>=Z)J;R=Qp;Jm(1,n);Ji(R.Q4);G Q8=Q3();F(G t=Q8;t<Z;t=Q3()){G progress=(t-Q8)/(Z-Q8);G J3=.43*exp(log(.052/.43)*progress);F(E bat=0;bat<8;++bat){E h=S(n+1);E tournament=S(6);
Q U=[](E j){J tab[R.a[j]][R.a[j+1]].Q5;};F(E i=0;i<tournament;++i){E p=S(n+1);if(U(p)>U(h))h=p;}E v=S(12);E Q6=v==0?51:v<5?22:11;if(!Qa&&v<4)Q6=-1-S(5);G Jg=.70+.03*S(11);G jitter=.026+.019*S(6)+J3*.35;descend(h,12,Q6,Jg,.55*jitter,J3,Qa);}}}Qi Lease{Arc*at;Arc saved;G rent;Qf set(G strength)V{at->Qg=saved.Qg-rent*strength;
at->Q5=saved.Q5+rent*strength;}};E choose(E l,E r){Q J6=[](E j){J tab[R.a[j]][R.a[j+1]].Q5;};E h=l+S(r-l+1);F(E k=S(7);k;--k){E p=l+S(r-l+1);if(J6(p)>J6(h))h=p;}J h;}Qf tide(G Z,E Qa){if(Q3()>=Z)J;R=Qp;Jm(1,n);Ji(R.Q4);tree[0].edit={};E age[N]{},Xb[N];iota(Xb,Xb+n+1,0);G Q8=Q3();Lease old[N];Jc(Q3()<Z){F(E j=0;j<=n;++j){
E x=R.a[j],y=R.a[j+1];if(Xb[x]!=y)Xb[x]=y,age[x]=0;++age[x];Arc&e=tab[x][y];G f=(.30+.23*S(7))*Jf(.70+.60*e.Q5,.6,1.9)*X(1.,.50+.25*age[x]);old[j]={&e,e,.18*f};}Je anchor=R;E period=2*n;F(E i=0;i<period;i+=8){G now=Q3();if(now>=Z)Qr;G t=(now-Q8)/(Z-Q8);G J3=.45*exp(log(.042/.45)*t);G strength=T(0.,1-1.6*i/period)*(1.2-t);if(flex){
G drift=G(R.U-Q2)/T(1LL,Q2-Qy.U);Xw=Jf(Xw*exp(Jf(.145*drift,-.045,.045)),1.,1024.);unitCost=Xw/(Q2*Qz);}F(E j=0;j<=n;++j)old[j].set(strength);F(E k=0;k<8;++k){E h=choose(0,n),v=S(12);E Q6=v==0?51:v<5?22:11;if(!Qa&&v<4)Q6=-1-S(5);G Jg=.70+.03*S(11);G jitter=.026+.019*S(6)+J3*.35;descend<Jb>(h,E(5+15*t),Q6,Jg,.55*jitter,J3,Qa);
}}if(!flex)slice::join(anchor,R);F(E j=0;j<=n;++j)old[j].set(0);}}__attribute__((Jk("avx2"),noinline))
Qf balance(Q9 a[][N],G*Xq,G*col){E m=(n+1)&~3;F(E it=0;it<10;++it){G Jy[N]{};F(E x=0;x<=n;++x){__m256d v=_mm256_setzero_pd();F(E y=0;y<m;y+=4)
v=_mm256_add_pd(v,_mm256_mul_pd(_mm256_cvtps_pd(_mm_loadu_ps(a[x]+y)),_mm256_loadu_pd(col+y)));G t[4];_mm256_storeu_pd(t,v);G sum=(t[0]+t[1])+(t[2]+t[3]);F(E y=m;y<=n;++y)sum+=a[x][y]*col[y];Xq[x]=1./T(1.e-28,sum);v=_mm256_set1_pd(Xq[x]);F(E y=0;y<m;y+=4)
_mm256_storeu_pd(Jy+y,_mm256_add_pd(_mm256_loadu_pd(Jy+y),_mm256_mul_pd(_mm256_cvtps_pd(_mm_loadu_ps(a[x]+y)),v)));F(E y=m;y<=n;++y)Jy[y]+=a[x][y]*Xq[x];}F(E y=0;y<=n;++y)col[y]=1./T(1.e-28,Jy[y]);}}Qf rescale(E style){Xo Q9 a[N][N];G Xq[N],col[N],mx[N];fill_n(Xq,n+1,1.);fill_n(col,n+1,1.);G J3=.125;G inv=1./J3;G U=1.;G local=style?.0016:.0065;F(E i=0;i<=n;++i){E x=R.a[i];G z=-INF;
F(E j=0;j<=n;++j){E y=R.a[j+1];G w=tab[x][y].Qg-local*abs(i-j);if(U&&i!=j&&x&&y){ll dl=Q7[j]-Q7[i],dp=Q1[j]-Q1[i];G b=unitCost*X(dl*Ql[x]-dp*len[x],dp*len[y]-dl*Ql[y]);w-=U*Jf(b,-.12,1.2);}z=T(z,w);a[x][y]=w;}mx[x]=z;F(E y=0;y<=n;++y){G v=(a[x][y]-z)*inv;a[x][y]=v<-22.?0:Q9(exp(v));}}if(__builtin_cpu_supports("avx2"))balance(a,Xq,col);J5 F(E it=0;it<10;++it){G Jy[N]{};F(E x=0;x<=n;++x){
G sum=0.;F(E y=0;y<=n;++y)sum+=a[x][y]*col[y];Xq[x]=1./T(1.e-28,sum);F(E y=0;y<=n;++y)Jy[y]+=a[x][y]*Xq[x];}F(E y=0;y<=n;++y)col[y]=1./T(1.e-28,Jy[y]);}F(E x=0;x<=n;++x){Xq[x]=mx[x]-J3*log(Xq[x]);col[x]=-J3*log(col[x]);}F(E x=0;x<=n;++x)F(E y=0;y<=n;++y){Arc&e=tab[x][y];e.Q5=T(0.,Xq[x]+col[y]-e.Qg);}}Qh market{Qi EdgeBid{E x,y;Q9 w;};Qv E Q6=54;Qv Q9 J3=.11f;
Xo EdgeBid bids[N*(2*Q6+1)];Qf quote(){Ji(R.Q4);V Q&a=R.a;E earliest[N]{},latest[N]{};F(E x=1;x<=n;++x){earliest[x]=lo[x];latest[x]=hi[x];F(E y:Xh[x])earliest[x]=T(earliest[x],X2[y]+1);F(E y:Xp[x])latest[x]=X(latest[x],X2[y]-1);}Q Xn=[&](E x,E i,E k){J Ql[x]*(Q7[k]-Q7[i])-len[x]*(Q1[k]-Q1[i]);};Q9 u[N],v[N],w[N];E Qe=0;fill_n(u,n+1,-1.e30f);fill_n(v,n+1,-1.e30f);
F(E i=0;i<=n;++i)F(E j=T(0,i-Q6);j<=X(i+Q6,n);++j){E x=a[i],y=a[j+1];if(Qb::Xa[x][y]>1.e20)Q0;Q9 Xt=0;if(x&&y&&i!=j){E Qj=X(i,j),Qm=T(i,j);E p=Jf(i>j?earliest[x]:earliest[y]-1,Qj,Qm);E q=Jf(i>j?latest[y]-1:latest[x],Qj,Qm);Q meet=[&](E k){J Xn(x,i,k)+Xn(y,j,k);};ll low=X({meet(p),meet(q),meet((p+q)/2)});Xt=Jf(Q9(low*unitCost),-.8f,1.8f);if(p>q)Xt+=.50f;}
Q9 z=tab[x][y].Qg-.60f*Xt;u[x]=T(u[x],z);v[y]=T(v[y],z);bids[Qe++]={x,y,z};}F(E x=0;x<=n;++x)u[x]*=.5f,v[x]*=.5f;E top=0;F(E i=0;i<Qe;++i){Q[x,y,z]=bids[i];Q9 d=(z-u[x]-v[y])/J3;if(d>=-9)bids[top++]={x,y,expf(X(d,0.f))};}Q9 Xq[N],col[N];fill_n(col,n+1,1.f);F(E it=0;it<5;++it){fill_n(w,n+1,.0001f);F(E i=0;i<top;++i){Q[x,y,z]=bids[i];w[x]+=z*col[y];}F(E x=0;x<=n;++x)Xq[x]=1.f/w[x];fill_n(w,n+1,.0001f);
F(E i=0;i<top;++i){Q[x,y,z]=bids[i];w[y]+=z*Xq[x];}F(E y=0;y<=n;++y)col[y]=1.f/w[y];}F(E x=0;x<=n;++x){u[x]-=J3*logf(Xq[x]);v[x]-=J3*logf(col[x]);}F(E x=0;x<=n;++x)F(E y=0;y<=n;++y){Arc&e=tab[x][y];if(Qb::Xa[x][y]>1.e20)Q0;Q9 market=T(.0f,u[x]+v[y]-e.Qg-J3*.70f);e.Q5+=Jf(.7f*(market-e.Q5),-.6f,.6f);}}}Qh stream{Qv E period=4;Qi Mark{Arc base;E Qe;G rent;
Qf change(Arc&Qu,G amount,E delta){if(!Qe)base=Qu;Qe+=delta;if(Qe){rent+=amount;Qu={base.Qg-Q9(rent),base.Q5+Q9(rent)};}J5{rent=0;Qu=base;}}};Mark mark[N][N];Qi Slot{E other[N];G Jl[N];Qf erase(){F(E x=0;x<=n;++x){E y=other[x];mark[x][y].change(tab[x][y],-Jl[x],-1);}}Qf capture(G rate){F(E i=0;i<=n;++i){E x=R.a[i],y=R.a[i+1];Mark&memo=mark[x][y];Arc&e=tab[x][y];
V Arc&original=memo.Qe?memo.base:e;other[x]=y;Jl[x]=rate*Jf(.58+.85*original.Q5,.6,1.9);memo.change(e,Jl[x],1);}}};Qi History{Slot path[period];E at=0,Y=0;Qf push(G t){if(Y==period)path[at].erase();J5++Y;path[at].capture(.12*(1-t)/period);if(++at==period)at=0;}Qf clear(){F(E i=0;i<Y;++i)path[i].erase();Y=at=0;}};}Qf streamSearch(G Z,E Qa){if(Q3()>=Z)J;R=Qp;Jm(1,n);
Ji(R.Q4);tree[0].edit={};Xo stream::History memory;E countdown=0;G Jy=Q3();G Q8=Q3();F(G now=Q8;now<Z;now=Q3()){G t=(now-Q8)/(Z-Q8);if(now>=Jy){memory.clear();market::quote();Jy+=T(.052,(Z-Q8)/14);countdown=0;}if(countdown<=0){memory.push(t);countdown+=T(12,n/7);}countdown-=8;G J3=.45*exp(log(.042/.45)*t);F(E k=0;k<8;++k){E h=choose(0,n),v=S(12);
E Q6=!Qa&&v<4?-1-S(5):11;G Jg=.70+.03*S(11);G jitter=.026+.019*S(6)+J3*.35;descend<Jb>(h,E(5+15*t),Q6,Jg,.55*jitter,J3,Qa);}}memory.clear();}__attribute__((Jk("avx2"),noinline))
E changes(V E*old,E*changed){E q=0,num=0;V Q*a=R.a.data();F(;q+7<=n;q+=8){Q keys=_mm256_cvtepu16_epi32(_mm_loadu_si128((V __m128i*)(a+q)));Q x=_mm256_i32gather_epi32(old,keys,4);Q y=_mm256_cvtepu16_epi32(_mm_loadu_si128((V __m128i*)(a+q+1)));J0 bits=255u^J0(_mm256_movemask_ps(_mm256_castsi256_ps(_mm256_cmpeq_epi32(x,y))));F(;bits;bits&=bits-1)changed[num++]=q+__builtin_ctz(bits);}
F(;q<=n;q++)if(old[a[q]]!=a[q+1])changed[num++]=q;J num;}Qf orbit(G Z,E Qa){V Qq avx=__builtin_cpu_supports("avx2");if(Q3()>=Z)J;Ji(Qp.Q4);tree[0].edit={};E old[N],changed[N];E counter=0;Arc backup[N];Jc(Q3()<Z){R=Qp;Jm(1,n);Je anchor=R;if(counter++%15==0)rescale(lens::style);E Jk=36;E Xr=choose(0,n),num=0;F(E i=0;i<=n;++i){E x=R.a[i];old[x]=R.a[i+1];
backup[x]=tab[x][old[x]];}E duration=X(1152,Jk*15);Q findRoot=[&](G time){if(!num)J Xr;if(S(6)==0&&time<.48)J choose(0,n);E h=changed[S(num)];if(!S(3))J h;E d=2+S(time>.6?8:18);J choose(T(0,h-d),X(n,h+d));};G integral=.05;F(E i=0;i<duration;i+=6){if(Q3()>=Z)Qr;G t=G(i)/duration;G zone=0.59;G error=(Jk-num)/G(Jk);integral=Jf(integral+.045*error,-.17,.42);
G force=t<zone?Jf(integral+.18*error,-.19,.60):0.;F(E x=0;x<=n;++x)
tab[x][old[x]]={Q9(backup[x].Qg-force),T(0.f,Q9(backup[x].Q5+force))};G J3=t<zone?0.2:.21*exp(-2.2*(t-zone)/(1.-zone));F(E j=0;j<6;++j){E h=findRoot(t);E p=S(12),r=p==0?43:p<6?18:10;if(!Qa&&p<4)r=-1-S(5);if(!descend<Jb>(h,E(7+14*t),r,.70+.03*S(11),.035+.15*J3,J3,Qa))Q0;if(avx){num=changes(old,changed);Q0;}num=0;F(E q=0;q<=n;++q)
if(old[R.a[q]]!=R.a[q+1])changed[num++]=q;}if(!num&&t>zone)Qr;}slice::join(anchor,R);F(E x=0;x<=n;++x)tab[x][old[x]]=backup[x];}}Schedule schedule(){E pins=0;G Ja=0;F(E x=1;x<=n;++x)pins+=hi[x]==lo[x];F(E j=0;j<=n;++j)
Ja+=Qb::Xa[Qp.a[j]][Qp.a[j+1]];G pressure=(n*costScale/Qz)*(Ja/((n+1)*Qz));G share=0.43+0.34*Jf((pressure-4.3)/4.0,0.0,1.0);if(pins*20>n)J{T(0.73,share),3};J{share,0};}}Qh relink{using Jp=Xc;Qv E K=64;Qi Segment{E l,r,Jh,Qk,Y,low,high;ll o,p;Jp need,costly;};Segment part[K];E Xb[N],k,length,route[K],answer[K];G mat[K][K],Ja[K][K],scale,cap;ll inversion[K][K];
Qi Arc{E to;G regret;};Arc moves[K][K];E Jw[K],work;Jp late[N],Xz[N];Jp partner[K];Qq improved;Qf dfs(Jp Qt,E x,E at,E depth,G spent,ll Xj,ll limit,Jp lost){if(Qt==0){G Xa=spent+Ja[x][0];if(Xa+1e-13<cap){cap=Xa;copy(route,route+k,answer);improved=Jb;}J;}if(--work<0||(late[at]&Qt))J;G bound=spent;F(Jp rows=lost;rows;rows&=rows-1){E i=__builtin_ctzll(rows);
G low=Ja[i][0];F(E p=0;p<Jw[i];++p){if(moves[i][p].regret>=low)Qr;if(Qt>>moves[i][p].to&1){low=moves[i][p].regret;Qr;}}bound+=low;if(bound>=cap)J;}Jp Jd=Xz[at]&Qt;F(E h=0;h<Jw[x];++h){Q[y,residual]=moves[x][h];G z=spent+residual;if(z>=cap||work<0)Qr;if(!(Jd>>y&1))Q0;V Q&b=part[y];if(b.need&Qt)Q0;Jp rem=Qt^(1ULL<<y);if(late[at+b.Y]&rem)Q0;ll fee=0;
F(Jp m=rem&b.costly;m;m&=m-1)
fee+=inversion[y][__builtin_ctzll(m)];if(Xj+fee>limit)Q0;z+=scale*fee;if(z>=cap)Q0;route[depth]=y;dfs(rem,y,at+b.Y,depth+1,z,Xj+fee,limit,(lost|partner[y])&Qt);}}Qh completion{Qv E W=256;Qi State{Jp rem;G spent;ll Xj;E x,at,Jz;};Qi Key{G Jt;E index;Qq operator<(V Key&b)V{J Jt<b.Jt;}};State front[W],nodes[W*K];Key keys[W*K];E prevState[K][W],choice[K][W];
J0 char rows[K][K],cols[K][K];G shadow=1;Qq splice=Jb;G stopAt=INF;J2 Jp bit(E x){J 1ULL<<x;}J2 E low(Jp x){J __builtin_ctzll(x);}Qf run(ll limit,E Qa){V Jp all=~0ULL>>(63-k);G tail[K]{};ll feeTail[K]{};tail[k]=Ja[k][0];F(E y=k-1;y>0;--y){ll fee=0;F(Jp m=part[y].costly&((~0ULL<<y)<<1);m;m&=m-1)
fee+=inversion[y][low(m)];tail[y]=tail[y+1]+scale*fee+Ja[y][y+1];feeTail[y]=feeTail[y+1]+fee;}Q close=[&](E d,E f,E y,G v){if(v+1e-13>=cap)J;cap=v;improved=Jb;F(E i=d+1;i<k;++i)answer[i]=i+1;answer[d]=y;F(E h=d;h>0;--h){answer[h-1]=choice[h][f];f=prevState[h][f];}};F(E i=0;i<=k;++i){E h=0;F(E j=0;j<=k;++j)if(j!=i)rows[i][h]=cols[i][h]=j,++h;sort(rows[i],rows[i]+k,[i](E x,E y){J Ja[i][x]<Ja[i][y];});
sort(cols[i],cols[i]+k,[i](E x,E y){J Ja[x][i]<Ja[y][i];});}front[0]={all^1,0,0,0,1,0};E Jx=1;F(E d=0;d<k;++d){if(!(d&3)&&Q3()>=stopAt)J;E cnt=0;Jp suffix=all&((~0ULL<<(d+1))<<1);F(E f=0;f<Jx;++f){V Q&s=front[f];Jp rem=s.rem;if(d==k-1){E y=low(rem);if(!(Xz[s.at]&rem))Q0;G v=s.spent+Ja[s.x][y]+Ja[y][0];close(d,f,y,v);Q0;}Jp ready=0,unlock[K]{};F(Jp z=rem;z;z&=z-1){E i=low(z);
Jp r=part[i].need&rem;if(!r)ready|=bit(i);J5 if(!(r&(r-1)))unlock[low(r)]|=bit(i);}Jp allowed=ready&Xz[s.at];if(!allowed)Q0;G ro=0,co=0,outgoing[K],incoming[K],debt[K]{};if(shadow>0){F(Jp z=rem;z;z&=z-1){E i=low(z);V Q*p=rows[i];Jc(!(bit(*p)&(rem|1)))++p;E j=*p++;G a=Ja[i][j];ro+=a;outgoing[i]=a;if(allowed&bit(j)){Jc(!(bit(*p)&(rem|1)))++p;debt[j]+=Ja[i][*p]-a;}}F(Jp z=rem|1;z;z&=z-1){E j=low(z);
V Q*p=cols[j];Jc(!(bit(*p)&rem))++p;co+=incoming[j]=Ja[*p][j];}if(s.spent+ro>=cap)Q0;}F(Jp z=allowed;z;z&=z-1){E y=low(z);G v=s.spent+Ja[s.x][y];if(v>=cap)Q0;Jp r=rem^bit(y);E t=s.at+part[y].Y;if(late[t]&r)Q0;Jp nxt=(ready|unlock[y])&r&Xz[t];if(!nxt)Q0;ll fee=0;F(Jp m=part[y].costly&r;m;m&=m-1)fee+=inversion[y][low(m)];if(s.Xj+fee>limit)Q0;v+=scale*fee;
if(splice&&r==suffix&&s.Xj+fee+feeTail[d+2]<=limit)
close(d,f,y,v+Ja[y][d+2]+tail[d+2]);G Jt=v;if(shadow>0){V Q*p=rows[y];Jc(!(bit(*p)&nxt))++p;G out=ro+debt[y]-outgoing[y]+Ja[y][*p],in=co-incoming[y];if(v+T(in,out)>=cap)Q0;Jt+=shadow*(0.78*out+0.55*in);}J5 if(v>=cap)Q0;if(splice&&r==suffix&&y==d+1)Jt=-1;keys[cnt]={Jt,cnt};nodes[cnt++]={r,v,s.Xj+fee,y,t,f};}}if(!cnt)Qr;E Jk=X(cnt,Qa+Qa/2);if(cnt>Jk)nth_element(keys,keys+Jk,keys+cnt);E id[W*4]{};
E distinct=0;F(E h=0;h<Jk;++h){V Q&s=nodes[keys[h].index];E p=E((s.rem^(s.x*0x9e3779b97f4a7c15ULL))*0xbf58476d1ce4e5b9ULL>>54);Jc(id[p]){Q&a=keys[id[p]-1];Q&b=nodes[a.index];if(s.rem==b.rem&&s.x==b.x){if(s.spent<b.spent)a=keys[h];Qr;}p=(p+1)&(W*4-1);}if(!id[p]){keys[distinct]=keys[h];id[p]=++distinct;}}if(distinct>Qa)nth_element(keys,keys+Qa,keys+distinct);Jx=X(Qa,distinct);F(E h=0;h<Jx;++h){front[h]=nodes[keys[h].index];
prevState[d+1][h]=front[h].Jz;choice[d+1][h]=front[h].x;}}}}Qf solveRegion(V Je&s,E Qn,E X3,V E*cuts,E Qe,Qq X0,E visits){length=X3-Qn+1;k=Qe;V Q&a=s.a;part[0]={};part[0].Qk=X0?a[X3+1]:a[Qn-1];part[0].Jh=X0?a[Qn-1]:a[X3+1];part[0].low=part[0].high=0;fill(Xb,Xb+n+1,0);fill(late,late+length+2,0);fill(Xz,Xz+length+2,0);F(E i=1;i<=k;++i){Segment&b=part[i];b={};E t=X0?k-i:i-1;b.l=cuts[t];
b.r=cuts[t+1]-1;b.Jh=a[X0?b.r:b.l];b.Qk=a[X0?b.l:b.r];b.Y=b.r-b.l+1;b.low=1;b.high=length+1-b.Y;F(E j=b.l;j<=b.r;++j){E x=a[j];E Xv=X0?b.r-j:j-b.l;b.o+=X0?Ql[x]:len[x];b.p+=X0?len[x]:Ql[x];b.low=T(b.low,(X0?X3-hi[x]:lo[x]-Qn)+1-Xv);b.high=X(b.high,(X0?X3-lo[x]:hi[x]-Qn)+1-Xv);F(E y:(X0?Xp[x]:Xh[x]))
if(Xb[y]&&Xb[y]!=i)b.need|=1ULL<<Xb[y];Xb[x]=i;}late[b.high+1]|=1ULL<<i;F(E j=b.low;j<=b.high;++j)Xz[j]|=1ULL<<i;}F(E j=1;j<=length+1;++j)late[j]|=late[j-1];ll old=0;F(E i=1;i<=k;++i){Q&b=part[i];F(Jp m=b.need;m;m&=m-1)b.need|=part[__builtin_ctzll(m)].need;F(E j=1;j<i;++j){Q&f=part[j];if((b.need>>j&1)||b.low+b.Y>f.high)Q0;ll diff=f.o*b.p-b.o*f.p;if(diff>0){f.costly|=1ULL<<i;inversion[j][i]=diff;old+=diff;}J5 if(diff<0){
b.costly|=1ULL<<j;inversion[i][j]=-diff;}}}Jp downstream[K]{};if(visits<0){F(E j=1;j<=k;++j)
F(Jp m=part[j].need;m;m&=m-1)
downstream[__builtin_ctzll(m)]|=1ULL<<j;}V G invQ=1.0/T(1,s.Q4);F(E i=0;i<=k;++i){V Q&b=part[i];F(E j=0;j<=k;++j){V Q&c=part[j];mat[i][j]=10;if(i==j||(b.need>>j&1))Q0;if(visits<0&&((!i&&c.need)||(!j&&downstream[i])
||(downstream[i]&c.need)))Q0;if(j&&(i?(b.low+b.Y>c.high||b.high+b.Y<c.low):c.low>1))Q0;if(!j&&b.high+b.Y<=length)Q0;Edge e=X0?Qu[c.Jh][b.Qk]:Qu[b.Qk][c.Jh];mat[i][j]=2e-6*e.J9-invQ*e.J1;}}AssignmentDual dual;Q assignment=minAssignment(k+1,[](E i,E j){J mat[i][j];},&dual);F(E j=0;j<=k;++j){E i=assignment.second[j];partner[j]=1ULL<<i;G Xq=1,col=1;F(E z=0;z<=k;++z){
if(z!=j)Xq=X(Xq,mat[i][z]-dual.u[i]-dual.v[z]);if(z!=i)col=X(col,mat[z][j]-dual.u[z]-dual.v[j]);}G Xn=0.5*(Xq-col);dual.u[i]+=Xn;dual.v[j]-=Xn;}scale=1.0/Q2;cap=scale*old;F(E i=0;i<=k;++i){F(E j=0;j<=k;++j)
Ja[i][j]=mat[i][j]-dual.u[i]-dual.v[j];cap+=Ja[i][i==k?0:i+1];}if(cap<1e-12)J;if(visits>=0)F(E i=0;i<=k;++i){Jw[i]=0;F(E j=1;j<=k;++j){if(mat[i][j]==10||Ja[i][j]>=cap)Q0;moves[i][Jw[i]++]={j,Ja[i][j]};}sort(moves[i],moves[i]+Jw[i],[](Arc x,Arc y){J x.regret<y.regret;});}improved=Qd;work=visits;if(visits<0)completion::run(old+(Q2-s.U),-visits);J5 dfs((~0ULL>>(63-k))^1,0,1,0,0,0,old+(Q2-s.U),0);
if(!improved)J;Je trial=s;E dst=Qn;F(E i=0;i<k;++i){V Q&b=part[answer[X0?k-1-i:i]];F(E j=b.l;j<=b.r;++j)trial.a[dst++]=s.a[j];}trial.X8();Xf(trial);}Qf search(G Z){F(E it=0;Q3()<Z;++it){E cnt=X(n,15+S(22));E Jn=X(n,cnt+(S(2)?0:S(2*cnt)));E l=1+S(n-Jn+1);E cuts[K+1];cuts[0]=l;cuts[cnt]=l+Jn;if(Jn==cnt){F(E j=1;j<cnt;++j)cuts[j]=l+j;}J5{Qq Xd[N]{};Q weak=[&](E i){
J Qb::Xa[Qp.a[i-1]][Qp.a[i]];};F(E j=1;j<cnt;++j){E t;do t=l+1+S(Jn-1);Jc(Xd[t]);F(E h=0;h<3;++h){E v=l+1+S(Jn-1);if(!Xd[v]&&weak(v)>weak(t))t=v;}Xd[t]=Jb;}E p=1;F(E j=l+1;j<l+Jn;++j)if(Xd[j])cuts[p++]=j;}solveRegion(Qp,l,l+Jn-1,cuts,cnt,S(2),2200);}}Qf polish(G Z,Qq narrow){completion::stopAt=Z;E age[N]{},queue[N],centers=0;F(E p=1;p<=n;p+=10)queue[centers++]=p;E revisit=0;
F(E turn=0;Q3()<Z;++turn){E idx=turn%centers;swap(queue[idx],queue[idx+S(centers-idx)]);E Xr=X(n,queue[idx]+S(10));if(revisit)Xr=revisit,revisit=0;E level=age[Xr]/4;E Qa=level>=4&&S(2)?144:level>=1&&S(3)?80:36;E kind=S(10);E cnt=X(n,17+S(17));if(kind<5||level>=2)cnt=X(n,25+S(20));if(kind==0&&level>0)cnt=X(n,38+S(19));E Jn=cnt;if(kind>=3){E room=kind>=8&&!narrow?cnt*2:cnt/2;Jn=X(n,cnt+S(room+1));}
E l=Jf(Xr-S(Jn/2+1)-Jn/4,1,n-Jn+1);E cuts[K+1];cuts[0]=l;cuts[cnt]=l+Jn;if(Jn==cnt){F(E j=1;j<cnt;++j)cuts[j]=l+j;}J5{Q weak=[&](E p){J Qb::Xa[Qp.a[p-1]][Qp.a[p]];};E pool[N],Qj=Jn-1;iota(pool,pool+Qj,l+1);F(E j=1;j<cnt;++j){E t=S(Qj);F(E h=0;h<3;++h){E v=S(Qj);if(weak(pool[v])>weak(pool[t]))t=v;}cuts[j]=pool[t];pool[t]=pool[--Qj];}sort(cuts+1,cuts+cnt);}completion::shadow=S(6)==0?0.0:1.0;
G old=bestValue;solveRegion(Qp,l,l+Jn-1,cuts,cnt,S(2),-Qa);if(bestValue>old){fill(age+l,age+l+Jn,0);if(S(2))revisit=S(2)?l:l+Jn-1;}J5 F(E i=l;i<l+Jn;++i)++age[i];}}}Qh J4{using Qh Qb;Qv ll big=1LL<<55;Qc<Qc<E>>Jq;E matched[N],stamp[N],nextJob[N],Xb[N],head[N];E startDate[N],endDate[N];ll fee[N][N],colFee[N][N],lower;bitset<N>Xl[N];Qq X6;Qq earlier(E x,E y){
J X6?Xl[x][y]:Xl[y][x];}Qq augment(E x,E epoch){F(E y=1;y<=n;++y){if(stamp[y]==epoch||!earlier(x,y))Q0;stamp[y]=epoch;if(!matched[y]||augment(matched[y],epoch)){matched[y]=x;J Jb;}}J Qd;}Qf cover(){F(E x=1;x<=n;++x){Xl[x]=before[x];F(E y=1;y<=n;++y)
if(x!=y&&hi[y]<=lo[x])Xl[x].set(y);}F(E k=1;k<=n;++k)
F(E x=1;x<=n;++x)
if(Xl[x][k])Xl[x]|=Xl[k];Jq.clear();fill(matched,matched+n+1,0);fill(stamp,stamp+n+1,0);fill(nextJob,nextJob+n+1,0);F(E x=1;x<=n;++x)augment(x,x);F(E y=1;y<=n;++y)if(matched[y])nextJob[matched[y]]=y;F(E x=1;x<=n;++x)if(!matched[x]){head[Jq.Y()]=x;Qc<E>chain;F(E y=x;y;y=nextJob[y]){Xb[y]=E(Jq.Y());chain.Qw(y);}Jq.Qw(move(chain));}}ll O(E x){J X6?Ql[x]:len[x];}
ll P(E x){J X6?len[x]:Ql[x];}ll project(V Qc<E>&a,V Qc<E>&b){E h=E(a.Y()),w=E(b.Y());Xo ll d[N][N],l[N],r[N];l[0]=r[0]=0;F(E i=0;i<h;++i)l[i+1]=l[i]+O(a[i]);F(E j=0;j<w;++j)r[j+1]=r[j]+O(b[j]);d[h][w]=0;F(E i=h;i>=0;--i){F(E j=w;j>=0;--j){if(i==h&&j==w)Q0;E x=i==h?0:a[i],y=j==w?0:b[j];E at=i+j+1;E outside=n-h-w;ll u=big,v=big;if(x&&!earlier(y,x)&&at<=endDate[x]&&at+outside>=startDate[x])
u=d[i+1][j]+r[j]*P(x);if(y&&!earlier(x,y)&&at<=endDate[y]&&at+outside>=startDate[y])
v=d[i][j+1]+l[i]*P(y);ll z=d[i][j]=X({big,u,v});if(x&&y){fee[x][y]=u>=big?0:u-z;fee[y][x]=v>=big?0:v-z;}}}J d[0][0];}Qf prepareChains(Qq X0){X6=X0;cover();F(E x=1;x<=n;++x){fill(fee[x],fee[x]+n+1,0);startDate[x]=X0?n+1-hi[x]:lo[x];endDate[x]=X0?n+1-lo[x]:hi[x];}lower=fixedCost;F(E i=0;i<E(Jq.Y());++i){ll Qs=0;F(E x:Jq[i]){lower+=Qs*P(x);Qs+=O(x);}F(E j=0;j<i;++j)lower+=project(Jq[i],Jq[j]);}}
ll trace(V Je&s){E Jh[N]{};copy(head,head+Jq.Y(),Jh);ll U=lower;F(E i=1;i<=n;++i){E x=s.a[X6?n+1-i:i];if(Jh[Xb[x]]!=x)J-1;F(E j=0;j<E(Jq.Y());++j)U+=fee[x][Jh[j]];Jh[Xb[x]]=nextJob[x];}J U;}Qi Walk{array<short,N>Jh{},Jw{},deadlines{},order{};array<ll,N>pay{};Xc maskHash=0;ll Xj=0;G J6=0;};Qi Option{E Jz,x;G J6;ll Xj;Xc hash;};
Qf solve(Qq X0,E Qa,G Z){prepareChains(X0);if(lower>Q2||trace(Qp)!=Qp.U||Q3()>=Z)J;E Qe=E(Jq.Y());F(E x=0;x<=n;++x)F(E y=0;y<=n;++y)colFee[x][y]=fee[y][x];Qc<Walk>layer(Qa),Jy(Qa);Q&root=layer.front();F(E i=0;i<Qe;++i){root.Jh[i]=short(head[i]);F(E j=0;j<Qe;++j)root.pay[i]+=fee[head[i]][head[j]];}F(E x=1;x<=n;++x){++root.deadlines[endDate[x]];
root.Jw[x]=short((X0?Xp[x]:Xh[x]).Y());}Qc<Option>pool;pool.reserve(Qa*6);E Jx=1;E epoch[8192]{};Xc seen[8192]{};F(E t=1;t<=n;++t){if((t&7)==0&&Q3()>=Z)J;pool.clear();F(E z=0;z<Jx;++z){Q&state=layer[z];E stop=t,Qj=0;F(;stop<=n;++stop){Qj+=1-state.deadlines[stop];if(Qj==0)Qr;}E prev=state.order[t-1],Xg=0;Option X9[7];F(E i=0;i<Qe;++i){E x=state.Jh[i];
if(!x||state.Jw[x]||t<startDate[x]||endDate[x]>stop)Q0;E a=X0?x:prev,b=X0?prev:x;if(Xa[a][b]>=1e20)Q0;G val=state.J6+Xa[a][b]-Xt[a][b];if(Xg==6&&val>=X9[5].J6)Q0;ll more=state.pay[i];if(lower+state.Xj+more>Q2)Q0;val+=more/G(Q2);if(t==n)val+=X0?Xa[0][x]-Xt[0][x]:Xa[x][0]-Xt[x][0];E r=Xg;Jc(r&&X9[r-1].J6>val){X9[r]=X9[r-1];--r;}
X9[r]={z,x,val,state.Xj+more,state.maskHash^fingerprint[x]};Xg=X(6,Xg+1);}pool.insert(pool.X3(),X9,X9+Xg);}if(pool.empty())J;sort(pool.Q8(),pool.X3(),[](V Option&a,V Option&b){J a.J6<b.J6;});Jx=0;F(V Q&v:pool){E x=v.x;Xc key=v.hash+x*0x94d049bb133111ebULL;E slot=E(key&8191);Jc(epoch[slot]==t&&seen[slot]!=key)slot=(slot+1)&8191;if(epoch[slot]==t)Q0;epoch[slot]=t;seen[slot]=key;Q&s=Jy[Jx++];
s=layer[v.Jz];E idx=Xb[x],u=nextJob[x];s.Jh[idx]=short(u);ll Qg=0;F(E j=0;j<Qe;++j){E h=s.Jh[j];s.pay[j]+=colFee[u][h]-colFee[x][h];Qg+=fee[u][h];}s.pay[idx]=Qg;s.order[t]=short(x);s.maskHash=v.hash;s.J6=v.J6;s.Xj=v.Xj;--s.deadlines[endDate[x]];F(E y:(X0?Xh[x]:Xp[x]))--s.Jw[y];if(Jx==Qa)Qr;}layer.swap(Jy);}F(E i=0;i<Jx;++i){Je s;F(E k=1;k<=n;++k)s.a[X0?n+1-k:k]=layer[i].order[k];s.X8();
if(s.U==lower+layer[i].Xj)Xf(s);}}}Qh rescue13{using Slots=Qc<E>;Qc<Slots>hard;Qq valid(V Je&s){E at[N]{};F(E i=1;i<=n;++i){E x=s.a[i];if(x<1||x>n||at[x]||i<lo[x]||i>hi[x])J Qd;F(E y:Xh[x])if(!at[y])J Qd;at[x]=i;}J Jb;}Qc<Slots>components(){bitset<N>reach[N],Xg;F(E i=1;i<=n;++i){E x=Qy.a[i];F(E j=lo[x];j<=hi[x];++j)reach[i].set(j);}F(E k=1;k<=n;++k)
F(E i=1;i<=n;++i)if(reach[i][k])reach[i]|=reach[k];Qc<Slots>result;F(E i=1;i<=n;++i)if(!Xg[i]){Slots block;F(E j=i;j<=n;++j)if(reach[i][j]&&reach[j][i]){block.Qw(j);Xg.set(j);}if(block.Y()>1)result.Qw(move(block));}sort(result.Q8(),result.X3(),[](V Slots&a,V Slots&b){J a.Y()<b.Y();});J result;}Qq weave(V Slots&J7,E bins,E cap,G Z){if(Q3()>=Z)J Qd;V Q&a=Qy.a;
E label[N]{},Jj[N],at[N],Qj[N],Qm[N];E Qe=0,X7=1;Qc<E>seq[N];bitset<N>Qt;F(E t:J7){E x=a[t],&g=label[J4::Xb[x]];if(!g)g=bins?1+S(bins):1+Qe++;seq[g].Qw(x);Qt.set(x);}if(bins)Qe=bins;F(E j=1;j<=Qe;++j){E radix=1+E(seq[j].Y());if(X7>cap/radix)J Qd;Jj[j]=X7;X7*=radix;}if(X7==E(J7.Y())+1)J Jb;ll outsideLen[N]{},outsidePrice[N]{};F(E t=1;t<=n;++t){
E x=a[t];at[x]=t;outsideLen[t]=outsideLen[t-1]+(Qt[x]?0:len[x]);outsidePrice[t]=outsidePrice[t-1]+(Qt[x]?0:Ql[x]);}F(E t:J7){E x=a[t];Qj[x]=lo[x];Qm[x]=hi[x];F(E y:Xh[x])if(!Qt[y])Qj[x]=T(Qj[x],at[y]+1);F(E y:Xp[x])if(!Qt[y])Qm[x]=X(Qm[x],at[y]-1);}Qc<ll>dp(X7,LLONG_MAX);Qc<short>Qk(X7);E digit[N]{},Xg=0;ll Qs=0;dp[0]=0;F(E id=0;id+1<X7;++id){
if(!(id&2047)&&Q3()>=Z)J Qd;if(dp[id]!=LLONG_MAX){E t=J7[Xg];ll l=Qs+outsideLen[t],p=outsidePrice[n]-outsidePrice[t];F(E j=1;j<=Qe;++j)if(digit[j]<E(seq[j].Y())){E x=seq[j][digit[j]];if(t<Qj[x]||t>Qm[x]||(before[x]&Qt).any())Q0;E Jy=id+Jj[j];ll v=dp[id]+l*Ql[x]+p*len[x];if(v<dp[Jy])dp[Jy]=v,Qk[Jy]=short(x);}}F(E j=1;j<=Qe;++j){if(digit[j]<E(seq[j].Y())){E x=seq[j][digit[j]++];
Qt.reset(x);Qs+=len[x];++Xg;Qr;}F(E x:seq[j]){Qt.set(x);Qs-=len[x];--Xg;}digit[j]=0;}}if(dp.back()==LLONG_MAX)J Qd;Je r=Qy;E id=X7-1;F(Q i=J7.rbegin();i!=J7.rend();++i){E x=r.a[*i]=Qk[id];id-=Jj[label[J4::Xb[x]]];}if(!valid(r))J Qd;r.X8();if(r.U<Qy.U)Xf(r);J Jb;}Qf run(E pass,G Z){if(Qp.U<=Q2||Q3()>=Z)J;if(!pass){
if(!valid(Qy))J;J4::X6=Qd;J4::cover();hard.clear();F(V Slots&v:components()){if(Qp.U<=Q2||Q3()>=Z)J;if(!weave(v,0,4800000,Z))hard.Qw(v);}}Z=X(Z,Q3()+0.085);F(E it=0;it<8;++it){F(V Slots&v:hard){if(Qp.U<=Q2||Q3()>=Z)J;E m=E(v.Y());if(it%2==0){weave(v,m<=165?3:2,200000,Z);}J5{E k=X(m,13);E l=S(m-k+1);
Slots block(v.Q8()+l,v.Q8()+l+k);weave(block,0,8192,Z);}}}}}Qh slot13{Qi Stats{E passes=0,active=0,Jx=0,Jn=0,components=0,match=0,wins=0;E arcs=0,moves=0,cycles=0,maxCycle=0,far=0,wholeOver=0,subset=0;ll maxCross=0,maxError2=0;};enum Pick{Blind,Live,Structured};Qi Options{Pick pick=Structured;E maxRounds=4096;Qq blocks=Jb,subsets=Jb;J0 rng=0xa3d61c91u;};Qi Unit{E at,Qj,Qm;ll out,pin,Qs,suffix;
Qq accepts(E t)V{J Qj<=t&&t<=Qm;}};Qi Xs{E g=0,r=0;ll c=0;Qf add(Xs v,E sign=1){g+=sign*v.g;r+=sign*v.r;c+=sign*v.c;}};Qi Solver{Options opt;Stats st;Je src;E d,X2[N];ll lpre[N],ppre[N];Qc<Unit>J7;Qc<E>from;G lambda=1;J0 roll(){Q&x=opt.rng;x^=x<<13;x^=x>>17;x^=x<<5;J x;}Edge ports(V Unit&u,V Unit&v)V{Q&a=src.a;Edge e=Qu[a[v.at-1]][a[u.at]],f=Qu[a[u.at+d-1]][a[v.at+d]];
J{e.J1+f.J1,e.J9+f.J9};}ll linear2(V Unit&u,V Unit&v)V{J(u.pin-v.pin)*(2*v.Qs+v.out)+
(u.out-v.out)*(2*v.suffix+v.pin);}Qq select(E round){src=Qp;d=opt.blocks?(round%6==1?2:round%6==4?3:1):1;if(n<2*d+1)J Qd;Q&a=src.a;lpre[0]=ppre[0]=0;F(E t=1;t<=n;++t){E x=a[t];X2[x]=t;lpre[t]=lpre[t-1]+len[x];ppre[t]=ppre[t-1]+Ql[x];}E Qk=n-d+1;Qc<Unit>pool(Qk+1);E avail[N]{},Qn[N]{};F(E t=1;t<=Qk;++t){Q&b=pool[t];b={t,1,Qk,lpre[t+d-1]-lpre[t-1],ppre[t+d-1]-ppre[t-1],lpre[t-1],ppre[n]-ppre[t+d-1]};F(E j=0;j<d;++j){
E x=a[t+j];b.Qj=T(b.Qj,lo[x]-j);b.Qm=X(b.Qm,hi[x]-j);F(E y:Xh[x])if(X2[y]<t)b.Qj=T(b.Qj,X2[y]+1-j);F(E y:Xp[x])if(X2[y]>=t+d)b.Qm=X(b.Qm,X2[y]-1-j);}Qq ok=t-b.Qj>d||b.Qm-t>d;avail[t]=avail[t-1]+ok;if(ok){++Qn[b.Qj];--Qn[b.Qm+1];}}if(!round)st.active=avail[Qk];if(avail[Qk]<2)J Qd;E f[N]{},Ju[N]{},inside=0;F(E t=1;t<=Qk;++t){inside+=Qn[t];Q&b=pool[t];Qq Jx=avail[t]!=avail[t-1];
E other=avail[b.Qm]-avail[b.Qj-1]-Jx;Qq X9=opt.pick==Blind||(Jx&&(opt.pick==Live||(inside>=2&&other>0)));E Jl=1+E(roll()%4096);if(opt.pick==Structured)Jl+=round?600:4096;E J6=f[T(0,t-d-1)]+Jl;f[t]=f[t-1];if(X9&&J6>f[t]){f[t]=J6;Ju[t]=1;}}J7.clear();E id[N]{};F(E t=Qk;t>0;){if(!Ju[t]){--t;Q0;}if(avail[t]!=avail[t-1])J7.Qw(pool[t]);t-=d+1;}reverse(J7.Q8(),J7.X3());
if(J7.Y()<2)J Qd;F(E i=0;i<(E)J7.Y();++i)
F(E j=0;j<d;++j)id[a[J7[i].at+j]]=i+1;F(Q&u:J7)F(E j=0;j<d;++j){E x=a[u.at+j];F(E y:Xp[x])if(id[y]&&id[y]!=id[x]){Q&v=J7[id[y]-1];E cut=X2[x]+E(roll()%J0(X2[y]-X2[x]));u.Qm=X(u.Qm,cut-j);v.Qj=T(v.Qj,cut+1-(X2[y]-v.at));}}J Jb;}Qf assign(V Qc<E>&ids){E m=(E)ids.Y();++st.components;st.Jn=T(st.Jn,J7[ids.back()].at-J7[ids.front()].at);Qc<G>w(m*m,1e30);
G inv=1./T(1,src.Q4);F(E j=0;j<m;++j){Q&v=J7[ids[j]];Q old=ports(v,v);F(E i=0;i<m;++i){Q&u=J7[ids[i]];if(!u.accepts(v.at))Q0;st.arcs+=(i!=j);Q e=ports(u,v);w[i*m+j]=(old.J1-e.J1)*inv+2e-6*(e.J9-old.J9)
+lambda*linear2(u,v)*(.5/Q2);}}G u[N]{},v[N]{},dist[N];E mate[N],Jz[N],freeCol[N],visited[N];fill_n(mate,m+1,-1);F(E r=0;r<m;++r){iota(freeCol,freeCol+m,0);fill_n(dist,m,1e31);E c=m,k=m;mate[c]=r;do{visited[m-k]=c;E x=mate[c],idx=0;V G*Xq=&w[x*m];G Jj=1e32;F(E p=0;p<k;++p){E j=freeCol[p];G z=Xq[j]-u[x]-v[j];if(z<dist[j]){dist[j]=z;Jz[j]=c;}if(dist[j]<Jj||(dist[j]==Jj&&mate[j]<0))
Jj=dist[j],idx=p;}F(E p=0;p<=m-k;++p){E j=visited[p];u[mate[j]]+=Jj;v[j]-=Jj;}F(E p=0;p<k;++p)dist[freeCol[p]]-=Jj;c=freeCol[idx];freeCol[idx]=freeCol[--k];}Jc(mate[c]>=0);Jc(c!=m){mate[c]=mate[Jz[c]];c=Jz[c];}}F(E j=0;j<m;++j)from[ids[j]]=ids[mate[j]];}Qf match(){E k=(E)J7.Y(),tin[N]{},low[N],stack[N],top=0,tick=0,total=0;Qq on[N]{};from.resize(k);iota(from.Q8(),from.X3(),0);Q visit=[&](Q&&self,E i)->Qf{
stack[top++]=i;on[i]=Jb;low[i]=tin[i]=++tick;F(E j=0;j<k;++j)if(J7[i].accepts(J7[j].at)){if(!tin[j])self(self,j),low[i]=X(low[i],low[j]);J5 if(on[j])low[i]=X(low[i],tin[j]);}if(low[i]!=tin[i])J;Qc<E>ids;do{E j=stack[--top];ids.Qw(j);on[j]=Qd;}Jc(ids.back()!=i);if(ids.Y()>1){sort(ids.Q8(),ids.X3());total+=(E)ids.Y();assign(ids);}};F(E i=0;i<k;++i)if(!tin[i])visit(visit,i);st.Jx=T(st.Jx,total);++st.match;}
Qf evaluate(){E k=(E)J7.Y(),id[N]{},c=0;F(E i=0;i<k;++i)if(from[i]!=i&&!id[i]){++c;E Y=0;F(E j=i;!id[j];j=from[j])id[j]=c,++Y;st.maxCycle=T(st.maxCycle,Y);}if(!c){lambda=1+(lambda-1)*.5;J;}st.cycles+=c;Qc<Xs>own(c+1);Qc<ll>cross((c+1)*(c+1));Q Xy=[&](E i,E j)->ll&{J cross[i*(c+1)+j];};ll dl[N]{},predicted=0;Xs all;F(E j=0;j<k;++j)if(E t=id[j]){Q&v=J7[j],&u=J7[from[j]];
Edge x=ports(u,v),y=ports(v,v);dl[j]=u.out-v.out;ll dp=u.pin-v.pin;predicted+=linear2(u,v);own[t].add({x.J1-y.J1,x.J9-y.J9,dp*v.Qs+dl[j]*v.suffix});F(E i=0;i<j;++i)if(E h=id[i]){ll dc=dl[i]*dp;if(h==t)own[t].c+=dc;J5 Xy(h,t)+=dc,Xy(t,h)+=dc;}}F(E i=1;i<=c;++i){all.add(own[i]);F(E j=1;j<i;++j){all.c+=Xy(i,j);st.maxCross=T(st.maxCross,abs(Xy(i,j)));}}st.maxError2=T(st.maxError2,abs(predicted-2*all.c));
Qq over=src.U+all.c>Q2;st.wholeOver+=over;lambda=over?X(256.,lambda*1.6):T(1.,lambda*.82);Q Qg=[&](Xs z){if(src.U+z.c>Q2||src.Q4+z.g<=0)J-1e99;J log(G(src.Q4+z.g))-2e-6*(src.J9+z.r)
-(src.U+z.c)/G(Q2);};G top=src.Qg();Qc<char>Xd(c+1,1),X9;Xs result;Q test=[&](Xs z){G J6=Qg(z);if(J6>top+1e-14){top=J6;X9=Xd;result=z;}};test(all);if(opt.subsets&&c>=2){if(c<=10){Q walk=[&](Q&&self,E i,Xs z)->Qf{if(i>c){test(z);J;}Xd[i]=0;self(self,i+1,z);Xd[i]=1;z.add(own[i]);F(E j=1;j<i;++j)if(Xd[j])z.c+=Xy(i,j);self(self,i+1,z);};walk(walk,1,Xs{});}J5{
F(E dir:{-1,1}){fill(Xd.Q8(),Xd.X3(),dir<0);Xs R=dir<0?all:Xs{};Qc<Xs>inc=own;if(dir<0)F(E i=1;i<=c;++i)
F(E j=1;j<=c;++j)inc[i].c+=Xy(i,j);F(E Jj=1;Jj<c;++Jj){E Ju=0;G mx=-1e100;F(E j=1;j<=c;++j)if(Qq(Xd[j])==(dir<0)){Q z=inc[j];G U=z.c/G(Q2);G w=dir*(z.g/G(T(1,src.Q4+R.g))-2e-6*z.r-U);if(src.U+R.c+dir*z.c>Q2)w-=1+T(0.,dir*U);if(w>mx)mx=w,Ju=j;}Xd[Ju]^=1;R.add(inc[Ju],dir);test(R);F(E j=1;j<=c;++j)inc[j].c+=dir*Xy(j,Ju);}}}}if(X9.empty())J;
Je r=src;F(E j=0;j<k;++j)if(id[j]&&X9[id[j]]){E t=J7[j].at,b=J7[from[j]].at;copy_n(src.a.Q8()+b,d,r.a.Q8()+t);++st.moves;st.far=T(st.far,abs(t-b));}r.X8();if(r.U!=src.U+result.c||r.Q4!=src.Q4+result.g||r.J9!=src.J9+result.r)
J;if(r.U<=Q2&&r.Qg()>src.Qg()){Xf(r);++st.wins;st.subset+=Qq(Qe(X9.Q8()+1,X9.X3(),0));}}Stats run(G Z){if(Qp.U>Q2)J st;F(E it=0;it<opt.maxRounds&&Q3()<Z;++it){++st.passes;if(!select(it))Q0;match();evaluate();}J st;}};J2 Stats run(G Z,Options opt={}){Solver s;s.opt=opt;J s.run(Z);}}Qh slot13{Qi Space{E movable=0,distant=0,Jn=0;Qq sparse()V{
J 3*movable<=2*n&&distant>=2;}};J2 Space probe(V Je&r){E where[N],Qj[N],Qm[N],Qe[N]{};F(E t=1;t<=n;++t)where[r.a[t]]=t;F(E t=1;t<=n;++t){E x=r.a[t];Qj[t]=lo[x];Qm[t]=hi[x];F(E y:Xh[x])Qj[t]=T(Qj[t],where[y]+1);F(E y:Xp[x])Qm[t]=X(Qm[t],where[y]-1);Qe[t]=Qe[t-1]+(t-Qj[t]>=2||Qm[t]-t>=2);}Space f;E Jh=0,Q6=T(2,E(sqrt(n)*2));F(E t=1;t<=n;++t)if(Qe[t]!=Qe[t-1]){
E l=Qj[t],h=Qm[t];if(Qe[h]-Qe[l-1]<=1)Q0;++f.movable;if(!Jh)Jh=t;f.Jn=t-Jh;if((t-l>=Q6&&Qe[t-Q6]!=Qe[l-1])||
(h-t>=Q6&&Qe[h]!=Qe[t+Q6-1]))++f.distant;}J f;}}Qh pinDP{using I=ll;using M=Xc;J2 M bit(E i){J 1ULL<<i;}J2 E Jh(M x){J __builtin_ctzll(x);}Qi Portals{Xo Qv E H=16,L=24;Qi Jp{M a[8]{};Qf flip(E i){a[i>>6]^=bit(i&63);}Qq test(E i)V{J(a[i>>6]>>(i&63))&1;}Qq intersects(V Jp&b)V{M x=0;F(E i=0;i<8;++i)x|=a[i]&b.a[i];J x!=0;}};
Qi Node{M hash;Q9 g,key;E par;int16_t Qk,runs;};Qi Link{int16_t j;uint16_t par;};bitset<N>direct[N];J0 short*seed;G Z;Qc<Node>R,Jy;Qc<Link>hist;Qc<Jp>rem,rem2;E Jj,Qa;Xo Qv E cap=H,Kout=10;E job[N],lo[N],hi[N],po[N],pp[N],o[N],p[N],latest[N],np[N],list[N][L],stamp[N],seen[N]{},version=0;Jp pre[N];M id[N];Q9 Qu[N][N],Xn[N][N],bonus[N],future[N][N];G mult;Qf init(){mt19937_64 S(7712345);
G den=T(1.,::Qp.Q4*.001);mult=den/Q2;job[0]=job[n+1]=0;po[0]=pp[0]=0;F(E j=1;j<=n;++j){id[j]=S();pre[j]={};E u=job[j]=seed[Jj==1?j:n+1-j];o[j]=Jj==1?len[u]:Ql[u];p[j]=Jj==1?Ql[u]:len[u];lo[j]=Jj==1?(::lo)[u]:n+1-(::hi)[u];hi[j]=Jj==1?(::hi)[u]:n+1-(::lo)[u];po[j]=po[j-1]+o[j];pp[j]=pp[j-1]+p[j];latest[j]=0;F(E i=1;i<j;++i)if(Jj==1?direct[u][job[i]]:direct[job[i]][u]){pre[j].flip(i);lo[j]=T(lo[j],lo[i]+1);latest[j]=i;}}
F(E j=n;j>=1;--j)F(E i=1;i<j;++i)
if(pre[j].test(i))hi[i]=X(hi[i],hi[j]-1);Q9 base[N];Q U=[&](E i,E j){if(Jj<0)swap(i,j);J Q9(2e-6*den*::Qu[job[i]][job[j]].J9-.001*::Qu[job[i]][job[j]].J1);};F(E i=0;i<=n;++i)base[i]=U(i,i+1);F(E i=0;i<=n;++i)F(E j=1;j<=n+1;++j){Qu[i][j]=U(i,j)-.5f*(base[i]+base[j-1]);if(i==j||pre[i].test(j))Qu[i][j]=1e6f;if(i>=1&&j<=n)Xn[i][j]=j<=i?0.f:Q9(mult*(I(o[j])*(pp[j-1]-pp[i-1])-I(p[j])*(po[j-1]-po[i-1])));}{E Jd[N];
F(E j=1;j<=n;++j){E nc=0;F(E k=1;k<=n;++k)if(k!=j&&k!=j+1&&lo[j]<hi[k]&&hi[j]+1>=lo[k]&&!pre[j].test(k))
Jd[nc++]=k;E X9=X(18,nc);if(X9<nc)nth_element(Jd,Jd+X9,Jd+nc,[&](E x,E y){J Qu[j][x]<Qu[j][y];});if(j!=n)Jd[X9++]=j+1;F(E t=lo[j];t<=hi[j];++t){if(t==n){future[t][j]=Qu[j][n+1];Q0;}Q9 U=19;F(E i=0;i<X9;++i){E x=Jd[i];if(x>t&&lo[x]<=t+1)
U=X(U,Qu[j][x]+T(-6.f,Xn[t+1][x]));}future[t][j]=T(U,-19.f);}}}fill_n(stamp,n+1,0);}Qf propose(E Qk,E t){if(stamp[Qk]==t)J;stamp[Qk]=t;Q9 Qp[L+1];E*dst=list[Qk],k=0;F(E j=t;j<=n;++j){if(lo[j]>t)Q0;Q9 Qg=Qu[Qk][j]+bonus[j];if(k==Kout&&Qg>=Qp[k-1])Q0;E b=X(k,Kout-1);Jc(b>0&&Qg<Qp[b-1]){Qp[b]=Qp[b-1];dst[b]=dst[b-1];--b;}dst[b]=j;Qp[b]=Qg;if(k<Kout)++k;}np[Qk]=k;}
E pass(Q9 bias,Q9 lag){init();R.resize(Qa);Jy.resize(size_t(Qa)*(Kout+H+4));hist.resize(size_t(n)*Qa);rem.resize(Qa);rem2.resize(Qa);Jp orig{};F(E i=1;i<=n;++i)orig.flip(i);rem[0]=orig;R[0]={0,0,0,0,0,0};E Jx=1,Xk=0,Qk=0,par=0;Q9 Qp=-1e-4f;F(E t=1;t<=n;++t){if(Q3()>=Z)Qr;E nc=0,X9=-1;F(E j=t;j<=n;++j){Q9 Ql=Xn[t][j];bonus[j]=T(-12.f,Ql)*.8f+Q9(j-t)*.025f;}
F(E i=0;i<Jx;++i)propose(R[i].Qk,t);F(E Qn=0,X3;Qn<Jx;Qn=X3){X3=Qn+1;Jc(X3<Jx&&R[Qn].hash==R[X3].hash&&
!memcmp(rem[Qn].a,rem[X3].a,sizeof rem[Qn].a))++X3;Q&r=rem[Qn];E diff[2*H+1],so[2*H+1],sp[2*H+1],num=0,Xl=0;so[0]=sp[0]=0;F(E k=0;k<8;++k)F(M x=orig.a[k]^r.a[k];x;x&=x-1){if(num>=2*H)J 0;E j=64*k+Jh(x);diff[num]=j;E s=j<t?1:-1;so[num+1]=so[num]+o[j]*s;sp[num+1]=sp[num]+p[j]*s;if(s>0&&hi[j]<=t)Xl=j;++num;}if(hi[t]==t&&r.test(t))Xl=t;E old=num/2,add=r.test(t);diff[num]=n+2;++version;Q emit=[&](E j){
if(seen[j]==version)J;seen[j]=version;if(!r.test(j)||lo[j]>t||hi[j]<t||pre[j].intersects(r))J;E h=old+add-(j<=t);if(h>cap)J;E k=Qn;Q9 g=R[Qn].g+Qu[R[Qn].Qk][j];F(E i=Qn+1;i<X3;++i){Q9 v=R[i].g+Qu[R[i].Qk][j];if(v<g)g=v,k=i;}E at=0;Jc(diff[at]<j)++at;g+=Xn[t][j]+Q9(mult*(I(o[j])*sp[at]-I(p[j])*so[at]));M code=R[Qn].hash^id[j];if(h==0){Q9 f=g+Qu[j][t+1];if(f<Qp)Qp=f,Xk=t,Qk=j,par=k;
if(j==t)X9=nc;}E open=R[Qn].runs+(j>1&&r.test(j-1));E run=open-(j!=n&&!r.test(j+1));Q9 key=g+bias*open+lag*h;key+=.75f*future[t][j];Jy[nc++]={code,g,key,k,int16_t(j),int16_t(run)};};if(Xl){emit(Xl);Q0;}F(E j=0;j<old;++j)emit(diff[j]);emit(t);if(t<n)emit(t+1);F(E i=Qn;i<X3;++i){E x=R[i].Qk;if(x<n)emit(x+1);F(E b=0;b<np[x];++b)emit(list[x][b]);}}if(!nc)Qr;if(X9>=0)Jy[X9].key=-1e8f;Jx=X(Qa,nc);
if(Jx<nc)nth_element(Jy.Q8(),Jy.Q8()+Jx,Jy.Q8()+nc,[](Q&a,Q&b){J a.key<b.key;});copy_n(Jy.Q8(),Jx,R.Q8());sort(R.Q8(),R.Q8()+Jx,[](Q&a,Q&b){J a.hash<b.hash;});F(E i=0;i<Jx;++i){Q x=R[i];hist[Qa*(t-1)+i]={x.Qk,uint16_t(x.par)};rem2[i]=rem[x.par];rem2[i].flip(x.Qk);}orig.flip(t);rem.swap(rem2);}if(!Xk)J 0;Je candidate=::Qp;F(E t=Xk;t>=1;--t){
candidate.a[Jj==1?t:n+1-t]=job[Qk];if(t>1){Q h=hist[Qa*(t-2)+par];par=h.par;Qk=h.j;}}if(!rescue13::valid(candidate))J 0;candidate.X8();Xf(candidate);J 1;}Qf run(G stop){F(E x=1;x<=n;++x)F(E y:Xh[x])direct[x].set(y);seed=::Qp.a.data();Z=stop;F(E i=0;Q3()<Z;++i){Jj=i&1?-1:1;Qa=X(8000,512*(1+i/2));Qq mild=J4::Jq.Y()<=.12*n;Q9 bias=mild?14.f:24.f,lag=mild?5.5f:9.f;
if(i%4>=2)bias*=.7f,lag*=.7f;pass(bias,lag);}}};Qf retry(G X3){if(Q3()>=X3)J;Q p=new Portals;p->run(X3);delete p;}}Qh slot13{J2 Qf tail(G Z){G now=Q3();if(now>=Z)J;G Qa=G(J4::Jq.Y())/n;G frac=Jf(0.14+1.8*T(0.,Qa-0.32),0.14,1.);G X3=Z-(probe(Qp).sparse()?.045:0.);E pins=0;F(E x=1;x<=n;++x)pins+=lo[x]==hi[x]&&lo[x]>1&&hi[x]<n;if(pins){pinDP::retry(X3);
if(Q3()<Z&&probe(Qp).sparse())run(Z);J;}relink::search(now+frac*T(0.,X3-now));if(frac<1)relink::polish(X3,Qa<.17);if(Q3()<Z&&Qp.U<=Q2&&probe(Qp).sparse())
run(Z);J5 relink::search(Z);}}Qh twin{Qi Arm{E cut,outer,x;Q9 J6;};Arm Jh[N],second[N];Q9 tile[N][N],jit[32768],J8,beta;E blocker[N],ref;E hits;Qf Ql(){ref=T(1,R.Q4);V Q9 J9=ref*2.e-9f;F(E i=0;i<=n;++i)
F(E j=0;j<=n;++j)tile[i][j]=.001f*Qu[i][j].J1-J9*Qu[i][j].J9;beta=Q9(.001*ref/Q2);}J2 Q9 Xu(){J J8*jit[S(32768)];}Jv<Qq Qj>
J2 E half(E t,E Q6,E cap,Arm*out){V Q&p=R.a;Q at=[&](E side){J Qj?t+1-side:t+side;};Q arc=[&](E i,E j){J Qj?tile[p[at(j)]][p[at(i)]]:tile[p[at(i)]][p[at(j)]];};E Jn=X(Q6,Qj?t:n-t),room=Jn,scan=0,Qe=1;out[0]={t,t,p[at(1)],Xu()};F(E u=1;u<Jn&&u<=cap;++u){E j=at(u),x=p[j];room=X(room,Qj?j-lo[x]:hi[x]-j);if(room==0)Qr;E split=Qj?t-u:t+u;
ll o=Q7[split]-Q7[t],h=Q1[split]-Q1[t];E Qk=X(Jn,u+room),Ju=0;Q9 high=-1.e30f;F(E k=u+1;k<=Qk;++k){E i=at(k),v=p[i];if(Qj?i+u>hi[v]:i-u<lo[v])Qr;if(k>scan){E bound=k;if Qv(Qj){F(E y:Xp[v])if(X2[y]<=t)bound=X(bound,t+1-X2[y]);}J5{F(E y:Xh[v])if(X2[y]>t)bound=X(bound,X2[y]-t);}blocker[k]=bound;scan=k;}if(blocker[k]<=u)Qr;E X3=Qj?i-1:i;
ll U=o*(Q1[X3]-Q1[split])-h*(Q7[X3]-Q7[split]);if(!Qj)U=-U;Q9 z=arc(k,1)+arc(u,k+1)-arc(k,k+1)-beta*U+Xu();if(z>high)high=z,Ju=k;}if(Ju)out[Qe++]={split,Qj?t-Ju:t+Ju,p[at(u+1)],high-arc(u,u+1)};}J Qe;}J2 Qf draw(E t,E r,E cap){V Q&a=R.a;if(lo[a[t]]==t&&hi[a[t+1]]==t+1)J;E A=half<Jb>(t,r,cap,Jh);E B=half<Qd>(t,r,cap,second);if(A+B==2)J;Q9 top=-1.e30f;E ai=0,bi=0;
F(E i=0;i<A;++i){V Arm&u=Jh[i];F(E j=0;j<B;++j){V Arm&v=second[j];Q9 z=u.J6+v.J6+tile[u.x][v.x];if(z>top)top=z,ai=i,bi=j;}}if(!ai&&!bi)J;Q[b,l,x,lv]=Jh[ai];Q[c,h,y,rv]=second[bi];Q rotation=[](E i,E j,E k){J(Q7[k]-Q7[j])*(Q1[j]-Q1[i])
-(Q1[k]-Q1[j])*(Q7[j]-Q7[i]);};ll dc=rotation(l,b,t)+rotation(t,c,h);if(R.U+dc>Q2)J;E g=0,s=0;Q diff=[&](E u,E v,E i,E j){g+=Qu[a[i]][a[j]].J1-Qu[a[u]][a[v]].J1;s+=Qu[a[i]][a[j]].J9-Qu[a[u]][a[v]].J9;};diff(t,t+1,b,c+1);if(ai){diff(l,l+1,l,b+1);diff(b,b+1,t,l+1);}if(bi){diff(c,c+1,c,h+1);diff(h,h+1,h,t+1);}Q*p=R.a.data()+1;if(ai)rotate(p+l,p+b,p+t);if(bi)rotate(p+t,p+c,p+h);R.U+=dc;R.Q4+=g;
R.J9+=s;Jm(l+1,h);++hits;Xf(R);}Qf run(G Z){R=Qp;Jm(1,n);F(E i=0;i<32768;++i)jit[i]=Q9(-log(-log((i+.5)/32768.)));Ql();Qq combine=J4::Jq.Y()>.15*n;if(combine)Xe::Ji(R.Q4);E circuit=0;E spread=0;F(E i=1;i<=n;++i)spread+=hi[i]-lo[i];V G openness=spread/G(n*n);G Qn=Q3(),Xv=0;hits=0;E Xi=0;F(G now=Qn;now<Z;now=Q3()){
G t=(now-Qn)/(Z-Qn);if(abs(ref-R.Q4)>.009*T(1,R.Q4))Ql();if(Xi>=4096){G Jk=(.28+.20*openness)*exp(-3.8*t);Xv=Jf(Xv*.975+Jf(log(Jk*Xi/(hits+.1))*.11,-.11,.11),-1.3,1.);hits=Xi=0;}J8=Q9(12.5*exp(-1.9*t+Xv));F(E q=0;q<128;++q){E j=1+S(n-1),v=S(20);E r=v<5?5:v<11?11:v<16?22:v<19?40:85;draw(j,r,v>=16&&S(2)?5:r);}Xi+=128;if(combine){
if((++circuit&511)==0)Xe::Ji(R.Q4);G J3=Jf(J8/(.001*ref*Qz),.025,.62);F(E s=0;s<8;++s){E h=Xe::choose(0,n);E v=S(12),Q6=v<4?-1-S(4):v<6?19:9;G heat=J3*1.4;G Jg=.70+.03*S(11);Xe::descend(h,3+E(8*t),Q6,Jg,.03+.14*heat,heat,0);}}}}}Qh Xe{Qf warm(G Z){R=Qp;Jm(1,n);tree[0].edit={};Ji(R.Q4);G Q8=Q3(),correction=0.;
E moved=0,done=0;Jc(Q3()<Z){Je Jz=R;if(abs(R.Q4-Qp.Q4)>.008*R.Q4||!S(8))Ji(R.Q4);F(E i=0;i<768;i+=8){G t=(Q3()-Q8)/(Z-Q8);if(t>=1)Qr;if(done>=256){G goal=(.58-.13*t)*exp(-2.75*t*t);G observed=(moved+.1)/done;correction=Jf(.95*correction+Jf(log(goal/observed)*.28,-.22,.22),-.8,1.2);done=moved=0;}G J8=.36*exp(-1.93*t+correction);F(E j=0;j<8;++j){
E h=choose(0,n);E r=descend(h,5+E(14*t),0,.70+.03*S(11),.035+.16*J8,J8,0);moved+=r>0;++done;}}slice::join(Jz,R);}}}Qf optimizeRoute(){G Qn=Q3(),Jn=Jo-Qn;if(Jn<0.12)J;Qb::priceArcs();J4::solve(Qd,76,Qn+0.080*Jn);J4::solve(Jb,76,Qn+0.160*Jn);G freedom=G(Qb::numArcs)/n/(n-1);G open=Jf((freedom-0.40)/0.54,0.0,1.0);Qn=Q3();
Jn=Jo-Qn;if(Jn<=0)J;Q Z=[&](G f){J Qn+Jn*f;};Q policy=Xe::schedule();G routeEnd=0.81-open*0.07;Qq tight=Qp.U>.984*Q2||Qy.U>.96*Q2;G mix=(tight?.58:policy.pivotShare)*routeEnd;G X3=Z(mix);R=Qp;Q evaluateBand=[]{Je trajectory=R;bandDP(Qp,5,Qd);R=trajectory;};E pins=0;F(E i=1;i<=n;++i)pins+=lo[i]==hi[i]&&lo[i]>1&&hi[i]<n;
Qq broad=open>.85&&J4::Jq.Y()>.55*n;Xe::lens::style=broad&&!policy.bridgeWidth;if(broad&&J4::Jq.Y()>.75*n&&unrestricted&&!tight&&!pins&&n>=96&&n*costScale<=11.5*Qz){Xe::warm(Z(.3182));Xe::orbit(Jo,0);J;}if(!tight&&!pins)twin::run(X3);J5{Xr::run(Z(0.49*mix),0,Qn,X3);evaluateBand();Xr::run(Z(0.81*mix),1,Qn,X3);evaluateBand();Xr::run(X3,2,Qn,X3);}E Qa=policy.bridgeWidth;
if(tight){flex=Jb;Xe::tide(Z(.956),Qa);flex=Qd;}J5 if(pins||J4::Jq.Y()<=.15*n){if(broad||Qa)Xe::campaign(Z(routeEnd),Qa);J5 Xe::streamSearch(Z(routeEnd),Qa);}if(!tight)Xe::orbit(Z(Qa?.876:.948),Qa);slot13::tail(Jo);}Qf solve(){if(n<=10){enumerate(1,0,0,fixedCost,accumulate(Ql+1,Ql+n+1,0LL));J;}Jo=X(4.62,1.80+0.038*n);X1=G(Q2);prepare();
F(E mode=0;mode<5;++mode)
F(Qq X0:{Qd,Jb})construct(X0,mode);Qq fixed=Jb;F(E x=1;x<=n;++x)if(lo[x]<hi[x])fixed=Qd;if(fixed)J;if(Qp.U>Q2&&n<=20)minimumCost();if(Qp.U>Q2){G base=qsum+80000.0*(n-1);Q Jl=[base](E x,E y){J Qu[x][y].J1/base-2e-6*Qu[x][y].J9;};F(E x=1;x<=n;++x){sort(Jr[x].Q8(),Jr[x].X3(),[&](E u,E v){J Jl(x,u)>Jl(x,v);});sort(Xm[x].Q8(),Xm[x].X3(),
[&](E u,E v){J Jl(u,x)>Jl(v,x);});}bandDP(Qy,5,Jb);}F(E run=0;Qp.U>Q2&&Q3()<Jo;++run){anneal(Qy,X(Jo,Q3()+0.20),costScale*(run%2?9:2),0,Jb);if(Qp.U>Q2)bandDP(Qy,6,Jb);if(Qp.U>Q2)rescue13::run(run,Jo);}if(Qp.U>Q2)J;Je fallback=Qp;optimizeRoute();Qp.X8();if(Qp.U>Q2||!rescue13::valid(Qp)||Qp.Qg()<fallback.Qg())
Qp=fallback;}E main(){readInput();solve();V Q&ans=Qp.U<=Q2?Qp:Qy;F (E i = 1; i <= n; ++i) cout << ans.a[i] << (i == n ? '\n' : ' ');J 0;}
