// CF2291A | https://codeforces.com/contest/2291/problem/A | v21_perftune
#pragma GCC optimize("O3")
#include <bits/stdc++.h>
#include <immintrin.h>
#define E int
#define F for
#define G double
#define J return
#define Q cur
#define R auto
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
#define Q7 width
#define Q8 sumLen
#define Q9 begin
#define Qa float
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
#define Qx cheapest
#define Qy edgeScale
#define Qz gain
#define J0 inline
#define J1 temp
#define J2 chainPath
#define J3 else
#define J4 score
#define J5 slots
#define J6 temperature
#define J7 refresh
#define J8 risk
#define J9 slack
#define Ja true
#define Jb choices
#define Jc while
#define Jd Route
#define Je clamp
#define Jf discount
#define Jg first
#define Jh priceEdges
#define Ji step
#define Jj unsigned
#define Jk weight
#define Jl span
#define Jm timeLimit
#define Jn Mask
#define Jo chains
#define Jp goodNext
#define Jq priority
#define Jr rank
#define Js take
#define Jt template
#define Ju degree
#define Jv live
#define Jw next
#define Jx rev
#define Jy softBudget
#define Jz pos
#define X0 end
#define X1 costOnly
#define X2 exchangeBlocks
#define X3 number
#define X4 parent
#define X5 reverseOrder
#define X6 states
#define X7 measure
#define X8 keep
#define X9 loss
#define Xa owner
#define Xb uint64_t
#define Xc chosen
#define Xd defect
#define Xe record
#define Xf target
#define Xg used
#define Xh pred
#define Xi samples
#define Xj extra
#define Xk finish
#define Xl forced
#define Xm goodPrev
using Qh std;using ll=long long;using Timer=chrono::steady_clock;Qv E N=505;Qv G INF=1e100;V R startTime=Timer::now();G Q3(){J chrono::duration<G>(Timer::now()-startTime).Qe();}Xb seed=0x7fe32b81491a35d9ULL;E S(E range){seed^=seed<<7;seed^=seed>>9;J E(((seed>>32)*range)>>32);}Qi Edge{E Qz,J8;}Qu[N][N];E n,qsum,lo[N],hi[N];ll Q2,fixedCost,len[N],Ql[N];
Qc<E>Xh[N],succ[N],Jp[N],Xm[N];bitset<N>before[N],after[N];G Jm,Qy,costScale,noise[16384];Qi Jd{array<E,N>a{};ll U=LLONG_MAX;E Q4=0,J8=0;Qf X7(){U=fixedCost;Q4=qsum;J8=0;ll Qs=0;F(E i=1;i<=n;++i){E x=a[i];U+=Qs*Ql[x];Qs+=len[x];Edge e=Qu[a[i-1]][x];Q4+=e.Qz;J8+=e.J8;}}G Qg()V{if(Q4==0)J-1e50;
J log(G(Q4))-U/G(Q2)-2e-6*J8;}}Qx,Qp,Q;G bestValue=-INF;Qf Xe(V Jd&s){if(s.U<Qx.U)Qx=s;if(s.U<=Q2&&s.Qg()>bestValue){bestValue=s.Qg();Qp=s;}}Qh input{Qv E bufferSize=65536;Jj char buf[bufferSize];E position,available;J0 E get(){if(position==available){available=E(fread(buf,1,bufferSize,stdin));position=0;if(!available)J-1;}J buf[position++];}
Jt<Qq decimal=Qd>
ll X3(){E c;do c=get();Jc(c>=0&&c<=32);ll x=0;Jc (c >= '0' && c <= '9') {x = 10 * x + c - '0';c=get();}if Qv(decimal){E scale=1000;if (c == '.') {F (c = get(); c >= '0' && c <= '9'; c = get()) {x = 10 * x + c - '0';scale/=10;}}x*=scale;}J x;}}Qf readInput(){using input::X3;n=E(X3());ll initial=X3();Q2=X3();F(E x=1;x<=n;++x){qsum+=E(X3<Ja>());len[x]=X3();Ql[x]=X3();
fixedCost+=initial*Ql[x]+X3()*len[x];}F(E x=1;x<=n;++x)
F(E y=1;y<=n;++y)Qu[x][y].Qz=E(X3<Ja>());F(E x=1;x<=n;++x)
F(E y=1;y<=n;++y)Qu[x][y].J8=E(X3<Ja>());E m=E(X3());F(E i=0;i<m;++i){E x=E(X3()),y=E(X3());succ[x].Qw(y);Xh[y].Qw(x);}F(E x=1;x<=n;++x){lo[x]=E(X3());hi[x]=E(X3());}}Qf enumerate(E i,E Xg,ll Qs,ll U,ll remainingPrice){if(U+Qs*remainingPrice>Q2)J;if(i>n){Q.X7();Xe(Q);J;}F(E x=1;x<=n;++x){if((Xg>>x&1)||i<lo[x]||i>hi[x])Q0;Qq ready=Ja;
F(E y:Xh[x])if(!(Xg>>y&1))ready=Qd;if(!ready)Q0;Q.a[i]=x;enumerate(i+1,Xg|(1<<x),Qs+len[x],U+Qs*Ql[x],remainingPrice-Ql[x]);}}Qq unrestricted;Qf prepare(){unrestricted=Ja;F(E x=1;x<=n;++x)unrestricted&=lo[x]==1&&hi[x]==n;Qc<E>topo;E deg[N];F(E x=1;x<=n;++x){deg[x]=E(Xh[x].Y());if(!deg[x])topo.Qw(x);}F(E i=0;i<n;++i){E x=topo[i];F(E y:succ[x]){before[y]|=before[x];before[y].set(x);
if(!--deg[y])topo.Qw(y);}}F(E i=n-1;i>=0;--i){E x=topo[i];F(E y:succ[x]){after[x]|=after[y];after[x].set(y);}}F(E Jx:{0,1}){F(E x:topo){Qc<E>releases;V R&required=Jx?after[x]:before[x];F(E y=1;y<=n;++y)
if(required[y])releases.Qw(Jx?n+1-hi[y]:lo[y]);sort(releases.Q9(),releases.X0());E slot=1;F(E t:releases)slot=T(slot,t)+1;if(Jx)hi[x]=X(hi[x],n+1-slot);J3 lo[x]=T(lo[x],slot);}reverse(topo.Q9(),topo.X0());}G base=qsum+80000.0*(n-1);R Jk=[base](E x,E y){J Qu[x][y].Qz/base-2e-6*Qu[x][y].J8;};G s=0,ss=0,c=0;E Qe=0;F(E x=1;x<=n;++x){F(E y=1;y<=n;++y){
if(x==y||before[x][y]||hi[x]+1<lo[y]||lo[x]+1>hi[y])Q0;if((after[x]&before[y]).any())Q0;Jp[x].Qw(y);Xm[y].Qw(x);G w=Jk(x,y);s+=w;ss+=w*w;c+=abs(len[x]*Ql[y]-len[y]*Ql[x]);++Qe;}}Qe=T(1,Qe);costScale=T(1e-15,c/Qe/Q2);Qy=T(4*costScale,sqrt(T(0.0,ss/Qe-(s/Qe)*(s/Qe))));F(E i=0;i<16384;++i)noise[i]=-log((i+0.5)/16384);}Qf construct(Qq Jx,E mode){
E deg[N],release[N],deadline[N],cnt[N]{};Jd s;G base=qsum+80000.0*(n-1);F(E x=1;x<=n;++x){deg[x]=E((Jx?succ[x]:Xh[x]).Y());release[x]=Jx?n+1-hi[x]:lo[x];deadline[x]=Jx?n+1-lo[x]:hi[x];++cnt[deadline[x]];}E Qk=0;F(E k=1;k<=n;++k){E t=k,J9=0;F(;t<=n;++t){J9+=1-cnt[t];if(!J9)Qr;}E pick=0;G top=-INF;F(E x=1;x<=n;++x){if(deg[x]||release[x]>k||deadline[x]>t)Q0;G ratio=len[x]/G(Ql[x]);
G J4=(Jx?1:-1)*ratio/(5+ratio);if(mode==1)J4=-deadline[x];if(mode==2)J4=Jx?x:-x;if(mode>=3){Edge e=Jx?Qu[x][Qk]:Qu[Qk][x];J4=J4*(mode==3?0.0:Qy*1.8)
+e.Qz/base-2e-6*e.J8;}if(J4>top||(J4==top&&deadline[x]<deadline[pick])){top=J4;pick=x;}}if(!pick)J;s.a[Jx?n+1-k:k]=Qk=pick;deg[pick]=-1;--cnt[deadline[pick]];F(E y:(Jx?Xh[pick]:succ[pick]))--deg[y];}s.X7();Xe(s);}Qf minimumCost(){E full=(1<<n)-1,need[N]{};Qc<ll>dp(full+1,LLONG_MAX);Qc<E>Qs(full+1);Qc<Jj char>Qk(full+1);F(E x=1;x<=n;++x)
F(E y:Xh[x])need[x]|=1<<(y-1);dp[0]=fixedCost;F(E mask=0;mask<full;++mask){if(dp[mask]>Q2)Q0;E i=__builtin_popcount(mask)+1;F(E bits=full^mask;bits;bits&=bits-1){E x=__builtin_ctz(bits)+1;if(i<lo[x]||i>hi[x]||(need[x]&~mask))Q0;E to=mask|(bits&-bits);ll U=dp[mask]+Ql[x]*Qs[mask];if(U<dp[to]){dp[to]=U;Qs[to]=E(Qs[mask]+len[x]);Qk[to]=x;}}}if(dp[full]>Q2)J;Jd s;F(E i=n,mask=full;i;--i){
s.a[i]=Qk[mask];mask^=1<<(s.a[i]-1);}s.X7();Xe(s);}E Jz[N];ll Q8[N],Q1[N];Qf J7(E l,E r){F(E i=l;i<=r;++i){E x=Q.a[i];Jz[x]=i;Q8[i]=Q8[i-1]+len[x];Q1[i]=Q1[i-1]+Ql[x];}}Qf bandDP(Jd s,E d,Qq X1){if(Q3()>=Jm)J;V E w=2*d+1,X6=(1<<(2*d))*w;V E initial=(1<<d)-1;Qc<E>masks;F(E m=0;m<(1<<(2*d));++m)
if(__builtin_popcount(m)==d)masks.Qw(m);Qc<G>dp(X6,-INF),ndp(X6);Qc<Jj char>X4((n+1)*X6);dp[initial*w+d]=0;Q=s;J7(1,n);G unit=X1?0:G(Q2)/T(1,s.Q4);G riskUnit=X1?0:2e-6*Q2;F(E i=1;i<=n;++i){if((i&15)==0&&Q3()>=Jm)J;E l=i-d;E allowed=0,need[13]{};G bonus[13][13]{};ll lengths[13]{},prices[13]{};F(E t=0;t<w;++t){E j=l+t;if(j<1||j>n)Q0;E x=s.a[j];
lengths[t]=len[x];prices[t]=Ql[x];if(i<lo[x]||i>hi[x])Q0;allowed|=1<<t;F(E y:Xh[x])if(Jz[y]>=l)need[t]|=1<<(Jz[y]-l);F(E h=0;h<w;++h){E k=l-1+h;if(k<0||k>n)Q0;Edge e=Qu[s.a[k]][x];bonus[t][h]=unit*e.Qz-riskUnit*e.J8;}}fill(ndp.Q9(),ndp.X0(),-INF);F(E m:masks){E Jb=allowed&~m;if(!(m&1))Jb&=1;if(!Jb)Q0;ll Qs=Q8[T(0,l-1)];F(E b=m;b;b&=b-1)Qs+=lengths[__builtin_ctz(b)];
F(;Jb;Jb&=Jb-1){E t=__builtin_ctz(Jb);if(need[t]&~m)Q0;E to=((m|(1<<t))>>1)*w+t;G top=-INF;E from=0;F(E h=0;h<w;++h){G v=dp[m*w+h]+bonus[t][h];if(v>top)top=v,from=h;}if(top<=-INF/2)Q0;ndp[to]=top-Qs*prices[t];X4[i*X6+to]=(Jj char)from;}}dp.swap(ndp);}E m=initial,h=0;F(E j=1;j<w;++j)
if(dp[m*w+j]>dp[m*w+h])h=j;if(dp[m*w+h]<=-INF/2)J;F(E i=n;i>=1;--i){E prev=X4[i*X6+m*w+h];Q.a[i]=s.a[i-d+h];m=((m<<1)|1)^(1<<h);h=prev;}Q.X7();Xe(Q);}E moved;G Jy;G savedPressure=1.;Qq flex;Qq X2(E l,E j,E k,E r,G J1,G Qo,Qq X1){R&a=Q.a;if(hi[a[j]]<r||lo[a[k]]>l)J Qd;E da=r-j,db=k-l,dm=(r-k)-(j-l);ll oa=Q8[j]-Q8[l-1],pa=Q1[j]-Q1[l-1];
ll ob=Q8[r]-Q8[k-1],pb=Q1[r]-Q1[k-1];ll om=Q8[k-1]-Q8[j],pm=Q1[k-1]-Q1[j];ll dc=ob*(pa+pm)-pb*(oa+om)+om*pa-pm*oa;ll newCost=Q.U+dc;if(Qo<0&&newCost>Q2)J Qd;E dg=0,dr=0;R change=[&](E x,E y,E u,E v){dg+=Qu[u][v].Qz-Qu[x][y].Qz;dr+=Qu[u][v].J8-Qu[x][y].J8;};change(a[l-1],a[l],a[l-1],a[k]);change(a[r],a[r+1],a[j],a[r+1]);if(k==j+1){change(a[j],a[k],a[r],a[l]);}J3{
change(a[j],a[j+1],a[r],a[j+1]);change(a[k-1],a[k],a[k-1],a[l]);}G delta=-dc/Jy;if(!X1){if(dg)delta+=log(G(T(1,Q.Q4+dg))/T(1,Q.Q4));delta-=2e-6*dr;if(Qo>0)
delta-=Qo*(T(0LL,newCost-Q2)-T(0LL,Q.U-Q2))/Jy;}if(delta<0&&delta<-J1*noise[S(16384)])J Qd;F(E i=l;i<=j;++i){E x=a[i];if(i+da>hi[x])J Qd;if(k>j+1||j-l<=r-k)
F(E y:succ[x])if(Jz[y]>j&&Jz[y]<=r)J Qd;}F(E i=k;i<=r;++i){E x=a[i];if(i-db<lo[x])J Qd;if(k>j+1||j-l>r-k)
F(E y:Xh[x])if(Jz[y]>=l&&Jz[y]<k)J Qd;}if(dm!=0){F(E i=j+1;i<k;++i)
if(i+dm<lo[a[i]]||i+dm>hi[a[i]])J Qd;}E tmp[N];E*p=copy(a.Q9()+k,a.Q9()+r+1,tmp);p=copy(a.Q9()+j+1,a.Q9()+k,p);p=copy(a.Q9()+l,a.Q9()+j+1,p);copy(tmp,p,a.Q9()+l);++moved;Q.U=newCost;Q.Q4+=dg;Q.J8+=dr;J7(l,r);Xe(Q);J Ja;}Qf propose(G J1,G Qo,Qq X1){V E i=1+S(n),x=Q.a[i];E l,r,j,k;if(!X1&&S(100)<42){Qq forward=S(2);
V R&list=forward?Jp[x]:Xm[x];if(list.empty())J;E y=list[S(1+S(X(40,E(list.Y()))))];E u=forward?i:Jz[y],v=forward?Jz[y]:i;if(v==u+1)J;E type=S(6);if(type<2&&u<n&&v>1){E a=type==0?u+1:v-1,b=type==0?v:u;l=j=X(a,b);k=r=T(a,b);}J3 if(u<v){E Xj=type<4?0:S(6);if(S(2)){l=u+1;j=v-1;r=X(n,v+Xj);}J3{l=T(1,u-Xj);j=u;r=v-1;}k=j+1;}J3{l=v;r=u;j=type==2?l:type==3?r-1:l+S(r-l);k=j+1;}}J3{E reach=S(4);
E Q6=reach==0?4:reach==1?20:n;E a=T(lo[x],i-Q6),b=X(hi[x],i+Q6);if(b<=a)J;E y=a+S(b-a);if(y>=i)++y;l=X(i,y);r=T(i,y);E type=S(10);if(type<=2){j=l;k=r;}J3 if(type<=5){j=i==l?l:r-1;k=j+1;}J3 if(type<=7){j=l+S(r-l);k=j+1;}J3{E cap=X(6,(r-l+1)/2);E Y=1+S(cap);j=l+Y-1;k=r+1-(type==8?Y:1+S(cap));}}X2(l,j,k,r,J1,Qo,X1);}Qf anneal(Jd s,G Z,G heat,G Qo,Qq X1){
Q=s;J7(1,n);G Q9=Q3();F(G now=Q9;now<Z;now=Q3()){G progress=(now-Q9)/(Z-Q9);G J1=heat*exp(-3.7*progress);F(E it=0;it<4096;++it){propose(J1,Qo,X1);if(X1&&Qp.U<=Q2)J;}}}Qi AssignmentDual{std::Qc<G>u,v;};Jt<class Cost>
std::pair<G,std::Qc<E>>minAssignment(E Y,Cost U,AssignmentDual*dual=nullptr){V G inf=std::numeric_limits<G>::infinity();V E root=Y;std::Qc<G>u(Y+1),v(Y+1),dist(Y);std::Qc<E>row(Y+1,-1),from(Y);std::Qc<char>Xg(Y+1);F(E i=0;i<Y;++i){row[root]=i;E j=root;std::fill(dist.Q9(),dist.X0(),inf);std::fill(Xg.Q9(),Xg.X0(),Qd);do{E x=row[j],to=-1;G Ji=inf;Xg[j]=Ja;
F(E y=0;y<Y;++y)if(!Xg[y]){G d=U(x,y)-u[x]-v[y];if(d<dist[y])dist[y]=d,from[y]=j;if(dist[y]<Ji)Ji=dist[y],to=y;}if (to == -1) throw std::runtime_error("no matching");F(E y=0;y<=root;++y){if(Xg[y])u[row[y]]+=Ji,v[y]-=Ji;J3 dist[y]-=Ji;}j=to;}Jc(row[j]!=-1);Jc(j!=root){row[j]=row[from[j]];j=from[j];}}row.pop_back();G Qg=-v[root];if(dual){u.pop_back();v.pop_back();*dual={std::move(u),std::move(v)};}J{Qg,std::move(row)};}
Qh Qb{G X9[N][N],charge[N][N],gumbel[16384];E numArcs;Xb fingerprint[N];Qf priceArcs(){Qc<E>ids(n);iota(ids.Q9(),ids.X0(),1);sort(ids.Q9(),ids.X0(),[](E x,E y){J len[x]*Ql[y]<len[y]*Ql[x];});ll L[N]{},P[N]{},atHome[N]{};F(E k=1;k<=n;++k){E x=ids[k-1];L[k]=L[k-1]+len[x];P[k]=P[k-1]+Ql[x];}R cut=[&](E x,E k){J Ql[x]*L[k]+len[x]*(P[n]-P[k]);};Xb key=3141592653ULL;F(E x=1;x<=n;++x){
atHome[ids[x-1]]=cut(ids[x-1],x);numArcs+=E(Jp[x].Y());key+=0x9e3779b97f4a7c15ULL;Xb h=(key^(key>>30))*0xbf58476d1ce4e5b9ULL;h=(h^(h>>27))*0x94d049bb133111ebULL;fingerprint[x]=h^(h>>31);}G factor=0.25*sqrt(G(numArcs)/n/(n-1))/Q2;G D=0.55*Qp.Q4+0.45*(qsum+90000.0*(n-1));F(E x=0;x<=n;++x)fill(X9[x],X9[x]+n+1,INF);F(E x=1;x<=n;++x){if(lo[x]==1)X9[0][x]=charge[0][x]=factor*(cut(x,0)-atHome[x]);
if(hi[x]==n)X9[x][0]=charge[x][0]=factor*(cut(x,n)-atHome[x]);F(E y:Jp[x]){ll o=len[x]+len[y],p=Ql[x]+Ql[y];E Qj=0,Qm=n;Jc(Qj<Qm){E mid=(Qj+Qm)>>1,z=ids[mid];if(len[z]*p<o*Ql[z])Qj=mid+1;J3 Qm=mid;}ll direct=T(0LL,len[x]*Ql[y]-len[y]*Ql[x]);ll diff=cut(x,Qj)-atHome[x]+cut(y,Qj)-atHome[y];charge[x][y]=factor*(2*direct+diff);X9[x][y]=charge[x][y]+2e-6*Qu[x][y].J8-Qu[x][y].Qz/D;}}AssignmentDual dual;
minAssignment(n+1,[&](E x,E y){J X9[x][y];},&dual);F(E x=0;x<=n;++x)
F(E y=0;y<=n;++y)
X9[x][y]-=dual.u[x]+dual.v[y];R Jk=[&](E x,E y){J X9[x][y]+0.30*(2e-6*Qu[x][y].J8-Qu[x][y].Qz/D);};F(E x=1;x<=n;++x){sort(Jp[x].Q9(),Jp[x].X0(),[&](E u,E v){J Jk(x,u)<Jk(x,v);});sort(Xm[x].Q9(),Xm[x].X0(),[&](E u,E v){J Jk(u,x)<Jk(v,x);});}F(E i=0;i<16384;++i)gumbel[i]=-log(noise[i]);}Qf relocate(G J1,G Qo){R&a=Q.a;E l=1+S(n),Y=1;
E kind=S(10);if(kind<4)Y+=S(kind<2?4:13);if(kind==4&&l>1){V R&v=Jp[a[l-1]];if(!v.empty()){E y=Jz[v[S(X(12,E(v.Y())))]];if(y>l&&y-l<=45)Y=y-l;}}if(kind>=7){F(E i=0;i<3;++i){E y=1+S(n);if(X9[a[y-1]][a[y]]+X9[a[y]][a[y+1]]
>X9[a[l-1]][a[l]]+X9[a[l]][a[l+1]])l=y;}}E r=X(n,l+Y-1);Y=r-l+1;E Qj=1-l,Qm=n-r;F(E k=l;k<=r;++k){Qj=T(Qj,lo[a[k]]-k);Qm=X(Qm,hi[a[k]]-k);}if(!Qj&&!Qm)J;ll o=Q8[r]-Q8[l-1],p=Q1[r]-Q1[l-1];G invQ=1.0/T(1,Q.Q4);R w=[&](E u,E v){J Qu[u][v].Qz*invQ-Qu[u][v].J8*2e-6;};G common=w(a[l-1],a[r+1])-w(a[l-1],a[l])-w(a[r],a[r+1]);G top=J1*gumbel[S(16384)];E gap=l-1;
R test=[&](E i,ll dc){if(Qo<0&&Q.U+dc>Q2)J;E x=a[i],y=a[i+1];G z=common+w(x,a[l])+w(a[r],y)-w(x,y)-dc/Jy;if(Qo>0)
z-=Qo*(T(0LL,Q.U+dc-Q2)-T(0LL,Q.U-Q2))/Jy;z+=J1*gumbel[S(16384)];if(z>top)top=z,gap=i;};F(E i=r+1;i<=r+Qm;++i){if(i-Y<lo[a[i]])Qr;Qq blocked=Qd;F(E x:Xh[a[i]])if(l<=Jz[x]&&Jz[x]<=r){blocked=Ja;Qr;}if(blocked)Qr;test(i,(Q8[i]-Q8[r])*p-(Q1[i]-Q1[r])*o);}F(E i=l-1;i>=l+Qj;--i){if(i+Y>hi[a[i]])Qr;Qq blocked=Qd;
F(E x:succ[a[i]])if(l<=Jz[x]&&Jz[x]<=r){blocked=Ja;Qr;}if(blocked)Qr;test(i-1,(Q1[l-1]-Q1[i-1])*o-(Q8[l-1]-Q8[i-1])*p);}if(gap<l-1)X2(gap+1,l-1,l,r,INF,Qo,Qd);if(gap>r)X2(l,r,r+1,gap,INF,Qo,Qd);}}Qh pivot{Qf sample(E j,E Q6,G J1,G Qo){V R&a=Q.a;E u=a[j],v=a[j+1];if(hi[u]==j||lo[v]==j+1)J;G q=1.0/T(1,Q.Q4);V G rate=1.0/Jy;
R w=[&](E x,E y){V R&e=Qu[x][y];J e.Qz*q-e.J8*2e-6;};G top=w(u,v)+J1*Qb::gumbel[S(16384)];E Qj=0,Qm=0;E Qk=X(n,j+Q6);G bonus[N];V ll free=Q2-Q.U;F(E l=j,stop=T(1,j-Q6+1);l>=stop;--l){E x=a[l];Qk=X(Qk,j+hi[x]-l);F(E y:succ[x])if(Jz[y]>j)Qk=X(Qk,Jz[y]-1);if(Qk==j||l<lo[v])Qr;ll o=Q8[j]-Q8[l-1],p=Q1[j]-Q1[l-1];
G shift=w(a[l-1],v)-w(a[l-1],x);F(E r=j+1;r<=Qk;++r){E y=a[r];if(r-(j-l+1)<lo[y]){Qk=r-1;Qr;}if(l==j)bonus[r]=w(u,a[r+1])-w(y,a[r+1]);ll dc=(Q8[r]-Q8[j])*p-(Q1[r]-Q1[j])*o;if(dc>free&&Qo<0)Q0;G z=shift+bonus[r]+w(y,x)-dc*rate;if(Qo>0&&(free<0||dc>free))
z-=Qo*rate*(T(0LL,dc-free)-T(0LL,-free));z+=J1*Qb::gumbel[S(16384)];if(z>top)top=z,Qj=l,Qm=r;}}if(Qj)X2(Qj,j,j+1,Qm,INF,Qo,Qd);}Qf run(G Z,E phase,G Qn,G X0){J7(1,n);static G offset;static E Xi;if(!phase){moved=Xi=0;offset=0;}E freq=3+X(11,Qb::numArcs/(n*30));G Q9=Q3();F(G t=Q9;t<Z;t=Q3()){
G progress=(t-Q9)/(Z-Q9);G Qo=(progress>0.86||phase==2)?-1:8+12*phase;G t0=(t-Qn)/(X0-Qn);if(Xi>=12288){G Xf=0.055*exp(-4.4*t0);G measured=(moved+1.0)/Xi;G Ji=Je(0.14*log(Xf/measured),-0.11,0.11);offset=Je(offset*0.965+Ji,-0.60,0.69);Xi=moved=0;}static V Qq active=Qp.U>0.984*Q2||Qx.U>0.96*Q2;if(active){static E tick;
static G pressure=Je(0.08*Q2/T(1LL,Q2-Qx.U),1.,128.);if(t0<0.84){if((tick++&3)==0){G distance=(Q.U-Q2)/G(T(1LL,Q2-Qx.U));pressure=Je(pressure*exp(Je(0.42*distance,-0.12,0.12)),1.,512.);savedPressure=pressure;Jy=Q2/pressure;}Qo=0.35;}J3{Jy=G(Q2);Qo=-1;if(Q.U>Q2){Q=Qp;J7(1,n);}}}if(!active&&Qo<0&&Q.U>Q2){Q=Qp;J7(1,n);}
Xi+=256;G J1=Qy*0.52*exp(offset-1.65*t0-3.8*T(0.0,t0-0.89));F(E i=0;i<256;++i){if(!S(freq)){E j=1+S(n-1);E v=S(12);E r=v==0?64:v<5?26:11;sample(j,r,J1,Qo);}J3 if(!S(12))Qb::relocate(J1,Qo);J3 propose(J1,Qo,Qd);}}}}Qh slice{Qi Node{short x,l,r,via;ll fee;G val;};Node line[N][2*N];E Qk[N];Qf join(V Jd&A,V Jd&B){if(A.a==B.a)J;E pos0[N];F(E i=1;i<=n;++i){
E x=A.a[i];pos0[x]=i;line[i][Qk[i]=0]={short(x),0,0,0,0,0};}F(E i=1;i<=n;++i){E t=B.a[i];F(E j=pos0[t]-1;j>=i;--j){R a=line[j][Qk[j]],b=line[j+1][Qk[j+1]];E u=a.x;++a.r;++b.l;a.fee+=len[t]*Ql[u]-len[u]*Ql[t];a.x=t;b.x=u;pos0[u]=j+1;line[j][++Qk[j]]=a;line[j+1][++Qk[j+1]]=b;}}G scale=1./T(1,A.Q4),rate=1./Q2;F(E i=1;i<=n;++i){E l=0;F(E j=0;j<=Qk[i];++j){R&b=line[i][j];b.val=-INF;if(lo[b.x]>i||hi[b.x]<i)Q0;
Jc(l<=Qk[i-1]&&line[i-1][l].r<b.l)++l;F(E k=l;k<=Qk[i-1]&&line[i-1][k].r==b.l;++k){R&a=line[i-1][k];Edge e=Qu[a.x][b.x];G z=a.val+scale*e.Qz-2.e-6*e.J8;if(z>b.val)b.val=z,b.via=k;}b.val-=b.fee*rate;}}E j=0;F(E k=1;k<=Qk[n];++k)if(line[n][k].val>line[n][j].val)j=k;Jd s;F(E i=n;i;--i){R&p=line[i][j];s.a[i]=p.x;j=p.via;}s.X7();Xe(s);}}Qh Xd{Qi Arc{Qa Qg,Q5;};Arc tab[N][N];G unitCost;
Qa rolls[16384];Qf Jh(E Q4){Jj u0=233;F(E i=0;i<16384;++i){u0=u0*1664525+1013904223;rolls[i]=Qa(Qb::gumbel[u0>>18]);}unitCost=1.0/(Q2*Qy);G u=1.0/(T(1,Q4)*Qy),v=2e-6/Qy;Qa row[N],col[N];fill(row,row+n+1,-1e30f);fill(col,col+n+1,-1e30f);F(E x=0;x<=n;++x)F(E y=0;y<=n;++y){if(Qb::X9[x][y]>1e20){tab[x][y]={-1e12f,1e12f};Q0;}
Qa z=Qa(Qu[x][y].Qz*u-Qu[x][y].J8*v);tab[x][y].Qg=z;row[x]=T(row[x],z);col[y]=T(col[y],z);}F(E x=0;x<=n;++x)F(E y=0;y<=n;++y){if(Qb::X9[x][y]>1e20)Q0;Qa regret=(row[x]+col[y])*0.5f-tab[x][y].Qg;Qa dual=Qa(Qb::X9[x][y]/Qy);tab[x][y].Q5=T(0.0f,0.75f*regret+0.25f*X(dual,regret+0.7f));}}E hintOutside[2][N];Jt<Qq Jx,class Visit>
J0 Qf outside(E h,E Q6,Visit&visit){Qv E Ji=Jx?-1:1;V R&a=Q.a;V E space=Jx?h:n-h;E thin=abs(Q6);E extent=Q6<0?space:Q6;E high=X(space-1,extent),room=extent,seen=1;E cap[N];R&hint=hintOutside[Jx];F(E d=1;d<=high;++d){E j=h+Ji*d,t=j+E(Jx),x=a[t];room=X(room,Jx?t-lo[x]:hi[x]-t);if(!room)Qr;if(d>=seen){E y=a[t+Ji];if(Jx?hi[y]<h:lo[y]>h+1)Q0;E z=hint[y];
if(z&&(Jx?Jz[z]<=h:Jz[z]>h))Q0;F(E k:(Jx?succ[y]:Xh[y]))
if(Jx?Jz[k]<=h:Jz[k]>h){hint[y]=k;goto reject;}}J3 if(cap[d+1]<d)Q0;{R row=visit.line(Jx?j:h,Jx?h:j,Qd);row(j+Ji);E Qk=X(room,space-d);if(d>thin)Qk=X(Qk,thin);F(E k=2;k<=Qk;++k){E i=d+k,f=j+Ji*k;if(i>seen){E s=f+E(Jx),y=a[s];E limit=Jx?hi[y]-s:s-lo[y];F(E w:(Jx?succ[y]:Xh[y])){E b=Jx?h-Jz[w]:Jz[w]-h-1;if(b>=0)limit=X(limit,b);}cap[i]=limit;seen=i;}if(cap[i]<d)Qr;row(f);}}reject:;}}Jt<class Visit>
J0 Qf neighbors(E h,E Q6,Visit&visit){outside<Qd>(h,Q6,visit);outside<Ja>(h,Q6,visit);V R&a=Q.a;E thin=abs(Q6);if(Q6<0)Q6=n;E X0=X(n,h+Q6);F(E p=h-1;p>=T(0,h-Q6)&&X0>h;--p){if(h-p>thin)X0=X(X0,h+thin);E x=a[p+1];X0=X(X0,h+hi[x]-p-1);F(E y:succ[x])if(Jz[y]>h)X0=X(X0,Jz[y]-1);R row=visit.line(p,h,Qd);F(E r=h+1;r<=X0;++r){if(r-(h-p)<lo[a[r]]){X0=r-1;Qr;}row(r);}}}
Qh lens{E style;J0 Qq legal(E p,E q,E r){V R&a=Q.a;if(unrestricted){if(q-p<=r-q){F(E i=q;i>p;--i)
F(E y:succ[a[i]])if(Jz[y]>q&&Jz[y]<=r)J Qd;}J3{F(E i=q+1;i<=r;++i)
F(E y:Xh[a[i]])if(Jz[y]>p&&Jz[y]<=q)J Qd;}J Ja;}if(hi[a[q]]<r||lo[a[q+1]]>p+1)J Qd;F(E i=q;i>p;--i){E x=a[i];if(i+r-q>hi[x])J Qd;if(q-p<=r-q)F(E y:succ[x])if(Jz[y]>q&&Jz[y]<=r)J Qd;}F(E i=q+1;i<=r;++i){E x=a[i];if(i-q+p<lo[x])J Qd;if(q-p>r-q)F(E y:Xh[x])if(Jz[y]>p&&Jz[y]<=q)J Qd;}J Ja;}Jt<class Visit>
J0 Qf complete(E u,E v,E b,Visit&Js){if(u<v){F(E i=v+1;i<=X(n,v+b);++i)Js(i);F(E i=u-1;i>=T(0,u-b);--i)Js(i);}J3 if(u>v){E stop=X(u-1,v+b);F(E i=v+1;i<=stop;++i)Js(i);F(E i=T(stop+1,u-b);i<u;++i)Js(i);}}}Qi Move{G Jr=-INF;E p=0,q=0,r=0,h=0,gap=0;G plain=0;Qq apply()V{if(gap)J X2(p+1,q,q+gap+1,r,INF,flex?0:-1,Qd);R&a=Q.a;R swapHead=[&](E i,E j){
R u=Qu[a[i]][a[i+1]],v=Qu[a[i]][a[j+1]];Q.J8+=v.J8-u.J8;Q.Q4+=v.Qz-u.Qz;};Q.U+=(Q8[r]-Q8[q])*(Q1[q]-Q1[p])
-(Q8[q]-Q8[p])*(Q1[r]-Q1[q]);swapHead(p,q);swapHead(q,r);swapHead(r,p);E J1[N];E*b=copy(a.Q9()+q+1,a.Q9()+r+1,J1);copy(a.Q9()+p+1,a.Q9()+q+1,b);ll u=Q8[p],v=Q1[p];F(E i=p+1;i<=r;++i){E x=J1[i-p-1];a[i]=x;Jz[x]=i;Q8[i]=u+=len[x];Q1[i]=v+=Ql[x];}Xe(Q);J Ja;}};Qi Selector{G Jf,J6,Qs;Move Jw,close;Move branch[4]{};Jj cursor=Jj(S(16384));
J0 Qf X8(Move e){E i=3;Jc(i>0&&e.Jr>branch[i-1].Jr){branch[i]=branch[i-1];--i;}branch[i]=e;Jw.Jr=T(Jw.Jr,branch[3].Jr);}__attribute__((always_inline))J0 Qf submit(E p,E q,E r,G Qz,G Jq,E h,Qq filter){if(filter&&!lens::legal(p,q,r))J;if(Qz>close.Jr)close={Qz,p,q,r,0};if(Jq>Jw.Jr)X8({Jq,p,q,r,h,0,Qz});}__attribute__((noinline))
Qf finalist(E u,E v,E t,G Qz,G Jq,Qq test){E p,q,r;if(u>v)p=v,q=t,r=u;J3 if(t<u)p=t,q=u,r=v;J3 p=u,q=v,r=t;V R&a=Q.a;Qa A=tab[a[p]][a[q+1]].Q5,B=tab[a[r]][a[p+1]].Q5,C=tab[a[q]][a[r+1]].Q5;Qa high=T({A,B,C});if(X({A,B,C})<0){if(Qz<=T(close.Jr,1e-6)||high<0)J;Jq=-INF;}E h=high==A?p:high==B?p+r-q:r;submit(p,q,r,Qz,Jq,h,test);}Qi Sweep{Selector&sel;E u,v,i,y;ll dL,dP,constant;
G base;Qa Q5;Qq test;__attribute__((always_inline))J0 Qf operator()(E t)V{V R&a=Q.a;ll dc=dP*Q8[t]-dL*Q1[t]+constant;if(!flex&&dc>Q2-Q.U)J;E x=a[t],j=a[t+1];Arc b=tab[y][j],c=tab[x][i];G Qz=base-dc*unitCost+b.Qg+(c.Qg-tab[x][j].Qg);G Jq=Qz+sel.Jf*T(Q5,T(b.Q5,c.Q5))
+sel.J6*rolls[(sel.cursor++)&16383];if(__builtin_expect((Qz>sel.close.Jr)|(Jq>sel.Jw.Jr),Qd))
sel.finalist(u,v,t,Qz,Jq,test);}};__attribute__((always_inline))J0 Sweep line(E u,E v,Qq test){V R&a=Q.a;E x=a[u],i=a[u+1],y=a[v],j=a[v+1];ll dL=Q8[v]-Q8[u],dP=Q1[v]-Q1[u];Arc e=tab[x][j];J{*this,u,v,i,y,dL,dP,dL*Q1[u]-dP*Q8[u],Qs+(e.Qg-tab[x][i].Qg)-tab[y][j].Qg,e.Q5,test};}J0 Qf operator()(E p,E q,E r,E s){V R&a=Q.a;
ll la=Q8[q]-Q8[p],lb=Q8[s]-Q8[r],lm=Q8[r]-Q8[q];ll pa=Q1[q]-Q1[p],pb=Q1[s]-Q1[r],pm=Q1[r]-Q1[q];ll dc=lb*(pa+pm)-pb*(la+lm)+lm*pa-pm*la;if(!flex&&dc>Q2-Q.U)J;E x=a[p],y=a[q],z=a[r],w=a[s];E i=a[p+1],j=a[q+1],k=a[r+1],m=a[s+1];Arc b=tab[x][k],c=tab[w][j],d=tab[z][i],e=tab[y][m];G Qz=Qs-dc*unitCost+(b.Qg-tab[x][i].Qg)
+(c.Qg-tab[w][m].Qg)+(d.Qg-tab[z][k].Qg)
+(e.Qg-tab[y][j].Qg);Qq taboo=X({b.Q5,c.Q5,d.Q5,e.Q5})<0;if(Qz>close.Jr&&(!taboo||(Qz>1e-6&&
T({b.Q5,c.Q5,d.Q5,e.Q5})>=0)))
close={Qz,p,q,s,0,r-q};if(taboo)J;Qa Q5=T({b.Q5,c.Q5,d.Q5,e.Q5});G Jq=Qz+Jf*Q5+J6*Qb::gumbel[S(16384)];if(Jq>Jw.Jr){E h=Q5==b.Q5?p:Q5==c.Q5?p+s-r:Q5==d.Q5?p+s-q:s;X8({Jq,p,q,s,h,r-q,Qz});}}};Jt<class Visit>
J0 Qf bridges(E h,E Q6,E Q7,Visit&visit){V R&a=Q.a;F(E d=1;d<=Q7;++d)F(E u:{h,h-d}){if(u<0||u+d>n)Q0;E Qj=T(0,u-Q6),Qm=X(n-d,u+Q6);F(E i=u+1;i<=u+d;++i){E x=a[i];Qj=T(Qj,u+lo[x]-i);Qm=X(Qm,u+hi[x]-i);F(E y:Xh[x])if(Jz[y]<=u)Qj=T(Qj,Jz[y]);F(E y:succ[x])if(Jz[y]>u+d)Qm=X(Qm,Jz[y]-d-1);}F(E v=Qj;v<=u-d-1;++v){Qq ok=Ja;F(E i=v+1;i<=v+d&&ok;++i){
E x=a[i];if(hi[x]<i+u-v)ok=Qd;J3 F(E y:succ[x])if(Jz[y]>v+d&&Jz[y]<=u){ok=Qd;Qr;}}if(ok)visit(v,v+d,u,u+d);}F(E v=u+d+1;v<=Qm;++v){Qq ok=Ja;F(E i=v+1;i<=v+d&&ok;++i){E x=a[i];if(lo[x]>i+u-v)ok=Qd;J3 F(E y:Xh[x])if(Jz[y]>u+d&&Jz[y]<=v){ok=Qd;Qr;}}if(ok)visit(u,u+d,v,v+d);}}}Jt<class Visit>
J0 Qf others(E h,E Q6,E Q7,Visit&visit){if(Q6<0)Q6=n;if(Q7>0)bridges(h,Q6,Q7,visit);}Qi Removed{Arc*Qu;Qa Q5;};Qi Schedule{G pivotShare;E bridgeWidth;};Jt<Qq Jx>
J0 E selectPorts(E pivot,E Ju,E*list){V R&a=Q.a;E x=Jx?a[pivot+1]:a[pivot],z=Jx?a[pivot]:a[pivot+1];V R&cand=Jx?Xm[x]:Jp[x];Qa U[16];E k=0;E c=0;E half=0;Qv E nlook=18;F(E y:cand){if(y==z)Q0;if(++c>nlook)Qr;E q=Jz[y]-E(!Jx),old=Jx?a[q+1]:a[q];R link=Jx?tab[y][x]:tab[x][y];R current=Jx?tab[y][old]:tab[old][y];if(link.Q5<0)Q0;E shift=abs(pivot-q);
Qa key=current.Q5-link.Q5;key-=.0024f*shift;key+=.13f*Qa(Qb::gumbel[S(16384)]);if(k==Ju&&key<=U[k-1])Q0;E j=X(k,Ju-1);Jc(j>half&&U[j-1]<key){U[j]=U[j-1];list[j]=list[j-1];--j;}list[j]=y;U[j]=key;k=X(Ju,k+1);}J k;}Jt<class Visit>
Qf chase(E u,E v,E Q7,E quota,Visit&Js){R row=Js.line(u,v,Ja);lens::complete(u,v,Q7,row);if(!quota)J;R&a=Q.a;R tryCut=[&](E t){if(u<v){if(t>v+Q7)row(t);J3 if(t<u-Q7)row(t);}J3 if(v+Q7<t&&t<u-Q7)row(t);};E Xg=0;F(E z:Jp[a[v]]){if(Xg++==quota)Qr;tryCut(Jz[z]-1);}Xg=0;F(E z:Xm[a[u+1]]){if(Xg++==quota)Qr;tryCut(Jz[z]);}}Jt<class Visit>
Qf fillPorts(E h,Visit&Js,E Ju,E Q7,E quota){E t[16];E k=selectPorts<Qd>(h,Ju,t);F(E j=0;j<k;++j)chase(h,Jz[t[j]]-1,Q7,quota,Js);k=selectPorts<Ja>(h,Ju,t);F(E j=0;j<k;++j)chase(Jz[t[j]],h,Q7,quota,Js);}Qv E maxNodes=36;Qi Node{Jd s;E X4,depth,h;Move edit;};Qi Pending{Move m;E from;};static Node tree[maxNodes];Jt<Qq tilted=Qd>
E descend(E h,E limit,E Q6,G Jf,G jitter,G J1,E Q7,E shift=0){E style=lens::style;Pending Jv[4*maxNodes];E Qe=0,l=n+1,r=0;G initial=Q.Qg(),cutoff=-J1*noise[S(16384)];tree[0].s=Q;tree[0].depth=0;tree[0].h=h;E tail=0;Move Xk;F(E at=0;at<limit;++at){V Node&node=tree[at];G Qs=tilted?node.edit.plain:(Q.Qg()-initial)/Qy;Removed history[4*maxNodes];E Y=0;
F(E p=at;p;p=tree[p].X4){V Move&e=tree[p].edit;V R&a=tree[tree[p].X4].s.a;R ban=[&](E j){Arc&x=tab[a[j]][a[j+1]];history[Y++]={&x,x.Q5};x.Q5=-1;};ban(e.p);ban(e.q);ban(e.r);if(e.gap)ban(e.q+e.gap);}Selector Js{Jf,jitter,Qs,{},{}};Js.close.Jr=T(cutoff,Xk.Jr);Js.Jw.Jr=Js.close.Jr-.3500000001;E extent=Q6;if(at&&shift&&!S(2))extent=Q6<0?(S(2)?22:11):-1-S(5);if(style==1){
neighbors(node.h,4,Js);fillPorts(node.h,Js,5,4,4);}J3{if(!Q7&&extent>0&&at%4)extent=X(4,extent);neighbors(node.h,extent,Js);if(Q7)others(node.h,extent,Q7,Js);}Jc(Y){R x=history[--Y];x.Qu->Q5=x.Q5;}if(Js.close.Jr>Xk.Jr){Xk=Js.close;tail=at;}if(Xk.Jr>1e-6||at+1==limit)Qr;F(V Move&e:Js.branch){if(e.Jr<T(cutoff,Xk.Jr)-0.35)Qr;Jv[Qe++]={e,at};}if(!Qe)Qr;E f=0;
F(E j=1;j<Qe;++j)if(Jv[j].m.Jr>Jv[f].m.Jr)f=j;R[m,from]=Jv[f];Jv[f]=Jv[--Qe];if(m.Jr<T(cutoff,Xk.Jr)-0.35)Qr;if(from!=at){Q=tree[from].s;J7(l,r);}if(!m.apply())Qr;l=X(l,m.p+1);r=T(r,m.r);tree[at+1]={Q,from,tree[from].depth+1,m.h,m};}if(Xk.Jr>cutoff){Q=tree[tail].s;J7(l,r);if(Xk.apply()){J tree[tail].depth+1;}}Q=tree[0].s;J7(l,r);J 0;}Qf campaign(G Z,E Q7){
if(Q3()>=Z)J;Q=Qp;J7(1,n);Jh(Q.Q4);G Q9=Q3();F(G t=Q9;t<Z;t=Q3()){G progress=(t-Q9)/(Z-Q9);G J1=.43*exp(log(.052/.43)*progress);F(E bat=0;bat<8;++bat){E h=S(n+1);E tournament=S(6);R U=[](E j){J tab[Q.a[j]][Q.a[j+1]].Q5;};F(E i=0;i<tournament;++i){E p=S(n+1);if(U(p)>U(h))h=p;}E v=S(12);E Q6=v==0?51:v<5?22:11;
if(!Q7&&v<4)Q6=-1-S(5);G Jf=.70+.03*S(11);G jitter=.026+.019*S(6)+J1*.35;descend(h,12,Q6,Jf,.55*jitter,J1,Q7);}}}Qi Lease{Arc*at;Arc saved;G rent;Qf set(G strength)V{at->Qg=saved.Qg-rent*strength;at->Q5=saved.Q5+rent*strength;}};E choose(E l,E r){R J4=[](E j){J tab[Q.a[j]][Q.a[j+1]].Q5;};E h=l+S(r-l+1);F(E k=S(7);k;--k){E p=l+S(r-l+1);
if(J4(p)>J4(h))h=p;}J h;}Qf tide(G Z,E Q7){if(Q3()>=Z)J;Q=Qp;J7(1,n);Jh(Q.Q4);tree[0].edit={};E age[N]{},Xa[N];iota(Xa,Xa+n+1,0);G Q9=Q3();Lease old[N];Jc(Q3()<Z){F(E j=0;j<=n;++j){E x=Q.a[j],y=Q.a[j+1];if(Xa[x]!=y)Xa[x]=y,age[x]=0;++age[x];Arc&e=tab[x][y];G f=(.30+.23*S(7))*Je(.70+.60*e.Q5,.6,1.9)*X(1.,.50+.25*age[x]);old[j]={&e,e,.18*f};}
Jd anchor=Q;E period=2*n;F(E i=0;i<period;i+=8){G now=Q3();if(now>=Z)Qr;G t=(now-Q9)/(Z-Q9);G J1=.45*exp(log(.042/.45)*t);G strength=T(0.,1-1.6*i/period)*(1.2-t);if(flex){G drift=G(Q.U-Q2)/T(1LL,Q2-Qx.U);savedPressure=Je(savedPressure*exp(Je(.145*drift,-.045,.045)),1.,1024.);unitCost=savedPressure/(Q2*Qy);}F(E j=0;j<=n;++j)old[j].set(strength);F(E k=0;k<8;++k){
E h=choose(0,n),v=S(12);E Q6=v==0?51:v<5?22:11;if(!Q7&&v<4)Q6=-1-S(5);G Jf=.70+.03*S(11);G jitter=.026+.019*S(6)+J1*.35;descend<Ja>(h,E(5+15*t),Q6,Jf,.55*jitter,J1,Q7);}}if(!flex)slice::join(anchor,Q);F(E j=0;j<=n;++j)old[j].set(0);}}__attribute__((Xf("avx2"),noinline))
Qf balance(Qa a[][N],G*row,G*col){E m=(n+1)&~3;F(E it=0;it<10;++it){G Jw[N]{};F(E x=0;x<=n;++x){__m256d v=_mm256_setzero_pd();F(E y=0;y<m;y+=4)
v=_mm256_add_pd(v,_mm256_mul_pd(_mm256_cvtps_pd(_mm_loadu_ps(a[x]+y)),_mm256_loadu_pd(col+y)));G t[4];_mm256_storeu_pd(t,v);G sum=(t[0]+t[1])+(t[2]+t[3]);F(E y=m;y<=n;++y)sum+=a[x][y]*col[y];row[x]=1./T(1.e-28,sum);v=_mm256_set1_pd(row[x]);F(E y=0;y<m;y+=4)
_mm256_storeu_pd(Jw+y,_mm256_add_pd(_mm256_loadu_pd(Jw+y),_mm256_mul_pd(_mm256_cvtps_pd(_mm_loadu_ps(a[x]+y)),v)));F(E y=m;y<=n;++y)Jw[y]+=a[x][y]*row[x];}F(E y=0;y<=n;++y)col[y]=1./T(1.e-28,Jw[y]);}}Qf rescale(E style){static Qa a[N][N];G row[N],col[N],mx[N];fill_n(row,n+1,1.);fill_n(col,n+1,1.);G J1=.125;G inv=1./J1;G U=1.;G local=style?.0016:.0065;F(E i=0;i<=n;++i){E x=Q.a[i];G z=-INF;
F(E j=0;j<=n;++j){E y=Q.a[j+1];G w=tab[x][y].Qg-local*abs(i-j);if(U&&i!=j&&x&&y){ll dl=Q8[j]-Q8[i],dp=Q1[j]-Q1[i];G b=unitCost*X(dl*Ql[x]-dp*len[x],dp*len[y]-dl*Ql[y]);w-=U*Je(b,-.12,1.2);}z=T(z,w);a[x][y]=w;}mx[x]=z;F(E y=0;y<=n;++y){G v=(a[x][y]-z)*inv;a[x][y]=v<-22.?0:Qa(exp(v));}}if(__builtin_cpu_supports("avx2"))balance(a,row,col);J3 F(E it=0;it<10;++it){G Jw[N]{};F(E x=0;x<=n;++x){
G sum=0.;F(E y=0;y<=n;++y)sum+=a[x][y]*col[y];row[x]=1./T(1.e-28,sum);F(E y=0;y<=n;++y)Jw[y]+=a[x][y]*row[x];}F(E y=0;y<=n;++y)col[y]=1./T(1.e-28,Jw[y]);}F(E x=0;x<=n;++x){row[x]=mx[x]-J1*log(row[x]);col[x]=-J1*log(col[x]);}F(E x=0;x<=n;++x)F(E y=0;y<=n;++y){Arc&e=tab[x][y];e.Q5=T(0.,row[x]+col[y]-e.Qg);}}Qh market{Qi EdgeBid{E x,y;Qa w;};Qv E Q6=54;Qv Qa J1=.11f;
static EdgeBid bids[N*(2*Q6+1)];Qf quote(){Jh(Q.Q4);V R&a=Q.a;E earliest[N]{},latest[N]{};F(E x=1;x<=n;++x){earliest[x]=lo[x];latest[x]=hi[x];F(E y:Xh[x])earliest[x]=T(earliest[x],Jz[y]+1);F(E y:succ[x])latest[x]=X(latest[x],Jz[y]-1);}R shift=[&](E x,E i,E k){J Ql[x]*(Q8[k]-Q8[i])-len[x]*(Q1[k]-Q1[i]);};Qa u[N],v[N],w[N];E Qe=0;fill_n(u,n+1,-1.e30f);fill_n(v,n+1,-1.e30f);
F(E i=0;i<=n;++i)F(E j=T(0,i-Q6);j<=X(i+Q6,n);++j){E x=a[i],y=a[j+1];if(Qb::X9[x][y]>1.e20)Q0;Qa charge=0;if(x&&y&&i!=j){E Qj=X(i,j),Qm=T(i,j);E p=Je(i>j?earliest[x]:earliest[y]-1,Qj,Qm);E q=Je(i>j?latest[y]-1:latest[x],Qj,Qm);R meet=[&](E k){J shift(x,i,k)+shift(y,j,k);};ll low=X({meet(p),meet(q),meet((p+q)/2)});charge=Je(Qa(low*unitCost),-.8f,1.8f);if(p>q)charge+=.50f;}
Qa z=tab[x][y].Qg-.60f*charge;u[x]=T(u[x],z);v[y]=T(v[y],z);bids[Qe++]={x,y,z};}F(E x=0;x<=n;++x)u[x]*=.5f,v[x]*=.5f;E top=0;F(E i=0;i<Qe;++i){R[x,y,z]=bids[i];Qa d=(z-u[x]-v[y])/J1;if(d>=-9)bids[top++]={x,y,expf(X(d,0.f))};}Qa row[N],col[N];fill_n(col,n+1,1.f);F(E it=0;it<5;++it){fill_n(w,n+1,.0001f);F(E i=0;i<top;++i){R[x,y,z]=bids[i];w[x]+=z*col[y];}F(E x=0;x<=n;++x)row[x]=1.f/w[x];fill_n(w,n+1,.0001f);
F(E i=0;i<top;++i){R[x,y,z]=bids[i];w[y]+=z*row[x];}F(E y=0;y<=n;++y)col[y]=1.f/w[y];}F(E x=0;x<=n;++x){u[x]-=J1*logf(row[x]);v[x]-=J1*logf(col[x]);}F(E x=0;x<=n;++x)F(E y=0;y<=n;++y){Arc&e=tab[x][y];if(Qb::X9[x][y]>1.e20)Q0;Qa market=T(.0f,u[x]+v[y]-e.Qg-J1*.70f);e.Q5+=Je(.7f*(market-e.Q5),-.6f,.6f);}}}Qh stream{Qv E period=4;Qi Mark{Arc base;E Qe;G rent;
Qf change(Arc&Qu,G amount,E delta){if(!Qe)base=Qu;Qe+=delta;if(Qe){rent+=amount;Qu={base.Qg-Qa(rent),base.Q5+Qa(rent)};}J3{rent=0;Qu=base;}}};Mark mark[N][N];Qi Slot{E other[N];G Jk[N];Qf erase(){F(E x=0;x<=n;++x){E y=other[x];mark[x][y].change(tab[x][y],-Jk[x],-1);}}Qf capture(G rate){F(E i=0;i<=n;++i){E x=Q.a[i],y=Q.a[i+1];Mark&memo=mark[x][y];Arc&e=tab[x][y];
V Arc&original=memo.Qe?memo.base:e;other[x]=y;Jk[x]=rate*Je(.58+.85*original.Q5,.6,1.9);memo.change(e,Jk[x],1);}}};Qi History{Slot path[period];E at=0,Y=0;Qf push(G t){if(Y==period)path[at].erase();J3++Y;path[at].capture(.12*(1-t)/period);if(++at==period)at=0;}Qf clear(){F(E i=0;i<Y;++i)path[i].erase();Y=at=0;}};}Qf streamSearch(G Z,E Q7){if(Q3()>=Z)J;Q=Qp;J7(1,n);
Jh(Q.Q4);tree[0].edit={};static stream::History memory;E countdown=0;G Jw=Q3();G Q9=Q3();F(G now=Q9;now<Z;now=Q3()){G t=(now-Q9)/(Z-Q9);if(now>=Jw){memory.clear();market::quote();Jw+=T(.052,(Z-Q9)/14);countdown=0;}if(countdown<=0){memory.push(t);countdown+=T(12,n/7);}countdown-=8;G J1=.45*exp(log(.042/.45)*t);F(E k=0;k<8;++k){E h=choose(0,n),v=S(12);
E Q6=!Q7&&v<4?-1-S(5):11;G Jf=.70+.03*S(11);G jitter=.026+.019*S(6)+J1*.35;descend<Ja>(h,E(5+15*t),Q6,Jf,.55*jitter,J1,Q7);}}memory.clear();}__attribute__((Xf("avx2"),noinline))
E changes(V E*old,E*changed){E q=0,num=0;V R*a=Q.a.data();F(;q+7<=n;q+=8){R keys=_mm256_loadu_si256((V __m256i*)(a+q));R x=_mm256_i32gather_epi32(old,keys,4);R y=_mm256_loadu_si256((V __m256i*)(a+q+1));Jj bits=255u^Jj(_mm256_movemask_ps(_mm256_castsi256_ps(_mm256_cmpeq_epi32(x,y))));F(;bits;bits&=bits-1)changed[num++]=q+__builtin_ctz(bits);}F(;q<=n;q++)if(old[a[q]]!=a[q+1])changed[num++]=q;J num;}
Qf orbit(G Z,E Q7){V Qq avx=__builtin_cpu_supports("avx2");if(Q3()>=Z)J;Jh(Qp.Q4);tree[0].edit={};E old[N],changed[N];E counter=0;Arc backup[N];Jc(Q3()<Z){Q=Qp;J7(1,n);Jd anchor=Q;if(counter++%15==0)rescale(lens::style);E Xf=Q7?57:36;E pivot=choose(0,n),num=0;F(E i=0;i<=n;++i){E x=Q.a[i];old[x]=Q.a[i+1];backup[x]=tab[x][old[x]];}E duration=X(1152,Xf*15);
R findRoot=[&](G time){if(!num)J pivot;if(S(6)==0&&time<.48)J choose(0,n);E h=changed[S(num)];if(!S(3))J h;E d=2+S(time>.6?8:18);J choose(T(0,h-d),X(n,h+d));};G integral=.05;F(E i=0;i<duration;i+=6){if(Q3()>=Z)Qr;G t=G(i)/duration;G zone=0.59;G error=(Xf-num)/G(Xf);integral=Je(integral+.045*error,-.17,.42);G force=t<zone?Je(integral+.18*error,-.19,.60):0.;
F(E x=0;x<=n;++x)
tab[x][old[x]]={Qa(backup[x].Qg-force),T(0.f,Qa(backup[x].Q5+force))};G J1=t<zone?0.2:.21*exp(-2.2*(t-zone)/(1.-zone));F(E j=0;j<6;++j){E h=findRoot(t);E p=S(12),r=p==0?43:p<6?18:10;if(!Q7&&p<4)r=-1-S(5);if(!descend<Ja>(h,E(7+14*t),r,.70+.03*S(11),.035+.15*J1,J1,Q7))Q0;if(avx){num=changes(old,changed);Q0;}num=0;F(E q=0;q<=n;++q)
if(old[Q.a[q]]!=Q.a[q+1])changed[num++]=q;}if(!num&&t>zone)Qr;}slice::join(anchor,Q);F(E x=0;x<=n;++x)tab[x][old[x]]=backup[x];}}Schedule schedule(){E pins=0;G J9=0;F(E x=1;x<=n;++x)pins+=hi[x]==lo[x];F(E j=0;j<=n;++j)
J9+=Qb::X9[Qp.a[j]][Qp.a[j+1]];G pressure=(n*costScale/Qy)*(J9/((n+1)*Qy));G share=0.43+0.34*Je((pressure-4.3)/4.0,0.0,1.0);if(pins*20>n)J{T(0.73,share),3};J{share,0};}}Qh relink{using Jn=Xb;Qv E K=64;Qi Segment{E l,r,Jg,Qk,Y,low,high;ll o,p;Jn need,costly;};Segment part[K];E Xa[N],k,length,route[K],answer[K];G mat[K][K],J9[K][K],scale,cap;ll inversion[K][K];
Qi Arc{E to;G regret;};Arc moves[K][K];E Ju[K],work;Jn late[N],possible[N];Jn partner[K];Qq improved;Qf dfs(Jn Qt,E x,E at,E depth,G spent,ll Xj,ll limit,Jn lost){if(Qt==0){G X9=spent+J9[x][0];if(X9+1e-13<cap){cap=X9;copy(route,route+k,answer);improved=Ja;}J;}if(--work<0||(late[at]&Qt))J;G bound=spent;F(Jn rows=lost;rows;rows&=rows-1){E i=__builtin_ctzll(rows);
G low=J9[i][0];F(E p=0;p<Ju[i];++p){if(moves[i][p].regret>=low)Qr;if(Qt>>moves[i][p].to&1){low=moves[i][p].regret;Qr;}}bound+=low;if(bound>=cap)J;}Jn Jb=possible[at]&Qt;F(E h=0;h<Ju[x];++h){R[y,residual]=moves[x][h];G z=spent+residual;if(z>=cap||work<0)Qr;if(!(Jb>>y&1))Q0;V R&b=part[y];if(b.need&Qt)Q0;Jn rem=Qt^(1ULL<<y);if(late[at+b.Y]&rem)Q0;ll fee=0;
F(Jn m=rem&b.costly;m;m&=m-1)
fee+=inversion[y][__builtin_ctzll(m)];if(Xj+fee>limit)Q0;z+=scale*fee;if(z>=cap)Q0;route[depth]=y;dfs(rem,y,at+b.Y,depth+1,z,Xj+fee,limit,(lost|partner[y])&Qt);}}Qh completion{Qv E W=256;Qi State{Jn rem;G spent;ll Xj;E x,at,X4;};Qi Key{G Jr;E index;Qq operator<(V Key&b)V{J Jr<b.Jr;}};State front[W],nodes[W*K];Key keys[W*K];E prevState[K][W],choice[K][W];
Jj char rows[K][K],cols[K][K];G shadow=1;Qq splice=Ja;G stopAt=INF;J0 Jn bit(E x){J 1ULL<<x;}J0 E low(Jn x){J __builtin_ctzll(x);}Qf run(ll limit,E Q7){V Jn all=~0ULL>>(63-k);G tail[K]{};ll feeTail[K]{};tail[k]=J9[k][0];F(E y=k-1;y>0;--y){ll fee=0;F(Jn m=part[y].costly&((~0ULL<<y)<<1);m;m&=m-1)
fee+=inversion[y][low(m)];tail[y]=tail[y+1]+scale*fee+J9[y][y+1];feeTail[y]=feeTail[y+1]+fee;}R close=[&](E d,E f,E y,G v){if(v+1e-13>=cap)J;cap=v;improved=Ja;F(E i=d+1;i<k;++i)answer[i]=i+1;answer[d]=y;F(E h=d;h>0;--h){answer[h-1]=choice[h][f];f=prevState[h][f];}};F(E i=0;i<=k;++i){E h=0;F(E j=0;j<=k;++j)if(j!=i)rows[i][h]=cols[i][h]=j,++h;sort(rows[i],rows[i]+k,[i](E x,E y){J J9[i][x]<J9[i][y];});
sort(cols[i],cols[i]+k,[i](E x,E y){J J9[x][i]<J9[y][i];});}front[0]={all^1,0,0,0,1,0};E Jv=1;F(E d=0;d<k;++d){if(!(d&3)&&Q3()>=stopAt)J;E cnt=0;Jn suffix=all&((~0ULL<<(d+1))<<1);F(E f=0;f<Jv;++f){V R&s=front[f];Jn rem=s.rem;if(d==k-1){E y=low(rem);if(!(possible[s.at]&rem))Q0;G v=s.spent+J9[s.x][y]+J9[y][0];close(d,f,y,v);Q0;}Jn ready=0,unlock[K]{};F(Jn z=rem;z;z&=z-1){E i=low(z);
Jn r=part[i].need&rem;if(!r)ready|=bit(i);J3 if(!(r&(r-1)))unlock[low(r)]|=bit(i);}Jn allowed=ready&possible[s.at];if(!allowed)Q0;G ro=0,co=0,outgoing[K],incoming[K],debt[K]{};if(shadow>0){F(Jn z=rem;z;z&=z-1){E i=low(z);V R*p=rows[i];Jc(!(bit(*p)&(rem|1)))++p;E j=*p++;G a=J9[i][j];ro+=a;outgoing[i]=a;if(allowed&bit(j)){Jc(!(bit(*p)&(rem|1)))++p;debt[j]+=J9[i][*p]-a;}}F(Jn z=rem|1;z;z&=z-1){E j=low(z);
V R*p=cols[j];Jc(!(bit(*p)&rem))++p;co+=incoming[j]=J9[*p][j];}if(s.spent+ro>=cap)Q0;}F(Jn z=allowed;z;z&=z-1){E y=low(z);G v=s.spent+J9[s.x][y];if(v>=cap)Q0;Jn r=rem^bit(y);E t=s.at+part[y].Y;if(late[t]&r)Q0;Jn nxt=(ready|unlock[y])&r&possible[t];if(!nxt)Q0;ll fee=0;F(Jn m=part[y].costly&r;m;m&=m-1)fee+=inversion[y][low(m)];if(s.Xj+fee>limit)Q0;v+=scale*fee;
if(splice&&r==suffix&&s.Xj+fee+feeTail[d+2]<=limit)
close(d,f,y,v+J9[y][d+2]+tail[d+2]);G Jr=v;if(shadow>0){V R*p=rows[y];Jc(!(bit(*p)&nxt))++p;G out=ro+debt[y]-outgoing[y]+J9[y][*p],in=co-incoming[y];if(v+T(in,out)>=cap)Q0;Jr+=shadow*(0.78*out+0.55*in);}J3 if(v>=cap)Q0;if(splice&&r==suffix&&y==d+1)Jr=-1;keys[cnt]={Jr,cnt};nodes[cnt++]={r,v,s.Xj+fee,y,t,f};}}if(!cnt)Qr;E Xf=X(cnt,Q7+Q7/2);if(cnt>Xf)nth_element(keys,keys+Xf,keys+cnt);E id[W*4]{};
E distinct=0;F(E h=0;h<Xf;++h){V R&s=nodes[keys[h].index];E p=E((s.rem^(s.x*0x9e3779b97f4a7c15ULL))*0xbf58476d1ce4e5b9ULL>>54);Jc(id[p]){R&a=keys[id[p]-1];R&b=nodes[a.index];if(s.rem==b.rem&&s.x==b.x){if(s.spent<b.spent)a=keys[h];Qr;}p=(p+1)&(W*4-1);}if(!id[p]){keys[distinct]=keys[h];id[p]=++distinct;}}if(distinct>Q7)nth_element(keys,keys+Q7,keys+distinct);Jv=X(Q7,distinct);F(E h=0;h<Jv;++h){front[h]=nodes[keys[h].index];
prevState[d+1][h]=front[h].X4;choice[d+1][h]=front[h].x;}}}}Qf solveRegion(V Jd&s,E Qn,E X0,V E*cuts,E Qe,Qq Jx,E visits){length=X0-Qn+1;k=Qe;V R&a=s.a;part[0]={};part[0].Qk=Jx?a[X0+1]:a[Qn-1];part[0].Jg=Jx?a[Qn-1]:a[X0+1];part[0].low=part[0].high=0;fill(Xa,Xa+n+1,0);fill(late,late+length+2,0);fill(possible,possible+length+2,0);F(E i=1;i<=k;++i){Segment&b=part[i];b={};E t=Jx?k-i:i-1;b.l=cuts[t];
b.r=cuts[t+1]-1;b.Jg=a[Jx?b.r:b.l];b.Qk=a[Jx?b.l:b.r];b.Y=b.r-b.l+1;b.low=1;b.high=length+1-b.Y;F(E j=b.l;j<=b.r;++j){E x=a[j];E offset=Jx?b.r-j:j-b.l;b.o+=Jx?Ql[x]:len[x];b.p+=Jx?len[x]:Ql[x];b.low=T(b.low,(Jx?X0-hi[x]:lo[x]-Qn)+1-offset);b.high=X(b.high,(Jx?X0-lo[x]:hi[x]-Qn)+1-offset);F(E y:(Jx?succ[x]:Xh[x]))
if(Xa[y]&&Xa[y]!=i)b.need|=1ULL<<Xa[y];Xa[x]=i;}late[b.high+1]|=1ULL<<i;F(E j=b.low;j<=b.high;++j)possible[j]|=1ULL<<i;}F(E j=1;j<=length+1;++j)late[j]|=late[j-1];ll old=0;F(E i=1;i<=k;++i){R&b=part[i];F(Jn m=b.need;m;m&=m-1)b.need|=part[__builtin_ctzll(m)].need;F(E j=1;j<i;++j){R&f=part[j];if((b.need>>j&1)||b.low+b.Y>f.high)Q0;ll diff=f.o*b.p-b.o*f.p;if(diff>0){f.costly|=1ULL<<i;inversion[j][i]=diff;old+=diff;}J3 if(diff<0){
b.costly|=1ULL<<j;inversion[i][j]=-diff;}}}Jn downstream[K]{};if(visits<0){F(E j=1;j<=k;++j)
F(Jn m=part[j].need;m;m&=m-1)
downstream[__builtin_ctzll(m)]|=1ULL<<j;}V G invQ=1.0/T(1,s.Q4);F(E i=0;i<=k;++i){V R&b=part[i];F(E j=0;j<=k;++j){V R&c=part[j];mat[i][j]=10;if(i==j||(b.need>>j&1))Q0;if(visits<0&&((!i&&c.need)||(!j&&downstream[i])
||(downstream[i]&c.need)))Q0;if(j&&(i?(b.low+b.Y>c.high||b.high+b.Y<c.low):c.low>1))Q0;if(!j&&b.high+b.Y<=length)Q0;Edge e=Jx?Qu[c.Jg][b.Qk]:Qu[b.Qk][c.Jg];mat[i][j]=2e-6*e.J8-invQ*e.Qz;}}AssignmentDual dual;R assignment=minAssignment(k+1,[](E i,E j){J mat[i][j];},&dual);F(E j=0;j<=k;++j){E i=assignment.second[j];partner[j]=1ULL<<i;G row=1,col=1;F(E z=0;z<=k;++z){
if(z!=j)row=X(row,mat[i][z]-dual.u[i]-dual.v[z]);if(z!=i)col=X(col,mat[z][j]-dual.u[z]-dual.v[j]);}G shift=0.5*(row-col);dual.u[i]+=shift;dual.v[j]-=shift;}scale=1.0/Q2;cap=scale*old;F(E i=0;i<=k;++i){F(E j=0;j<=k;++j)
J9[i][j]=mat[i][j]-dual.u[i]-dual.v[j];cap+=J9[i][i==k?0:i+1];}if(cap<1e-12)J;if(visits>=0)F(E i=0;i<=k;++i){Ju[i]=0;F(E j=1;j<=k;++j){if(mat[i][j]==10||J9[i][j]>=cap)Q0;moves[i][Ju[i]++]={j,J9[i][j]};}sort(moves[i],moves[i]+Ju[i],[](Arc x,Arc y){J x.regret<y.regret;});}improved=Qd;work=visits;if(visits<0)completion::run(old+(Q2-s.U),-visits);J3 dfs((~0ULL>>(63-k))^1,0,1,0,0,0,old+(Q2-s.U),0);
if(!improved)J;Jd trial=s;E dst=Qn;F(E i=0;i<k;++i){V R&b=part[answer[Jx?k-1-i:i]];F(E j=b.l;j<=b.r;++j)trial.a[dst++]=s.a[j];}trial.X7();Xe(trial);}Qf search(G Z){F(E it=0;Q3()<Z;++it){E cnt=X(n,15+S(22));E Jl=X(n,cnt+(S(2)?0:S(2*cnt)));E l=1+S(n-Jl+1);E cuts[K+1];cuts[0]=l;cuts[cnt]=l+Jl;if(Jl==cnt){F(E j=1;j<cnt;++j)cuts[j]=l+j;}J3{Qq Xc[N]{};R weak=[&](E i){
J Qb::X9[Qp.a[i-1]][Qp.a[i]];};F(E j=1;j<cnt;++j){E t;do t=l+1+S(Jl-1);Jc(Xc[t]);F(E h=0;h<3;++h){E v=l+1+S(Jl-1);if(!Xc[v]&&weak(v)>weak(t))t=v;}Xc[t]=Ja;}E p=1;F(E j=l+1;j<l+Jl;++j)if(Xc[j])cuts[p++]=j;}solveRegion(Qp,l,l+Jl-1,cuts,cnt,S(2),2200);}}Qf polish(G Z,Qq narrow){completion::stopAt=Z;E age[N]{},queue[N],centers=0;F(E p=1;p<=n;p+=10)queue[centers++]=p;E revisit=0;
F(E turn=0;Q3()<Z;++turn){E idx=turn%centers;swap(queue[idx],queue[idx+S(centers-idx)]);E pivot=X(n,queue[idx]+S(10));if(revisit)pivot=revisit,revisit=0;E level=age[pivot]/4;E Q7=level>=4&&S(2)?144:level>=1&&S(3)?80:36;E kind=S(10);E cnt=X(n,17+S(17));if(kind<5||level>=2)cnt=X(n,25+S(20));if(kind==0&&level>0)cnt=X(n,38+S(19));E Jl=cnt;if(kind>=3){E room=kind>=8&&!narrow?cnt*2:cnt/2;Jl=X(n,cnt+S(room+1));}
E l=Je(pivot-S(Jl/2+1)-Jl/4,1,n-Jl+1);E cuts[K+1];cuts[0]=l;cuts[cnt]=l+Jl;if(Jl==cnt){F(E j=1;j<cnt;++j)cuts[j]=l+j;}J3{R weak=[&](E p){J Qb::X9[Qp.a[p-1]][Qp.a[p]];};E pool[N],Qj=Jl-1;iota(pool,pool+Qj,l+1);F(E j=1;j<cnt;++j){E t=S(Qj);F(E h=0;h<3;++h){E v=S(Qj);if(weak(pool[v])>weak(pool[t]))t=v;}cuts[j]=pool[t];pool[t]=pool[--Qj];}sort(cuts+1,cuts+cnt);}completion::shadow=S(6)==0?0.0:1.0;
G old=bestValue;solveRegion(Qp,l,l+Jl-1,cuts,cnt,S(2),-Q7);if(bestValue>old){fill(age+l,age+l+Jl,0);if(S(2))revisit=S(2)?l:l+Jl-1;}J3 F(E i=l;i<l+Jl;++i)++age[i];}}}Qh J2{using Qh Qb;Qv ll big=1LL<<55;Qc<Qc<E>>Jo;E matched[N],stamp[N],nextJob[N],Xa[N],head[N];E startDate[N],endDate[N];ll fee[N][N],colFee[N][N],lower;bitset<N>Xl[N];Qq X5;Qq earlier(E x,E y){
J X5?Xl[x][y]:Xl[y][x];}Qq augment(E x,E epoch){F(E y=1;y<=n;++y){if(stamp[y]==epoch||!earlier(x,y))Q0;stamp[y]=epoch;if(!matched[y]||augment(matched[y],epoch)){matched[y]=x;J Ja;}}J Qd;}Qf cover(){F(E x=1;x<=n;++x){Xl[x]=before[x];F(E y=1;y<=n;++y)
if(x!=y&&hi[y]<=lo[x])Xl[x].set(y);}F(E k=1;k<=n;++k)
F(E x=1;x<=n;++x)
if(Xl[x][k])Xl[x]|=Xl[k];Jo.clear();fill(matched,matched+n+1,0);fill(stamp,stamp+n+1,0);fill(nextJob,nextJob+n+1,0);F(E x=1;x<=n;++x)augment(x,x);F(E y=1;y<=n;++y)if(matched[y])nextJob[matched[y]]=y;F(E x=1;x<=n;++x)if(!matched[x]){head[Jo.Y()]=x;Qc<E>chain;F(E y=x;y;y=nextJob[y]){Xa[y]=E(Jo.Y());chain.Qw(y);}Jo.Qw(move(chain));}}ll O(E x){J X5?Ql[x]:len[x];}
ll P(E x){J X5?len[x]:Ql[x];}ll project(V Qc<E>&a,V Qc<E>&b){E h=E(a.Y()),w=E(b.Y());static ll d[N][N],l[N],r[N];l[0]=r[0]=0;F(E i=0;i<h;++i)l[i+1]=l[i]+O(a[i]);F(E j=0;j<w;++j)r[j+1]=r[j]+O(b[j]);d[h][w]=0;F(E i=h;i>=0;--i){F(E j=w;j>=0;--j){if(i==h&&j==w)Q0;E x=i==h?0:a[i],y=j==w?0:b[j];E at=i+j+1;E outside=n-h-w;ll u=big,v=big;if(x&&!earlier(y,x)&&at<=endDate[x]&&at+outside>=startDate[x])
u=d[i+1][j]+r[j]*P(x);if(y&&!earlier(x,y)&&at<=endDate[y]&&at+outside>=startDate[y])
v=d[i][j+1]+l[i]*P(y);ll z=d[i][j]=X({big,u,v});if(x&&y){fee[x][y]=u>=big?0:u-z;fee[y][x]=v>=big?0:v-z;}}}J d[0][0];}Qf prepareChains(Qq Jx){X5=Jx;cover();F(E x=1;x<=n;++x){fill(fee[x],fee[x]+n+1,0);startDate[x]=Jx?n+1-hi[x]:lo[x];endDate[x]=Jx?n+1-lo[x]:hi[x];}lower=fixedCost;F(E i=0;i<E(Jo.Y());++i){ll Qs=0;F(E x:Jo[i]){lower+=Qs*P(x);Qs+=O(x);}F(E j=0;j<i;++j)lower+=project(Jo[i],Jo[j]);}}
ll trace(V Jd&s){E Jg[N]{};copy(head,head+Jo.Y(),Jg);ll U=lower;F(E i=1;i<=n;++i){E x=s.a[X5?n+1-i:i];if(Jg[Xa[x]]!=x)J-1;F(E j=0;j<E(Jo.Y());++j)U+=fee[x][Jg[j]];Jg[Xa[x]]=nextJob[x];}J U;}Qi Walk{array<short,N>Jg{},Ju{},deadlines{},order{};array<ll,N>pay{};Xb maskHash=0;ll Xj=0;G J4=0;};Qi Option{E X4,x;G J4;ll Xj;Xb hash;};
Qf solve(Qq Jx,E Q7,G Z){prepareChains(Jx);if(lower>Q2||trace(Qp)!=Qp.U||Q3()>=Z)J;E Qe=E(Jo.Y());F(E x=0;x<=n;++x)F(E y=0;y<=n;++y)colFee[x][y]=fee[y][x];Qc<Walk>layer(Q7),Jw(Q7);R&root=layer.front();F(E i=0;i<Qe;++i){root.Jg[i]=short(head[i]);F(E j=0;j<Qe;++j)root.pay[i]+=fee[head[i]][head[j]];}F(E x=1;x<=n;++x){++root.deadlines[endDate[x]];
root.Ju[x]=short((Jx?succ[x]:Xh[x]).Y());}Qc<Option>pool;pool.reserve(Q7*6);E Jv=1;E epoch[8192]{};Xb seen[8192]{};F(E t=1;t<=n;++t){if((t&7)==0&&Q3()>=Z)J;pool.clear();F(E z=0;z<Jv;++z){R&state=layer[z];E stop=t,Qj=0;F(;stop<=n;++stop){Qj+=1-state.deadlines[stop];if(Qj==0)Qr;}E prev=state.order[t-1],Xg=0;Option X8[7];F(E i=0;i<Qe;++i){E x=state.Jg[i];
if(!x||state.Ju[x]||t<startDate[x]||endDate[x]>stop)Q0;E a=Jx?x:prev,b=Jx?prev:x;if(X9[a][b]>=1e20)Q0;G val=state.J4+X9[a][b]-charge[a][b];if(Xg==6&&val>=X8[5].J4)Q0;ll more=state.pay[i];if(lower+state.Xj+more>Q2)Q0;val+=more/G(Q2);if(t==n)val+=Jx?X9[0][x]-charge[0][x]:X9[x][0]-charge[x][0];E r=Xg;Jc(r&&X8[r-1].J4>val){X8[r]=X8[r-1];--r;}
X8[r]={z,x,val,state.Xj+more,state.maskHash^fingerprint[x]};Xg=X(6,Xg+1);}pool.insert(pool.X0(),X8,X8+Xg);}if(pool.empty())J;sort(pool.Q9(),pool.X0(),[](V Option&a,V Option&b){J a.J4<b.J4;});Jv=0;F(V R&v:pool){E x=v.x;Xb key=v.hash+x*0x94d049bb133111ebULL;E slot=E(key&8191);Jc(epoch[slot]==t&&seen[slot]!=key)slot=(slot+1)&8191;if(epoch[slot]==t)Q0;epoch[slot]=t;seen[slot]=key;R&s=Jw[Jv++];
s=layer[v.X4];E idx=Xa[x],u=nextJob[x];s.Jg[idx]=short(u);ll Qg=0;F(E j=0;j<Qe;++j){E h=s.Jg[j];s.pay[j]+=colFee[u][h]-colFee[x][h];Qg+=fee[u][h];}s.pay[idx]=Qg;s.order[t]=short(x);s.maskHash=v.hash;s.J4=v.J4;s.Xj=v.Xj;--s.deadlines[endDate[x]];F(E y:(Jx?Xh[x]:succ[x]))--s.Ju[y];if(Jv==Q7)Qr;}layer.swap(Jw);}F(E i=0;i<Jv;++i){Jd s;F(E k=1;k<=n;++k)s.a[Jx?n+1-k:k]=layer[i].order[k];s.X7();
if(s.U==lower+layer[i].Xj)Xe(s);}}}Qh rescue13{using Slots=Qc<E>;Qc<Slots>hard;Qq valid(V Jd&s){E at[N]{};F(E i=1;i<=n;++i){E x=s.a[i];if(x<1||x>n||at[x]||i<lo[x]||i>hi[x])J Qd;F(E y:Xh[x])if(!at[y])J Qd;at[x]=i;}J Ja;}Qc<Slots>components(){bitset<N>reach[N],Xg;F(E i=1;i<=n;++i){E x=Qx.a[i];F(E j=lo[x];j<=hi[x];++j)reach[i].set(j);}F(E k=1;k<=n;++k)
F(E i=1;i<=n;++i)if(reach[i][k])reach[i]|=reach[k];Qc<Slots>result;F(E i=1;i<=n;++i)if(!Xg[i]){Slots block;F(E j=i;j<=n;++j)if(reach[i][j]&&reach[j][i]){block.Qw(j);Xg.set(j);}if(block.Y()>1)result.Qw(move(block));}sort(result.Q9(),result.X0(),[](V Slots&a,V Slots&b){J a.Y()<b.Y();});J result;}Qq weave(V Slots&J5,E bins,E cap,G Z){if(Q3()>=Z)J Qd;V R&a=Qx.a;
E label[N]{},Ji[N],at[N],Qj[N],Qm[N];E Qe=0,X6=1;Qc<E>seq[N];bitset<N>Qt;F(E t:J5){E x=a[t],&g=label[J2::Xa[x]];if(!g)g=bins?1+S(bins):1+Qe++;seq[g].Qw(x);Qt.set(x);}if(bins)Qe=bins;F(E j=1;j<=Qe;++j){E radix=1+E(seq[j].Y());if(X6>cap/radix)J Qd;Ji[j]=X6;X6*=radix;}if(X6==E(J5.Y())+1)J Ja;ll outsideLen[N]{},outsidePrice[N]{};F(E t=1;t<=n;++t){
E x=a[t];at[x]=t;outsideLen[t]=outsideLen[t-1]+(Qt[x]?0:len[x]);outsidePrice[t]=outsidePrice[t-1]+(Qt[x]?0:Ql[x]);}F(E t:J5){E x=a[t];Qj[x]=lo[x];Qm[x]=hi[x];F(E y:Xh[x])if(!Qt[y])Qj[x]=T(Qj[x],at[y]+1);F(E y:succ[x])if(!Qt[y])Qm[x]=X(Qm[x],at[y]-1);}Qc<ll>dp(X6,LLONG_MAX);Qc<short>Qk(X6);E digit[N]{},Xg=0;ll Qs=0;dp[0]=0;F(E id=0;id+1<X6;++id){
if(!(id&2047)&&Q3()>=Z)J Qd;if(dp[id]!=LLONG_MAX){E t=J5[Xg];ll l=Qs+outsideLen[t],p=outsidePrice[n]-outsidePrice[t];F(E j=1;j<=Qe;++j)if(digit[j]<E(seq[j].Y())){E x=seq[j][digit[j]];if(t<Qj[x]||t>Qm[x]||(before[x]&Qt).any())Q0;E Jw=id+Ji[j];ll v=dp[id]+l*Ql[x]+p*len[x];if(v<dp[Jw])dp[Jw]=v,Qk[Jw]=short(x);}}F(E j=1;j<=Qe;++j){if(digit[j]<E(seq[j].Y())){E x=seq[j][digit[j]++];
Qt.reset(x);Qs+=len[x];++Xg;Qr;}F(E x:seq[j]){Qt.set(x);Qs-=len[x];--Xg;}digit[j]=0;}}if(dp.back()==LLONG_MAX)J Qd;Jd r=Qx;E id=X6-1;F(R i=J5.rbegin();i!=J5.rend();++i){E x=r.a[*i]=Qk[id];id-=Ji[label[J2::Xa[x]]];}if(!valid(r))J Qd;r.X7();if(r.U<Qx.U)Xe(r);J Ja;}Qf run(E pass,G Z){if(Qp.U<=Q2||Q3()>=Z)J;if(!pass){
if(!valid(Qx))J;J2::X5=Qd;J2::cover();hard.clear();F(V Slots&v:components()){if(Qp.U<=Q2||Q3()>=Z)J;if(!weave(v,0,4800000,Z))hard.Qw(v);}}Z=X(Z,Q3()+0.085);F(E it=0;it<8;++it){F(V Slots&v:hard){if(Qp.U<=Q2||Q3()>=Z)J;E m=E(v.Y());if(it%2==0){weave(v,m<=165?3:2,200000,Z);}J3{E k=X(m,13);E l=S(m-k+1);
Slots block(v.Q9()+l,v.Q9()+l+k);weave(block,0,8192,Z);}}}}}Qh slot13{Qi Stats{E passes=0,active=0,Jv=0,Jl=0,components=0,match=0,wins=0;E arcs=0,moves=0,cycles=0,maxCycle=0,far=0,wholeOver=0,subset=0;ll maxCross=0,maxError2=0;};enum Pick{Blind,Live,Structured};Qi Options{Pick pick=Structured;E maxRounds=4096;Qq blocks=Ja,subsets=Ja;Jj rng=0xa3d61c91u;};Qi Unit{E at,Qj,Qm;ll out,pin,Qs,suffix;
Qq accepts(E t)V{J Qj<=t&&t<=Qm;}};Qi Change{E g=0,r=0;ll c=0;Qf add(Change v,E sign=1){g+=sign*v.g;r+=sign*v.r;c+=sign*v.c;}};Qi Solver{Options opt;Stats st;Jd src;E d,Jz[N];ll lpre[N],ppre[N];Qc<Unit>J5;Qc<E>from;G lambda=1;Jj roll(){R&x=opt.rng;x^=x<<13;x^=x>>17;x^=x<<5;J x;}Edge ports(V Unit&u,V Unit&v)V{R&a=src.a;Edge e=Qu[a[v.at-1]][a[u.at]],f=Qu[a[u.at+d-1]][a[v.at+d]];
J{e.Qz+f.Qz,e.J8+f.J8};}ll linear2(V Unit&u,V Unit&v)V{J(u.pin-v.pin)*(2*v.Qs+v.out)+
(u.out-v.out)*(2*v.suffix+v.pin);}Qq select(E round){src=Qp;d=opt.blocks?(round%6==1?2:round%6==4?3:1):1;if(n<2*d+1)J Qd;R&a=src.a;lpre[0]=ppre[0]=0;F(E t=1;t<=n;++t){E x=a[t];Jz[x]=t;lpre[t]=lpre[t-1]+len[x];ppre[t]=ppre[t-1]+Ql[x];}E Qk=n-d+1;Qc<Unit>pool(Qk+1);E avail[N]{},Qn[N]{};F(E t=1;t<=Qk;++t){R&b=pool[t];b={t,1,Qk,lpre[t+d-1]-lpre[t-1],ppre[t+d-1]-ppre[t-1],lpre[t-1],ppre[n]-ppre[t+d-1]};F(E j=0;j<d;++j){
E x=a[t+j];b.Qj=T(b.Qj,lo[x]-j);b.Qm=X(b.Qm,hi[x]-j);F(E y:Xh[x])if(Jz[y]<t)b.Qj=T(b.Qj,Jz[y]+1-j);F(E y:succ[x])if(Jz[y]>=t+d)b.Qm=X(b.Qm,Jz[y]-1-j);}Qq ok=t-b.Qj>d||b.Qm-t>d;avail[t]=avail[t-1]+ok;if(ok){++Qn[b.Qj];--Qn[b.Qm+1];}}if(!round)st.active=avail[Qk];if(avail[Qk]<2)J Qd;E f[N]{},Js[N]{},inside=0;F(E t=1;t<=Qk;++t){inside+=Qn[t];R&b=pool[t];Qq Jv=avail[t]!=avail[t-1];
E other=avail[b.Qm]-avail[b.Qj-1]-Jv;Qq X8=opt.pick==Blind||(Jv&&(opt.pick==Live||(inside>=2&&other>0)));E Jk=1+E(roll()%4096);if(opt.pick==Structured)Jk+=round?600:4096;E J4=f[T(0,t-d-1)]+Jk;f[t]=f[t-1];if(X8&&J4>f[t]){f[t]=J4;Js[t]=1;}}J5.clear();E id[N]{};F(E t=Qk;t>0;){if(!Js[t]){--t;Q0;}if(avail[t]!=avail[t-1])J5.Qw(pool[t]);t-=d+1;}reverse(J5.Q9(),J5.X0());
if(J5.Y()<2)J Qd;F(E i=0;i<(E)J5.Y();++i)
F(E j=0;j<d;++j)id[a[J5[i].at+j]]=i+1;F(R&u:J5)F(E j=0;j<d;++j){E x=a[u.at+j];F(E y:succ[x])if(id[y]&&id[y]!=id[x]){R&v=J5[id[y]-1];E cut=Jz[x]+E(roll()%Jj(Jz[y]-Jz[x]));u.Qm=X(u.Qm,cut-j);v.Qj=T(v.Qj,cut+1-(Jz[y]-v.at));}}J Ja;}Qf assign(V Qc<E>&ids){E m=(E)ids.Y();++st.components;st.Jl=T(st.Jl,J5[ids.back()].at-J5[ids.front()].at);Qc<G>w(m*m,1e30);
G inv=1./T(1,src.Q4);F(E j=0;j<m;++j){R&v=J5[ids[j]];R old=ports(v,v);F(E i=0;i<m;++i){R&u=J5[ids[i]];if(!u.accepts(v.at))Q0;st.arcs+=(i!=j);R e=ports(u,v);w[i*m+j]=(old.Qz-e.Qz)*inv+2e-6*(e.J8-old.J8)
+lambda*linear2(u,v)*(.5/Q2);}}G u[N]{},v[N]{},dist[N];E mate[N],X4[N],freeCol[N],visited[N];fill_n(mate,m+1,-1);F(E r=0;r<m;++r){iota(freeCol,freeCol+m,0);fill_n(dist,m,1e31);E c=m,k=m;mate[c]=r;do{visited[m-k]=c;E x=mate[c],idx=0;V G*row=&w[x*m];G Ji=1e32;F(E p=0;p<k;++p){E j=freeCol[p];G z=row[j]-u[x]-v[j];if(z<dist[j]){dist[j]=z;X4[j]=c;}if(dist[j]<Ji||(dist[j]==Ji&&mate[j]<0))
Ji=dist[j],idx=p;}F(E p=0;p<=m-k;++p){E j=visited[p];u[mate[j]]+=Ji;v[j]-=Ji;}F(E p=0;p<k;++p)dist[freeCol[p]]-=Ji;c=freeCol[idx];freeCol[idx]=freeCol[--k];}Jc(mate[c]>=0);Jc(c!=m){mate[c]=mate[X4[c]];c=X4[c];}}F(E j=0;j<m;++j)from[ids[j]]=ids[mate[j]];}Qf match(){E k=(E)J5.Y(),tin[N]{},low[N],stack[N],top=0,tick=0,total=0;Qq on[N]{};from.resize(k);iota(from.Q9(),from.X0(),0);R visit=[&](R&&self,E i)->Qf{
stack[top++]=i;on[i]=Ja;low[i]=tin[i]=++tick;F(E j=0;j<k;++j)if(J5[i].accepts(J5[j].at)){if(!tin[j])self(self,j),low[i]=X(low[i],low[j]);J3 if(on[j])low[i]=X(low[i],tin[j]);}if(low[i]!=tin[i])J;Qc<E>ids;do{E j=stack[--top];ids.Qw(j);on[j]=Qd;}Jc(ids.back()!=i);if(ids.Y()>1){sort(ids.Q9(),ids.X0());total+=(E)ids.Y();assign(ids);}};F(E i=0;i<k;++i)if(!tin[i])visit(visit,i);st.Jv=T(st.Jv,total);++st.match;}
Qf evaluate(){E k=(E)J5.Y(),id[N]{},c=0;F(E i=0;i<k;++i)if(from[i]!=i&&!id[i]){++c;E Y=0;F(E j=i;!id[j];j=from[j])id[j]=c,++Y;st.maxCycle=T(st.maxCycle,Y);}if(!c){lambda=1+(lambda-1)*.5;J;}st.cycles+=c;Qc<Change>own(c+1);Qc<ll>cross((c+1)*(c+1));R pairCost=[&](E i,E j)->ll&{J cross[i*(c+1)+j];};ll dl[N]{},predicted=0;Change all;F(E j=0;j<k;++j)if(E t=id[j]){R&v=J5[j],&u=J5[from[j]];
Edge x=ports(u,v),y=ports(v,v);dl[j]=u.out-v.out;ll dp=u.pin-v.pin;predicted+=linear2(u,v);own[t].add({x.Qz-y.Qz,x.J8-y.J8,dp*v.Qs+dl[j]*v.suffix});F(E i=0;i<j;++i)if(E h=id[i]){ll dc=dl[i]*dp;if(h==t)own[t].c+=dc;J3 pairCost(h,t)+=dc,pairCost(t,h)+=dc;}}F(E i=1;i<=c;++i){all.add(own[i]);F(E j=1;j<i;++j){all.c+=pairCost(i,j);st.maxCross=T(st.maxCross,abs(pairCost(i,j)));}}st.maxError2=T(st.maxError2,abs(predicted-2*all.c));
Qq over=src.U+all.c>Q2;st.wholeOver+=over;lambda=over?X(256.,lambda*1.6):T(1.,lambda*.82);R Qg=[&](Change z){if(src.U+z.c>Q2||src.Q4+z.g<=0)J-1e99;J log(G(src.Q4+z.g))-2e-6*(src.J8+z.r)
-(src.U+z.c)/G(Q2);};G top=src.Qg();Qc<char>Xc(c+1,1),X8;Change result;R test=[&](Change z){G J4=Qg(z);if(J4>top+1e-14){top=J4;X8=Xc;result=z;}};test(all);if(opt.subsets&&c>=2){if(c<=10){R walk=[&](R&&self,E i,Change z)->Qf{if(i>c){test(z);J;}Xc[i]=0;self(self,i+1,z);Xc[i]=1;z.add(own[i]);F(E j=1;j<i;++j)if(Xc[j])z.c+=pairCost(i,j);self(self,i+1,z);};walk(walk,1,Change{});}J3{
F(E dir:{-1,1}){fill(Xc.Q9(),Xc.X0(),dir<0);Change Q=dir<0?all:Change{};Qc<Change>inc=own;if(dir<0)F(E i=1;i<=c;++i)
F(E j=1;j<=c;++j)inc[i].c+=pairCost(i,j);F(E Ji=1;Ji<c;++Ji){E Js=0;G mx=-1e100;F(E j=1;j<=c;++j)if(Qq(Xc[j])==(dir<0)){R z=inc[j];G U=z.c/G(Q2);G w=dir*(z.g/G(T(1,src.Q4+Q.g))-2e-6*z.r-U);if(src.U+Q.c+dir*z.c>Q2)w-=1+T(0.,dir*U);if(w>mx)mx=w,Js=j;}Xc[Js]^=1;Q.add(inc[Js],dir);test(Q);F(E j=1;j<=c;++j)inc[j].c+=dir*pairCost(j,Js);}}}}if(X8.empty())J;
Jd r=src;F(E j=0;j<k;++j)if(id[j]&&X8[id[j]]){E t=J5[j].at,b=J5[from[j]].at;copy_n(src.a.Q9()+b,d,r.a.Q9()+t);++st.moves;st.far=T(st.far,abs(t-b));}r.X7();if(r.U!=src.U+result.c||r.Q4!=src.Q4+result.g||r.J8!=src.J8+result.r)
J;if(r.U<=Q2&&r.Qg()>src.Qg()){Xe(r);++st.wins;st.subset+=Qq(Qe(X8.Q9()+1,X8.X0(),0));}}Stats run(G Z){if(Qp.U>Q2)J st;F(E it=0;it<opt.maxRounds&&Q3()<Z;++it){++st.passes;if(!select(it))Q0;match();evaluate();}J st;}};J0 Stats run(G Z,Options opt={}){Solver s;s.opt=opt;J s.run(Z);}}Qh slot13{Qi Space{E movable=0,distant=0,Jl=0;Qq sparse()V{
J 3*movable<=2*n&&distant>=2;}};J0 Space probe(V Jd&r){E where[N],Qj[N],Qm[N],Qe[N]{};F(E t=1;t<=n;++t)where[r.a[t]]=t;F(E t=1;t<=n;++t){E x=r.a[t];Qj[t]=lo[x];Qm[t]=hi[x];F(E y:Xh[x])Qj[t]=T(Qj[t],where[y]+1);F(E y:succ[x])Qm[t]=X(Qm[t],where[y]-1);Qe[t]=Qe[t-1]+(t-Qj[t]>=2||Qm[t]-t>=2);}Space f;E Jg=0,Q6=T(2,E(sqrt(n)*2));F(E t=1;t<=n;++t)if(Qe[t]!=Qe[t-1]){
E l=Qj[t],h=Qm[t];if(Qe[h]-Qe[l-1]<=1)Q0;++f.movable;if(!Jg)Jg=t;f.Jl=t-Jg;if((t-l>=Q6&&Qe[t-Q6]!=Qe[l-1])||
(h-t>=Q6&&Qe[h]!=Qe[t+Q6-1]))++f.distant;}J f;}}Qh pinDP{using I=ll;using M=Xb;J0 M bit(E i){J 1ULL<<i;}J0 E Jg(M x){J __builtin_ctzll(x);}Qi Portals{static Qv E H=16,L=24;Qi Jn{M a[8]{};Qf flip(E i){a[i>>6]^=bit(i&63);}Qq test(E i)V{J(a[i>>6]>>(i&63))&1;}Qq intersects(V Jn&b)V{M x=0;F(E i=0;i<8;++i)x|=a[i]&b.a[i];J x!=0;}};
Qi Node{M hash;Qa g,key;E par;int16_t Qk,runs;};Qi Link{int16_t j;uint16_t par;};bitset<N>direct[N];E*seed;G Z;Qc<Node>Q,Jw;Qc<Link>hist;Qc<Jn>rem,rem2;E Ji,Q7;static Qv E cap=H,Kout=10;E job[N],lo[N],hi[N],po[N],pp[N],o[N],p[N],latest[N],np[N],list[N][L],stamp[N],seen[N]{},version=0;Jn pre[N];M id[N];Qa Qu[N][N],shift[N][N],bonus[N],future[N][N];G mult;Qf init(){mt19937_64 S(7712345);
G den=T(1.,::Qp.Q4*.001);mult=den/Q2;job[0]=job[n+1]=0;po[0]=pp[0]=0;F(E j=1;j<=n;++j){id[j]=S();pre[j]={};E u=job[j]=seed[Ji==1?j:n+1-j];o[j]=Ji==1?len[u]:Ql[u];p[j]=Ji==1?Ql[u]:len[u];lo[j]=Ji==1?(::lo)[u]:n+1-(::hi)[u];hi[j]=Ji==1?(::hi)[u]:n+1-(::lo)[u];po[j]=po[j-1]+o[j];pp[j]=pp[j-1]+p[j];latest[j]=0;F(E i=1;i<j;++i)if(Ji==1?direct[u][job[i]]:direct[job[i]][u]){pre[j].flip(i);lo[j]=T(lo[j],lo[i]+1);latest[j]=i;}}
F(E j=n;j>=1;--j)F(E i=1;i<j;++i)
if(pre[j].test(i))hi[i]=X(hi[i],hi[j]-1);Qa base[N];R U=[&](E i,E j){if(Ji<0)swap(i,j);J Qa(2e-6*den*::Qu[job[i]][job[j]].J8-.001*::Qu[job[i]][job[j]].Qz);};F(E i=0;i<=n;++i)base[i]=U(i,i+1);F(E i=0;i<=n;++i)F(E j=1;j<=n+1;++j){Qu[i][j]=U(i,j)-.5f*(base[i]+base[j-1]);if(i==j||pre[i].test(j))Qu[i][j]=1e6f;if(i>=1&&j<=n)shift[i][j]=j<=i?0.f:Qa(mult*(I(o[j])*(pp[j-1]-pp[i-1])-I(p[j])*(po[j-1]-po[i-1])));}{E Jb[N];
F(E j=1;j<=n;++j){E nc=0;F(E k=1;k<=n;++k)if(k!=j&&k!=j+1&&lo[j]<hi[k]&&hi[j]+1>=lo[k]&&!pre[j].test(k))
Jb[nc++]=k;E X8=X(18,nc);if(X8<nc)nth_element(Jb,Jb+X8,Jb+nc,[&](E x,E y){J Qu[j][x]<Qu[j][y];});if(j!=n)Jb[X8++]=j+1;F(E t=lo[j];t<=hi[j];++t){if(t==n){future[t][j]=Qu[j][n+1];Q0;}Qa U=19;F(E i=0;i<X8;++i){E x=Jb[i];if(x>t&&lo[x]<=t+1)
U=X(U,Qu[j][x]+T(-6.f,shift[t+1][x]));}future[t][j]=T(U,-19.f);}}}fill_n(stamp,n+1,0);}Qf propose(E Qk,E t){if(stamp[Qk]==t)J;stamp[Qk]=t;Qa Qp[L+1];E*dst=list[Qk],k=0;F(E j=t;j<=n;++j){if(lo[j]>t)Q0;Qa Qg=Qu[Qk][j]+bonus[j];if(k==Kout&&Qg>=Qp[k-1])Q0;E b=X(k,Kout-1);Jc(b>0&&Qg<Qp[b-1]){Qp[b]=Qp[b-1];dst[b]=dst[b-1];--b;}dst[b]=j;Qp[b]=Qg;if(k<Kout)++k;}np[Qk]=k;}
E pass(Qa bias,Qa lag){init();Q.resize(Q7);Jw.resize(size_t(Q7)*(Kout+H+4));hist.resize(size_t(n)*Q7);rem.resize(Q7);rem2.resize(Q7);Jn orig{};F(E i=1;i<=n;++i)orig.flip(i);rem[0]=orig;Q[0]={0,0,0,0,0,0};E Jv=1,Xk=0,Qk=0,par=0;Qa Qp=-1e-4f;F(E t=1;t<=n;++t){if(Q3()>=Z)Qr;E nc=0,X8=-1;F(E j=t;j<=n;++j){Qa Ql=shift[t][j];bonus[j]=T(-12.f,Ql)*.8f+Qa(j-t)*.025f;}
F(E i=0;i<Jv;++i)propose(Q[i].Qk,t);F(E Qn=0,X0;Qn<Jv;Qn=X0){X0=Qn+1;Jc(X0<Jv&&Q[Qn].hash==Q[X0].hash&&
!memcmp(rem[Qn].a,rem[X0].a,sizeof rem[Qn].a))++X0;R&r=rem[Qn];E diff[2*H+1],so[2*H+1],sp[2*H+1],num=0,Xl=0;so[0]=sp[0]=0;F(E k=0;k<8;++k)F(M x=orig.a[k]^r.a[k];x;x&=x-1){if(num>=2*H)J 0;E j=64*k+Jg(x);diff[num]=j;E s=j<t?1:-1;so[num+1]=so[num]+o[j]*s;sp[num+1]=sp[num]+p[j]*s;if(s>0&&hi[j]<=t)Xl=j;++num;}if(hi[t]==t&&r.test(t))Xl=t;E old=num/2,add=r.test(t);diff[num]=n+2;++version;R emit=[&](E j){
if(seen[j]==version)J;seen[j]=version;if(!r.test(j)||lo[j]>t||hi[j]<t||pre[j].intersects(r))J;E h=old+add-(j<=t);if(h>cap)J;E k=Qn;Qa g=Q[Qn].g+Qu[Q[Qn].Qk][j];F(E i=Qn+1;i<X0;++i){Qa v=Q[i].g+Qu[Q[i].Qk][j];if(v<g)g=v,k=i;}E at=0;Jc(diff[at]<j)++at;g+=shift[t][j]+Qa(mult*(I(o[j])*sp[at]-I(p[j])*so[at]));M code=Q[Qn].hash^id[j];if(h==0){Qa f=g+Qu[j][t+1];if(f<Qp)Qp=f,Xk=t,Qk=j,par=k;
if(j==t)X8=nc;}E open=Q[Qn].runs+(j>1&&r.test(j-1));E run=open-(j!=n&&!r.test(j+1));Qa key=g+bias*open+lag*h;key+=.75f*future[t][j];Jw[nc++]={code,g,key,k,int16_t(j),int16_t(run)};};if(Xl){emit(Xl);Q0;}F(E j=0;j<old;++j)emit(diff[j]);emit(t);if(t<n)emit(t+1);F(E i=Qn;i<X0;++i){E x=Q[i].Qk;if(x<n)emit(x+1);F(E b=0;b<np[x];++b)emit(list[x][b]);}}if(!nc)Qr;if(X8>=0)Jw[X8].key=-1e8f;Jv=X(Q7,nc);
if(Jv<nc)nth_element(Jw.Q9(),Jw.Q9()+Jv,Jw.Q9()+nc,[](R&a,R&b){J a.key<b.key;});copy_n(Jw.Q9(),Jv,Q.Q9());sort(Q.Q9(),Q.Q9()+Jv,[](R&a,R&b){J a.hash<b.hash;});F(E i=0;i<Jv;++i){R x=Q[i];hist[Q7*(t-1)+i]={x.Qk,uint16_t(x.par)};rem2[i]=rem[x.par];rem2[i].flip(x.Qk);}orig.flip(t);rem.swap(rem2);}if(!Xk)J 0;Jd candidate=::Qp;F(E t=Xk;t>=1;--t){
candidate.a[Ji==1?t:n+1-t]=job[Qk];if(t>1){R h=hist[Q7*(t-2)+par];par=h.par;Qk=h.j;}}if(!rescue13::valid(candidate))J 0;candidate.X7();Xe(candidate);J 1;}Qf run(G stop){F(E x=1;x<=n;++x)F(E y:Xh[x])direct[x].set(y);seed=::Qp.a.data();Z=stop;F(E i=0;Q3()<Z;++i){Ji=i&1?-1:1;Q7=X(8000,512*(1+i/2));Qq mild=J2::Jo.Y()<=.12*n;Qa bias=mild?14.f:24.f,lag=mild?5.5f:9.f;
if(i%4>=2)bias*=.7f,lag*=.7f;pass(bias,lag);}}};Qf retry(G X0){if(Q3()>=X0)J;R p=new Portals;p->run(X0);delete p;}}Qh slot13{J0 Qf tail(G Z){G now=Q3();if(now>=Z)J;G Q7=G(J2::Jo.Y())/n;G frac=Je(0.14+1.8*T(0.,Q7-0.32),0.14,1.);G X0=Z-(probe(Qp).sparse()?.045:0.);E pins=0;F(E x=1;x<=n;++x)pins+=lo[x]==hi[x]&&lo[x]>1&&hi[x]<n;if(pins){pinDP::retry(X0);
if(Q3()<Z&&probe(Qp).sparse())run(Z);J;}relink::search(now+frac*T(0.,X0-now));if(frac<1)relink::polish(X0,Q7<.17);if(Q3()<Z&&Qp.U<=Q2&&probe(Qp).sparse())
run(Z);J3 relink::search(Z);}}Qh twin{Qi Arm{E cut,outer,x;Qa J4;};Arm Jg[N],second[N];Qa tile[N][N],jit[32768],J6,beta;E blocker[N],ref;E hits;Qf Ql(){ref=T(1,Q.Q4);V Qa J8=ref*2.e-9f;F(E i=0;i<=n;++i)
F(E j=0;j<=n;++j)tile[i][j]=.001f*Qu[i][j].Qz-J8*Qu[i][j].J8;beta=Qa(.001*ref/Q2);}J0 Qa gumbel(){J J6*jit[S(32768)];}Jt<Qq Qj>
J0 E half(E t,E Q6,E cap,Arm*out){V R&p=Q.a;R at=[&](E side){J Qj?t+1-side:t+side;};R arc=[&](E i,E j){J Qj?tile[p[at(j)]][p[at(i)]]:tile[p[at(i)]][p[at(j)]];};E Jl=X(Q6,Qj?t:n-t),room=Jl,scan=0,Qe=1;out[0]={t,t,p[at(1)],gumbel()};F(E u=1;u<Jl&&u<=cap;++u){E j=at(u),x=p[j];room=X(room,Qj?j-lo[x]:hi[x]-j);if(room==0)Qr;E split=Qj?t-u:t+u;
ll o=Q8[split]-Q8[t],h=Q1[split]-Q1[t];E Qk=X(Jl,u+room),Js=0;Qa high=-1.e30f;F(E k=u+1;k<=Qk;++k){E i=at(k),v=p[i];if(Qj?i+u>hi[v]:i-u<lo[v])Qr;if(k>scan){E bound=k;if Qv(Qj){F(E y:succ[v])if(Jz[y]<=t)bound=X(bound,t+1-Jz[y]);}J3{F(E y:Xh[v])if(Jz[y]>t)bound=X(bound,Jz[y]-t);}blocker[k]=bound;scan=k;}if(blocker[k]<=u)Qr;E X0=Qj?i-1:i;
ll U=o*(Q1[X0]-Q1[split])-h*(Q8[X0]-Q8[split]);if(!Qj)U=-U;Qa z=arc(k,1)+arc(u,k+1)-arc(k,k+1)-beta*U+gumbel();if(z>high)high=z,Js=k;}if(Js)out[Qe++]={split,Qj?t-Js:t+Js,p[at(u+1)],high-arc(u,u+1)};}J Qe;}J0 Qf draw(E t,E r,E cap){V R&a=Q.a;if(lo[a[t]]==t&&hi[a[t+1]]==t+1)J;E A=half<Ja>(t,r,cap,Jg);E B=half<Qd>(t,r,cap,second);if(A+B==2)J;Qa top=-1.e30f;E ai=0,bi=0;
F(E i=0;i<A;++i){V Arm&u=Jg[i];F(E j=0;j<B;++j){V Arm&v=second[j];Qa z=u.J4+v.J4+tile[u.x][v.x];if(z>top)top=z,ai=i,bi=j;}}if(!ai&&!bi)J;R[b,l,x,lv]=Jg[ai];R[c,h,y,rv]=second[bi];R rotation=[](E i,E j,E k){J(Q8[k]-Q8[j])*(Q1[j]-Q1[i])
-(Q1[k]-Q1[j])*(Q8[j]-Q8[i]);};ll dc=rotation(l,b,t)+rotation(t,c,h);if(Q.U+dc>Q2)J;E g=0,s=0;R diff=[&](E u,E v,E i,E j){g+=Qu[a[i]][a[j]].Qz-Qu[a[u]][a[v]].Qz;s+=Qu[a[i]][a[j]].J8-Qu[a[u]][a[v]].J8;};diff(t,t+1,b,c+1);if(ai){diff(l,l+1,l,b+1);diff(b,b+1,t,l+1);}if(bi){diff(c,c+1,c,h+1);diff(h,h+1,h,t+1);}E*p=Q.a.data()+1;if(ai)rotate(p+l,p+b,p+t);if(bi)rotate(p+t,p+c,p+h);Q.U+=dc;Q.Q4+=g;
Q.J8+=s;J7(l+1,h);++hits;Xe(Q);}Qf run(G Z){Q=Qp;J7(1,n);F(E i=0;i<32768;++i)jit[i]=Qa(-log(-log((i+.5)/32768.)));Ql();Qq combine=J2::Jo.Y()>.15*n;if(combine)Xd::Jh(Q.Q4);E circuit=0;E spread=0;F(E i=1;i<=n;++i)spread+=hi[i]-lo[i];V G openness=spread/G(n*n);G Qn=Q3(),offset=0;hits=0;E Xi=0;F(G now=Qn;now<Z;now=Q3()){
G t=(now-Qn)/(Z-Qn);if(abs(ref-Q.Q4)>.009*T(1,Q.Q4))Ql();if(Xi>=4096){G Xf=(.28+.20*openness)*exp(-3.8*t);offset=Je(offset*.975+Je(log(Xf*Xi/(hits+.1))*.11,-.11,.11),-1.3,1.);hits=Xi=0;}J6=Qa(12.5*exp(-1.9*t+offset));F(E q=0;q<128;++q){E j=1+S(n-1),v=S(20);E r=v<5?5:v<11?11:v<16?22:v<19?40:85;draw(j,r,v>=16&&S(2)?5:r);}Xi+=128;if(combine){
if((++circuit&511)==0)Xd::Jh(Q.Q4);G J1=Je(J6/(.001*ref*Qy),.025,.62);F(E s=0;s<8;++s){E h=Xd::choose(0,n);E v=S(12),Q6=v<4?-1-S(4):v<6?19:9;G heat=J1*1.4;G Jf=.70+.03*S(11);Xd::descend(h,3+E(8*t),Q6,Jf,.03+.14*heat,heat,0);}}}}}Qh Xd{Qf warm(G Z){Q=Qp;J7(1,n);tree[0].edit={};Jh(Q.Q4);G Q9=Q3(),correction=0.;
E moved=0,done=0;Jc(Q3()<Z){Jd X4=Q;if(abs(Q.Q4-Qp.Q4)>.008*Q.Q4||!S(8))Jh(Q.Q4);F(E i=0;i<768;i+=8){G t=(Q3()-Q9)/(Z-Q9);if(t>=1)Qr;if(done>=256){G goal=(.58-.13*t)*exp(-2.75*t*t);G observed=(moved+.1)/done;correction=Je(.95*correction+Je(log(goal/observed)*.28,-.22,.22),-.8,1.2);done=moved=0;}G J6=.36*exp(-1.93*t+correction);F(E j=0;j<8;++j){
E h=choose(0,n);E r=descend(h,5+E(14*t),0,.70+.03*S(11),.035+.16*J6,J6,0);moved+=r>0;++done;}}slice::join(X4,Q);}}}Qf optimizeRoute(){G Qn=Q3(),Jl=Jm-Qn;if(Jl<0.12)J;Qb::priceArcs();J2::solve(Qd,76,Qn+0.080*Jl);J2::solve(Ja,76,Qn+0.160*Jl);G freedom=G(Qb::numArcs)/n/(n-1);G open=Je((freedom-0.40)/0.54,0.0,1.0);Qn=Q3();
Jl=Jm-Qn;if(Jl<=0)J;R Z=[&](G f){J Qn+Jl*f;};R policy=Xd::schedule();G routeEnd=0.81-open*0.07;Qq tight=Qp.U>.984*Q2||Qx.U>.96*Q2;G mix=(tight?.58:policy.pivotShare)*routeEnd;G X0=Z(mix);Q=Qp;R evaluateBand=[]{Jd trajectory=Q;bandDP(Qp,5,Qd);Q=trajectory;};E pins=0;F(E i=1;i<=n;++i)pins+=lo[i]==hi[i]&&lo[i]>1&&hi[i]<n;
Qq broad=open>.85&&J2::Jo.Y()>.55*n;Xd::lens::style=broad&&!policy.bridgeWidth;if(broad&&J2::Jo.Y()>.75*n&&unrestricted&&!tight&&!pins&&n>=96&&n*costScale<=11.5*Qy){Xd::warm(Z(.3182));Xd::orbit(Jm,0);J;}if(!tight&&!pins)twin::run(X0);J3{pivot::run(Z(0.49*mix),0,Qn,X0);evaluateBand();pivot::run(Z(0.81*mix),1,Qn,X0);evaluateBand();pivot::run(X0,2,Qn,X0);}E Q7=policy.bridgeWidth;
if(tight){flex=Ja;Xd::tide(Z(.956),Q7);flex=Qd;}J3 if(pins||J2::Jo.Y()<=.15*n){if(broad||Q7)Xd::campaign(Z(routeEnd),Q7);J3 Xd::streamSearch(Z(routeEnd),Q7);}if(!tight)Xd::orbit(Z(Q7?.876:.948),Q7);slot13::tail(Jm);}Qf solve(){if(n<=10){enumerate(1,0,0,fixedCost,accumulate(Ql+1,Ql+n+1,0LL));J;}Jm=X(4.60,2.25+0.035*n);Jy=G(Q2);prepare();
F(E mode=0;mode<5;++mode)
F(Qq Jx:{Qd,Ja})construct(Jx,mode);Qq fixed=Ja;F(E x=1;x<=n;++x)if(lo[x]<hi[x])fixed=Qd;if(fixed)J;if(Qp.U>Q2&&n<=20)minimumCost();if(Qp.U>Q2){G base=qsum+80000.0*(n-1);R Jk=[base](E x,E y){J Qu[x][y].Qz/base-2e-6*Qu[x][y].J8;};F(E x=1;x<=n;++x){sort(Jp[x].Q9(),Jp[x].X0(),[&](E u,E v){J Jk(x,u)>Jk(x,v);});sort(Xm[x].Q9(),Xm[x].X0(),
[&](E u,E v){J Jk(u,x)>Jk(v,x);});}bandDP(Qx,5,Ja);}F(E run=0;Qp.U>Q2&&Q3()<Jm;++run){anneal(Qx,X(Jm,Q3()+0.20),costScale*(run%2?9:2),0,Ja);if(Qp.U>Q2)bandDP(Qx,6,Ja);if(Qp.U>Q2)rescue13::run(run,Jm);}if(Qp.U>Q2)J;Jd fallback=Qp;optimizeRoute();Qp.X7();if(Qp.U>Q2||!rescue13::valid(Qp)||Qp.Qg()<fallback.Qg())
Qp=fallback;}E main(){readInput();solve();V R&ans=Qp.U<=Q2?Qp:Qx;F (E i = 1; i <= n; ++i) cout << ans.a[i] << (i == n ? '\n' : ' ');J 0;}
