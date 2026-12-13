// CF2291A | https://codeforces.com/contest/2291/problem/A | P13
#include <bits/stdc++.h>
#define E int
#define F for
#define G double
#define J return
#define Q cur
#define R auto
#define S cost
#define T rnd
#define U max
#define V const
#define X min
#define Y size
#define Z rev
#define Q0 continue
#define Q1 budget
#define Q2 sumPrice
#define Q3 elapsed
#define Q4 until
#define Q5 width
#define Q6 begin
#define Q7 quality
#define Q8 credit
#define Q9 radius
#define Qa sumLen
#define Qb float
#define Qc globalSearch
#define Qd vector
#define Qe false
#define Qf count
#define Qg namespace
#define Qh struct
#define Qi cheapest
#define Qj price
#define Qk void
#define Ql start
#define Qm value
#define Qn best
#define Qo left
#define Qp last
#define Qq right
#define Qr slots
#define Qs penalty
#define Qt bool
#define Qu push_back
#define Qv break
#define Qw constexpr
#define Qx prefix
#define Qy remaining
#define Qz edge
#define J0 Route
#define J1 edgeScale
#define J2 Mask
#define J3 inline
#define J4 else
#define J5 gain
#define J6 temp
#define J7 chainPath
#define J8 score
#define J9 temperature
#define Ja while
#define Jb refresh
#define Jc live
#define Jd slack
#define Je true
#define Jf timeLimit
#define Jg risk
#define Jh choices
#define Ji clamp
#define Jj discount
#define Jk first
#define Jl priceEdges
#define Jm step
#define Jn template
#define Jo span
#define Jp chains
#define Jq parent
#define Jr pool
#define Js weight
#define Jt goodNext
#define Ju priority
#define Jv rank
#define Jw take
#define Jx uint64_t
#define Jy unsigned
#define Jz degree
#define X0 softBudget
#define X1 end
#define X2 pos
#define X3 costOnly
#define X4 exchangeBlocks
#define X5 measure
#define X6 number
#define X7 reverseOrder
#define X8 static
#define X9 shift
#define Xa record
#define Xb states
#define Xc keep
#define Xd loss
#define Xe next
#define Xf owner
#define Xg pred
#define Xh chosen
#define Xi defect
#define Xj succ
#define Xk used
#define Xl samples
#define Xm extra
#define Xn finish
#define Xo forced
#define Xp goodPrev
#define Xq allowed
#define Xr pivot
#define Xs stamp
#define Xt Change
#define Xu charge
#define Xv gumbel
#define Xw offset
#define Xx savedPressure
#define Xy target
#define Xz deadline
#define Z0 from
#define Z1 pairCost
#define Z2 possible
#define Z3 test
#define Z4 row
#define Z5 fill_n
#define Z6 high
#define Z7 len
#define Z8 matched
#define Z9 need
#define Za outsidePrice
#define Zb unrestricted
#define Zc Visit
#define Zd close
#define Ze visit
#define Zf tab
#define Zg rem
#define Zh AssignmentDual
#define Zi cap
#define Zj diff
#define Zk dual
#define Zl epoch
#define Zm extent
#define Zn limit
#define Zo nth_element
#define Zp part
#define Zq pressure
#define Zr result
#define Zs tree
#define Zt unitCost
#define Zu costScale
#define Zv fixedCost
#define Zw freeCol
#define Zx inversion
#define Zy fee
#define Zz base
#define K0 before
#define K1 change
#define K2 cnt
#define K3 cuts
#define K4 latest
#define K5 line
#define K6 low
#define K7 Slots
#define K8 avail
#define K9 bound
#define Ka descend
#define Kb dist
#define Kc distinct
using Qg std;using ll=long long;using Timer=chrono::steady_clock;Qw E N=505;Qw G INF=1e100;V R startTime=Timer::now();G Q3(){J chrono::duration<G>(Timer::now()-startTime).Qf();}Jx seed=0x7fe32b81491a35d9ULL;E T(E range){seed^=seed<<7;seed^=seed>>9;J E(((seed>>32)*range)>>32);}Qh Edge{E J5,Jg;}Qz[N][N];E n,qsum,lo[N],hi[N];ll Q1,Zv,Z7[N],Qj[N];
Qd<E>Xg[N],Xj[N],Jt[N],Xp[N];bitset<N>K0[N],after[N];G Jf,J1,Zu,noise[16384];Qh J0{array<E,N>a{};ll S=LLONG_MAX;E Q7=0,Jg=0;Qk X5(){S=Zv;Q7=qsum;Jg=0;ll Qx=0;F(E i=1;i<=n;++i){E x=a[i];S+=Qx*Qj[x];Qx+=Z7[x];Edge e=Qz[a[i-1]][x];Q7+=e.J5;Jg+=e.Jg;}}G Qm()V{if(Q7==0)J-1e50;
J log(G(Q7))-S/G(Q1)-2e-6*Jg;}}Qi,Qn,Q;G bestValue=-INF;Qk Xa(V J0&s){if(s.S<Qi.S)Qi=s;if(s.S<=Q1&&s.Qm()>bestValue){bestValue=s.Qm();Qn=s;}}Qg input{Qw E bufferSize=65536;Jy char buf[bufferSize];E position,available;J3 E get(){if(position==available){available=E(fread(buf,1,bufferSize,stdin));position=0;if(!available)J-1;}J buf[position++];}
Jn<Qt decimal=Qe>
ll X6(){E c;do c=get();Ja(c>=0&&c<=32);ll x=0;Ja (c >= '0' && c <= '9') {x = 10 * x + c - '0';c=get();}if Qw(decimal){E scale=1000;if (c == '.') {F (c = get(); c >= '0' && c <= '9'; c = get()) {x = 10 * x + c - '0';scale/=10;}}x*=scale;}J x;}}Qk readInput(){using input::X6;n=E(X6());ll initial=X6();Q1=X6();F(E x=1;x<=n;++x){qsum+=E(X6<Je>());Z7[x]=X6();Qj[x]=X6();
Zv+=initial*Qj[x]+X6()*Z7[x];}F(E x=1;x<=n;++x)
F(E y=1;y<=n;++y)Qz[x][y].J5=E(X6<Je>());F(E x=1;x<=n;++x)
F(E y=1;y<=n;++y)Qz[x][y].Jg=E(X6<Je>());E m=E(X6());F(E i=0;i<m;++i){E x=E(X6()),y=E(X6());Xj[x].Qu(y);Xg[y].Qu(x);}F(E x=1;x<=n;++x){lo[x]=E(X6());hi[x]=E(X6());}}Qk enumerate(E i,E Xk,ll Qx,ll S,ll remainingPrice){if(S+Qx*remainingPrice>Q1)J;if(i>n){Q.X5();Xa(Q);J;}F(E x=1;x<=n;++x){if((Xk>>x&1)||i<lo[x]||i>hi[x])Q0;Qt ready=Je;
F(E y:Xg[x])if(!(Xk>>y&1))ready=Qe;if(!ready)Q0;Q.a[i]=x;enumerate(i+1,Xk|(1<<x),Qx+Z7[x],S+Qx*Qj[x],remainingPrice-Qj[x]);}}Qt Zb;Qk prepare(){Zb=Je;F(E x=1;x<=n;++x)Zb&=lo[x]==1&&hi[x]==n;Qd<E>topo;E deg[N];F(E x=1;x<=n;++x){deg[x]=E(Xg[x].Y());if(!deg[x])topo.Qu(x);}F(E i=0;i<n;++i){E x=topo[i];F(E y:Xj[x]){K0[y]|=K0[x];K0[y].set(x);
if(!--deg[y])topo.Qu(y);}}F(E i=n-1;i>=0;--i){E x=topo[i];F(E y:Xj[x]){after[x]|=after[y];after[x].set(y);}}F(E Z:{0,1}){F(E x:topo){Qd<E>releases;V R&required=Z?after[x]:K0[x];F(E y=1;y<=n;++y)
if(required[y])releases.Qu(Z?n+1-hi[y]:lo[y]);sort(releases.Q6(),releases.X1());E slot=1;F(E t:releases)slot=U(slot,t)+1;if(Z)hi[x]=X(hi[x],n+1-slot);J4 lo[x]=U(lo[x],slot);}reverse(topo.Q6(),topo.X1());}G Zz=qsum+80000.0*(n-1);R Js=[Zz](E x,E y){J Qz[x][y].J5/Zz-2e-6*Qz[x][y].Jg;};G s=0,ss=0,c=0;E Qf=0;F(E x=1;x<=n;++x){F(E y=1;y<=n;++y){
if(x==y||K0[x][y]||hi[x]+1<lo[y]||lo[x]+1>hi[y])Q0;if((after[x]&K0[y]).any())Q0;Jt[x].Qu(y);Xp[y].Qu(x);G w=Js(x,y);s+=w;ss+=w*w;c+=abs(Z7[x]*Qj[y]-Z7[y]*Qj[x]);++Qf;}}F(E x=1;x<=n;++x){sort(Jt[x].Q6(),Jt[x].X1(),[&](E u,E v){J Js(x,u)>Js(x,v);});sort(Xp[x].Q6(),Xp[x].X1(),[&](E u,E v){J Js(u,x)>Js(v,x);});}Qf=U(1,Qf);
Zu=U(1e-15,c/Qf/Q1);J1=U(4*Zu,sqrt(U(0.0,ss/Qf-(s/Qf)*(s/Qf))));F(E i=0;i<16384;++i)noise[i]=-log((i+0.5)/16384);}Qk construct(Qt Z,E mode){E deg[N],release[N],Xz[N],K2[N]{};J0 s;G Zz=qsum+80000.0*(n-1);F(E x=1;x<=n;++x){deg[x]=E((Z?Xj[x]:Xg[x]).Y());release[x]=Z?n+1-hi[x]:lo[x];Xz[x]=Z?n+1-lo[x]:hi[x];++K2[Xz[x]];}E Qp=0;F(E k=1;k<=n;++k){E t=k,Jd=0;
F(;t<=n;++t){Jd+=1-K2[t];if(!Jd)Qv;}E pick=0;G top=-INF;F(E x=1;x<=n;++x){if(deg[x]||release[x]>k||Xz[x]>t)Q0;G ratio=Z7[x]/G(Qj[x]);G J8=(Z?1:-1)*ratio/(5+ratio);if(mode==1)J8=-Xz[x];if(mode==2)J8=Z?x:-x;if(mode>=3){Edge e=Z?Qz[x][Qp]:Qz[Qp][x];J8=J8*(mode==3?0.0:J1*1.8)
+e.J5/Zz-2e-6*e.Jg;}if(J8>top||(J8==top&&Xz[x]<Xz[pick])){top=J8;pick=x;}}if(!pick)J;s.a[Z?n+1-k:k]=Qp=pick;deg[pick]=-1;--K2[Xz[pick]];F(E y:(Z?Xg[pick]:Xj[pick]))--deg[y];}s.X5();Xa(s);}Qk minimumCost(){E full=(1<<n)-1,Z9[N]{};Qd<ll>dp(full+1,LLONG_MAX);Qd<E>Qx(full+1);Qd<Jy char>Qp(full+1);F(E x=1;x<=n;++x)
F(E y:Xg[x])Z9[x]|=1<<(y-1);dp[0]=Zv;F(E mask=0;mask<full;++mask){if(dp[mask]>Q1)Q0;E i=__builtin_popcount(mask)+1;F(E bits=full^mask;bits;bits&=bits-1){E x=__builtin_ctz(bits)+1;if(i<lo[x]||i>hi[x]||(Z9[x]&~mask))Q0;E to=mask|(bits&-bits);ll S=dp[mask]+Qj[x]*Qx[mask];if(S<dp[to]){dp[to]=S;Qx[to]=E(Qx[mask]+Z7[x]);Qp[to]=x;}}}if(dp[full]>Q1)J;J0 s;F(E i=n,mask=full;i;--i){
s.a[i]=Qp[mask];mask^=1<<(s.a[i]-1);}s.X5();Xa(s);}E X2[N];ll Qa[N],Q2[N];Qk Jb(E l,E r){F(E i=l;i<=r;++i){E x=Q.a[i];X2[x]=i;Qa[i]=Qa[i-1]+Z7[x];Q2[i]=Q2[i-1]+Qj[x];}}Qk bandDP(J0 s,E d,Qt X3){if(Q3()>=Jf)J;V E w=2*d+1,Xb=(1<<(2*d))*w;V E initial=(1<<d)-1;Qd<E>masks;F(E m=0;m<(1<<(2*d));++m)
if(__builtin_popcount(m)==d)masks.Qu(m);Qd<G>dp(Xb,-INF),ndp(Xb);Qd<Jy char>Jq((n+1)*Xb);dp[initial*w+d]=0;Q=s;Jb(1,n);G unit=X3?0:G(Q1)/U(1,s.Q7);G riskUnit=X3?0:2e-6*Q1;F(E i=1;i<=n;++i){if((i&15)==0&&Q3()>=Jf)J;E l=i-d;E Xq=0,Z9[13]{};G bonus[13][13]{};ll lengths[13]{},prices[13]{};F(E t=0;t<w;++t){E j=l+t;if(j<1||j>n)Q0;E x=s.a[j];
lengths[t]=Z7[x];prices[t]=Qj[x];if(i<lo[x]||i>hi[x])Q0;Xq|=1<<t;F(E y:Xg[x])if(X2[y]>=l)Z9[t]|=1<<(X2[y]-l);F(E h=0;h<w;++h){E k=l-1+h;if(k<0||k>n)Q0;Edge e=Qz[s.a[k]][x];bonus[t][h]=unit*e.J5-riskUnit*e.Jg;}}fill(ndp.Q6(),ndp.X1(),-INF);F(E m:masks){E Jh=Xq&~m;if(!(m&1))Jh&=1;if(!Jh)Q0;ll Qx=Qa[U(0,l-1)];F(E b=m;b;b&=b-1)Qx+=lengths[__builtin_ctz(b)];
F(;Jh;Jh&=Jh-1){E t=__builtin_ctz(Jh);if(Z9[t]&~m)Q0;E to=((m|(1<<t))>>1)*w+t;G top=-INF;E Z0=0;F(E h=0;h<w;++h){G v=dp[m*w+h]+bonus[t][h];if(v>top)top=v,Z0=h;}if(top<=-INF/2)Q0;ndp[to]=top-Qx*prices[t];Jq[i*Xb+to]=(Jy char)Z0;}}dp.swap(ndp);}E m=initial,h=0;F(E j=1;j<w;++j)
if(dp[m*w+j]>dp[m*w+h])h=j;if(dp[m*w+h]<=-INF/2)J;F(E i=n;i>=1;--i){E prev=Jq[i*Xb+m*w+h];Q.a[i]=s.a[i-d+h];m=((m<<1)|1)^(1<<h);h=prev;}Q.X5();Xa(Q);}E moved;G X0;G Xx=1.;Qt flex;Qt X4(E l,E j,E k,E r,G J6,G Qs,Qt X3){R&a=Q.a;if(hi[a[j]]<r||lo[a[k]]>l)J Qe;E da=r-j,db=k-l,dm=(r-k)-(j-l);ll oa=Qa[j]-Qa[l-1],pa=Q2[j]-Q2[l-1];
ll ob=Qa[r]-Qa[k-1],pb=Q2[r]-Q2[k-1];ll om=Qa[k-1]-Qa[j],pm=Q2[k-1]-Q2[j];ll dc=ob*(pa+pm)-pb*(oa+om)+om*pa-pm*oa;ll newCost=Q.S+dc;if(Qs<0&&newCost>Q1)J Qe;E dg=0,dr=0;R K1=[&](E x,E y,E u,E v){dg+=Qz[u][v].J5-Qz[x][y].J5;dr+=Qz[u][v].Jg-Qz[x][y].Jg;};K1(a[l-1],a[l],a[l-1],a[k]);K1(a[r],a[r+1],a[j],a[r+1]);if(k==j+1){K1(a[j],a[k],a[r],a[l]);}J4{
K1(a[j],a[j+1],a[r],a[j+1]);K1(a[k-1],a[k],a[k-1],a[l]);}G delta=-dc/X0;if(!X3){if(dg)delta+=log(G(U(1,Q.Q7+dg))/U(1,Q.Q7));delta-=2e-6*dr;if(Qs>0)
delta-=Qs*(U(0LL,newCost-Q1)-U(0LL,Q.S-Q1))/X0;}if(delta<0&&delta<-J6*noise[T(16384)])J Qe;F(E i=l;i<=j;++i){E x=a[i];if(i+da>hi[x])J Qe;if(k>j+1||j-l<=r-k)
F(E y:Xj[x])if(X2[y]>j&&X2[y]<=r)J Qe;}F(E i=k;i<=r;++i){E x=a[i];if(i-db<lo[x])J Qe;if(k>j+1||j-l>r-k)
F(E y:Xg[x])if(X2[y]>=l&&X2[y]<k)J Qe;}if(dm!=0){F(E i=j+1;i<k;++i)
if(i+dm<lo[a[i]]||i+dm>hi[a[i]])J Qe;}E tmp[N];E*p=copy(a.Q6()+k,a.Q6()+r+1,tmp);p=copy(a.Q6()+j+1,a.Q6()+k,p);p=copy(a.Q6()+l,a.Q6()+j+1,p);copy(tmp,p,a.Q6()+l);++moved;Q.S=newCost;Q.Q7+=dg;Q.Jg+=dr;Jb(l,r);Xa(Q);J Je;}Qk propose(G J6,G Qs,Qt X3){V E i=1+T(n),x=Q.a[i];E l,r,j,k;if(!X3&&T(100)<42){Qt forward=T(2);
V R&list=forward?Jt[x]:Xp[x];if(list.empty())J;E y=list[T(1+T(X(40,E(list.Y()))))];E u=forward?i:X2[y],v=forward?X2[y]:i;if(v==u+1)J;E type=T(6);if(type<2&&u<n&&v>1){E a=type==0?u+1:v-1,b=type==0?v:u;l=j=X(a,b);k=r=U(a,b);}J4 if(u<v){E Xm=type<4?0:T(6);if(T(2)){l=u+1;j=v-1;r=X(n,v+Xm);}J4{l=U(1,u-Xm);j=u;r=v-1;}k=j+1;}J4{l=v;r=u;j=type==2?l:type==3?r-1:l+T(r-l);k=j+1;}}J4{E reach=T(4);
E Q9=reach==0?4:reach==1?20:n;E a=U(lo[x],i-Q9),b=X(hi[x],i+Q9);if(b<=a)J;E y=a+T(b-a);if(y>=i)++y;l=X(i,y);r=U(i,y);E type=T(10);if(type<=2){j=l;k=r;}J4 if(type<=5){j=i==l?l:r-1;k=j+1;}J4 if(type<=7){j=l+T(r-l);k=j+1;}J4{E Zi=X(6,(r-l+1)/2);E Y=1+T(Zi);j=l+Y-1;k=r+1-(type==8?Y:1+T(Zi));}}X4(l,j,k,r,J6,Qs,X3);}Qk anneal(J0 s,G Q4,G heat,G Qs,Qt X3){
Q=s;Jb(1,n);G Q6=Q3();F(G now=Q6;now<Q4;now=Q3()){G progress=(now-Q6)/(Q4-Q6);G J6=heat*exp(-3.7*progress);F(E it=0;it<4096;++it){propose(J6,Qs,X3);if(X3&&Qn.S<=Q1)J;}}}Qh Zh{std::Qd<G>u,v;};Jn<class Cost>
std::pair<G,std::Qd<E>>minAssignment(E Y,Cost S,Zh*Zk=nullptr){V G inf=std::numeric_limits<G>::infinity();V E root=Y;std::Qd<G>u(Y+1),v(Y+1),Kb(Y);std::Qd<E>Z4(Y+1,-1),Z0(Y);std::Qd<char>Xk(Y+1);F(E i=0;i<Y;++i){Z4[root]=i;E j=root;std::fill(Kb.Q6(),Kb.X1(),inf);std::fill(Xk.Q6(),Xk.X1(),Qe);do{E x=Z4[j],to=-1;G Jm=inf;Xk[j]=Je;
F(E y=0;y<Y;++y)if(!Xk[y]){G d=S(x,y)-u[x]-v[y];if(d<Kb[y])Kb[y]=d,Z0[y]=j;if(Kb[y]<Jm)Jm=Kb[y],to=y;}if (to == -1) throw std::runtime_error("no matching");F(E y=0;y<=root;++y){if(Xk[y])u[Z4[y]]+=Jm,v[y]-=Jm;J4 Kb[y]-=Jm;}j=to;}Ja(Z4[j]!=-1);Ja(j!=root){Z4[j]=Z4[Z0[j]];j=Z0[j];}}Z4.pop_back();G Qm=-v[root];if(Zk){u.pop_back();v.pop_back();*Zk={std::move(u),std::move(v)};}J{Qm,std::move(Z4)};}
Qg Qc{G Xd[N][N],Xu[N][N],Xv[16384];E numArcs;Jx fingerprint[N];Qk priceArcs(){Qd<E>ids(n);iota(ids.Q6(),ids.X1(),1);sort(ids.Q6(),ids.X1(),[](E x,E y){J Z7[x]*Qj[y]<Z7[y]*Qj[x];});ll L[N]{},P[N]{},atHome[N]{};F(E k=1;k<=n;++k){E x=ids[k-1];L[k]=L[k-1]+Z7[x];P[k]=P[k-1]+Qj[x];}R cut=[&](E x,E k){J Qj[x]*L[k]+Z7[x]*(P[n]-P[k]);};Jx key=3141592653ULL;F(E x=1;x<=n;++x){
atHome[ids[x-1]]=cut(ids[x-1],x);numArcs+=E(Jt[x].Y());key+=0x9e3779b97f4a7c15ULL;Jx h=(key^(key>>30))*0xbf58476d1ce4e5b9ULL;h=(h^(h>>27))*0x94d049bb133111ebULL;fingerprint[x]=h^(h>>31);}G factor=0.25*sqrt(G(numArcs)/n/(n-1))/Q1;G D=0.55*Qn.Q7+0.45*(qsum+90000.0*(n-1));F(E x=0;x<=n;++x)fill(Xd[x],Xd[x]+n+1,INF);F(E x=1;x<=n;++x){if(lo[x]==1)Xd[0][x]=Xu[0][x]=factor*(cut(x,0)-atHome[x]);
if(hi[x]==n)Xd[x][0]=Xu[x][0]=factor*(cut(x,n)-atHome[x]);F(E y:Jt[x]){ll o=Z7[x]+Z7[y],p=Qj[x]+Qj[y];E Qo=0,Qq=n;Ja(Qo<Qq){E mid=(Qo+Qq)>>1,z=ids[mid];if(Z7[z]*p<o*Qj[z])Qo=mid+1;J4 Qq=mid;}ll direct=U(0LL,Z7[x]*Qj[y]-Z7[y]*Qj[x]);ll Zj=cut(x,Qo)-atHome[x]+cut(y,Qo)-atHome[y];Xu[x][y]=factor*(2*direct+Zj);Xd[x][y]=Xu[x][y]+2e-6*Qz[x][y].Jg-Qz[x][y].J5/D;}}Zh Zk;
minAssignment(n+1,[&](E x,E y){J Xd[x][y];},&Zk);F(E x=0;x<=n;++x)
F(E y=0;y<=n;++y)
Xd[x][y]-=Zk.u[x]+Zk.v[y];R Js=[&](E x,E y){J Xd[x][y]+0.30*(2e-6*Qz[x][y].Jg-Qz[x][y].J5/D);};F(E x=1;x<=n;++x){sort(Jt[x].Q6(),Jt[x].X1(),[&](E u,E v){J Js(x,u)<Js(x,v);});sort(Xp[x].Q6(),Xp[x].X1(),[&](E u,E v){J Js(u,x)<Js(v,x);});}F(E i=0;i<16384;++i)Xv[i]=-log(noise[i]);}Qk relocate(G J6,G Qs){R&a=Q.a;E l=1+T(n),Y=1;
E kind=T(10);if(kind<4)Y+=T(kind<2?4:13);if(kind==4&&l>1){V R&v=Jt[a[l-1]];if(!v.empty()){E y=X2[v[T(X(12,E(v.Y())))]];if(y>l&&y-l<=45)Y=y-l;}}if(kind>=7){F(E i=0;i<3;++i){E y=1+T(n);if(Xd[a[y-1]][a[y]]+Xd[a[y]][a[y+1]]
>Xd[a[l-1]][a[l]]+Xd[a[l]][a[l+1]])l=y;}}E r=X(n,l+Y-1);Y=r-l+1;E Qo=1-l,Qq=n-r;F(E k=l;k<=r;++k){Qo=U(Qo,lo[a[k]]-k);Qq=X(Qq,hi[a[k]]-k);}if(!Qo&&!Qq)J;ll o=Qa[r]-Qa[l-1],p=Q2[r]-Q2[l-1];G invQ=1.0/U(1,Q.Q7);R w=[&](E u,E v){J Qz[u][v].J5*invQ-Qz[u][v].Jg*2e-6;};G common=w(a[l-1],a[r+1])-w(a[l-1],a[l])-w(a[r],a[r+1]);G top=J6*Xv[T(16384)];E gap=l-1;
R Z3=[&](E i,ll dc){if(Qs<0&&Q.S+dc>Q1)J;E x=a[i],y=a[i+1];G z=common+w(x,a[l])+w(a[r],y)-w(x,y)-dc/X0;if(Qs>0)
z-=Qs*(U(0LL,Q.S+dc-Q1)-U(0LL,Q.S-Q1))/X0;z+=J6*Xv[T(16384)];if(z>top)top=z,gap=i;};F(E i=r+1;i<=r+Qq;++i){if(i-Y<lo[a[i]])Qv;Qt blocked=Qe;F(E x:Xg[a[i]])if(l<=X2[x]&&X2[x]<=r){blocked=Je;Qv;}if(blocked)Qv;Z3(i,(Qa[i]-Qa[r])*p-(Q2[i]-Q2[r])*o);}F(E i=l-1;i>=l+Qo;--i){if(i+Y>hi[a[i]])Qv;Qt blocked=Qe;
F(E x:Xj[a[i]])if(l<=X2[x]&&X2[x]<=r){blocked=Je;Qv;}if(blocked)Qv;Z3(i-1,(Q2[l-1]-Q2[i-1])*o-(Qa[l-1]-Qa[i-1])*p);}if(gap<l-1)X4(gap+1,l-1,l,r,INF,Qs,Qe);if(gap>r)X4(l,r,r+1,gap,INF,Qs,Qe);}}Qg Xr{Qk sample(E j,E Q9,G J6,G Qs){V R&a=Q.a;E u=a[j],v=a[j+1];if(hi[u]==j||lo[v]==j+1)J;G q=1.0/U(1,Q.Q7);V G rate=1.0/X0;
R w=[&](E x,E y){V R&e=Qz[x][y];J e.J5*q-e.Jg*2e-6;};G top=w(u,v)+J6*Qc::Xv[T(16384)];E Qo=0,Qq=0;E Qp=X(n,j+Q9);G bonus[N];V ll free=Q1-Q.S;F(E l=j,stop=U(1,j-Q9+1);l>=stop;--l){E x=a[l];Qp=X(Qp,j+hi[x]-l);F(E y:Xj[x])if(X2[y]>j)Qp=X(Qp,X2[y]-1);if(Qp==j||l<lo[v])Qv;ll o=Qa[j]-Qa[l-1],p=Q2[j]-Q2[l-1];
G X9=w(a[l-1],v)-w(a[l-1],x);F(E r=j+1;r<=Qp;++r){E y=a[r];if(r-(j-l+1)<lo[y]){Qp=r-1;Qv;}if(l==j)bonus[r]=w(u,a[r+1])-w(y,a[r+1]);ll dc=(Qa[r]-Qa[j])*p-(Q2[r]-Q2[j])*o;if(dc>free&&Qs<0)Q0;G z=X9+bonus[r]+w(y,x)-dc*rate;if(Qs>0&&(free<0||dc>free))
z-=Qs*rate*(U(0LL,dc-free)-U(0LL,-free));z+=J6*Qc::Xv[T(16384)];if(z>top)top=z,Qo=l,Qq=r;}}if(Qo)X4(Qo,j,j+1,Qq,INF,Qs,Qe);}Qk run(G Q4,E phase,G Ql,G X1){Jb(1,n);X8 G Xw;X8 E Xl;if(!phase){moved=Xl=0;Xw=0;}E freq=3+X(11,Qc::numArcs/(n*30));G Q6=Q3();F(G t=Q6;t<Q4;t=Q3()){
G progress=(t-Q6)/(Q4-Q6);G Qs=(progress>0.86||phase==2)?-1:8+12*phase;G t0=(t-Ql)/(X1-Ql);if(Xl>=12288){G Xy=0.055*exp(-4.4*t0);G measured=(moved+1.0)/Xl;G Jm=Ji(0.14*log(Xy/measured),-0.11,0.11);Xw=Ji(Xw*0.965+Jm,-0.60,0.69);Xl=moved=0;}X8 V Qt active=Qn.S>0.984*Q1||Qi.S>0.96*Q1;if(active){X8 E tick;
X8 G Zq=Ji(0.08*Q1/U(1LL,Q1-Qi.S),1.,128.);if(t0<0.84){if((tick++&3)==0){G distance=(Q.S-Q1)/G(U(1LL,Q1-Qi.S));Zq=Ji(Zq*exp(Ji(0.42*distance,-0.12,0.12)),1.,512.);Xx=Zq;X0=Q1/Zq;}Qs=0.35;}J4{X0=G(Q1);Qs=-1;if(Q.S>Q1){Q=Qn;Jb(1,n);}}}if(!active&&Qs<0&&Q.S>Q1){Q=Qn;Jb(1,n);}
Xl+=256;G J6=J1*0.52*exp(Xw-1.65*t0-3.8*U(0.0,t0-0.89));F(E i=0;i<256;++i){if(!T(freq)){E j=1+T(n-1);E v=T(12);E r=v==0?64:v<5?26:11;sample(j,r,J6,Qs);}J4 if(!T(12))Qc::relocate(J6,Qs);J4 propose(J6,Qs,Qe);}}}}Qg slice{Qh Node{short x,l,r,via;ll Zy;G val;};Node K5[N][2*N];E Qp[N];Qk join(V J0&A,V J0&B){if(A.a==B.a)J;E pos0[N];F(E i=1;i<=n;++i){
E x=A.a[i];pos0[x]=i;K5[i][Qp[i]=0]={short(x),0,0,0,0,0};}F(E i=1;i<=n;++i){E t=B.a[i];F(E j=pos0[t]-1;j>=i;--j){R a=K5[j][Qp[j]],b=K5[j+1][Qp[j+1]];E u=a.x;++a.r;++b.l;a.Zy+=Z7[t]*Qj[u]-Z7[u]*Qj[t];a.x=t;b.x=u;pos0[u]=j+1;K5[j][++Qp[j]]=a;K5[j+1][++Qp[j+1]]=b;}}G scale=1./U(1,A.Q7),rate=1./Q1;F(E i=1;i<=n;++i){E l=0;F(E j=0;j<=Qp[i];++j){R&b=K5[i][j];b.val=-INF;if(lo[b.x]>i||hi[b.x]<i)Q0;
Ja(l<=Qp[i-1]&&K5[i-1][l].r<b.l)++l;F(E k=l;k<=Qp[i-1]&&K5[i-1][k].r==b.l;++k){R&a=K5[i-1][k];Edge e=Qz[a.x][b.x];G z=a.val+scale*e.J5-2.e-6*e.Jg;if(z>b.val)b.val=z,b.via=k;}b.val-=b.Zy*rate;}}E j=0;F(E k=1;k<=Qp[n];++k)if(K5[n][k].val>K5[n][j].val)j=k;J0 s;F(E i=n;i;--i){R&p=K5[i][j];s.a[i]=p.x;j=p.via;}s.X5();Xa(s);}}Qg Xi{Qh Arc{Qb Qm,Q8;};Arc Zf[N][N];G Zt;
Qb rolls[16384];Qk Jl(E Q7){Jy u0=233;F(E i=0;i<16384;++i){u0=u0*1664525+1013904223;rolls[i]=Qb(Qc::Xv[u0>>18]);}Zt=1.0/(Q1*J1);G u=1.0/(U(1,Q7)*J1),v=2e-6/J1;Qb Z4[N],col[N];fill(Z4,Z4+n+1,-1e30f);fill(col,col+n+1,-1e30f);F(E x=0;x<=n;++x)F(E y=0;y<=n;++y){if(Qc::Xd[x][y]>1e20){Zf[x][y]={-1e12f,1e12f};Q0;}
Qb z=Qb(Qz[x][y].J5*u-Qz[x][y].Jg*v);Zf[x][y].Qm=z;Z4[x]=U(Z4[x],z);col[y]=U(col[y],z);}F(E x=0;x<=n;++x)F(E y=0;y<=n;++y){if(Qc::Xd[x][y]>1e20)Q0;Qb regret=(Z4[x]+col[y])*0.5f-Zf[x][y].Qm;Qb Zk=Qb(Qc::Xd[x][y]/J1);Zf[x][y].Q8=U(0.0f,0.75f*regret+0.25f*X(Zk,regret+0.7f));}}E hintOutside[2][N];Jn<Qt Z,class Zc>
J3 Qk outside(E h,E Q9,Zc&Ze){Qw E Jm=Z?-1:1;V R&a=Q.a;V E space=Z?h:n-h;E thin=abs(Q9);E Zm=Q9<0?space:Q9;E Z6=X(space-1,Zm),room=Zm,seen=1;E Zi[N];R&hint=hintOutside[Z];F(E d=1;d<=Z6;++d){E j=h+Jm*d,t=j+E(Z),x=a[t];room=X(room,Z?t-lo[x]:hi[x]-t);if(!room)Qv;if(d>=seen){E y=a[t+Jm];if(Z?hi[y]<h:lo[y]>h+1)Q0;E z=hint[y];
if(z&&(Z?X2[z]<=h:X2[z]>h))Q0;F(E k:(Z?Xj[y]:Xg[y]))
if(Z?X2[k]<=h:X2[k]>h){hint[y]=k;goto reject;}}J4 if(Zi[d+1]<d)Q0;{R Z4=Ze.K5(Z?j:h,Z?h:j,Qe);Z4(j+Jm);E Qp=X(room,space-d);if(d>thin)Qp=X(Qp,thin);F(E k=2;k<=Qp;++k){E i=d+k,f=j+Jm*k;if(i>seen){E s=f+E(Z),y=a[s];E Zn=Z?hi[y]-s:s-lo[y];F(E w:(Z?Xj[y]:Xg[y])){E b=Z?h-X2[w]:X2[w]-h-1;if(b>=0)Zn=X(Zn,b);}Zi[i]=Zn;seen=i;}if(Zi[i]<d)Qv;Z4(f);}}reject:;}}Jn<class Zc>
J3 Qk neighbors(E h,E Q9,Zc&Ze){outside<Qe>(h,Q9,Ze);outside<Je>(h,Q9,Ze);V R&a=Q.a;E thin=abs(Q9);if(Q9<0)Q9=n;E X1=X(n,h+Q9);F(E p=h-1;p>=U(0,h-Q9)&&X1>h;--p){if(h-p>thin)X1=X(X1,h+thin);E x=a[p+1];X1=X(X1,h+hi[x]-p-1);F(E y:Xj[x])if(X2[y]>h)X1=X(X1,X2[y]-1);R Z4=Ze.K5(p,h,Qe);F(E r=h+1;r<=X1;++r){if(r-(h-p)<lo[a[r]]){X1=r-1;Qv;}Z4(r);}}}
Qg lens{E style;J3 Qt legal(E p,E q,E r){V R&a=Q.a;if(Zb){if(q-p<=r-q){F(E i=q;i>p;--i)
F(E y:Xj[a[i]])if(X2[y]>q&&X2[y]<=r)J Qe;}J4{F(E i=q+1;i<=r;++i)
F(E y:Xg[a[i]])if(X2[y]>p&&X2[y]<=q)J Qe;}J Je;}if(hi[a[q]]<r||lo[a[q+1]]>p+1)J Qe;F(E i=q;i>p;--i){E x=a[i];if(i+r-q>hi[x])J Qe;if(q-p<=r-q)F(E y:Xj[x])if(X2[y]>q&&X2[y]<=r)J Qe;}F(E i=q+1;i<=r;++i){E x=a[i];if(i-q+p<lo[x])J Qe;if(q-p>r-q)F(E y:Xg[x])if(X2[y]>p&&X2[y]<=q)J Qe;}J Je;}Jn<class Zc>
J3 Qk complete(E u,E v,E b,Zc&Jw){if(u<v){F(E i=v+1;i<=X(n,v+b);++i)Jw(i);F(E i=u-1;i>=U(0,u-b);--i)Jw(i);}J4 if(u>v){E stop=X(u-1,v+b);F(E i=v+1;i<=stop;++i)Jw(i);F(E i=U(stop+1,u-b);i<u;++i)Jw(i);}}}Qh Move{G Jv=-INF;E p=0,q=0,r=0,h=0,gap=0;G plain=0;Qt apply()V{if(gap)J X4(p+1,q,q+gap+1,r,INF,flex?0:-1,Qe);R&a=Q.a;R swapHead=[&](E i,E j){
R u=Qz[a[i]][a[i+1]],v=Qz[a[i]][a[j+1]];Q.Jg+=v.Jg-u.Jg;Q.Q7+=v.J5-u.J5;};Q.S+=(Qa[r]-Qa[q])*(Q2[q]-Q2[p])
-(Qa[q]-Qa[p])*(Q2[r]-Q2[q]);swapHead(p,q);swapHead(q,r);swapHead(r,p);E J6[N];E*b=copy(a.Q6()+q+1,a.Q6()+r+1,J6);copy(a.Q6()+p+1,a.Q6()+q+1,b);ll u=Qa[p],v=Q2[p];F(E i=p+1;i<=r;++i){E x=J6[i-p-1];a[i]=x;X2[x]=i;Qa[i]=u+=Z7[x];Q2[i]=v+=Qj[x];}Xa(Q);J Je;}};Qh Selector{G Jj,J9,Qx;Move Xe,Zd;Move branch[4]{};Jy cursor=Jy(T(16384));
J3 Qk Xc(Move e){E i=3;Ja(i>0&&e.Jv>branch[i-1].Jv){branch[i]=branch[i-1];--i;}branch[i]=e;Xe.Jv=U(Xe.Jv,branch[3].Jv);}__attribute__((always_inline))J3 Qk submit(E p,E q,E r,G J5,G Ju,E h,Qt filter){if(filter&&!lens::legal(p,q,r))J;if(J5>Zd.Jv)Zd={J5,p,q,r,0};if(Ju>Xe.Jv)Xc({Ju,p,q,r,h,0,J5});}__attribute__((noinline))
Qk finalist(E u,E v,E t,G J5,G Ju,Qt Z3){E p,q,r;if(u>v)p=v,q=t,r=u;J4 if(t<u)p=t,q=u,r=v;J4 p=u,q=v,r=t;V R&a=Q.a;Qb A=Zf[a[p]][a[q+1]].Q8,B=Zf[a[r]][a[p+1]].Q8,C=Zf[a[q]][a[r+1]].Q8;Qb Z6=U({A,B,C});if(X({A,B,C})<0){if(J5<=U(Zd.Jv,1e-6)||Z6<0)J;Ju=-INF;}E h=Z6==A?p:Z6==B?p+r-q:r;submit(p,q,r,J5,Ju,h,Z3);}Qh Sweep{Selector&sel;E u,v,i,y;ll dL,dP,constant;
G Zz;Qb Q8;Qt Z3;__attribute__((always_inline))J3 Qk operator()(E t)V{V R&a=Q.a;ll dc=dP*Qa[t]-dL*Q2[t]+constant;if(!flex&&dc>Q1-Q.S)J;E x=a[t],j=a[t+1];Arc b=Zf[y][j],c=Zf[x][i];G J5=Zz-dc*Zt+b.Qm+(c.Qm-Zf[x][j].Qm);G Ju=J5+sel.Jj*U(Q8,U(b.Q8,c.Q8))
+sel.J9*rolls[(sel.cursor++)&16383];if(__builtin_expect((J5>sel.Zd.Jv)|(Ju>sel.Xe.Jv),Qe))
sel.finalist(u,v,t,J5,Ju,Z3);}};__attribute__((always_inline))J3 Sweep K5(E u,E v,Qt Z3){V R&a=Q.a;E x=a[u],i=a[u+1],y=a[v],j=a[v+1];ll dL=Qa[v]-Qa[u],dP=Q2[v]-Q2[u];Arc e=Zf[x][j];J{*this,u,v,i,y,dL,dP,dL*Q2[u]-dP*Qa[u],Qx+(e.Qm-Zf[x][i].Qm)-Zf[y][j].Qm,e.Q8,Z3};}J3 Qk operator()(E p,E q,E r,E s){V R&a=Q.a;
ll la=Qa[q]-Qa[p],lb=Qa[s]-Qa[r],lm=Qa[r]-Qa[q];ll pa=Q2[q]-Q2[p],pb=Q2[s]-Q2[r],pm=Q2[r]-Q2[q];ll dc=lb*(pa+pm)-pb*(la+lm)+lm*pa-pm*la;if(!flex&&dc>Q1-Q.S)J;E x=a[p],y=a[q],z=a[r],w=a[s];E i=a[p+1],j=a[q+1],k=a[r+1],m=a[s+1];Arc b=Zf[x][k],c=Zf[w][j],d=Zf[z][i],e=Zf[y][m];G J5=Qx-dc*Zt+(b.Qm-Zf[x][i].Qm)
+(c.Qm-Zf[w][m].Qm)+(d.Qm-Zf[z][k].Qm)
+(e.Qm-Zf[y][j].Qm);Qt taboo=X({b.Q8,c.Q8,d.Q8,e.Q8})<0;if(J5>Zd.Jv&&(!taboo||(J5>1e-6&&
U({b.Q8,c.Q8,d.Q8,e.Q8})>=0)))
Zd={J5,p,q,s,0,r-q};if(taboo)J;Qb Q8=U({b.Q8,c.Q8,d.Q8,e.Q8});G Ju=J5+Jj*Q8+J9*Qc::Xv[T(16384)];if(Ju>Xe.Jv){E h=Q8==b.Q8?p:Q8==c.Q8?p+s-r:Q8==d.Q8?p+s-q:s;Xc({Ju,p,q,s,h,r-q,J5});}}};Jn<class Zc>
J3 Qk bridges(E h,E Q9,E Q5,Zc&Ze){V R&a=Q.a;F(E d=1;d<=Q5;++d)F(E u:{h,h-d}){if(u<0||u+d>n)Q0;E Qo=U(0,u-Q9),Qq=X(n-d,u+Q9);F(E i=u+1;i<=u+d;++i){E x=a[i];Qo=U(Qo,u+lo[x]-i);Qq=X(Qq,u+hi[x]-i);F(E y:Xg[x])if(X2[y]<=u)Qo=U(Qo,X2[y]);F(E y:Xj[x])if(X2[y]>u+d)Qq=X(Qq,X2[y]-d-1);}F(E v=Qo;v<=u-d-1;++v){Qt ok=Je;F(E i=v+1;i<=v+d&&ok;++i){
E x=a[i];if(hi[x]<i+u-v)ok=Qe;J4 F(E y:Xj[x])if(X2[y]>v+d&&X2[y]<=u){ok=Qe;Qv;}}if(ok)Ze(v,v+d,u,u+d);}F(E v=u+d+1;v<=Qq;++v){Qt ok=Je;F(E i=v+1;i<=v+d&&ok;++i){E x=a[i];if(lo[x]>i+u-v)ok=Qe;J4 F(E y:Xg[x])if(X2[y]>u+d&&X2[y]<=v){ok=Qe;Qv;}}if(ok)Ze(u,u+d,v,v+d);}}}Jn<class Zc>
J3 Qk others(E h,E Q9,E Q5,Zc&Ze){if(Q9<0)Q9=n;if(Q5>0)bridges(h,Q9,Q5,Ze);}Qh Removed{Arc*Qz;Qb Q8;};Qh Schedule{G pivotShare;E bridgeWidth;};Jn<Qt Z>
J3 E selectPorts(E Xr,E Jz,E*list){V R&a=Q.a;E x=Z?a[Xr+1]:a[Xr],z=Z?a[Xr]:a[Xr+1];V R&cand=Z?Xp[x]:Jt[x];Qb S[16];E k=0;E c=0;E half=0;Qw E nlook=18;F(E y:cand){if(y==z)Q0;if(++c>nlook)Qv;E q=X2[y]-E(!Z),old=Z?a[q+1]:a[q];R link=Z?Zf[y][x]:Zf[x][y];R current=Z?Zf[y][old]:Zf[old][y];if(link.Q8<0)Q0;E X9=abs(Xr-q);
Qb key=current.Q8-link.Q8;key-=.0024f*X9;key+=.13f*Qb(Qc::Xv[T(16384)]);if(k==Jz&&key<=S[k-1])Q0;E j=X(k,Jz-1);Ja(j>half&&S[j-1]<key){S[j]=S[j-1];list[j]=list[j-1];--j;}list[j]=y;S[j]=key;k=X(Jz,k+1);}J k;}Jn<class Zc>
Qk chase(E u,E v,E Q5,E quota,Zc&Jw){R Z4=Jw.K5(u,v,Je);lens::complete(u,v,Q5,Z4);if(!quota)J;R&a=Q.a;R tryCut=[&](E t){if(u<v){if(t>v+Q5)Z4(t);J4 if(t<u-Q5)Z4(t);}J4 if(v+Q5<t&&t<u-Q5)Z4(t);};E Xk=0;F(E z:Jt[a[v]]){if(Xk++==quota)Qv;tryCut(X2[z]-1);}Xk=0;F(E z:Xp[a[u+1]]){if(Xk++==quota)Qv;tryCut(X2[z]);}}Jn<class Zc>
Qk fillPorts(E h,Zc&Jw,E Jz,E Q5,E quota){E t[16];E k=selectPorts<Qe>(h,Jz,t);F(E j=0;j<k;++j)chase(h,X2[t[j]]-1,Q5,quota,Jw);k=selectPorts<Je>(h,Jz,t);F(E j=0;j<k;++j)chase(X2[t[j]],h,Q5,quota,Jw);}Qw E maxNodes=36;Qh Node{J0 s;E Jq,depth,h;Move edit;};Qh Pending{Move m;E Z0;};X8 Node Zs[maxNodes];Jn<Qt tilted=Qe>
E Ka(E h,E Zn,E Q9,G Jj,G jitter,G J6,E Q5,E X9=0){E style=lens::style;Pending Jc[4*maxNodes];E Qf=0,l=n+1,r=0;G initial=Q.Qm(),cutoff=-J6*noise[T(16384)];Zs[0].s=Q;Zs[0].depth=0;Zs[0].h=h;E tail=0;Move Xn;F(E at=0;at<Zn;++at){V Node&node=Zs[at];G Qx=tilted?node.edit.plain:(Q.Qm()-initial)/J1;Removed history[4*maxNodes];E Y=0;
F(E p=at;p;p=Zs[p].Jq){V Move&e=Zs[p].edit;V R&a=Zs[Zs[p].Jq].s.a;R ban=[&](E j){Arc&x=Zf[a[j]][a[j+1]];history[Y++]={&x,x.Q8};x.Q8=-1;};ban(e.p);ban(e.q);ban(e.r);if(e.gap)ban(e.q+e.gap);}Selector Jw{Jj,jitter,Qx,{},{}};Jw.Zd.Jv=U(cutoff,Xn.Jv);Jw.Xe.Jv=Jw.Zd.Jv-.3500000001;E Zm=Q9;if(at&&X9&&!T(2))Zm=Q9<0?(T(2)?22:11):-1-T(5);if(style==1){
neighbors(node.h,4,Jw);fillPorts(node.h,Jw,5,4,4);}J4{if(!Q5&&Zm>0&&at%4)Zm=X(4,Zm);neighbors(node.h,Zm,Jw);if(Q5)others(node.h,Zm,Q5,Jw);}Ja(Y){R x=history[--Y];x.Qz->Q8=x.Q8;}if(Jw.Zd.Jv>Xn.Jv){Xn=Jw.Zd;tail=at;}if(Xn.Jv>1e-6||at+1==Zn)Qv;F(V Move&e:Jw.branch){if(e.Jv<U(cutoff,Xn.Jv)-0.35)Qv;Jc[Qf++]={e,at};}if(!Qf)Qv;E f=0;
F(E j=1;j<Qf;++j)if(Jc[j].m.Jv>Jc[f].m.Jv)f=j;R[m,Z0]=Jc[f];Jc[f]=Jc[--Qf];if(m.Jv<U(cutoff,Xn.Jv)-0.35)Qv;if(Z0!=at){Q=Zs[Z0].s;Jb(l,r);}if(!m.apply())Qv;l=X(l,m.p+1);r=U(r,m.r);Zs[at+1]={Q,Z0,Zs[Z0].depth+1,m.h,m};}if(Xn.Jv>cutoff){Q=Zs[tail].s;Jb(l,r);if(Xn.apply()){J Zs[tail].depth+1;}}Q=Zs[0].s;Jb(l,r);J 0;}Qk campaign(G Q4,E Q5){
if(Q3()>=Q4)J;Q=Qn;Jb(1,n);Jl(Q.Q7);G Q6=Q3();F(G t=Q6;t<Q4;t=Q3()){G progress=(t-Q6)/(Q4-Q6);G J6=.43*exp(log(.052/.43)*progress);F(E bat=0;bat<8;++bat){E h=T(n+1);E tournament=T(6);R S=[](E j){J Zf[Q.a[j]][Q.a[j+1]].Q8;};F(E i=0;i<tournament;++i){E p=T(n+1);if(S(p)>S(h))h=p;}E v=T(12);E Q9=v==0?51:v<5?22:11;
if(!Q5&&v<4)Q9=-1-T(5);G Jj=.70+.03*T(11);G jitter=.026+.019*T(6)+J6*.35;Ka(h,12,Q9,Jj,.55*jitter,J6,Q5);}}}Qh Lease{Arc*at;Arc saved;G rent;Qk set(G strength)V{at->Qm=saved.Qm-rent*strength;at->Q8=saved.Q8+rent*strength;}};E choose(E l,E r){R J8=[](E j){J Zf[Q.a[j]][Q.a[j+1]].Q8;};E h=l+T(r-l+1);F(E k=T(7);k;--k){E p=l+T(r-l+1);
if(J8(p)>J8(h))h=p;}J h;}Qk tide(G Q4,E Q5){if(Q3()>=Q4)J;Q=Qn;Jb(1,n);Jl(Q.Q7);Zs[0].edit={};E age[N]{},Xf[N];iota(Xf,Xf+n+1,0);G Q6=Q3();Lease old[N];Ja(Q3()<Q4){F(E j=0;j<=n;++j){E x=Q.a[j],y=Q.a[j+1];if(Xf[x]!=y)Xf[x]=y,age[x]=0;++age[x];Arc&e=Zf[x][y];G f=(.30+.23*T(7))*Ji(.70+.60*e.Q8,.6,1.9)*X(1.,.50+.25*age[x]);old[j]={&e,e,.18*f};}
J0 anchor=Q;E period=2*n;F(E i=0;i<period;i+=8){G now=Q3();if(now>=Q4)Qv;G t=(now-Q6)/(Q4-Q6);G J6=.45*exp(log(.042/.45)*t);G strength=U(0.,1-1.6*i/period)*(1.2-t);if(flex){G drift=G(Q.S-Q1)/U(1LL,Q1-Qi.S);Xx=Ji(Xx*exp(Ji(.145*drift,-.045,.045)),1.,1024.);Zt=Xx/(Q1*J1);}F(E j=0;j<=n;++j)old[j].set(strength);F(E k=0;k<8;++k){
E h=choose(0,n),v=T(12);E Q9=v==0?51:v<5?22:11;if(!Q5&&v<4)Q9=-1-T(5);G Jj=.70+.03*T(11);G jitter=.026+.019*T(6)+J6*.35;Ka<Je>(h,E(5+15*t),Q9,Jj,.55*jitter,J6,Q5);}}if(!flex)slice::join(anchor,Q);F(E j=0;j<=n;++j)old[j].set(0);}}Qk rescale(E style){X8 Qb a[N][N];G Z4[N],col[N],mx[N];Z5(Z4,n+1,1.);Z5(col,n+1,1.);G J6=.125;G inv=1./J6;G S=1.;
G local=style?.0016:.0065;F(E i=0;i<=n;++i){E x=Q.a[i];G z=-INF;F(E j=0;j<=n;++j){E y=Q.a[j+1];G w=Zf[x][y].Qm-local*abs(i-j);if(S&&i!=j&&x&&y){ll dl=Qa[j]-Qa[i],dp=Q2[j]-Q2[i];G b=Zt*X(dl*Qj[x]-dp*Z7[x],dp*Z7[y]-dl*Qj[y]);w-=S*Ji(b,-.12,1.2);}z=U(z,w);a[x][y]=w;}mx[x]=z;F(E y=0;y<=n;++y){G v=(a[x][y]-z)*inv;a[x][y]=v<-22.?0:Qb(exp(v));}}F(E it=0;it<10;++it){
G Xe[N]{};F(E x=0;x<=n;++x){G sum=0.;F(E y=0;y<=n;++y)sum+=a[x][y]*col[y];Z4[x]=1./U(1.e-28,sum);F(E y=0;y<=n;++y)Xe[y]+=a[x][y]*Z4[x];}F(E y=0;y<=n;++y)col[y]=1./U(1.e-28,Xe[y]);}F(E x=0;x<=n;++x){Z4[x]=mx[x]-J6*log(Z4[x]);col[x]=-J6*log(col[x]);}F(E x=0;x<=n;++x)F(E y=0;y<=n;++y){Arc&e=Zf[x][y];e.Q8=U(0.,Z4[x]+col[y]-e.Qm);}}Qg market{Qh EdgeBid{E x,y;Qb w;};Qw E Q9=54;
Qw Qb J6=.11f;X8 EdgeBid bids[N*(2*Q9+1)];Qk quote(){Jl(Q.Q7);V R&a=Q.a;E earliest[N]{},K4[N]{};F(E x=1;x<=n;++x){earliest[x]=lo[x];K4[x]=hi[x];F(E y:Xg[x])earliest[x]=U(earliest[x],X2[y]+1);F(E y:Xj[x])K4[x]=X(K4[x],X2[y]-1);}R X9=[&](E x,E i,E k){J Qj[x]*(Qa[k]-Qa[i])-Z7[x]*(Q2[k]-Q2[i]);};Qb u[N],v[N],w[N];E Qf=0;Z5(u,n+1,-1.e30f);
Z5(v,n+1,-1.e30f);F(E i=0;i<=n;++i)F(E j=U(0,i-Q9);j<=X(i+Q9,n);++j){E x=a[i],y=a[j+1];if(Qc::Xd[x][y]>1.e20)Q0;Qb Xu=0;if(x&&y&&i!=j){E Qo=X(i,j),Qq=U(i,j);E p=Ji(i>j?earliest[x]:earliest[y]-1,Qo,Qq);E q=Ji(i>j?K4[y]-1:K4[x],Qo,Qq);R meet=[&](E k){J X9(x,i,k)+X9(y,j,k);};ll K6=X({meet(p),meet(q),meet((p+q)/2)});Xu=Ji(Qb(K6*Zt),-.8f,1.8f);
if(p>q)Xu+=.50f;}Qb z=Zf[x][y].Qm-.60f*Xu;u[x]=U(u[x],z);v[y]=U(v[y],z);bids[Qf++]={x,y,z};}F(E x=0;x<=n;++x)u[x]*=.5f,v[x]*=.5f;E top=0;F(E i=0;i<Qf;++i){R[x,y,z]=bids[i];Qb d=(z-u[x]-v[y])/J6;if(d>=-9)bids[top++]={x,y,expf(X(d,0.f))};}Qb Z4[N],col[N];Z5(col,n+1,1.f);F(E it=0;it<5;++it){Z5(w,n+1,.0001f);F(E i=0;i<top;++i){R[x,y,z]=bids[i];w[x]+=z*col[y];}F(E x=0;x<=n;++x)Z4[x]=1.f/w[x];
Z5(w,n+1,.0001f);F(E i=0;i<top;++i){R[x,y,z]=bids[i];w[y]+=z*Z4[x];}F(E y=0;y<=n;++y)col[y]=1.f/w[y];}F(E x=0;x<=n;++x){u[x]-=J6*logf(Z4[x]);v[x]-=J6*logf(col[x]);}F(E x=0;x<=n;++x)F(E y=0;y<=n;++y){Arc&e=Zf[x][y];if(Qc::Xd[x][y]>1.e20)Q0;Qb market=U(.0f,u[x]+v[y]-e.Qm-J6*.70f);e.Q8+=Ji(.7f*(market-e.Q8),-.6f,.6f);}}}Qg stream{Qw E period=4;Qh Mark{Arc Zz;E Qf;G rent;
Qk K1(Arc&Qz,G amount,E delta){if(!Qf)Zz=Qz;Qf+=delta;if(Qf){rent+=amount;Qz={Zz.Qm-Qb(rent),Zz.Q8+Qb(rent)};}J4{rent=0;Qz=Zz;}}};Mark mark[N][N];Qh Slot{E other[N];G Js[N];Qk erase(){F(E x=0;x<=n;++x){E y=other[x];mark[x][y].K1(Zf[x][y],-Js[x],-1);}}Qk capture(G rate){F(E i=0;i<=n;++i){E x=Q.a[i],y=Q.a[i+1];Mark&memo=mark[x][y];Arc&e=Zf[x][y];
V Arc&original=memo.Qf?memo.Zz:e;other[x]=y;Js[x]=rate*Ji(.58+.85*original.Q8,.6,1.9);memo.K1(e,Js[x],1);}}};Qh History{Slot path[period];E at=0,Y=0;Qk push(G t){if(Y==period)path[at].erase();J4++Y;path[at].capture(.12*(1-t)/period);if(++at==period)at=0;}Qk clear(){F(E i=0;i<Y;++i)path[i].erase();Y=at=0;}};}Qk streamSearch(G Q4,E Q5){if(Q3()>=Q4)J;Q=Qn;Jb(1,n);
Jl(Q.Q7);Zs[0].edit={};X8 stream::History memory;E countdown=0;G Xe=Q3();G Q6=Q3();F(G now=Q6;now<Q4;now=Q3()){G t=(now-Q6)/(Q4-Q6);if(now>=Xe){memory.clear();market::quote();Xe+=U(.052,(Q4-Q6)/14);countdown=0;}if(countdown<=0){memory.push(t);countdown+=U(12,n/7);}countdown-=8;G J6=.45*exp(log(.042/.45)*t);F(E k=0;k<8;++k){E h=choose(0,n),v=T(12);
E Q9=!Q5&&v<4?-1-T(5):11;G Jj=.70+.03*T(11);G jitter=.026+.019*T(6)+J6*.35;Ka<Je>(h,E(5+15*t),Q9,Jj,.55*jitter,J6,Q5);}}memory.clear();}Qk orbit(G Q4,E Q5){if(Q3()>=Q4)J;Jl(Qn.Q7);Zs[0].edit={};E old[N],changed[N];E counter=0;Arc backup[N];Ja(Q3()<Q4){Q=Qn;Jb(1,n);J0 anchor=Q;if(counter++%15==0)rescale(lens::style);E Xy=36;
E Xr=choose(0,n),num=0;F(E i=0;i<=n;++i){E x=Q.a[i];old[x]=Q.a[i+1];backup[x]=Zf[x][old[x]];}E duration=X(1152,Xy*15);R findRoot=[&](G time){if(!num)J Xr;if(T(6)==0&&time<.48)J choose(0,n);E h=changed[T(num)];if(!T(3))J h;E d=2+T(time>.6?8:18);J choose(U(0,h-d),X(n,h+d));};G integral=.05;F(E i=0;i<duration;i+=6){if(Q3()>=Q4)Qv;G t=G(i)/duration;G zone=0.59;
G error=(Xy-num)/G(Xy);integral=Ji(integral+.045*error,-.17,.42);G force=t<zone?Ji(integral+.18*error,-.19,.60):0.;F(E x=0;x<=n;++x)
Zf[x][old[x]]={Qb(backup[x].Qm-force),U(0.f,Qb(backup[x].Q8+force))};G J6=t<zone?0.2:.21*exp(-2.2*(t-zone)/(1.-zone));F(E j=0;j<6;++j){E h=findRoot(t);E p=T(12),r=p==0?43:p<6?18:10;if(!Q5&&p<4)r=-1-T(5);if(!Ka<Je>(h,E(7+14*t),r,.70+.03*T(11),.035+.15*J6,J6,Q5))Q0;num=0;F(E q=0;q<=n;++q)
if(old[Q.a[q]]!=Q.a[q+1])changed[num++]=q;}if(!num&&t>zone)Qv;}slice::join(anchor,Q);F(E x=0;x<=n;++x)Zf[x][old[x]]=backup[x];}}Schedule schedule(){E pins=0;G Jd=0;F(E x=1;x<=n;++x)pins+=hi[x]==lo[x];F(E j=0;j<=n;++j)
Jd+=Qc::Xd[Qn.a[j]][Qn.a[j+1]];G Zq=(n*Zu/J1)*(Jd/((n+1)*J1));G share=0.43+0.34*Ji((Zq-4.3)/4.0,0.0,1.0);if(pins*20>n)J{U(0.73,share),3};J{share,0};}}Qg relink{using J2=Jx;Qw E K=64;Qh Segment{E l,r,Jk,Qp,Y,K6,Z6;ll o,p;J2 Z9,costly;};Segment Zp[K];E Xf[N],k,length,route[K],answer[K];G mat[K][K],Jd[K][K],scale,Zi;ll Zx[K][K];
Qh Arc{E to;G regret;};Arc moves[K][K];E Jz[K],work;J2 late[N],Z2[N];J2 partner[K];Qt improved;Qk dfs(J2 Qy,E x,E at,E depth,G spent,ll Xm,ll Zn,J2 lost){if(Qy==0){G Xd=spent+Jd[x][0];if(Xd+1e-13<Zi){Zi=Xd;copy(route,route+k,answer);improved=Je;}J;}if(--work<0||(late[at]&Qy))J;G K9=spent;F(J2 rows=lost;rows;rows&=rows-1){E i=__builtin_ctzll(rows);
G K6=Jd[i][0];F(E p=0;p<Jz[i];++p){if(moves[i][p].regret>=K6)Qv;if(Qy>>moves[i][p].to&1){K6=moves[i][p].regret;Qv;}}K9+=K6;if(K9>=Zi)J;}J2 Jh=Z2[at]&Qy;F(E h=0;h<Jz[x];++h){R[y,residual]=moves[x][h];G z=spent+residual;if(z>=Zi||work<0)Qv;if(!(Jh>>y&1))Q0;V R&b=Zp[y];if(b.Z9&Qy)Q0;J2 Zg=Qy^(1ULL<<y);if(late[at+b.Y]&Zg)Q0;ll Zy=0;
F(J2 m=Zg&b.costly;m;m&=m-1)
Zy+=Zx[y][__builtin_ctzll(m)];if(Xm+Zy>Zn)Q0;z+=scale*Zy;if(z>=Zi)Q0;route[depth]=y;dfs(Zg,y,at+b.Y,depth+1,z,Xm+Zy,Zn,(lost|partner[y])&Qy);}}Qg completion{Qw E W=256;Qh State{J2 Zg;G spent;ll Xm;E x,at,Jq;};Qh Key{G Jv;E index;Qt operator<(V Key&b)V{J Jv<b.Jv;}};State front[W],nodes[W*K];Key keys[W*K];E prevState[K][W],choice[K][W];
Jy char rows[K][K],cols[K][K];G shadow=1;Qt splice=Je;G stopAt=INF;J3 J2 bit(E x){J 1ULL<<x;}J3 E K6(J2 x){J __builtin_ctzll(x);}Qk run(ll Zn,E Q5){V J2 all=~0ULL>>(63-k);G tail[K]{};ll feeTail[K]{};tail[k]=Jd[k][0];F(E y=k-1;y>0;--y){ll Zy=0;F(J2 m=Zp[y].costly&((~0ULL<<y)<<1);m;m&=m-1)
Zy+=Zx[y][K6(m)];tail[y]=tail[y+1]+scale*Zy+Jd[y][y+1];feeTail[y]=feeTail[y+1]+Zy;}R Zd=[&](E d,E f,E y,G v){if(v+1e-13>=Zi)J;Zi=v;improved=Je;F(E i=d+1;i<k;++i)answer[i]=i+1;answer[d]=y;F(E h=d;h>0;--h){answer[h-1]=choice[h][f];f=prevState[h][f];}};F(E i=0;i<=k;++i){E h=0;F(E j=0;j<=k;++j)if(j!=i)rows[i][h]=cols[i][h]=j,++h;sort(rows[i],rows[i]+k,[i](E x,E y){J Jd[i][x]<Jd[i][y];});
sort(cols[i],cols[i]+k,[i](E x,E y){J Jd[x][i]<Jd[y][i];});}front[0]={all^1,0,0,0,1,0};E Jc=1;F(E d=0;d<k;++d){if(!(d&3)&&Q3()>=stopAt)J;E K2=0;J2 suffix=all&((~0ULL<<(d+1))<<1);F(E f=0;f<Jc;++f){V R&s=front[f];J2 Zg=s.Zg;if(d==k-1){E y=K6(Zg);if(!(Z2[s.at]&Zg))Q0;G v=s.spent+Jd[s.x][y]+Jd[y][0];Zd(d,f,y,v);Q0;}J2 ready=0,unlock[K]{};F(J2 z=Zg;z;z&=z-1){E i=K6(z);
J2 r=Zp[i].Z9&Zg;if(!r)ready|=bit(i);J4 if(!(r&(r-1)))unlock[K6(r)]|=bit(i);}J2 Xq=ready&Z2[s.at];if(!Xq)Q0;G ro=0,co=0,outgoing[K],incoming[K],debt[K]{};if(shadow>0){F(J2 z=Zg;z;z&=z-1){E i=K6(z);V R*p=rows[i];Ja(!(bit(*p)&(Zg|1)))++p;E j=*p++;G a=Jd[i][j];ro+=a;outgoing[i]=a;if(Xq&bit(j)){Ja(!(bit(*p)&(Zg|1)))++p;debt[j]+=Jd[i][*p]-a;}}F(J2 z=Zg|1;z;z&=z-1){E j=K6(z);
V R*p=cols[j];Ja(!(bit(*p)&Zg))++p;co+=incoming[j]=Jd[*p][j];}if(s.spent+ro>=Zi)Q0;}F(J2 z=Xq;z;z&=z-1){E y=K6(z);G v=s.spent+Jd[s.x][y];if(v>=Zi)Q0;J2 r=Zg^bit(y);E t=s.at+Zp[y].Y;if(late[t]&r)Q0;J2 nxt=(ready|unlock[y])&r&Z2[t];if(!nxt)Q0;ll Zy=0;F(J2 m=Zp[y].costly&r;m;m&=m-1)Zy+=Zx[y][K6(m)];if(s.Xm+Zy>Zn)Q0;v+=scale*Zy;
if(splice&&r==suffix&&s.Xm+Zy+feeTail[d+2]<=Zn)
Zd(d,f,y,v+Jd[y][d+2]+tail[d+2]);G Jv=v;if(shadow>0){V R*p=rows[y];Ja(!(bit(*p)&nxt))++p;G out=ro+debt[y]-outgoing[y]+Jd[y][*p],in=co-incoming[y];if(v+U(in,out)>=Zi)Q0;Jv+=shadow*(0.78*out+0.55*in);}J4 if(v>=Zi)Q0;if(splice&&r==suffix&&y==d+1)Jv=-1;keys[K2]={Jv,K2};nodes[K2++]={r,v,s.Xm+Zy,y,t,f};}}if(!K2)Qv;E Xy=X(K2,Q5+Q5/2);if(K2>Xy)Zo(keys,keys+Xy,keys+K2);E id[W*4]{};
E Kc=0;F(E h=0;h<Xy;++h){V R&s=nodes[keys[h].index];E p=E((s.Zg^(s.x*0x9e3779b97f4a7c15ULL))*0xbf58476d1ce4e5b9ULL>>54);Ja(id[p]){R&a=keys[id[p]-1];R&b=nodes[a.index];if(s.Zg==b.Zg&&s.x==b.x){if(s.spent<b.spent)a=keys[h];Qv;}p=(p+1)&(W*4-1);}if(!id[p]){keys[Kc]=keys[h];id[p]=++Kc;}}if(Kc>Q5)Zo(keys,keys+Q5,keys+Kc);Jc=X(Q5,Kc);F(E h=0;h<Jc;++h){front[h]=nodes[keys[h].index];
prevState[d+1][h]=front[h].Jq;choice[d+1][h]=front[h].x;}}}}Qk solveRegion(V J0&s,E Ql,E X1,V E*K3,E Qf,Qt Z,E visits){length=X1-Ql+1;k=Qf;V R&a=s.a;Zp[0]={};Zp[0].Qp=Z?a[X1+1]:a[Ql-1];Zp[0].Jk=Z?a[Ql-1]:a[X1+1];Zp[0].K6=Zp[0].Z6=0;fill(Xf,Xf+n+1,0);fill(late,late+length+2,0);fill(Z2,Z2+length+2,0);F(E i=1;i<=k;++i){Segment&b=Zp[i];b={};E t=Z?k-i:i-1;b.l=K3[t];
b.r=K3[t+1]-1;b.Jk=a[Z?b.r:b.l];b.Qp=a[Z?b.l:b.r];b.Y=b.r-b.l+1;b.K6=1;b.Z6=length+1-b.Y;F(E j=b.l;j<=b.r;++j){E x=a[j];E Xw=Z?b.r-j:j-b.l;b.o+=Z?Qj[x]:Z7[x];b.p+=Z?Z7[x]:Qj[x];b.K6=U(b.K6,(Z?X1-hi[x]:lo[x]-Ql)+1-Xw);b.Z6=X(b.Z6,(Z?X1-lo[x]:hi[x]-Ql)+1-Xw);F(E y:(Z?Xj[x]:Xg[x]))
if(Xf[y]&&Xf[y]!=i)b.Z9|=1ULL<<Xf[y];Xf[x]=i;}late[b.Z6+1]|=1ULL<<i;F(E j=b.K6;j<=b.Z6;++j)Z2[j]|=1ULL<<i;}F(E j=1;j<=length+1;++j)late[j]|=late[j-1];ll old=0;F(E i=1;i<=k;++i){R&b=Zp[i];F(J2 m=b.Z9;m;m&=m-1)b.Z9|=Zp[__builtin_ctzll(m)].Z9;F(E j=1;j<i;++j){R&f=Zp[j];if((b.Z9>>j&1)||b.K6+b.Y>f.Z6)Q0;ll Zj=f.o*b.p-b.o*f.p;if(Zj>0){f.costly|=1ULL<<i;Zx[j][i]=Zj;old+=Zj;}J4 if(Zj<0){
b.costly|=1ULL<<j;Zx[i][j]=-Zj;}}}J2 downstream[K]{};if(visits<0){F(E j=1;j<=k;++j)
F(J2 m=Zp[j].Z9;m;m&=m-1)
downstream[__builtin_ctzll(m)]|=1ULL<<j;}V G invQ=1.0/U(1,s.Q7);F(E i=0;i<=k;++i){V R&b=Zp[i];F(E j=0;j<=k;++j){V R&c=Zp[j];mat[i][j]=10;if(i==j||(b.Z9>>j&1))Q0;if(visits<0&&((!i&&c.Z9)||(!j&&downstream[i])
||(downstream[i]&c.Z9)))Q0;if(j&&(i?(b.K6+b.Y>c.Z6||b.Z6+b.Y<c.K6):c.K6>1))Q0;if(!j&&b.Z6+b.Y<=length)Q0;Edge e=Z?Qz[c.Jk][b.Qp]:Qz[b.Qp][c.Jk];mat[i][j]=2e-6*e.Jg-invQ*e.J5;}}Zh Zk;R assignment=minAssignment(k+1,[](E i,E j){J mat[i][j];},&Zk);F(E j=0;j<=k;++j){E i=assignment.second[j];partner[j]=1ULL<<i;G Z4=1,col=1;F(E z=0;z<=k;++z){
if(z!=j)Z4=X(Z4,mat[i][z]-Zk.u[i]-Zk.v[z]);if(z!=i)col=X(col,mat[z][j]-Zk.u[z]-Zk.v[j]);}G X9=0.5*(Z4-col);Zk.u[i]+=X9;Zk.v[j]-=X9;}scale=1.0/Q1;Zi=scale*old;F(E i=0;i<=k;++i){F(E j=0;j<=k;++j)
Jd[i][j]=mat[i][j]-Zk.u[i]-Zk.v[j];Zi+=Jd[i][i==k?0:i+1];}if(Zi<1e-12)J;if(visits>=0)F(E i=0;i<=k;++i){Jz[i]=0;F(E j=1;j<=k;++j){if(mat[i][j]==10||Jd[i][j]>=Zi)Q0;moves[i][Jz[i]++]={j,Jd[i][j]};}sort(moves[i],moves[i]+Jz[i],[](Arc x,Arc y){J x.regret<y.regret;});}improved=Qe;work=visits;if(visits<0)completion::run(old+(Q1-s.S),-visits);J4 dfs((~0ULL>>(63-k))^1,0,1,0,0,0,old+(Q1-s.S),0);
if(!improved)J;J0 trial=s;E dst=Ql;F(E i=0;i<k;++i){V R&b=Zp[answer[Z?k-1-i:i]];F(E j=b.l;j<=b.r;++j)trial.a[dst++]=s.a[j];}trial.X5();Xa(trial);}Qk search(G Q4){F(E it=0;Q3()<Q4;++it){E K2=X(n,15+T(22));E Jo=X(n,K2+(T(2)?0:T(2*K2)));E l=1+T(n-Jo+1);E K3[K+1];K3[0]=l;K3[K2]=l+Jo;if(Jo==K2){F(E j=1;j<K2;++j)K3[j]=l+j;}J4{Qt Xh[N]{};R weak=[&](E i){
J Qc::Xd[Qn.a[i-1]][Qn.a[i]];};F(E j=1;j<K2;++j){E t;do t=l+1+T(Jo-1);Ja(Xh[t]);F(E h=0;h<3;++h){E v=l+1+T(Jo-1);if(!Xh[v]&&weak(v)>weak(t))t=v;}Xh[t]=Je;}E p=1;F(E j=l+1;j<l+Jo;++j)if(Xh[j])K3[p++]=j;}solveRegion(Qn,l,l+Jo-1,K3,K2,T(2),2200);}}Qk polish(G Q4,Qt narrow){completion::stopAt=Q4;E age[N]{},queue[N],centers=0;F(E p=1;p<=n;p+=10)queue[centers++]=p;E revisit=0;
F(E turn=0;Q3()<Q4;++turn){E idx=turn%centers;swap(queue[idx],queue[idx+T(centers-idx)]);E Xr=X(n,queue[idx]+T(10));if(revisit)Xr=revisit,revisit=0;E level=age[Xr]/4;E Q5=level>=4&&T(2)?144:level>=1&&T(3)?80:36;E kind=T(10);E K2=X(n,17+T(17));if(kind<5||level>=2)K2=X(n,25+T(20));if(kind==0&&level>0)K2=X(n,38+T(19));E Jo=K2;if(kind>=3){E room=kind>=8&&!narrow?K2*2:K2/2;Jo=X(n,K2+T(room+1));}
E l=Ji(Xr-T(Jo/2+1)-Jo/4,1,n-Jo+1);E K3[K+1];K3[0]=l;K3[K2]=l+Jo;if(Jo==K2){F(E j=1;j<K2;++j)K3[j]=l+j;}J4{R weak=[&](E p){J Qc::Xd[Qn.a[p-1]][Qn.a[p]];};E Jr[N],Qo=Jo-1;iota(Jr,Jr+Qo,l+1);F(E j=1;j<K2;++j){E t=T(Qo);F(E h=0;h<3;++h){E v=T(Qo);if(weak(Jr[v])>weak(Jr[t]))t=v;}K3[j]=Jr[t];Jr[t]=Jr[--Qo];}sort(K3+1,K3+K2);}completion::shadow=T(6)==0?0.0:1.0;
G old=bestValue;solveRegion(Qn,l,l+Jo-1,K3,K2,T(2),-Q5);if(bestValue>old){fill(age+l,age+l+Jo,0);if(T(2))revisit=T(2)?l:l+Jo-1;}J4 F(E i=l;i<l+Jo;++i)++age[i];}}}Qg J7{using Qg Qc;Qw ll big=1LL<<55;Qd<Qd<E>>Jp;E Z8[N],Xs[N],nextJob[N],Xf[N],head[N];E startDate[N],endDate[N];ll Zy[N][N],lower;bitset<N>Xo[N];Qt X7;Qt earlier(E x,E y){
J X7?Xo[x][y]:Xo[y][x];}Qt augment(E x,E Zl){F(E y=1;y<=n;++y){if(Xs[y]==Zl||!earlier(x,y))Q0;Xs[y]=Zl;if(!Z8[y]||augment(Z8[y],Zl)){Z8[y]=x;J Je;}}J Qe;}Qk cover(){F(E x=1;x<=n;++x){Xo[x]=K0[x];F(E y=1;y<=n;++y)
if(x!=y&&hi[y]<=lo[x])Xo[x].set(y);}F(E k=1;k<=n;++k)
F(E x=1;x<=n;++x)
if(Xo[x][k])Xo[x]|=Xo[k];Jp.clear();fill(Z8,Z8+n+1,0);fill(Xs,Xs+n+1,0);fill(nextJob,nextJob+n+1,0);F(E x=1;x<=n;++x)augment(x,x);F(E y=1;y<=n;++y)if(Z8[y])nextJob[Z8[y]]=y;F(E x=1;x<=n;++x)if(!Z8[x]){head[Jp.Y()]=x;Qd<E>chain;F(E y=x;y;y=nextJob[y]){Xf[y]=E(Jp.Y());chain.Qu(y);}Jp.Qu(move(chain));}}ll O(E x){J X7?Qj[x]:Z7[x];}
ll P(E x){J X7?Z7[x]:Qj[x];}ll project(V Qd<E>&a,V Qd<E>&b){E h=E(a.Y()),w=E(b.Y());X8 ll d[N][N],l[N],r[N];l[0]=r[0]=0;F(E i=0;i<h;++i)l[i+1]=l[i]+O(a[i]);F(E j=0;j<w;++j)r[j+1]=r[j]+O(b[j]);d[h][w]=0;F(E i=h;i>=0;--i){F(E j=w;j>=0;--j){if(i==h&&j==w)Q0;E x=i==h?0:a[i],y=j==w?0:b[j];E at=i+j+1;E outside=n-h-w;ll u=big,v=big;if(x&&!earlier(y,x)&&at<=endDate[x]&&at+outside>=startDate[x])
u=d[i+1][j]+r[j]*P(x);if(y&&!earlier(x,y)&&at<=endDate[y]&&at+outside>=startDate[y])
v=d[i][j+1]+l[i]*P(y);ll z=d[i][j]=X({big,u,v});if(x&&y){Zy[x][y]=u>=big?0:u-z;Zy[y][x]=v>=big?0:v-z;}}}J d[0][0];}Qk prepareChains(Qt Z){X7=Z;cover();F(E x=1;x<=n;++x){fill(Zy[x],Zy[x]+n+1,0);startDate[x]=Z?n+1-hi[x]:lo[x];endDate[x]=Z?n+1-lo[x]:hi[x];}lower=Zv;F(E i=0;i<E(Jp.Y());++i){ll Qx=0;F(E x:Jp[i]){lower+=Qx*P(x);Qx+=O(x);}F(E j=0;j<i;++j)lower+=project(Jp[i],Jp[j]);}}
ll trace(V J0&s){E Jk[N]{};copy(head,head+Jp.Y(),Jk);ll S=lower;F(E i=1;i<=n;++i){E x=s.a[X7?n+1-i:i];if(Jk[Xf[x]]!=x)J-1;F(E j=0;j<E(Jp.Y());++j)S+=Zy[x][Jk[j]];Jk[Xf[x]]=nextJob[x];}J S;}Qh Walk{array<short,N>Jk{},Jz{},deadlines{},order{};array<ll,N>pay{};Jx maskHash=0;ll Xm=0;G J8=0;};Qh Option{E Jq,x;G J8;ll Xm;Jx hash;};
Qk solve(Qt Z,E Q5,G Q4){prepareChains(Z);if(lower>Q1||trace(Qn)!=Qn.S||Q3()>=Q4)J;E Qf=E(Jp.Y());Qd<Walk>layer(Q5),Xe(Q5);R&root=layer.front();F(E i=0;i<Qf;++i){root.Jk[i]=short(head[i]);F(E j=0;j<Qf;++j)root.pay[i]+=Zy[head[i]][head[j]];}F(E x=1;x<=n;++x){++root.deadlines[endDate[x]];root.Jz[x]=short((Z?Xj[x]:Xg[x]).Y());}Qd<Option>Jr;Jr.reserve(Q5*6);
E Jc=1;E Zl[8192]{};Jx seen[8192]{};F(E t=1;t<=n;++t){if((t&7)==0&&Q3()>=Q4)J;Jr.clear();F(E z=0;z<Jc;++z){R&state=layer[z];E stop=t,Qo=0;F(;stop<=n;++stop){Qo+=1-state.deadlines[stop];if(Qo==0)Qv;}E prev=state.order[t-1],Xk=0;Option Xc[7];F(E i=0;i<Qf;++i){E x=state.Jk[i];if(!x||state.Jz[x]||t<startDate[x]||endDate[x]>stop)Q0;E a=Z?x:prev,b=Z?prev:x;if(Xd[a][b]>=1e20)Q0;
G val=state.J8+Xd[a][b]-Xu[a][b];if(Xk==6&&val>=Xc[5].J8)Q0;ll more=state.pay[i];if(lower+state.Xm+more>Q1)Q0;val+=more/G(Q1);if(t==n)val+=Z?Xd[0][x]-Xu[0][x]:Xd[x][0]-Xu[x][0];E r=Xk;Ja(r&&Xc[r-1].J8>val){Xc[r]=Xc[r-1];--r;}Xc[r]={z,x,val,state.Xm+more,state.maskHash^fingerprint[x]};Xk=X(6,Xk+1);}Jr.insert(Jr.X1(),Xc,Xc+Xk);}if(Jr.empty())J;
sort(Jr.Q6(),Jr.X1(),[](V Option&a,V Option&b){J a.J8<b.J8;});Jc=0;F(V R&v:Jr){E x=v.x;Jx key=v.hash+x*0x94d049bb133111ebULL;E slot=E(key&8191);Ja(Zl[slot]==t&&seen[slot]!=key)slot=(slot+1)&8191;if(Zl[slot]==t)Q0;Zl[slot]=t;seen[slot]=key;R&s=Xe[Jc++];s=layer[v.Jq];E idx=Xf[x],u=nextJob[x];s.Jk[idx]=short(u);ll Qm=0;F(E j=0;j<Qf;++j){E h=s.Jk[j];
s.pay[j]+=Zy[h][u]-Zy[h][x];Qm+=Zy[u][h];}s.pay[idx]=Qm;s.order[t]=short(x);s.maskHash=v.hash;s.J8=v.J8;s.Xm=v.Xm;--s.deadlines[endDate[x]];F(E y:(Z?Xg[x]:Xj[x]))--s.Jz[y];if(Jc==Q5)Qv;}layer.swap(Xe);}F(E i=0;i<Jc;++i){J0 s;F(E k=1;k<=n;++k)s.a[Z?n+1-k:k]=layer[i].order[k];s.X5();if(s.S==lower+layer[i].Xm)Xa(s);}}}Qg rescue13{using K7=Qd<E>;Qd<K7>hard;Qt valid(V J0&s){
E at[N]{};F(E i=1;i<=n;++i){E x=s.a[i];if(x<1||x>n||at[x]||i<lo[x]||i>hi[x])J Qe;F(E y:Xg[x])if(!at[y])J Qe;at[x]=i;}J Je;}Qd<K7>components(){bitset<N>reach[N],Xk;F(E i=1;i<=n;++i){E x=Qi.a[i];F(E j=lo[x];j<=hi[x];++j)reach[i].set(j);}F(E k=1;k<=n;++k)
F(E i=1;i<=n;++i)if(reach[i][k])reach[i]|=reach[k];Qd<K7>Zr;F(E i=1;i<=n;++i)if(!Xk[i]){K7 block;F(E j=i;j<=n;++j)if(reach[i][j]&&reach[j][i]){block.Qu(j);Xk.set(j);}if(block.Y()>1)Zr.Qu(move(block));}sort(Zr.Q6(),Zr.X1(),[](V K7&a,V K7&b){J a.Y()<b.Y();});J Zr;}Qt weave(V K7&Qr,E bins,E Zi,G Q4){if(Q3()>=Q4)J Qe;V R&a=Qi.a;
E label[N]{},Jm[N],at[N],Qo[N],Qq[N];E Qf=0,Xb=1;Qd<E>seq[N];bitset<N>Qy;F(E t:Qr){E x=a[t],&g=label[J7::Xf[x]];if(!g)g=bins?1+T(bins):1+Qf++;seq[g].Qu(x);Qy.set(x);}if(bins)Qf=bins;F(E j=1;j<=Qf;++j){E radix=1+E(seq[j].Y());if(Xb>Zi/radix)J Qe;Jm[j]=Xb;Xb*=radix;}if(Xb==E(Qr.Y())+1)J Je;ll outsideLen[N]{},Za[N]{};F(E t=1;t<=n;++t){
E x=a[t];at[x]=t;outsideLen[t]=outsideLen[t-1]+(Qy[x]?0:Z7[x]);Za[t]=Za[t-1]+(Qy[x]?0:Qj[x]);}F(E t:Qr){E x=a[t];Qo[x]=lo[x];Qq[x]=hi[x];F(E y:Xg[x])if(!Qy[y])Qo[x]=U(Qo[x],at[y]+1);F(E y:Xj[x])if(!Qy[y])Qq[x]=X(Qq[x],at[y]-1);}Qd<ll>dp(Xb,LLONG_MAX);Qd<short>Qp(Xb);E digit[N]{},Xk=0;ll Qx=0;dp[0]=0;F(E id=0;id+1<Xb;++id){
if(!(id&2047)&&Q3()>=Q4)J Qe;if(dp[id]!=LLONG_MAX){E t=Qr[Xk];ll l=Qx+outsideLen[t],p=Za[n]-Za[t];F(E j=1;j<=Qf;++j)if(digit[j]<E(seq[j].Y())){E x=seq[j][digit[j]];if(t<Qo[x]||t>Qq[x]||(K0[x]&Qy).any())Q0;E Xe=id+Jm[j];ll v=dp[id]+l*Qj[x]+p*Z7[x];if(v<dp[Xe])dp[Xe]=v,Qp[Xe]=short(x);}}F(E j=1;j<=Qf;++j){if(digit[j]<E(seq[j].Y())){E x=seq[j][digit[j]++];
Qy.reset(x);Qx+=Z7[x];++Xk;Qv;}F(E x:seq[j]){Qy.set(x);Qx-=Z7[x];--Xk;}digit[j]=0;}}if(dp.back()==LLONG_MAX)J Qe;J0 r=Qi;E id=Xb-1;F(R i=Qr.rbegin();i!=Qr.rend();++i){E x=r.a[*i]=Qp[id];id-=Jm[label[J7::Xf[x]]];}if(!valid(r))J Qe;r.X5();if(r.S<Qi.S)Xa(r);J Je;}Qk run(E pass,G Q4){if(Qn.S<=Q1||Q3()>=Q4)J;if(!pass){
if(!valid(Qi))J;J7::X7=Qe;J7::cover();hard.clear();F(V K7&v:components()){if(Qn.S<=Q1||Q3()>=Q4)J;if(!weave(v,0,4800000,Q4))hard.Qu(v);}}Q4=X(Q4,Q3()+0.085);F(E it=0;it<8;++it){F(V K7&v:hard){if(Qn.S<=Q1||Q3()>=Q4)J;E m=E(v.Y());if(it%2==0){weave(v,m<=165?3:2,200000,Q4);}J4{E k=X(m,13);E l=T(m-k+1);
K7 block(v.Q6()+l,v.Q6()+l+k);weave(block,0,8192,Q4);}}}}}Qg slot13{Qh Stats{E passes=0,active=0,Jc=0,Jo=0,components=0,match=0,wins=0;E arcs=0,moves=0,cycles=0,maxCycle=0,far=0,wholeOver=0,subset=0;ll maxCross=0,maxError2=0;};enum Pick{Blind,Live,Structured};Qh Options{Pick pick=Structured;E maxRounds=4096;Qt blocks=Je,subsets=Je;Jy rng=0xa3d61c91u;};Qh Unit{E at,Qo,Qq;ll out,pin,Qx,suffix;
Qt accepts(E t)V{J Qo<=t&&t<=Qq;}};Qh Xt{E g=0,r=0;ll c=0;Qk add(Xt v,E sign=1){g+=sign*v.g;r+=sign*v.r;c+=sign*v.c;}};Qh Solver{Options opt;Stats st;J0 src;E d,X2[N];ll lpre[N],ppre[N];Qd<Unit>Qr;Qd<E>Z0;G lambda=1;Jy roll(){R&x=opt.rng;x^=x<<13;x^=x>>17;x^=x<<5;J x;}Edge ports(V Unit&u,V Unit&v)V{R&a=src.a;Edge e=Qz[a[v.at-1]][a[u.at]],f=Qz[a[u.at+d-1]][a[v.at+d]];
J{e.J5+f.J5,e.Jg+f.Jg};}ll linear2(V Unit&u,V Unit&v)V{J(u.pin-v.pin)*(2*v.Qx+v.out)+
(u.out-v.out)*(2*v.suffix+v.pin);}Qt select(E round){src=Qn;d=opt.blocks?(round%6==1?2:round%6==4?3:1):1;if(n<2*d+1)J Qe;R&a=src.a;lpre[0]=ppre[0]=0;F(E t=1;t<=n;++t){E x=a[t];X2[x]=t;lpre[t]=lpre[t-1]+Z7[x];ppre[t]=ppre[t-1]+Qj[x];}E Qp=n-d+1;Qd<Unit>Jr(Qp+1);E K8[N]{},Ql[N]{};F(E t=1;t<=Qp;++t){R&b=Jr[t];b={t,1,Qp,lpre[t+d-1]-lpre[t-1],ppre[t+d-1]-ppre[t-1],lpre[t-1],ppre[n]-ppre[t+d-1]};F(E j=0;j<d;++j){
E x=a[t+j];b.Qo=U(b.Qo,lo[x]-j);b.Qq=X(b.Qq,hi[x]-j);F(E y:Xg[x])if(X2[y]<t)b.Qo=U(b.Qo,X2[y]+1-j);F(E y:Xj[x])if(X2[y]>=t+d)b.Qq=X(b.Qq,X2[y]-1-j);}Qt ok=t-b.Qo>d||b.Qq-t>d;K8[t]=K8[t-1]+ok;if(ok){++Ql[b.Qo];--Ql[b.Qq+1];}}if(!round)st.active=K8[Qp];if(K8[Qp]<2)J Qe;E f[N]{},Jw[N]{},inside=0;F(E t=1;t<=Qp;++t){inside+=Ql[t];R&b=Jr[t];Qt Jc=K8[t]!=K8[t-1];
E other=K8[b.Qq]-K8[b.Qo-1]-Jc;Qt Xc=opt.pick==Blind||(Jc&&(opt.pick==Live||(inside>=2&&other>0)));E Js=1+E(roll()%4096);if(opt.pick==Structured)Js+=round?600:4096;E J8=f[U(0,t-d-1)]+Js;f[t]=f[t-1];if(Xc&&J8>f[t]){f[t]=J8;Jw[t]=1;}}Qr.clear();E id[N]{};F(E t=Qp;t>0;){if(!Jw[t]){--t;Q0;}if(K8[t]!=K8[t-1])Qr.Qu(Jr[t]);t-=d+1;}reverse(Qr.Q6(),Qr.X1());
if(Qr.Y()<2)J Qe;F(E i=0;i<(E)Qr.Y();++i)
F(E j=0;j<d;++j)id[a[Qr[i].at+j]]=i+1;F(R&u:Qr)F(E j=0;j<d;++j){E x=a[u.at+j];F(E y:Xj[x])if(id[y]&&id[y]!=id[x]){R&v=Qr[id[y]-1];E cut=X2[x]+E(roll()%Jy(X2[y]-X2[x]));u.Qq=X(u.Qq,cut-j);v.Qo=U(v.Qo,cut+1-(X2[y]-v.at));}}J Je;}Qk assign(V Qd<E>&ids){E m=(E)ids.Y();++st.components;st.Jo=U(st.Jo,Qr[ids.back()].at-Qr[ids.front()].at);Qd<G>w(m*m,1e30);
G inv=1./U(1,src.Q7);F(E j=0;j<m;++j){R&v=Qr[ids[j]];R old=ports(v,v);F(E i=0;i<m;++i){R&u=Qr[ids[i]];if(!u.accepts(v.at))Q0;st.arcs+=(i!=j);R e=ports(u,v);w[i*m+j]=(old.J5-e.J5)*inv+2e-6*(e.Jg-old.Jg)
+lambda*linear2(u,v)*(.5/Q1);}}G u[N]{},v[N]{},Kb[N];E mate[N],Jq[N],Zw[N],visited[N];Z5(mate,m+1,-1);F(E r=0;r<m;++r){iota(Zw,Zw+m,0);Z5(Kb,m,1e31);E c=m,k=m;mate[c]=r;do{visited[m-k]=c;E x=mate[c],idx=0;V G*Z4=&w[x*m];G Jm=1e32;F(E p=0;p<k;++p){E j=Zw[p];G z=Z4[j]-u[x]-v[j];if(z<Kb[j]){Kb[j]=z;Jq[j]=c;}if(Kb[j]<Jm||(Kb[j]==Jm&&mate[j]<0))
Jm=Kb[j],idx=p;}F(E p=0;p<=m-k;++p){E j=visited[p];u[mate[j]]+=Jm;v[j]-=Jm;}F(E p=0;p<k;++p)Kb[Zw[p]]-=Jm;c=Zw[idx];Zw[idx]=Zw[--k];}Ja(mate[c]>=0);Ja(c!=m){mate[c]=mate[Jq[c]];c=Jq[c];}}F(E j=0;j<m;++j)Z0[ids[j]]=ids[mate[j]];}Qk match(){E k=(E)Qr.Y(),tin[N]{},K6[N],stack[N],top=0,tick=0,total=0;Qt on[N]{};Z0.resize(k);iota(Z0.Q6(),Z0.X1(),0);R Ze=[&](R&&self,E i)->Qk{
stack[top++]=i;on[i]=Je;K6[i]=tin[i]=++tick;F(E j=0;j<k;++j)if(Qr[i].accepts(Qr[j].at)){if(!tin[j])self(self,j),K6[i]=X(K6[i],K6[j]);J4 if(on[j])K6[i]=X(K6[i],tin[j]);}if(K6[i]!=tin[i])J;Qd<E>ids;do{E j=stack[--top];ids.Qu(j);on[j]=Qe;}Ja(ids.back()!=i);if(ids.Y()>1){sort(ids.Q6(),ids.X1());total+=(E)ids.Y();assign(ids);}};F(E i=0;i<k;++i)if(!tin[i])Ze(Ze,i);st.Jc=U(st.Jc,total);++st.match;}
Qk evaluate(){E k=(E)Qr.Y(),id[N]{},c=0;F(E i=0;i<k;++i)if(Z0[i]!=i&&!id[i]){++c;E Y=0;F(E j=i;!id[j];j=Z0[j])id[j]=c,++Y;st.maxCycle=U(st.maxCycle,Y);}if(!c){lambda=1+(lambda-1)*.5;J;}st.cycles+=c;Qd<Xt>own(c+1);Qd<ll>cross((c+1)*(c+1));R Z1=[&](E i,E j)->ll&{J cross[i*(c+1)+j];};ll dl[N]{},predicted=0;Xt all;F(E j=0;j<k;++j)if(E t=id[j]){R&v=Qr[j],&u=Qr[Z0[j]];
Edge x=ports(u,v),y=ports(v,v);dl[j]=u.out-v.out;ll dp=u.pin-v.pin;predicted+=linear2(u,v);own[t].add({x.J5-y.J5,x.Jg-y.Jg,dp*v.Qx+dl[j]*v.suffix});F(E i=0;i<j;++i)if(E h=id[i]){ll dc=dl[i]*dp;if(h==t)own[t].c+=dc;J4 Z1(h,t)+=dc,Z1(t,h)+=dc;}}F(E i=1;i<=c;++i){all.add(own[i]);F(E j=1;j<i;++j){all.c+=Z1(i,j);st.maxCross=U(st.maxCross,abs(Z1(i,j)));}}st.maxError2=U(st.maxError2,abs(predicted-2*all.c));
Qt over=src.S+all.c>Q1;st.wholeOver+=over;lambda=over?X(256.,lambda*1.6):U(1.,lambda*.82);R Qm=[&](Xt z){if(src.S+z.c>Q1||src.Q7+z.g<=0)J-1e99;J log(G(src.Q7+z.g))-2e-6*(src.Jg+z.r)
-(src.S+z.c)/G(Q1);};G top=src.Qm();Qd<char>Xh(c+1,1),Xc;Xt Zr;R Z3=[&](Xt z){G J8=Qm(z);if(J8>top+1e-14){top=J8;Xc=Xh;Zr=z;}};Z3(all);if(opt.subsets&&c>=2){if(c<=10){R walk=[&](R&&self,E i,Xt z)->Qk{if(i>c){Z3(z);J;}Xh[i]=0;self(self,i+1,z);Xh[i]=1;z.add(own[i]);F(E j=1;j<i;++j)if(Xh[j])z.c+=Z1(i,j);self(self,i+1,z);};walk(walk,1,Xt{});}J4{
F(E dir:{-1,1}){fill(Xh.Q6(),Xh.X1(),dir<0);Xt Q=dir<0?all:Xt{};Qd<Xt>inc=own;if(dir<0)F(E i=1;i<=c;++i)
F(E j=1;j<=c;++j)inc[i].c+=Z1(i,j);F(E Jm=1;Jm<c;++Jm){E Jw=0;G mx=-1e100;F(E j=1;j<=c;++j)if(Qt(Xh[j])==(dir<0)){R z=inc[j];G S=z.c/G(Q1);G w=dir*(z.g/G(U(1,src.Q7+Q.g))-2e-6*z.r-S);if(src.S+Q.c+dir*z.c>Q1)w-=1+U(0.,dir*S);if(w>mx)mx=w,Jw=j;}Xh[Jw]^=1;Q.add(inc[Jw],dir);Z3(Q);F(E j=1;j<=c;++j)inc[j].c+=dir*Z1(j,Jw);}}}}if(Xc.empty())J;
J0 r=src;F(E j=0;j<k;++j)if(id[j]&&Xc[id[j]]){E t=Qr[j].at,b=Qr[Z0[j]].at;copy_n(src.a.Q6()+b,d,r.a.Q6()+t);++st.moves;st.far=U(st.far,abs(t-b));}r.X5();if(r.S!=src.S+Zr.c||r.Q7!=src.Q7+Zr.g||r.Jg!=src.Jg+Zr.r)
J;if(r.S<=Q1&&r.Qm()>src.Qm()){Xa(r);++st.wins;st.subset+=Qt(Qf(Xc.Q6()+1,Xc.X1(),0));}}Stats run(G Q4){if(Qn.S>Q1)J st;F(E it=0;it<opt.maxRounds&&Q3()<Q4;++it){++st.passes;if(!select(it))Q0;match();evaluate();}J st;}};J3 Stats run(G Q4,Options opt={}){Solver s;s.opt=opt;J s.run(Q4);}}Qg slot13{Qh Space{E movable=0,distant=0,Jo=0;Qt sparse()V{
J 3*movable<=2*n&&distant>=2;}};J3 Space probe(V J0&r){E where[N],Qo[N],Qq[N],Qf[N]{};F(E t=1;t<=n;++t)where[r.a[t]]=t;F(E t=1;t<=n;++t){E x=r.a[t];Qo[t]=lo[x];Qq[t]=hi[x];F(E y:Xg[x])Qo[t]=U(Qo[t],where[y]+1);F(E y:Xj[x])Qq[t]=X(Qq[t],where[y]-1);Qf[t]=Qf[t-1]+(t-Qo[t]>=2||Qq[t]-t>=2);}Space f;E Jk=0,Q9=U(2,E(sqrt(n)*2));F(E t=1;t<=n;++t)if(Qf[t]!=Qf[t-1]){
E l=Qo[t],h=Qq[t];if(Qf[h]-Qf[l-1]<=1)Q0;++f.movable;if(!Jk)Jk=t;f.Jo=t-Jk;if((t-l>=Q9&&Qf[t-Q9]!=Qf[l-1])||
(h-t>=Q9&&Qf[h]!=Qf[t+Q9-1]))++f.distant;}J f;}}Qg pinDP{using I=ll;using M=Jx;J3 M bit(E i){J 1ULL<<i;}J3 E Jk(M x){J __builtin_ctzll(x);}Qh Portals{X8 Qw E H=16,L=24;Qh J2{M a[8]{};Qk flip(E i){a[i>>6]^=bit(i&63);}Qt Z3(E i)V{J(a[i>>6]>>(i&63))&1;}Qt intersects(V J2&b)V{M x=0;F(E i=0;i<8;++i)x|=a[i]&b.a[i];J x!=0;}};
Qh Node{M hash;Qb g,key;E par;int16_t Qp,runs;};Qh Link{int16_t j;uint16_t par;};bitset<N>direct[N];E*seed;G Q4;Qd<Node>Q,Xe;Qd<Link>hist;Qd<J2>Zg,rem2;E Jm,Q5;X8 Qw E Zi=H,Kout=10;E job[N],lo[N],hi[N],po[N],pp[N],o[N],p[N],K4[N],np[N],list[N][L],Xs[N],seen[N]{},version=0;J2 pre[N];M id[N];Qb Qz[N][N],X9[N][N],bonus[N],future[N][N];G mult;Qk init(){mt19937_64 T(7712345);
G den=U(1.,::Qn.Q7*.001);mult=den/Q1;job[0]=job[n+1]=0;po[0]=pp[0]=0;F(E j=1;j<=n;++j){id[j]=T();pre[j]={};E u=job[j]=seed[Jm==1?j:n+1-j];o[j]=Jm==1?Z7[u]:Qj[u];p[j]=Jm==1?Qj[u]:Z7[u];lo[j]=Jm==1?(::lo)[u]:n+1-(::hi)[u];hi[j]=Jm==1?(::hi)[u]:n+1-(::lo)[u];po[j]=po[j-1]+o[j];pp[j]=pp[j-1]+p[j];K4[j]=0;F(E i=1;i<j;++i)if(Jm==1?direct[u][job[i]]:direct[job[i]][u]){pre[j].flip(i);lo[j]=U(lo[j],lo[i]+1);K4[j]=i;}}
F(E j=n;j>=1;--j)F(E i=1;i<j;++i)
if(pre[j].Z3(i))hi[i]=X(hi[i],hi[j]-1);Qb Zz[N];R S=[&](E i,E j){if(Jm<0)swap(i,j);J Qb(2e-6*den*::Qz[job[i]][job[j]].Jg-.001*::Qz[job[i]][job[j]].J5);};F(E i=0;i<=n;++i)Zz[i]=S(i,i+1);F(E i=0;i<=n;++i)F(E j=1;j<=n+1;++j){Qz[i][j]=S(i,j)-.5f*(Zz[i]+Zz[j-1]);if(i==j||pre[i].Z3(j))Qz[i][j]=1e6f;if(i>=1&&j<=n)X9[i][j]=j<=i?0.f:Qb(mult*(I(o[j])*(pp[j-1]-pp[i-1])-I(p[j])*(po[j-1]-po[i-1])));}{E Jh[N];
F(E j=1;j<=n;++j){E nc=0;F(E k=1;k<=n;++k)if(k!=j&&k!=j+1&&lo[j]<hi[k]&&hi[j]+1>=lo[k]&&!pre[j].Z3(k))
Jh[nc++]=k;E Xc=X(18,nc);if(Xc<nc)Zo(Jh,Jh+Xc,Jh+nc,[&](E x,E y){J Qz[j][x]<Qz[j][y];});if(j!=n)Jh[Xc++]=j+1;F(E t=lo[j];t<=hi[j];++t){if(t==n){future[t][j]=Qz[j][n+1];Q0;}Qb S=19;F(E i=0;i<Xc;++i){E x=Jh[i];if(x>t&&lo[x]<=t+1)
S=X(S,Qz[j][x]+U(-6.f,X9[t+1][x]));}future[t][j]=U(S,-19.f);}}}Z5(Xs,n+1,0);}Qk propose(E Qp,E t){if(Xs[Qp]==t)J;Xs[Qp]=t;Qb Qn[L+1];E*dst=list[Qp],k=0;F(E j=t;j<=n;++j){if(lo[j]>t)Q0;Qb Qm=Qz[Qp][j]+bonus[j];if(k==Kout&&Qm>=Qn[k-1])Q0;E b=X(k,Kout-1);Ja(b>0&&Qm<Qn[b-1]){Qn[b]=Qn[b-1];dst[b]=dst[b-1];--b;}dst[b]=j;Qn[b]=Qm;if(k<Kout)++k;}np[Qp]=k;}
E pass(Qb bias,Qb lag){init();Q.resize(Q5);Xe.resize(size_t(Q5)*(Kout+H+4));hist.resize(size_t(n)*Q5);Zg.resize(Q5);rem2.resize(Q5);J2 orig{};F(E i=1;i<=n;++i)orig.flip(i);Zg[0]=orig;Q[0]={0,0,0,0,0,0};E Jc=1,Xn=0,Qp=0,par=0;Qb Qn=-1e-4f;F(E t=1;t<=n;++t){if(Q3()>=Q4)Qv;E nc=0,Xc=-1;F(E j=t;j<=n;++j){Qb Qj=X9[t][j];bonus[j]=U(-12.f,Qj)*.8f+Qb(j-t)*.025f;}
F(E i=0;i<Jc;++i)propose(Q[i].Qp,t);F(E Ql=0,X1;Ql<Jc;Ql=X1){X1=Ql+1;Ja(X1<Jc&&Q[Ql].hash==Q[X1].hash&&
!memcmp(Zg[Ql].a,Zg[X1].a,sizeof Zg[Ql].a))++X1;R&r=Zg[Ql];E Zj[2*H+1],so[2*H+1],sp[2*H+1],num=0,Xo=0;so[0]=sp[0]=0;F(E k=0;k<8;++k)F(M x=orig.a[k]^r.a[k];x;x&=x-1){if(num>=2*H)J 0;E j=64*k+Jk(x);Zj[num]=j;E s=j<t?1:-1;so[num+1]=so[num]+o[j]*s;sp[num+1]=sp[num]+p[j]*s;if(s>0&&hi[j]<=t)Xo=j;++num;}if(hi[t]==t&&r.Z3(t))Xo=t;E old=num/2,add=r.Z3(t);Zj[num]=n+2;++version;R emit=[&](E j){
if(seen[j]==version)J;seen[j]=version;if(!r.Z3(j)||lo[j]>t||hi[j]<t||pre[j].intersects(r))J;E h=old+add-(j<=t);if(h>Zi)J;E k=Ql;Qb g=Q[Ql].g+Qz[Q[Ql].Qp][j];F(E i=Ql+1;i<X1;++i){Qb v=Q[i].g+Qz[Q[i].Qp][j];if(v<g)g=v,k=i;}E at=0;Ja(Zj[at]<j)++at;g+=X9[t][j]+Qb(mult*(I(o[j])*sp[at]-I(p[j])*so[at]));M code=Q[Ql].hash^id[j];if(h==0){Qb f=g+Qz[j][t+1];if(f<Qn)Qn=f,Xn=t,Qp=j,par=k;
if(j==t)Xc=nc;}E open=Q[Ql].runs+(j>1&&r.Z3(j-1));E run=open-(j!=n&&!r.Z3(j+1));Qb key=g+bias*open+lag*h;key+=.75f*future[t][j];Xe[nc++]={code,g,key,k,int16_t(j),int16_t(run)};};if(Xo){emit(Xo);Q0;}F(E j=0;j<old;++j)emit(Zj[j]);emit(t);if(t<n)emit(t+1);F(E i=Ql;i<X1;++i){E x=Q[i].Qp;if(x<n)emit(x+1);F(E b=0;b<np[x];++b)emit(list[x][b]);}}if(!nc)Qv;if(Xc>=0)Xe[Xc].key=-1e8f;Jc=X(Q5,nc);
if(Jc<nc)Zo(Xe.Q6(),Xe.Q6()+Jc,Xe.Q6()+nc,[](R&a,R&b){J a.key<b.key;});copy_n(Xe.Q6(),Jc,Q.Q6());sort(Q.Q6(),Q.Q6()+Jc,[](R&a,R&b){J a.hash<b.hash;});F(E i=0;i<Jc;++i){R x=Q[i];hist[Q5*(t-1)+i]={x.Qp,uint16_t(x.par)};rem2[i]=Zg[x.par];rem2[i].flip(x.Qp);}orig.flip(t);Zg.swap(rem2);}if(!Xn)J 0;J0 candidate=::Qn;F(E t=Xn;t>=1;--t){
candidate.a[Jm==1?t:n+1-t]=job[Qp];if(t>1){R h=hist[Q5*(t-2)+par];par=h.par;Qp=h.j;}}if(!rescue13::valid(candidate))J 0;candidate.X5();Xa(candidate);J 1;}Qk run(G stop){F(E x=1;x<=n;++x)F(E y:Xg[x])direct[x].set(y);seed=::Qn.a.data();Q4=stop;F(E i=0;Q3()<Q4;++i){Jm=i&1?-1:1;Q5=X(8000,512*(1+i/2));Qt mild=J7::Jp.Y()<=.12*n;Qb bias=mild?14.f:24.f,lag=mild?5.5f:9.f;
if(i%4>=2)bias*=.7f,lag*=.7f;pass(bias,lag);}}};Qk retry(G X1){if(Q3()>=X1)J;R p=new Portals;p->run(X1);delete p;}}Qg slot13{J3 Qk tail(G Q4){G now=Q3();if(now>=Q4)J;G Q5=G(J7::Jp.Y())/n;G frac=Ji(0.14+1.8*U(0.,Q5-0.32),0.14,1.);G X1=Q4-(probe(Qn).sparse()?.045:0.);E pins=0;F(E x=1;x<=n;++x)pins+=lo[x]==hi[x]&&lo[x]>1&&hi[x]<n;if(pins){pinDP::retry(X1);
if(Q3()<Q4&&probe(Qn).sparse())run(Q4);J;}relink::search(now+frac*U(0.,X1-now));if(frac<1)relink::polish(X1,Q5<.17);if(Q3()<Q4&&Qn.S<=Q1&&probe(Qn).sparse())
run(Q4);J4 relink::search(Q4);}}Qg twin{Qh Arm{E cut,outer,x;Qb J8;};Arm Jk[N],second[N];Qb tile[N][N],jit[32768],J9,beta;E blocker[N],ref;E hits;Qk Qj(){ref=U(1,Q.Q7);V Qb Jg=ref*2.e-9f;F(E i=0;i<=n;++i)
F(E j=0;j<=n;++j)tile[i][j]=.001f*Qz[i][j].J5-Jg*Qz[i][j].Jg;beta=Qb(.001*ref/Q1);}J3 Qb Xv(){J J9*jit[T(32768)];}Jn<Qt Qo>
J3 E half(E t,E Q9,E Zi,Arm*out){V R&p=Q.a;R at=[&](E side){J Qo?t+1-side:t+side;};R arc=[&](E i,E j){J Qo?tile[p[at(j)]][p[at(i)]]:tile[p[at(i)]][p[at(j)]];};E Jo=X(Q9,Qo?t:n-t),room=Jo,scan=0,Qf=1;out[0]={t,t,p[at(1)],Xv()};F(E u=1;u<Jo&&u<=Zi;++u){E j=at(u),x=p[j];room=X(room,Qo?j-lo[x]:hi[x]-j);if(room==0)Qv;E split=Qo?t-u:t+u;
ll o=Qa[split]-Qa[t],h=Q2[split]-Q2[t];E Qp=X(Jo,u+room),Jw=0;Qb Z6=-1.e30f;F(E k=u+1;k<=Qp;++k){E i=at(k),v=p[i];if(Qo?i+u>hi[v]:i-u<lo[v])Qv;if(k>scan){E K9=k;if Qw(Qo){F(E y:Xj[v])if(X2[y]<=t)K9=X(K9,t+1-X2[y]);}J4{F(E y:Xg[v])if(X2[y]>t)K9=X(K9,X2[y]-t);}blocker[k]=K9;scan=k;}if(blocker[k]<=u)Qv;E X1=Qo?i-1:i;
ll S=o*(Q2[X1]-Q2[split])-h*(Qa[X1]-Qa[split]);if(!Qo)S=-S;Qb z=arc(k,1)+arc(u,k+1)-arc(k,k+1)-beta*S+Xv();if(z>Z6)Z6=z,Jw=k;}if(Jw)out[Qf++]={split,Qo?t-Jw:t+Jw,p[at(u+1)],Z6-arc(u,u+1)};}J Qf;}J3 Qk draw(E t,E r,E Zi){V R&a=Q.a;if(lo[a[t]]==t&&hi[a[t+1]]==t+1)J;E A=half<Je>(t,r,Zi,Jk);E B=half<Qe>(t,r,Zi,second);if(A+B==2)J;Qb top=-1.e30f;E ai=0,bi=0;
F(E i=0;i<A;++i){V Arm&u=Jk[i];F(E j=0;j<B;++j){V Arm&v=second[j];Qb z=u.J8+v.J8+tile[u.x][v.x];if(z>top)top=z,ai=i,bi=j;}}if(!ai&&!bi)J;R[b,l,x,lv]=Jk[ai];R[c,h,y,rv]=second[bi];R rotation=[](E i,E j,E k){J(Qa[k]-Qa[j])*(Q2[j]-Q2[i])
-(Q2[k]-Q2[j])*(Qa[j]-Qa[i]);};ll dc=rotation(l,b,t)+rotation(t,c,h);if(Q.S+dc>Q1)J;E g=0,s=0;R Zj=[&](E u,E v,E i,E j){g+=Qz[a[i]][a[j]].J5-Qz[a[u]][a[v]].J5;s+=Qz[a[i]][a[j]].Jg-Qz[a[u]][a[v]].Jg;};Zj(t,t+1,b,c+1);if(ai){Zj(l,l+1,l,b+1);Zj(b,b+1,t,l+1);}if(bi){Zj(c,c+1,c,h+1);Zj(h,h+1,h,t+1);}E*p=Q.a.data()+1;if(ai)rotate(p+l,p+b,p+t);if(bi)rotate(p+t,p+c,p+h);Q.S+=dc;Q.Q7+=g;
Q.Jg+=s;Jb(l+1,h);++hits;Xa(Q);}Qk run(G Q4){Q=Qn;Jb(1,n);F(E i=0;i<32768;++i)jit[i]=Qb(-log(-log((i+.5)/32768.)));Qj();Qt combine=J7::Jp.Y()>.15*n;if(combine)Xi::Jl(Q.Q7);E circuit=0;E spread=0;F(E i=1;i<=n;++i)spread+=hi[i]-lo[i];V G openness=spread/G(n*n);G Ql=Q3(),Xw=0;hits=0;E Xl=0;F(G now=Ql;now<Q4;now=Q3()){
G t=(now-Ql)/(Q4-Ql);if(abs(ref-Q.Q7)>.009*U(1,Q.Q7))Qj();if(Xl>=4096){G Xy=(.28+.20*openness)*exp(-3.8*t);Xw=Ji(Xw*.975+Ji(log(Xy*Xl/(hits+.1))*.11,-.11,.11),-1.3,1.);hits=Xl=0;}J9=Qb(12.5*exp(-1.9*t+Xw));F(E q=0;q<128;++q){E j=1+T(n-1),v=T(20);E r=v<5?5:v<11?11:v<16?22:v<19?40:85;draw(j,r,v>=16&&T(2)?5:r);}Xl+=128;if(combine){
if((++circuit&511)==0)Xi::Jl(Q.Q7);G J6=Ji(J9/(.001*ref*J1),.025,.62);F(E s=0;s<8;++s){E h=Xi::choose(0,n);E v=T(12),Q9=v<4?-1-T(4):v<6?19:9;G heat=J6*1.4;G Jj=.70+.03*T(11);Xi::Ka(h,3+E(8*t),Q9,Jj,.03+.14*heat,heat,0);}}}}}Qg Xi{Qk warm(G Q4){Q=Qn;Jb(1,n);Zs[0].edit={};Jl(Q.Q7);G Q6=Q3(),correction=0.;
E moved=0,done=0;Ja(Q3()<Q4){J0 Jq=Q;if(abs(Q.Q7-Qn.Q7)>.008*Q.Q7||!T(8))Jl(Q.Q7);F(E i=0;i<768;i+=8){G t=(Q3()-Q6)/(Q4-Q6);if(t>=1)Qv;if(done>=256){G goal=(.58-.13*t)*exp(-2.75*t*t);G observed=(moved+.1)/done;correction=Ji(.95*correction+Ji(log(goal/observed)*.28,-.22,.22),-.8,1.2);done=moved=0;}G J9=.36*exp(-1.93*t+correction);F(E j=0;j<8;++j){
E h=choose(0,n);E r=Ka(h,5+E(14*t),0,.70+.03*T(11),.035+.16*J9,J9,0);moved+=r>0;++done;}}slice::join(Jq,Q);}}}Qg front13{using J2=Jx;Qh State{J2 Zg;ll Zy;E Jq;};J0 solve(V J0&s,Qd<E>Qr,E Q5,Qt Z){E k=Qr.Y();if(k<2||k>63||Q5<1||Q5>128)J s;if(Z)reverse(Qr.Q6(),Qr.X1());E job[64],at[N]{},lo2[64],hi2[64];ll o[64],p[64],ext[64][64],os[N]{},ps[N]{};
J2 Z9[64]{},id[N]{},Xq[64]{},due[64]{};R pos2=[&](E i){J Z?n+1-i:i;};F(E j=0;j<k;++j){E x=job[j]=s.a[Qr[j]];id[x]=J2(1)<<j;o[j]=Z?Qj[x]:Z7[x];p[j]=Z?Z7[x]:Qj[x];}F(E i=1;i<=n;++i){E x=s.a[pos2(i)];at[x]=i;os[i]=os[i-1]+(id[x]?0:(Z?Qj[x]:Z7[x]));ps[i]=ps[i-1]+(id[x]?0:(Z?Z7[x]:Qj[x]));}F(E i=0;i<k;++i){E x=job[i];lo2[i]=Z?n+1-hi[x]:lo[x];hi2[i]=Z?n+1-lo[x]:hi[x];F(E y:(Z?Xj[x]:Xg[x])){
if(id[y])Z9[i]|=id[y];J4 lo2[i]=U(lo2[i],at[y]+1);}F(E y:(Z?Xg[x]:Xj[x]))if(!id[y])hi2[i]=X(hi2[i],at[y]-1);F(E t=0;t<k;++t){E loc=pos2(Qr[t]);ext[t][i]=p[i]*os[loc]+o[i]*(ps[n]-ps[loc]);if(lo2[i]<=loc&&loc<=hi2[i])Xq[t]|=id[x];if(t+1==k||pos2(Qr[t+1])>hi2[i])due[t]|=id[x];}}V J2 all=(J2(1)<<k)-1;Qd<State>memo((k+1)*Q5),Jr;Jr.reserve(Q5*k);memo[0]={all,0,-1};E Jc=1;Qw E Zi=1<<14;
X8 E key[Zi],Zl[Zi];X8 E Xs;F(E t=0;t<k;++t){Jr.clear();if(Xs==INT_MAX){Z5(Zl,Zi,0);Xs=0;}++Xs;F(E h=0;h<Jc;++h){R&u=memo[t*Q5+h];J2 can=u.Zg&Xq[t],must=u.Zg&due[t];if(must){if(must&(must-1))Q0;can&=must;}ll O=0,P=0,X9=0;E idx=t;F(J2 m=u.Zg;can&&m;m&=m-1,++idx){E j=__builtin_ctzll(m);J2 bit=m&-m;if((can&bit)&&!(u.Zg&Z9[j])){J2 rest=u.Zg^bit;
ll f=u.Zy+X9+o[j]*P-p[j]*O+ext[t][j]-ext[idx][j];J2 mix=rest*0x9e3779b97f4a7c15ULL;E z=E((mix^(mix>>23))>>(64-14));Ja(Zl[z]==Xs&&Jr[key[z]].Zg!=rest)z=(z+1)&(Zi-1);if(Zl[z]!=Xs){key[z]=E(Jr.Y());Zl[z]=Xs;Jr.Qu({rest,f,h});}J4 if(Jr[key[z]].Zy>f)Jr[key[z]]={rest,f,h};}can&=~bit;O+=o[j];P+=p[j];if(idx+1<k)X9+=ext[idx+1][j]-ext[idx][j];}}Jc=X(Q5,E(Jr.Y()));if(!Jc)J s;
if(Jc<E(Jr.Y()))Zo(Jr.Q6(),Jr.Q6()+Jc,Jr.X1(),[](R&a,R&b){J a.Zy<b.Zy;});copy_n(Jr.Q6(),Jc,&memo[(t+1)*Q5]);}ll dc=memo[k*Q5].Zy;if(dc>=0)J s;J0 z=s;F(E i=k,j=0;i>0;--i){R&v=memo[i*Q5+j];j=v.Jq;z.a[Qr[i-1]]=job[__builtin_ctzll(v.Zg^memo[(i-1)*Q5+j].Zg)];}z.X5();if(z.S!=s.S+dc||!rescue13::valid(z))J s;J z;}
Jn<class Dice>J0 draw(V J0&s,Dice&dice,E pass){E style=dice(6);Qd<E>Qr;F(E i=1;i<=n;++i){E x=s.a[i];if(lo[x]==hi[x])Q0;Qt border=lo[x]==i||hi[x]==i;if((style<3&&border)||(style==3&&border&&dice(3)))Q0;Qr.Qu(i);}E w=X(E(Qr.Y()),pass%4==1?58:17+dice(27));if(w<2)J s;E Ql=dice(E(Qr.Y())-w+1);J solve(s,Qd<E>(Qr.Q6()+Ql,Qr.Q6()+Ql+w),pass%5==0?96:32,(pass&1)!=0);}}
Qg front13{Qh Dice{Jy x=7781903;E operator()(E K9){x^=x<<13;x^=x>>17;x^=x<<5;J(Jx(x)*K9)>>32;}};Qk rescue(){X8 Dice generator;X8 E pass;G stop=X(Jf,Q3()+0.085);Ja(Qn.S>Q1&&Q3()<stop){J0 z=draw(Qi,generator,++pass);if(z.S<Qi.S)Xa(z);}}}Qk optimizeRoute(){G Ql=Q3(),Jo=Jf-Ql;if(Jo<0.12)J;Qc::priceArcs();
J7::solve(Qe,76,Ql+0.080*Jo);J7::solve(Je,76,Ql+0.160*Jo);G freedom=G(Qc::numArcs)/n/(n-1);G open=Ji((freedom-0.40)/0.54,0.0,1.0);Ql=Q3();Jo=Jf-Ql;if(Jo<=0)J;R Q4=[&](G f){J Ql+Jo*f;};R policy=Xi::schedule();G routeEnd=0.81-open*0.07;Qt tight=Qn.S>.984*Q1||Qi.S>.96*Q1;G mix=(tight?.58:policy.pivotShare)*routeEnd;
G X1=Q4(mix);Q=Qn;R evaluateBand=[]{J0 trajectory=Q;bandDP(Qn,5,Qe);Q=trajectory;};E pins=0;F(E i=1;i<=n;++i)pins+=lo[i]==hi[i]&&lo[i]>1&&hi[i]<n;Qt broad=open>.85&&J7::Jp.Y()>.55*n;Xi::lens::style=broad&&!policy.bridgeWidth;if(broad&&J7::Jp.Y()>.75*n&&Zb&&!tight&&!pins&&n>=96&&n*Zu<=11.5*J1){Xi::warm(Q4(.3182));Xi::orbit(Jf,0);J;}
if(!tight&&!pins)twin::run(X1);J4{Xr::run(Q4(0.49*mix),0,Ql,X1);evaluateBand();Xr::run(Q4(0.81*mix),1,Ql,X1);evaluateBand();Xr::run(X1,2,Ql,X1);}E Q5=policy.bridgeWidth;if(tight){flex=Je;Xi::tide(Q4(.956),Q5);flex=Qe;}J4 if(pins||J7::Jp.Y()<=.15*n){if(broad||Q5)Xi::campaign(Q4(routeEnd),Q5);J4 Xi::streamSearch(Q4(routeEnd),Q5);}if(!tight)Xi::orbit(Q4(Q5?.876:.948),Q5);
slot13::tail(Jf);}Qk solve(){if(n<=10){enumerate(1,0,0,Zv,accumulate(Qj+1,Qj+n+1,0LL));J;}Jf=X(4.20,0.40+0.034*n);X0=G(Q1);prepare();F(E mode=0;mode<5;++mode)
F(Qt Z:{Qe,Je})construct(Z,mode);Qt fixed=Je;F(E x=1;x<=n;++x)if(lo[x]<hi[x])fixed=Qe;if(fixed)J;if(Qn.S>Q1&&n<=20)minimumCost();if(Qn.S>Q1)bandDP(Qi,5,Je);J0 origin=Qi;F(E run=0;Qn.S>Q1&&Q3()<Jf;++run){J0 saved=Qi;if(run%3==2)Qi=origin;anneal(Qi,X(Jf,Q3()+0.20),Zu*(run%2?9:2),0,Je);if(Qn.S>Q1)bandDP(Qi,6,Je);
if(Qn.S>Q1)rescue13::run(run,Jf);if(Qn.S>Q1)front13::rescue();if(saved.S<Qi.S)Qi=saved;}if(Qn.S>Q1)J;J0 fallback=Qn;optimizeRoute();Qn.X5();if(Qn.S>Q1||!rescue13::valid(Qn)||Qn.Qm()<fallback.Qm())
Qn=fallback;}E main(){readInput();solve();V R&ans=Qn.S<=Q1?Qn:Qi;F (E i = 1; i <= n; ++i) cout << ans.a[i] << (i == n ? '\n' : ' ');J 0;}
