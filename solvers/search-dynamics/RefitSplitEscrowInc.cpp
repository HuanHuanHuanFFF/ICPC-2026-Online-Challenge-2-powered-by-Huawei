#include <functional>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <ctime>
#include <cstdint>
#include <cmath>
#include <algorithm>
#include <vector>
#include <array>
#include <bitset>
#include <numeric>
#include <cassert>
#include <memory>
#define G int
#define m0 for
#define X return
#define Y double
#define m2 min
#define Q0 continue
#define Q1 false
#define Q2 edgeScale
#define Q3 namespace
#define Q4 inline
#define Q5 while
#define Q6 count
#define Q7 vector
#define Q8 cheap
#define Q9 bool
#define Qa void
#define Qb true
#define Qc const
#define Qd auto
#define Qe next
#define Qf break
#define Qg value
#define Qi cur
#define Qk struct
#define Ql slot
#define Qm feasible
#define cc else
#define cd constexpr
#define Qr end
#define Qt width
#define Qu choices
#define Qv best
#define Qw original
#define Qy max
#define J1 before
#define J2 lower
#define J6 price
#define J8 highest
#define J9 rest
#define Ja bestVal
#define Jb constant
#define ca unsigned
#define Je pos
#define Jh sizeof
#define cb states
#define Jj release
#define Js hash
#define Jt timeout
#define Jv State
#define Jx nstate
#define X0 last
#define X1 live
#define X3 clamp
#define X4 reset
#define X5 stamp
#define X8 using
#define Xa halted
#define Xb memcpy
#define Xc rank
#define Xd pre
#define Xg arcHistory
#define Xh num
#define Xj scanned
#define Xk weight
#define Xm ready
#define Xn pick
#define Xo Group
#define Xq change
#define Xr key
#define cg memset
#define Xt move
#define Xu owner
#define Xv paid
#define Xw parent
#define Xz swap
#define Z1 augment
#define Z2 desc
#define Z3 read
#define Z4 LIMIT
#define Z8 tryIt
#define Z9 Plan
#define ci cursor
#define Zc intersects
#define Ze Never
#define ck need
#define Zm rightEnd
#define Zn shift
#define Zo uint64_t
#define Zp INF
#define Zr back
#define Zt candidate
#define Zy static
#define K1 extra
#define K2 graph
#define K3 items
#define K4 nth_element
#define K5 Mask
#define K7 side
#define Ka balance
#define Kd prepare
#define Kh cross
#define Ki degree
#define Kj fill_n
#define Kn otherPivot
#define Ko pop_back
#define Kr table
#define Ks target
#define Kt token
#define Ky cand
#define Kz fill
#define W0 goal
#define W1 oldW
#define W2 pool
#define W3 tail
#define W4 Learn
#define W5 construct
#define W8 share
#define W9 solve
#define Wa Edge
#define Wb Node
#define We beam
#define Wf bitset
#define Wg column
#define Wh copy_n
#define ce groups
#define Wl length
#define Wo radius
#define Wr Move
#define Wv float
#define Wx lost
#define V5 valid
#define Vd invB
#define Vh regret
#define Vi unique_ptr
#define jA for(int i=1;i<=n;++i)
#define jB for(int i=1;i<=m;i++)
#define jC for(int y:V[x].pre)
#define jD for(int i=0;i<=n;++i)
#define jE for(int t=1;t<=n;++t)
#define jF for(int i=1;i<=n;i++)
#define jG for(int x=1;x<=n;++x)
#define jH for(int i=0;i<q;i++)
#define jI for(int j=1;j<=n;++j)
#define jJ for(int y:V[x].suc)
#define jK for(int j=1;j<=m;j++)
#define jL for(int j=0;j<q;j++)
#define J m0(G
#define m1 V[x].
#define Z ;if(
#define m3 X Q1;
#define m4 Qi.a
#define m5 .a[i]
#define m7 a[i]
#define m8 ){if(
#define m9 G i
#define ma __builtin_ctzll(
#define mb cpu()>=Qr
#define mc cpu()
#define md i][j]
#define me i=0;i
#define mf G x
#define mg G j
#define mh }if(
#define mi V[y].
#define mj __builtin_ctz(
#define mk [N]={}
#define mn X Qb;
#define mo j=0;j
#define mp .size()
#define ms x][y]
#define cm ;++i)
#define mv Q8.c
#define mw N][N]
#define my __builtin_popcount(
#define mz V[i].
#define mA i]]
#define mB l[i]
#define mC [&](G
#define mD Q8.a
#define mE G k
#define mG 1]]
#define mH ){G
#define mJ G y
#define mK G t
#define mL rng()
#define mM ;}Qa
#define mP ck[i].has(j)){ck[i].set(j);succ[j][cnt[j]++]
#define mQ ;++j)
#define mR .begin()
#define mS ++)if(
#define mU id[i]
#define mX {G h=m2(3,(t-1)/5);K4(a,a+h,a+t,greater<G
#define mY ;}cc
#define mZ G(op[k]))*G(a>>32)-ll(G(a))*G(op[k]>>32
#define q0 .suc
#define q2 at[j]
#define q3 cc if(
#define q5 u.b=u.c=
#define q6 G a,G b,G
#define q7 .000002*
#define q8 po[a])*(pp[d]-pp[b]
#define q9 Q7<G>
#define qa ;j++)
#define qb ;Kr[j][k]=Kr[j][k&(k-1)]+(i<=n?op[i]
#define qd uni()
#define qe k=0;k
#define qf i=1;i
#define qg e.val
#define qh ][u]
#define qi Je[x]
#define qj .clear()
#define qk if(i
#define ql a[j]
#define qm .assess()
#define qn m0(Qd&e:edges)
#define qp .set(i)
#define qq {Xa=Qb;X
#define qr y=1;y<=m;y++
#define qs q.a+q.d-q.
#define qt j=1;j
#define qu i])
#define qw .has
#define qx [4][N]
#define qy G a
#define qz ;retain();
#define qA l[j]
#define qC <=n;++
#define qD ;}Q4
#define qE );}}
#define qF ix[j]
#define qG i+1
#define qH a+1
#define qI ][k]
#define qJ V[j].
#define qL Q7<I>().Xz
#define qM }[[gnu::always_inline]]Q4 Qa
#define qO j]]
#define qQ 1;if(
#define qT z.U[i]
#define qU n+1
#define qV ;++k)
#define qW .push_back(
#define qY z.J9
#define qZ t=0;t
#pragma GCC optimize("O1,no-unroll-loops")
#define z2 ;J me<
#define z6 =0;J
#define z9 ;J
#define za if(
#define zc ;Q5(
#define zf m0(mf=1;x<=n;x++
#define zh W1[m4[mA=W[m4[mA[m4[qG
#define zi __int128(
#define zk ||m1 l>i||m1 r<i)m3
#define zl =Qb;
#define zm )Z
#define zn m1 r
#define zq ;i++)
#define zr m1 l
#define zs <-l::S/2)
#define zt m0(mK=1;t<=
#define zu [i-1]
#define zv pp[b]-pp[a])-ll(po[
#define zx m0(mJ:
#define zy =ll(po[d]-po[b])*(
#define zA ;--i){
#define zB x<1||x>n||
#define zC P(b,i,s,j)
#define zD beta*Qy(-250000,m2
#define zE m0(mf:
#define zF temp*jitter(
#define zI (mf,mJ){
#define zJ mJ=mD[j]Z Xd[ms
#define zM 1LL<<
#define zN .empty()
#define zO )m3 G
#define zP long long
#define zQ Qi=Qv;X4();
#define zR m1 p
#define zS +T(k,j,t,i,s));
#define zT Cup::
#define zV .Qr()
#define zW Q7<ll>
#define zX ||Xj-m>=250000){now=mc;m=Xj
#define zY mo<=n/8 mQ J k=1;k<256 qV
#define zZ =[](m9){X D>0?
#define Qh *4);memmove(p+
X8 Q3 std;X8 ll=zP;cd G N=508;Y Z4=4.52;Q4 Y mc{X clock()*(1./CLOCKS_PER_SEC);}Q3 Input{char d[1<<16];mf=0,y=0;Q4 G b(m8 x>=y){x=0;y=(G)fread(d,1,Jh d,stdin)Z!y)X 0;}X d[x++];}ll Z3(Q9 f=Q1){G c=b()zc c<=32&&c)c=b();ll a=0;Q5(c>='0'&&c<='9'){a=a*10+c-'0';c=b();mh f){mE=1000;a*=k;if(c=='.'){c=b()zc c>='0'&&c<='9'){k/=10;a+=k*(c-'0');c=b(qE}X a;}}Zo seed=14536031621304249141ULL;Q4 uint32_t mL{seed^=seed<<7;seed^=seed>>9;X(uint32_t)seed qD G Xn(G n){X G((Zo(mL)*n)>>32)qD Y qd{X(mL+.5)*0x1p-32;}Qk Wa{G g,e;};Q4 Wa operator+(Wa a,Wa b){X{a.g+b.g,a.e+b.e}qD Wa operator-(Wa a,Wa b){X{a.g-b.g,a.e-b.e};}Qk Wb{G l,r,o,p;q9 Xd,suc;};G n,m;ll B,Cbase;Y Vd;Wb V[N];G Q;Wa E[mw;G top[N],nt;Wf<N>anc[N],Z2[N];G dl[N];Qk Z9{qy mk;ll c=0;G g=0,e=0;Qa assess(){c=Cbase;g=Q;e=0;ll o=0;jA{mf=m7;c+=o*zR;o+=m1 o;Wa s=E[a zu][x];g+=s.g;e+=s.e;}}Y Qg()Qc{X(g==0&&n>1?-60.:log((Y)Qy(g,1)))-c*Vd-q7 e;}}Qi,Qv,Q8;Y Ja=-1e60;Q9 Qm=Q1;Qa Z3(){X8 Input::Z3;n=Z3();ll L=Z3();B=Z3();Vd=1./B;jA{Q+=Z3(1);Wb&h=V[i];h.o=Z3();h.p=Z3();Cbase+=L*h.p+Z3()*h.o;}jA jI E[md.g=Z3(1);jA jI E[md.e=Z3(1);m=Z3()z9 qf<=m cm{G u=Z3(),v=Z3();V[u]q0 qW v);V[v].Xd qW u);}G A[N];jA{mz l=Z3();mz r=Z3(zm!(A[i]=(G)mz Xd mp))top[nt++]=i;}J me<n cm{mf=top[i];zr=Qy(zr,1+(G)anc[x].Q6());jJ{mi l=Qy(mi l,zr+1);anc[y]|=anc[x];anc[y][x]=Qb;if(!--A[y])top[nt++]=y;}}J i=n-1;i>=0 zA mf=top[i];zn=m2(zn,n-(G)Z2[x].Q6());jC{mi r=m2(mi r,zn-1);Z2[y]|=Z2[x];Z2[y][x]zl}++dl[zn];}}Q3 j{cd G K=32;G h[K][N],r;Qa C(){Wh(Qv.qH,n,h[r++%K]+1);}Qk Jv{Wf<N>b;G Xr,o,l,u;};Qk Cell{Y v;mf;};G link[N][K*K];Qa A(m8!Qm||n<2||Qv.g<1||r<2)X;G m=m2(r,K),w=1;Jv p[K]{},s[2][K]{};Cell a[2][K*K];a[0][0]={0.,0};s[0][0].u=1;Y c=Qv.g*Vd,e=Qv.g*.000002;zt n;t++m8!(t&63)&&mc>Z4+.08)X;Jv*I=s[1-(t&1)],*Qe=s[t&1];Cell*f=a[1-(t&1)],*g=a[t&1];G C=0,F=0 z2 m zq{mf=h[i][t];Qd&v=p[i];v.b[x]=1;v.o+=m1 o;v.Xr^=x+x*x*512;mg=0;Q5(j<C&&(Qe[j].Xr!=v.Xr||Qe[j].b!=v.b))++j;if(j<C)Q0;v.l=F;J b=0;b<w;b++){Qd&z=I[b];mJ=z.Xr^v.Xr,k=y&511 Z!k||k>n||y!=k+k*k*512)Q0;Qd q=z.b;q[k]=qQ q!=v.b)Q0;Y H=-1.e100;G L=-1;J j=z.
l;j<z.u qa{Qd u=E[f[j].x qI;Y d=f[j].v+u.g-e*u.e;if(d>H)H=d,L=j;}link[t][F]=(L<<9)|k;g[F++]={H-c*(ll(z.o)*V[k].p),k};}v.u=F;Qe[C++]=v;}w=C;}Qd&z=s[n&1][0];Qd*f=a[n&1];mf=z.l;J i=x+1;i<z.u;i mS f[i].v>f[x].v)x=i;Z9 D=Qv;J i=n;i;i--mH k=link[i][x];D m5=k&511;x=k>>9;}D qm;if(D.c<=B&&D.Qg()>Ja+1.e-14)Qv=D,Ja=D.Qg(qE Qa retain(m8 Qi.c<mv)Q8=Qi;if(Qi.c<=B){Y v=Qi.Qg(zm v>Ja){Qm=Qb;Qv=Qi;Ja=v;j::C(qE}Q3 Density{Qk Arc{G u,b;ll flow;};Qk Cut{Q7<Arc>c[N+2];G b[N+2],f[N+2],q[N+2];Zy cd G S=0,T=N;Qa e(mf,mJ,ll A){c[x]qW{y,G(c[y]mp),A});c[y]qW{x,G(c[x]mp)-1,0});}Q9 bfs(){cg(b,0,Jh b);b[0]=1;q[0]=0;G h=0,t=1;Q5(h<t){mf=q[h++];m0(Qd&a:c[x])if(a.flow>0&&!b[a.u])b[a.u]=b[x]+1,q[t++]=a.u;}X b[T];}ll d(mf,ll A m8 x==T)X A;J&k=f[x];k<(G)c[x]mp qV{Arc&a=c[x qI;if(a.flow>0&&b[a.u]==b[x]+1){ll z=d(a.u,m2(A,a.flow)zm z>0){a.flow-=z;c[a.u][a.b].flow+=z;X z;}}}b[x]=0;X 0 mM run(){Q5(bfs()){cg(f,0,Jh f)zc d(S,zM 60)>0){}}}};Cut d;G mark[N],c;Y j[N];Qa e(Qc q9&s){ll O=0,P=0;++c;zE s)O+=m1 o,P+=zR,mark[x]=c,d.c[x]qj;if(s mp>1){d.c[0]qj;d.c[N]qj;zE s){ll z=zR*O-m1 o*P;if(z>0)d.e(0,x,z);q3 z<0)d.e(x,N,-z);jC if(mark[y]==c)d.e(x,y,zM 58);}d.run();q9 a,b;zE s)(d.b[x]?a:b)qW x)Z!a zN&&!b zN){e(a);e(b);X;}}Y f=5.*P/(O+5.*P);zE s)j[x]=f mM compute(){q9 A(n);iota(A mR,A zV,1);e(A qE Q9 tile(G l,G r,Y B){mE=r-l+qQ k<2||k>20 zO C mk,E[21]={},D[21]={};qy[21]z2 k cm{mf=m4[l+i];m7=x;C[x]=1<<i;}J me<k cm{mf=m7;jC E[i]|=C[y]z9 mo<k mQ if(l+j>=zr&&l+j<=zn)D[j]|=1<<i;}Qc G L=1<<k;cd ll A=zM 61;Zy ll f[1<<20];Zy G poff[1<<20];Zy ca char from[1<<20];Kz(f+1,f+L,A);f[0]=0;poff[0]z6 s=0;s<L-1;++s)if(f[s]!=A m8(s&8191)==0&&mc>B zO v=D[my s)]&~s;Q5(v){mg=mj v);v&=v-qQ E[j]&~s)Q0;mK=s|(1<<j);Wb&h=V[ql];ll g=f[s]+ll(poff[s])*h.p;if(g<f[t]){f[t]=g;poff[t]=poff[s]+h.o;from[t]=j;}}mh f[L-1]==A zO z=L-1;J i=r;i>=l zA mg=from[z];z^=1<<j;m4[i]=ql;}mn}Qa tiled(Y B){G A=0,l=1;J qf<=n&&mc<B cm{A=Qy(A,V[m4[mA
.r)Z A==i){tile(l,i,B);l=qG;}}Qi qm qz}Q3 Block{X8 Bits=Wf<N>;X8 U=Zo;Qk Lot{U e[8]{},h=0;G c[N],b[N],f=0,ci=0,Xc=0;Qa open(){c[0]=1;jE{c[t]=t+1;b[t]=t-1;G q=t>>6;e[q]|=U(1)<<(t&63);h|=U(1)<<q;}b[qU]=n mM l(mf){G q=x>>6;U A=e[q]&(~U(0)<<(x&63)zm!A){U B=h&(~U(0)<<(q+1)zm!B){f=qU;X;}q=ma B);A=e[q];}mg=q*64+ma A);e[q]^=A&-A Z!e[q])h^=U(1)<<q;f=Qy(f,j)Z j<=ci){--Xc;if(j==ci)ci=b[j];}c[b[qO=c[j];b[c[qO=b[j];}G start(G d m8 d<=0)X 1;Q5(Xc<d)++Xc,ci=c[ci]zc Xc>d)--Xc,ci=b[ci];X ci+1;}};Bits support(Qc G*I,mE m8 k<1||k>n)X{};G l=1,r=qU-k;Bits E,C,A z2 k cm{mf=I[i]Z E[x]||C[x])X{};l=Qy(l,zr-i);r=m2(r,zn-i)Z l>r)X{};E.set(x);C|=anc[x];A|=Z2[x];}C&=~E;A&=~E Z(C&A).any())X{};G D[N]{},F[N]{};jA za!E[i]m8 C[i])l=Qy(l,mz l+1)Z A[i])r=m2(r,mz r-k);G d=C[i]?1:mz r;F[i]=D[d];D[d]=i;mh l>r)X{};Lot p;p.open();G m=0,B[N]{}z9 b=1;b qC b){J j=D[b];j;j=F[j]){p.l(A[j]?qU:qJ l);++m;}G h=b-k+qQ!m||p.f<h)Q0;G lo=p.start(h-m),hi=m2(b+1,p.f);assert(lo>=1&&lo<=hi);++B[lo];--B[hi+1];}Bits H;m0(mK=1,v=0;t<=r;++t){v+=B[t]Z!v&&t>=l)H.set(t);}X H;}}Q3 Frame{cd G K=20;X8 U=ca;G left[N],m[N],Vh[mw,order[N][K],pred[N][K],Ql[N],e[N];ll A,arcs,cuts;G d;Q9 tighten(Y B){jA{if(!(i&31)&&mc>B)m3 Qd A=Block::support(&i,1)Z A.none()zO a=1,b=n zc!A[a])++a zc!A[b])--b;left[i]=a;m[i]=b;}Kz(dl,dl+qU,0);jA{mz l=left[i];mz r=m[i];++dl[m[mA;}mn}ll tab[K][2][1024];Q4 ll at(G s,G c,mg){X Vh[order[s][c]][order[s][j]];}Q9 W9(Y g){d=0;G id mk,T mk,S=0;Kz(Ql,Ql+qU,0);Kz(e,e+qU,0);jE{jG if(zr==t){G h=mj~U(S)zm h==K){d=K+1;m3}d=Qy(d,h+1);id[x]=h;S|=1<<h;J j=t;j<=zn mQ order[j][h]=x;e[zn]|=1<<h;}Ql[t]=S;S^=e[t];mh mc>g||!d)m3 ll O=Cbase;jA J qt<i mQ{G u=mz o*qJ p,v=qJ o*mz p;G W=(Z2[md||mz r<=qJ l)?u:(Z2[j][i]||qJ r<=mz l)?v:m2(u,v);O+=W;Vh[md=Qy(0,u-W);Vh[j][i]=Qy(0,v-W);mh O>B)m3 Qc G M=1<<d,Q=d/2,lo=1<<Q,hi=M>>Q;G E[K+1]={},P=0,m=0;q9 w(M)z9 mo<M mQ w[j]=E[my j)]++;jE{m+=my e[t]);T[t]=P;P+=E[t-m];mh mc>g)m3 cd ll k=zM 61;Q7<ca char>H(P);zW D[]={zW(M,
k),zW(M,k)};q9 I[2];D[0][0]=O;I[0]qW 0);jE{if(mc>g zO a=(t-1)&1,b=1-a;I[b]qj;ll F[K]z9 h=0;h<d;++h)if(Ql[t]>>h&1){mf=order[t][h],q=0;jC if(mi r>=t)q|=1<<id[y];pred[t][h]=q;ll z=0;jI if(qJ r>=t)z+=Vh[x][j];F[h]=z;J qt<lo mQ tab[h][0][j]=tab[h][0][j&(j-1)]+at(t,h,mj j))z9 qt<hi mQ tab[h][1][j]=tab[h][1][j&(j-1)]+at(t,h,Q+mj j));}J s:I[a]m8!(++A&8191)&&mc>g)m3 ll Qg=D[a][s];D[a][s]=k;G C=Ql[t]&~s,R=C&e[t]Z R m8 R&(R-1))Q0;C=R;}Q5(C){G h=mj C);C&=C-qQ pred[t][h]&~s)Q0;G L=(s|(1<<h))&~e[t];++arcs;ll v=Qg+F[h]-tab[h][0][s&(lo-1)]-tab[h][1][s>>Q]Z v>B){++cuts;Q0;mh v>=D[b][L])Q0;if(D[b][L]==k)I[b]qW L);D[b][L]=v;H[T[t]+w[L]]=h;}mh I[b]zN)m3}Z9 q=Qi;G s z6 i=n;i zA G h=H[T[i]+w[s]];q m5=order[i][h];s=(s|e[qu^(1<<h);}q qm;if(s||q.c!=D[n&1][0]||q.c>B zO f mk;jA{mf=q m5 Z!x||x>n||f[x]zk jC za!f[y])m3 f[x]=i;}Qi=q qz mn}Qa l(Y A m8!tighten(A))X;Qi=Q8;tiled(A)Z!Qm)W9(A qE Y priority[N];Qa W5(Y B,Q9 H=Q1){G C[N],E mk;Y D[N];ll O[N],P[N]z9 i=n-1;i>=0 zA mf=top[i];O[x]=m1 o;P[x]=zR;C[x]=m1 Xd mp;Qd&s=V[x]q0;if(s mp>1)sort(s mR,s zV,mC i,mg){X O[i]*P[j]<O[j]*P[i];});zx s)if(mi Xd mp==1&&O[x]*P[y]>O[y]*P[x]){O[x]+=O[y];P[x]+=P[y];}priority[x]=D[x]=5.*P[x]/(O[x]+5.*P[x])+B*(qd-.5)Z H)D[x]=Density::j[x]+B*(qd-.5);E[x]=dl[x];}jE{G A=t,q=0;Q5(A<n&&(q+=E[A])<A-t+1)++A;Y F=-1.e80;mf=0;jI za!C[j]&&qJ l<=t&&qJ r<=A&&D[j]>F){x=j;F=D[j];}assert(x);m4[t]=x;C[x]=-1;--E[zn];jJ--C[y];}Qi qm qz}G ix[N],po[N],pp[N],d[N],Zm[N];G sl[N],sr[N];Wa Wx[N];G tmp[N];Q4 G le(mf){G v=d[x]Z v)X v;v=zr;jC v=Qy(v,ix[y]+1);X d[x]=v qD G ri(mf){G v=Zm[x]Z v)X v;v=zn;jJ v=m2(v,ix[y]-1);X Zm[x]=v qD Qa t(G l,G r,Q9 A=Q1){G*a=m4;J i=l;i<=r cm{mf=m7;Wb&h=V[x];ix[x]=i;po[i]=po zu+h.o;pp[i]=pp zu+h.p;sl[i]=i-h.l;sr[i]=h.r-i;Wx zu=E[a zu][x]Z!A){J u:h.Xd)Zm[u]z6 u:h q0)d[u]=0;}}Wx[r]=E[a[r]][a[r+1]]mM X4(){cg(d,0,Jh d);cg(Zm,0,Jh Zm);t(1,n,Qb)qD Q9 Zn(G b,G c,G d m8!d)mn G*z=d>0?sr:sl;G h=abs(d)
z9 j=b+1;j<=c mQ if(z[j]<h)m3 mn}Q4 Q9 fwd(q6 d m8 b==qH)X ri(m4[b])>=d;J i=b;i>a zA if(sr[i]<d-b)m3 J j:V[m4[i]]q0)if(qF>b&&qF<=d)m3}mn}Q4 Q9 rev(qy,G c,G d m8 c+1==d)X le(m4[d])<=qH;J i=c+1;i<=d cm{if(sl[i]<c-a)m3 J j:V[m4[mA.Xd)if(qF>a&&qF<=c)m3}mn}Qk Wr{qy,b,c,d;ll h;Wa dx;Q4 Q9 ok()Qc{if(b==c m8 b-a<=d-c)X fwd(a,b,d)&&Zn(c,d,a-b);X rev(a,c,d)&&Zn(a,b,d-c);}X fwd(a,b,d)&&rev(a,c,d)&&Zn(b,c,d-c-(b-a))qD Qa e(mH*p=m4;if(b==c){dx=E[p[a]][p[b+mG+E[p[b]][p[d+mG+E[p[d]][p[qH]]-Wx[a]-Wx[b]-Wx[d];h zy zv b]-q8)mY{dx=E[p[a]][p[c+mG+E[p[d]][p[b+mG+E[p[c]][p[qH]]+E[p[b]][p[d+mG-Wx[a]-Wx[b]-Wx[c]-Wx[d];h zy zv b]-q8)+ll(po[d]-po[c])*(pp[c]-pp[b])-ll(po[c]-po[b])*(pp[d]-pp[c]qE Q4 Qa f(mH*p=m4;mf=b-a,y=c-b,z=d-c Z!y m8 x<=z){Xb(tmp,p+qH,x Qh qH,p+b+1,z*4);Xb(p+a+z+1,tmp,x*4)mY{Xb(tmp,p+b+1,z Qh a+z+1,p+qH,x*4);Xb(p+qH,tmp,z*4 qE q3 x==z){J qf<=x cm Xz(p[a+i],p[c+i])mY{Xb(tmp,p+qH,x*4);Xb(tmp+x,p+c+1,z Qh a+z+1,p+b+1,y*4);Xb(p+qH,tmp+x,z*4);Xb(p+c+z-x+1,tmp,x*4);}Qi.g+=dx.g;Qi.e+=dx.e;Qi.c+=h;if(y&&x==z){G u=po[b],v=pp[b];t(qH,b);u=po[b]-u;v=pp[b]-v;J k=b+1;k<=c qV{po[k]+=u;pp[k]+=v;}t(c+1,d)mY t(qH,d qE;Y Q2=1;G topK[N],nbr[mw;Qa lists(Y B){Y s=0,C=0;G A=0;jA{Qd h=mC j){X E[md.g-B*q7 E[md.e;};mK=0;jI qk!=j&&!anc[md&&mz l+1<=qJ r&&qJ l<=mz r+1 m8 Z2[md&&(Z2[i]&anc[j]).any())Q0;nbr[i][t++]=j;s+=h(j);C+=h(j)*h(j);++A;}sort(nbr[i],nbr[i]+t,[&]zI X h(x)>h(y);});topK[i]=t;mh A)Q2=Qy(50.,sqrt(Qy(0.,C/A-(s/A)*(s/A))))qD G e(G h){mK=mL&7;if(t<2)X h;if(t<5)X m2(h,12)Z t==5)X m2(h,4);X 1+Xn(h)qD G Wl(){X 1+mj(mL&0x3fff)|0x4000)qD Q9 suggest(Wr&u,G A){m9=1+Xn(n),x=m4[i]Z A<4){Q9 B=mL&1;G h=B?ri(x)-i:i-le(x)Z h<1 zO j=1+Xn(e(h)zm B){u.a=i-1;q5 i;u.d=i+j mY{u.a=i-j-1;q5 i-1;u.d=i;mh A>=2&&j>1 m8 B)u.c=u.d-1;cc u.b=u.qH;}}q3 A<8){qk==n zO j=qG+Xn(e(n-i));u.a=i-1;u.d=j;if(A<6 m8 mL&1)u.c=u.b=m2(i+Wl()-1,j-1);cc q5 Qy(i,j-Wl())mY{G l=Wl(),r=(mL&1)?l:Wl(zm l+r>j-qG)m3 u.b=u.a+l;u.c=u.d-r;}}cc{mE=topK[x]Z!k zO v=nbr[x]
[Xn(m2(k,8+Xn(48)))];mg=ix[v];qk+1==j zO t=Wl(zm qG<j m8 mL&1){u.a=i;q5 j-1;u.d=m2(n,j+t-1)mY{u.a=Qy(0,i-t);q5 i;u.d=j-1;}}cc{u.a=j-1;u.d=i;q5(mL&1)?m2(i-1,j+t-1):Qy(j,i-t qE mn}Y logt[65536];Qa anneal(Y D,Y H,Q9 A m8!(H>D))X;Y C=A?2.5e8:Q2*.65;Y E=A?4e4:Q2*.038;J I=0;;++I){Y f=(mc-D)/(H-D)Z!(f<1.))Qf;Y T=C*pow(E/C,f)z9 qe<4096 qV{Wr v Z!suggest(v,Xn(A?8:12))||!v.ok())Q0;v.e(zm!A&&Qi.c+v.h>B)Q0;Y F=A?-Y(v.h):v.dx.g-Qy(Qi.g,1000)*(q7 v.dx.e+v.h*Vd)Z F<0&&F<T*logt[mL&65535])Q0;v.f()qz if(A&&Qm)X;}}}alignas(64)G W[mw,W1[N];Y J6;Q3 Mast{mg[N],hi[N],m[N],e[mw;ll h[mw;Qa f(){zf){qy=0,b=0;ll z=0;jF qk!=x){G c=mz o*zR,d=m1 o*mz p;if(anc[x][i]||mz r<=zr){++a;}q3!Z2[x][i]&&zn>mz l){e[x][b++]=c-d;z+=Qy(0,d-c qE m[x]=a;j[x]=Qy(a,zr-1);hi[x]=m2(a+b,zn-1);sort(e[x],e[x]+b);h[x][a]=z;J qZ<b;t++)h[x][a+t+1]=h[x][a+t]+e[x][t];}}ll cone zI qy=Qy(j[x],j[y]-1),b=m2(hi[x],hi[y]-1)Z a>b)X zM 55;Q5(a<b){mK=(a+b)/2;if(e[x][t-m[x]]+e[y][t+1-m[y]]<0)a=t+1;cc b=t;}G d=Z2[ms||zn<=mi l?0:Qy(0,m1 o*mi p-mi o*zR);X Qy<ll>(d,h[x][a]+h[y][qH]-d qE Zo fin[N],fout[N];G wk[mw;Qa initW(){jG jJ{fin[y]|=1ull<<(x&63);fout[x]|=1ull<<(y&63);}J6=Qy(Qi.g,1);G u mk,v mk;Zy Q9 good[mw;jG J qZ<topK[x];++t)good[x][nbr[x][t]]zl m0(mf=0;x qC x)m0(mJ=0;y qC y)W[ms=E[ms.g-lround(q7 J6*E[ms.e);Mast::f();zf)J mo<topK[x]qa{mJ=nbr[x][j];wk[ms=lround(m2(Q2*.47,Mast::cone(x,y)*(J6*Vd*.22)));W[ms-=wk[ms;}J A=0;A<3;++A){jG{qy[N],t z6 y=1;y qC y)if(good[ms)a[t++]=W[ms-v[y]Z t)mX>());u[x]=a[h];}}m0(mJ=1;y qC y){qy[N],t=0;jG if(good[ms)a[t++]=W[ms-u[x]Z t)mX>());v[y]=a[h];}}}u[0]=-accumulate(v+1,v+qU,0)/n;v[0]=-accumulate(u+1,u+qU,0)/n;m0(mf=0;x qC x)m0(mJ=0;y qC y)W[ms-=u[x]+v[y]-wk[ms;}alignas(64)Wv noise[8192];Q4 Y jitter(){uint32_t u=mL,j=u&4095;if(j==4095)j=4096+((u>>12)&4095);X noise[j];}zP chains,steps,Xj;mJ[11][N],maxspan=760,swapprob=97,full=1;Qa initSpan(){J h=0;h<=10;++h)jG y[h][x]=h==10?n:m2(n,2+G(maxspan*(.22+h*.17)/x));}G arcMode=1,arcGate=645,Xg=0,arcExact=5;Y arcMin=.16,arcMax=.395;Qk Arm{G b[N],Qe[N],c[N],ok[N];}armF,armR;Q3 h{G mode=7,b=99,f=3;Y Xk=.85,minimum=.10,h=0.,ceiling
=.95;Qk Hold{G Q6=0,x[3],y[3];G Je(mg=0)Qc{X j>=Q6?-1:ix[x[qO;}G debt(mg=0)Qc{X j>=Q6?0:Qy(0,-W[x[qO[y[qO);}Y b()Qc{Qd v=mC i){X X3(debt(i)-minimum*Q2,0.,ceiling*Q2);};X Xk*v(0);}Q9 apply(Qc Wr&q,G&p){G*a=m4;G r[7],m=0,B=-1;Qd C=mC j){X W1[ql];}z2 Q6 cm{G z=ix[x[mA;if(a[z+1]==y[qu{r[m++]=z;if(B<0)B=z;}}Q9 A=B>=0&&C(B)+h*Q2<m2(0,C(p)zm A){p=B;}r[m++]=q.a;r[m++]=q.d;r[m++]=qs b;if(q.b!=q.c)r[m++]=qs c;Q6=0 z2 m cm{G z=r[i],v=C(z)Z z==p||v>=-minimum*Q2)Q0;mg=Q6;if(j==f&&W1[x[j-mG<=v)Q0;if(j==f)--j;cc++Q6;Q5(j&&W1[x[j-mG>v){x[j]=x[j-1];y[j]=y[j-1];--j;}x[j]=a[z];y[j]=a[z+1];}X A;}};}Q3 l{cd G S=1<<23;G f,l[2]={51,51},Ka[2];Y toll[2]={.30,.08};Q4 G h(mf){X(S/2-x)>>23 qD G n(m9){X i!=f qD mg(G&a,G&b,G&c,G&d,G m){G r=h(m),A=n(r)Z!Ka[A])X-qQ(a==m)+(b==m)+(c==m)+(d==m)>1)X-1;r*=S;a+=m==a?r:0;b+=m==b?r:0;c+=m==c?r:0;d+=m==d?r:0;X A;}Qk Entry{G*b,J1;};Qk Book{Entry a[512];G c=0;Qa mark(G&x,G d){a[c++]={&x,x};x+=d mM f(G b=0){Q5(c>b){Qd[p,v]=a[--c];*p=v;}}Qa post(G&x m8 x<-S/2){G r=h(x),k=n(r);mark(x,r*S);mark(Ka[k],-1 qE};}Qk Repair{G f[3],g[3],Q;Y K1=0.,C=0.,low,S;Q9 L;Qa R(Qc h::Hold&A,Q9 B,mE=0){Q=A.Q6 z2 3 cm{f[i]=A.Je(i);g[i]=m2(250000,A.debt(i));}L=(h::mode&2)&&(h::b<0?Q||k<-1-h::b:k<h::b);C=B?h::Xk:0.;low=h::minimum*Q2;S=h::ceiling*Q2;K1=beta*Qy(g[0]+C*X3(g[1]-low,0.,S),C*S)+.01 qD Y add(q6 c,G d,mf,mJ,G z,mK=0){G A[2]={},s=0 z2 Q&&s<2 cm{G h=f[i]Z h!=a&&h!=b&&h!=c&&h!=d)A[s++]=g[i];}mg=m2(x,y),k=m2(z,t),l=Qy(j,k),m=m2(Qy(x,y),Qy(z,t));G B=X3(-m2(j,k),0,250000),D=X3(-m2(l,m),0,250000);G p=Qy({D,m2(A[0],B),A[1]});X beta*(Qy(0,A[0]-B)+C*X3(p-low,0.,S));}G e;Y beta,temp,coeff;Y J8,q;Wr Xt,D;G H,E;Q4 Qa offer(Y h,q6 c,G d,G A m8 h>J8){q=J8;D=Xt;E=H;J8=h;Xt.a=a;Xt.b=b;Xt.c=c;Xt.d=d;H=A mY{q=h;D.a=a;D.b=b;D.c=c;D.d=d;E=A;}}[[gnu::noinline]]Qa T(Y h,q6 c,G d,mf,mJ,G z,mK,G w m8 L m8 h<=q-beta*(Qy(0,g[0]-X3(-w,0,250000))+C*S)-.01)X;h+=add(a,b,c,d,x,y,z,t);mh h>q)offer(h,a,b,c,d,b
==c?w==x?a:w==y?d:a+d-b:w==x?a:w==y?b:w==z?c:d);qM Z8(q6 d){++Xj;G*p=m4;mf=W[p[a]][p[b+mG,y=W[p[b]][p[d+mG,z=W[p[d]][p[qH]];G A=m2(x,m2(y,z)),C=-qQ A zs{G D=0;C=l::j(x,y,z,D,A);A=m2(x,m2(y,z)zm C<0||A zs X;}ll E zy zv b]-q8)Z Qi.c+E>B)X;Y h=x+y+z-W1[p[a]]-W1[p[b]]-W1[p[d]]-zD(0,A))-coeff*E+zF)Z C>=0)h-=l::toll[C]*Q2;if(h>q-K1)T(h,a,b,b,d,x,y,z,0,A);qM O(m9,mg){++Xj;G*p=m4;mf=W[p zu][p[qO,y=W[p[qO[p[qG]];G z=W[p[j-mG[p[mA,t=W[p[mA[p[j+mG;G A=m2(m2(x,y),m2(z,t)),C=-qQ A zs{C=l::j(x,y,z,t,A);A=m2(m2(x,y),m2(z,t)zm C<0||A zs X;}ll D=ll(po[j]-po[qu*(pp[j-1]-pp zu)-ll(pp[j]-pp[qu*(po[j-1]-po zu)Z Qi.c+D>B)X;Y h=x+y+z+t-W1[p zu]-W1[p[mA-W1[p[j-mG-W1[p[qO-zD(0,A))-coeff*D+zF)Z C>=0)h-=l::toll[C]*Q2;if(h>q-K1)T(h,i-1,i,j-1,j,x,y,z,t,A);}template<G K7>Q4 G flank(Arm&f,Qc G*Q,G d){Qc mf=K7>0?e:n-e,B=n-x;G*p=m4;G O[N],C[N],D[N],g[N];G L=n,I=n,R=n;zt B;++t){m9=x+t,j=K7>0?i:qU-i;qy=K7>0?i:n-i,b=e;G U=K7>0?W[p[b]][p[qH]]:W[p[a]][p[b+mG;G T=K7>0?W[p[a]][p[b+mG:W[p[b]][p[qH]];f.ok[t]=U-(W1[p[a]]/2)>=d;g[t]=T-(W1[p[a]]/2)>=d;G M=K7>0?sl[j]:sr[j],S=K7>0?sr[j]:sl[j];O[t]=L=m2(L,S);f.b[t]=I=m2(I,M);G z=M;zx(K7>0?V[p[qO.Xd:V[p[j]]q0)mH s=(K7>0?ix[y]:qU-ix[y])-x;if(s>0)z=m2(z,s-1);q3 K7<0)R=m2(R,-s);}C[t]=z;if(K7<0)f.c[t]=m2(R,I);}G E=0,P=B+1,K=B+1,F=0;G A[N]z9 t=B;t>=1;--t){f.Qe[t]=K;if(f.ok[t])K=t;A[t]=P;if(g[t])P=t;}f.Qe[0]=K;m0(mK=B-1;t>=1;--t m8 C[t+1]<t)D[E++]=t+1;Q5(E&&C[D[E-mG>=t)--E;G H=m2(t+m2(O[t],Q[t]),E?D[E-1]-1:B);F+=H-t;if(f.ok[t]m8 K7>0)J u=t+1;u<=H;++u)Z8(e,e+t,e+u);cc J u=t+1;u<=H;++u)Z8(e-u,e-t,e)mY{if(K7>0)J u=A[t];u<=H;u=A[u])Z8(e,e+t,e+u);cc J u=A[t];u<=H;u=A[u])Z8(e-u,e-t,e qE X F qD Qa P(Qc G*C){G E=G(-Q2*(arcMin+qd*(arcMax-arcMin)));G B=flank<1>(armF,C,E);B+=flank<-1>(armR,C,E);G A=n-e;zt e;++t){A=m2(A,armR.c[t])zc A&&armF.b[A]<t)--A Z!A)Qf;G D=m2(C[t]
,A);B+=D;if(armR.ok[t]){J u=1;u<=D;++u)Z8(e-t,e,e+u)mY J u=armF.Qe[0];u<=D;u=armF.Qe[u])Z8(e-t,e,e+u);}Xg=(Xg*15+B)/16 mM scan(){q=J8=-1e100;Qc G*B=y[Xn(1000)<full?10:Xn(10)];Qc mf=e;G*p=m4;if(Xn(100)<swapprob){J i=Qy(1,x);i<=m2(x+1,n)cm{G l=le(p[qu,r=ri(p[qu;J j=l;j<=r mQ{if(j<i-1 m8 ri(p[j])<i)Q0;O(j,i);mh j>qG m8 le(p[j])>i)Q0;O(i,j qE}mh arcMode==2||(arcMode&&Xg>=arcGate&&Xn(100)>=arcExact)){P(B);X;}ll F=Xj;G A=n;Zo C z6 b=x+1;b<n;++b){C|=1ull<<(p[b]&63);A=m2(A,sr[b]zm!A)Qf;G E=m2(b+m2(A,B[b-x]),n)Z le(p[b+1])>x+1)Q0;Z8(x,b,b+1)z9 d=b+2;d<=E;++d m8 sl[d]<b-x)Qf;Q9 D=Q1;if(C&fin[p[d]])J j:V[p[d]].Xd)if(qF>x&&qF<=b){D=Qb;Qf;mh D)Qf;Z8(x,b,d qE A=n;C z6 b=x-1;b>0;--b){C|=1ull<<(p[b+1]&63);A=m2(A,sl[b+1]zm!A)Qf;G H=Qy(b-m2(A,B[x-b]),0)Z ri(p[b])<x)Q0;Z8(b-1,b,x)z9 a=b-2;a>=H;--a m8 sr[qH]<x-b)Qf;Q9 D=Q1;if(C&fout[p[qH]])J j:V[p[qH]]q0)if(qF>b&&qF<=x){D=Qb;Qf;mh D)Qf;Z8(a,b,x qE A=n;J a=x-1;a>=0;--a){A=m2(A,sr[qH])z9 j:V[p[qH]]q0)if(qF>x)A=m2(A,qF-x-1)Z!A)Qf;G E=m2(n,x+m2(A,B[x-a]))z9 d=x+1;d<=E;++d m8 sl[d]<x-a)Qf;Z8(a,x,d qE Xg=(15*Xg+G(Xj-F))/16;}};G r=36,probChord=9,topChord=6;G K=3,rescueProb=100;template<G D>Q9 Kh(Repair&f,Qc Wr*A=nullptr){Qc mf=D>0?f.e:n-f.e;G*p=m4;Qd O zZ i:qU-i;};Qd M=mC i){X p[O(i)];};Qd J6=mC i,mg){X D>0?W[p[mA[p[j+mG:W[p[n-qO[p[n-qG]];};Qd rm zZ sr[i]:sl[qU-i];};Qd lm zZ sl[i]:sr[qU-i];};Qk Chord{qy,c,v,w;Y Xr;};Chord I[10];G F=0;Qd U=mC a,G c m8!rm(qH))X;if(D>0?le(p[c+1])>qH:ri(p[n-c])<n-a)X;G v=J6(a,c),w=J6(c,a)Z A){G B=m2(v,w)Z B>=-l::S/2||l::h(B)!=l::f||!l::Ka[0])X;B==v?v+=l::f*l::S:w+=l::f*l::S;if(m2(v,w)zs X;I[F++]={a,c,v,w,0.};X;mh m2(v,w)zs X;Y Xr=v+w-J6(a,a)-J6(c,c)-f.beta*m2(0,m2(v,w))*.83+f.zF)Z F==topChord&&Xr<=I[F-1].Xr)X;G A=F<topChord?F++:F-1;Q5(A&&I[A-1].Xr<Xr){I[A]=I[A-1];--A;}I[A]={a,c,v,w,Xr};}Z A){G h[]={A->a,A->a+A->d-A->b,A->d}z9 mo<3 mQ J k=j+1;k<3 qV{qy=D>0?h[j]:n-h[k],c=D>0?h[k]:n-h[j]Z(K==3||x==a||x==c)&&c>=a+2&&c<n)U(a,c qE q3 x<n){J c=x+2;c<n;
++c)U(x,c)z9 a=0;a<x-1;++a)U(a,x);}G s[N],mr[N];Q9 o=Q1;J u=0;u<F;++u){Qd[a,c,v,w,ignore]=I[u];G T=c-a,P=a,hi=c;J d=c+1;d<=m2(n,c+r);++d m8 lm(d)<T)Qf;Q9 g=Q1;if(d>c+1)zx(D>0?V[M(d)].Xd:V[M(d)]q0)){mK=O(ix[y]zm t>a&&t<=c){g=Qb;Qf;}mh g)Qf;hi=d;mh hi==c)Q0;s[c]=mr[c]=n;J i=c-1;i>a zA s[i]=m2(s[qG],lm(qG));mr[i]=m2(mr[qG],rm(qG));}G R=n;G ox=D>0?po[c]-po[a]:po[n-a]-po[n-c];G px=D>0?pp[c]-pp[a]:pp[n-a]-pp[n-c]z9 b=qH;b<=m2(c-1,a+r);++b){R=m2(R,rm(b)zm!R)Qf;zx(D>0?V[M(b)]q0:V[M(b)].Xd)){mK=O(ix[y]zm t<=c)P=Qy(P,t);mh P>b)Q0;G Qr=m2({hi,b+R,b+T+mr[b]})z9 d=Qy(c+1,b+T-s[b]);d<=Qr;++d m8 b==qH&&d==c+1)Q0;G oy=D>0?po[d]-po[b]:po[n-b]-po[n-d];G py=D>0?pp[d]-pp[b]:pp[n-b]-pp[n-d];ll dc=D*(ll(px)*oy-ll(ox)*py)Z Qi.c+dc>B)Q0;G m=J6(b,d),t=J6(d,b);G weak=m2(m2(v,w),m2(m,t)zm weak zs Q0;Y z=v+w+m+t-J6(a,a)-J6(b,b)-J6(c,c)-J6(d,d)-f.coeff*dc-f.zD(weak,0))+f.zF)Z A){z-=l::toll[0]*Q2;mh f.L&&z>f.J8-f.K1)z+=D>0?f.add(a,b,c,d,v,w,m,t):f.add(n-d,n-c,n-b,n-a,v,w,m,t)Z z>f.J8){f.D=f.Xt;f.E=f.H;f.q=f.J8;f.J8=z;o=Qb;if(D>0){f.Xt.a=a;f.Xt.b=b;f.Xt.c=c;f.Xt.d=d mY{f.Xt.a=n-d;f.Xt.b=n-c;f.Xt.c=n-b;f.Xt.d=n-a;}G Q=weak==v?a:weak==w?a+d-b:weak==m?d:a+d-c;f.H=D>0?Q:n-Q;}}}}X o;}Q3 W4{Y m[N],in[N];Qk Note{mf,y,w;Y Qg;};Note d[128];G b=0,q=2100,X0=0;G c[mw;Y h=.039,t=.1,debt=.25,f=.03;Qa r(){jD Xb(c[i],W[i],Jh W[i])mM sample(mE,Y A){mf=m4[k],y=m4[k+1];d[b++]={x,y,c[ms,A}mM l(Q9 C){Y B=d[b-1].Qg;J i=b-1;i>=0 zA Qd[x,y,w,Qg]=d[i];qk+1<b||!C){Y D=(B-Qg)*J6;Y A=(-w+m[x]+in[y]zm A>t*Q2){Y e=X3(D-A,-Q2,Q2);m[x]=X3((1.-h*f)*m[x]+h*e,-debt*Q2,debt*Q2);in[y]=X3((1.-h*f)*in[y]+h*e,-debt*Q2,debt*Q2 qE B=Qy(B,Qg);}b=0 mM s(m8 steps-X0<q)X;X0=steps;mf[N],y[N];jD x[i]=G(m[qu,y[i]=G(in[qu;jD J mo qC j)W[md=c[md-x[i]-y[j];G*p=m4;jD W1[p[mA=W[p[mA[p[qG]];}}Q3 Flux{cd G CAP=4096,ITEM=CAP*4,HASH=8192;X8 U=Zo;Qk K5{U a[8]{};Qa set(m9){a[i>>6]|=U(1)<<(i&63)mM e(m9){a[i>>6]&=~(U
(1)<<(i&63));}Q9 has(m9)Qc{X(a[i>>6]>>(i&63))&1;}Q9 Zc(Qc K5&b)Qc{U v z6 mo<8 mQ v|=ql&b.ql;X v!=0;}};Qk Xo{K5 J9,Xm;U Xd[16],Js;G d,e,alt;Q9 f;};Qk Label{ll dc;Y b;Wv c;G d,e,k,Qe;};Xo GA[CAP],GB[CAP];Label W2[ITEM],X1[CAP];G links[N][CAP],L[HASH],K3,ce;K5 ck[N],Jj[N],due[N],Ky[N];G succ[mw,cnt[N];U Kt[N],op[N],Kr[64][256];Y w[mw,arc[N],I,coef,gate=-1.25,impair=-.22,gamma=-.11,quad=-.016;Q9 S;G Q=7;Y c=0,freedom=89;Y late=.862;G We=640,Wo=120,limit=12,preserve=1;Q4 G rk(mf){X S&&x?qU-x:x;}Y tangent;Z9 R;G atB[N],rankB[N],preB[N],sucB[N];Q9 weighted=Q1;Y W8=.285,Zn=0.,bval[N];Qa alternate(){Zn=0.;jE{mf=R.a[rk(t)],k=rk(ix[x]);atB[t]=k;rankB[k]=t;preB[k]=atB[t-1];sucB[atB[t-mG=k;}sucB[atB[n]]=0;jD{Y v=Qy(I,w[i][sucB[mA);bval[i]=v;Zn+=W8*(v-arc[i]qE Q4 Y credit(mE,Qc K5&r){mf=sucB[k];Y a=k==n||r qw(k+1)?arc[k]:I;Y b=!x||r qw(x)?bval[k]:I;X a+W8*(b-a)qD G diffB(Qc Xo&z,mK,mE){X z.alt+qY qw(atB[t])-(rankB[k]<=t)mM Kd(mH*p=m4;Xo&A=GA[0];A={};A.f=Qb;A.e=0;X1[0]={0,0.,0.f,0,0,0,-1};ce=1;Y q=q7 Qy(Qi.g,1);coef=Qy(Qi.g,1)*Vd;I=0.;U x=1399123439;jD{Jj[i]={};due[i]={};ck[i]={};Ky[i]={};cnt[i]=0;G u=p[rk(i)];op[i]=S?(U(V[u].o)<<32)+V[u].p:(U(V[u].p)<<32)+V[u].o;x^=x<<13;x^=x>>7;x^=x<<17;Kt[i]=x;J mo qC j){G v=p[rk(j)];G r=S?E[v qh.e:E[u][v].e;w[md=(S?W[v qh:W[u][v])+lround(q7 J6*r)-q*r;if(w[md>=Q2*gate||j==qG)Ky[i].set(j);}arc[i]=w[i][i==n?0:qG];I+=arc[i];}I=I/(qU)+impair*Q2;alternate();jA{G u=p[rk(i)];Qc Wb&h=V[u];due[S?qU-h.l:h.r]qp;Jj[Qy(S?qU-h.r:h.l,i-Wo)]qp;Qc Qd&C=S?h q0:h.Xd;if(C zN)A.Xm qp;J v:C){mg=rk(ix[v]zm!mP=i;}}A.J9 qp;A.Js^=Kt[i];}X1[0].b=Zn-credit(0,A.J9)z9 t=2;t qC t)J q=0;q<8;++q)Jj[t].a[q]|=Jj[t-1].a[q];U B=0;jI{if(!(j&31))A.Xd[j/32]=B;B+=op[j];}J zY{m9=j*8+mj k)qb:0 qE Q4 U J1(Qc Xo&g,mE){m9=k>>5,b=i*4;ca r=ca(g.J9.a[k>>6]>>(i%2*32))&((1u<<(k&31))-1);X g.Xd[i]+Kr[b][r&255]+Kr[b+1][(r>>8)&255]+Kr[b+2][(r>>16)&255]+Kr[b+3][r>>24];}Q3 Fare{Y W8=.41,cap=1.25;Wv future[mw;Qa e(){jA{mf=m4[rk(i)],r=S?qU-zr:zn;ll A z6 t=n;t>=i;--t m8 t<r&&!ck[t+1]qw(i)){A+=ll(G(op[qu)*G(op[t+1]>>32)-ll(G(op[i]>>32))*G(op[t+1]);A=Qy(A,0LL)
mY A=0;future[t][i]=Wv(W8*m2(cap*Q2,coef*A)qE}Q4 Y c(Qc Xo&g,mK,G B m8 B>t)X 0.;Y q=0.;J i=B>>6;i<=(t>>6)cm{U A=g.J9 m5;qk==t>>6)A&=~U(0)>>(63-(t&63))zc A){q+=future[t][64*i+ma A)];A&=A-1;}}X q;}}Q4 Wv trim(m8 K3<=We)X-1e30f;K4(W2,W2+We,W2+K3,[](Qc Label&a,Qc Label&b){X a.c>b.c;});K3=We;X W2[We].c;}Q9 optimize(Y Q){Kd();Fare::e();Xo*F=GA,*K=GB;jE{if(mc>=Q)m3 K3=0;Wv N=-1e30f;J g=0;g<ce;++g m8!(g&255)&&mc>=Q)m3 Xo&z=F[g];G f=0,A=0 z2 8 cm{U D=qY m5 Z!f&&D)f=i*64+ma D);U d=D&due[t]m5;if(d m8 A||(d&(d-1))){A=-1;Qf;}A=i*64+ma d);}mh A<0)Q0;if(t-f>Wo m8 A&&A!=f)Q0;A=f;}Y R=Fare::c(z,t,f);G d=z.d+qY qw(t);Qd P=mC k){G F=d-(k<=t),H=diffB(z,t,k)Z m2(F,H)>limit)X;U a=J1(z,k);ll C=ll(mZ);Y B=-1e100;G D=-1;J h=z.e;h>=0;h=X1[h].Qe){Y r=X1[h].b+w[X1[h].k qI;if(r>B)B=r,D=h;}B-=coef*C;if(qY qw(k-1))B+=(1.-W8)*(I-arc[k-1]);G b=preB[k]Z qY qw(b))B+=W8*(I-bval[b]zm t==n)B+=w[k][0]-credit(k,qY);Y E=weighted?F+W8*(H-F):Y(m2(F,H));Wv A=B+R-(k<=t?Fare::future[t qI:0.f)+Q2*E*(gamma+quad*E)Z preserve&&((k==t&&z.f)||(k==atB[t]&&!z.alt)))A=1e30f;if(A<N)X;W2[K3++]={X1[D].dc+C,B,A,D,g,k,F}Z K3==ITEM)N=trim();}Z A m8 z.Xm qw(A)&&Jj[t]qw(A))P(A)mY{J me<8 cm{U D=z.Xm m5&Jj[t]m5 Z!D)Q0;if(gate>-9.){U O z6 h=z.e;h>=0;h=X1[h].Qe)O|=Ky[X1[h].k]m5;qk==f/64)O|=U(1)<<(f&63);D&=O;}Q5(D){mE=i*64+ma D);D&=D-1;P(k qE}mh!K3)m3 trim(zm t==n)Qf;cg(L,0,Jh L);ce z6 h=0;h<K3;++h){Qd u=W2[h];mE=u.k;links[t][h]=(u.d<<9)+k;Qc Xo&z=F[u.e];K5 r=qY;r.e(k);U M=z.Js^Kt[k];G H=M&(HASH-1)zc L[H]){Qd&S=K[L[H]-1]Z S.Js==M&&!memcmp(&S.J9,&r,Jh r))Qf;H=(H+1)&(HASH-1);mh!L[H]){Xo&y=K[ce];L[H]=++ce;y=z;y.Js=M;y.J9=r;y.alt=diffB(z,t,k);y.d=u.Qe;y.e=-1;y.f=!y.d;y.Xm.e(k)z2 cnt[k]cm{G v=succ[k][i]Z!r.Zc(ck[v]))y.Xm.set(v);}J i=(k>>5)+1;i<=n/32 cm y.Xd[i]-=op[k];}Xo&y=K[L[H]-1];u.Qe=y.e;y.e=h;u.b-=credit(k,r);X1[h]=u;}Xz(F,K);}tangent=-1e90;G T=-1 z2 K3 cm if(W2[i].b>tangent&&Qi.c+W2[i].dc<=B)tangent=W2[i].b,T=i;if(T<0)m3 Z9 E=Qi;E.a[rk(n)]=m4[rk(W2[T].k)]z9 i=n-1,h=W2[T].d;i zA G z=links[i][h];E.a[rk(
i)]=m4[rk(z&511)];h=z>>9;}E qm;if(E.Qg()>Ja+1e-14){Qv=E;Ja=E.Qg();j::C();}mn}Q9 K=Q1;Qa capture(Y A m8!K&&A>=.25){R=Qv;K zl}}Qa final(Y L){Y B=mc;if(B+.004>=L)X;zQ c=0. Z!K)R=Qi;jA{mf=m4[i];c+=m2(i-le(x),120)+m2(ri(x)-i,120);}c*=.5/n;if(c>freedom)X;Y F=B+(L-B)*(c>53?.55:.92);Y H=sqrt(480./n)*X3(sqrt((F-B)/.49),.25,1.1);G I=X3(G(We*H),64,1800),D=0;Y A=0. z2 Q cm{Y a=mc,C=F-a;if(C<.004||D>=3)Qf;S=i&1;zQ weighted=i>=3;We=I;qk>=2){We=X3(G(I*(.72+qd*.93)),64,2048);Wo=43+Xn(137);gate=-.95-.55*qd;gamma=-.038-.14*qd;impair=-.095-.215*qd;quad=-.004-.018*qd;mh A>0 m8 C<A*74)Qf;We=m2(We,G(m2(3000.,C*.82/A)));}Y M=Ja Z!optimize(F))Qf;Y E=(mc-a)/We;A=A?.4*A+.6*E:E;if(Ja>M+1e-14)D=0;cc++D;}(Qa)mc;}}Q3 Site{Y Qg[N],d;Y bonus(mK){X X3(.83*Qg[t],-.65*Q2,.65*Q2)mM e(mK,Y A){Y y=Qy(0.,A)-Qy(0,-W[m4[t]][m4[t+mG);Y a=X3(y,-2.*Q2,2.*Q2);d+=.0017*(a-d);Qg[t]+=.116*(a-d-Qg[t]qE Q3 f{G mode=1,e=5;Y margin=.09,j=.35,f=.14,spread=.69;Qk Pending{Wr e,h;G Kn,l,Q6;Y Xv,alt;Q9 V5;Qa j(l::Book&A){A.f(l);qy=e.a,b=e.b,c=e.c,d=e.d;Wr m{a,a+d-c,a+d-b,d,0,{}};m.e();m.f()z9 i:{a,b,c,d})zh]];--W4::b;}};}G ctrl=7;Y heat=.275,gumb=.067,wide=.94;Y W0=.47,tmax=.59,targetEnd=.024,cut=.32;Y coolPow=1.,roll=.50,wPeak=1.012,branchTax=2.3,speed=.8;G dmin=9,dband=43,cperiod=40,tourMax=3;Q3 Cup{cd G K=4;G Xu[N],seen[N],X5,nxt[N],Ks[mw,Ki[N];G q,f[K][N],b[K];Q9 Z1(m9){J qe<Ki[i]qV{mg=Ks[i qI;if(seen[j]==X5)Q0 Z!Xu[j]){Xu[j]=i;mn}}J qe<Ki[i]qV{mg=Ks[i qI;if(seen[j]==X5)Q0;seen[j]=X5;if(Z1(Xu[j])){Xu[j]=i;mn}}m3}Q9 d(Q9){jA{Xu[i]=nxt[i]=Ki[i]z6 j=qG;j qC j){mf=m4[i],y=m4[j]Z Z2[ms||zn<=mi l)Ks[i][Ki[i]++]=j;}}J i=n;i zA++X5;Z1(i);}q=0;jA if(Xu[i])nxt[Xu[mA=i;cc++q;if(q>K||q<2)m3 q=0;jA za!Xu[qu{b[q]z6 j=i;j;j=nxt[j])f[q][++b[q]]=m4[j];++q;}mn}}Q3 Loom{X8 Byte=ca char;cd Y D=-1e90;cd G cap=80000000;G d[4],x qx,ch[N],r[N],O qx,P qx,lo qx,hi qx;G dep[4]qx,start qx,finish qx,beg[N],L[N],H[N];G bot[mw,top[mw,I[mw,S[N],W[4]qx,Q[4]qx;Qk Arena{G r=0,m=0,c=0;Vi<Y[]>buf;Vi<G[]>addr;Vi<Byte[]>trace;Qa f(q6 t m8 r<a)buf.X4(),buf.X4(new Y[r=a]zm m<b)addr.X4(),addr.X4(new G[m=b]zm c<t)trace.X4(),trace.X4(new Byte[c=t]qE arena;Y a[mw,b[mw,z[mw,w[mw,co;G why,cb,rows,used;Q4 Y fee(m9,mE,mJ){X co*(ll(O[i][d[mA-O[i
qI)*mi p-ll(P[i][d[mA-P[i qI)*mi o)mM setup(G A){G C[]={0,1,2,3}z2 zT q cm J mo<i mQ if(zT b[C[mA>zT b[C[qO)Xz(C[i],C[j])z2 4 cm{d[i]=i<zT q?zT b[C[mA:0;J u=1;u<=d[i];++u){mJ=x[i qh=zT f[C[i]qh;ch[y]=i;r[y]=u;O[i qh=O[i][u-1]+mi o;P[i qh=P[i][u-1]+mi p;}}J me<4 cm{J u=1;u<=d[i];++u){mJ=x[i qh;lo[i qh=Qy(mi l,lo[i][u-1]+1)z9 mo<4 mQ dep[md[u]=dep[md[u-1]z9 p:mi Xd)dep[i][ch[p]qh=Qy(dep[i][ch[p]qh,r[p]);}hi[i][d[mA=n;J u=d[i];u;--u)hi[i][u-1]=m2(V[x[i qh].r,hi[i qh)-1;}G m=0;jA{mJ=m4[i];S[y]=i;if(ch[y])beg[++m]=i;}beg[m+1]=qU;J qt<4 mQ{mE z6 u=0;u<=d[j];++u m8 u>A)lo[j qh=Qy(lo[j qh,S[x[j][u-A]]zm u+A<d[j])hi[j qh=m2(hi[j qh,S[x[j][u+A+mG-1)zc k<d[0]&&dep[0][j][k+1]<=u)++k;start[j qh=dep[j][0 qh;finish[j qh=k;}}J qf<4 cm J qt<4 mQ qk!=j){qy=0,b z6 u=0;u<=d[i];++u){Q5(a<=d[j]&&(hi[j][a]<lo[i qh||a<dep[md[u]))++a;Q5(b<d[j]&&lo[j][b+1]<=hi[i qh&&dep[j][i][b+1]<=u)++b;W[md[u]=a;Q[md[u]=b;}}G l=0,h z6 me<=m cm{Q5(h<d[0]&&lo[0][h+1]-h-1<=i)++h;Q5(l<d[0]&&hi[0][l]-l<i)++l;L[i]=Qy(l,beg[Qy(0,i-A)]-i);H[i]=m2(h,beg[m2(m,i+A)+1]-1-i);}Y g=Qy(1,Qi.g);co=g*Vd;Qd B=mC u,G v){X E[u][v].g-q7 g*E[u][v].e;}z9 v=1;v qC v){Y D=B(x[ch[v]][r[v]-1],v)z9 u=0;u qC u)w[u][v]=B(u,v)-D;}J u=0;u qC u)J qe<=d[0]qV{a[u qI=w[x[0][k]qh;b[u qI=w[u][x[0 qI];z[u qI=fee(0,k,u qE X8 D2[[gnu::vector_size(16)]]=Y;X8 I2[[gnu::vector_size(16)]]=zP;Q4 D2 load(Qc Y*p){D2 v;Xb(&v,p,16);X v qD I2 readTag(Qc ll*p){I2 v;Xb(&v,p,16);X v qD Qa store(Qa*p,Qc Qd&v){Xb(p,&v,16)qD D2 mx(D2 x,D2 y){X x>y?x:y;}Y W9(G rad,Z9&R,Y Qr){cb=rows=used=why=0 Z!zT d(Q1)||zT q>4){why=2;X D;}setup(rad);G K=d[0]+1,A=d[1]+1,B=d[2]+1,C=d[3]+1,P=B*C*K;arena.f(4*P,A*B*C,m2(cap,A*P));Y*buf=arena.buf.get();G*r=arena.addr.get();Byte*m=arena.trace.get();cg(I,-1,Jh I);G v[4]={},step[]={0,0,C,1}z9&u=v[1];u<A;++u)J V=W[1][2 qh;V<=Q[1][2 qh;++V){v[2]=V;J o=Qy(W[1][3 qh,W[2][3][V]),e=m2(Q[1][3 qh,Q[2][3][V]);o<=e;++o m8!(rows++&1023)&&mb){why=1;X D;}v[3]=o;G h=u+V+
o;G l=L[h],p=H[h],id=V*C+o;J qf<4 cm{mg=v[i];l=Qy(l,Qy(start[md,lo[md-h));p=m2(p,m2(finish[md,hi[md-h));mh l>p)Q0;if(cb+p-l+1>cap){why=3;X D;}r[u*B*C+id]=cb-l;Byte*path=m+cb;cb+=p-l+1;ll S[N];cg(S+l,0,(p-l+1)*Jh(ll));Y*M=buf+id*K;G F[]={0,x[1 qh,x[2][V],x[3][o]}z9 qf<4 cm{Y*E=M+i*P Z!v[qu{Kz(E+l,E+p+1,D)Z!h)E[0]=0;Q0;}mg=V-(i==2),k=o-(i==3)Z I[j qI!=u-(i==1)){Kz(E+l,E+p+1,D);Q0;}G ll=Qy(l,bot[j qI),rr=m2(p,top[j qI)Z ll>rr){Kz(E+l,E+p+1,D);Q0;}Kz(E+l,E+ll,D);Kz(E+rr+1,E+p+1,D);mJ=F[i];Y f z6 c=1;c<i;++c)f+=fee(c,v[c],y);Y d1=i==1?0:w[F[mG[y],d2=i==2?0:w[F[2]][y],d3=i==3?0:w[F[3]][y];Y*O=M-step[i]*K;G k0=ll;m0(;k0<rr;k0+=2){mE=k0;D2 e0=load(O+k)+load(a[y]+k),e1=load(O+P+k)+d1,e2=load(O+2*P+k)+d2,e3=load(O+3*P+k)+d3;D2 T=mx(e0,e1),U=mx(e2,e3),e=mx(T,U);I2 s=U>T;I2 t=(s&2)|((s?(e3>e2):(e1>e0))&1);store(E+k,e+load(z[y]+k)+f);store(S+k,readTag(S+k)|(t<<(i*2)));}J k=k0;k<=rr qV{Y e0=O[k]+a[y qI,e1=O[P+k]+d1,e2=O[2*P+k]+d2,e3=O[3*P+k]+d3;Y T=Qy(e0,e1),U=Qy(e2,e3);mK=((U>T)<<1)|((e3>e2)&(U>T))|((e1>e0)&(U<=T));E[k]=Qy(T,U)+z[y qI+f;S[k]|=t<<(i*2 qE M[l]=h?D:0.;path[0]=S[l]z9 k=l+1;k<=p qV{Y e0=M[k-1],e1=M[P+k-1]+b[F[1]qI,e2=M[2*P+k-1]+b[F[2]qI,e3=M[3*P+k-1]+b[F[3]qI;Y T=Qy(e0,e1),U=Qy(e2,e3);path[k-l]=S[k]|((U>T)<<1)|((e3>e2)&(U>T))|((e1>e0)&(U<=T));M[k]=Qy(T,U);}++used;I[V][o]=u;bot[V][o]=l;top[V][o]=p;}}Y Qv=D;G h=-1 z2 4 cm if(buf[(qG)*P-1]>Qv)Qv=buf[(qG)*P-1],h=i;if(h<0){why=4;X D;}J me<4 cm v[i]=d[i];R=Qi;m0(mK=n;t;--t){G where=r[(v[1]*B+v[2])*C+v[3]]+v[0];G prev=(m[where]>>(2*h))&3;assert(v[h]>0);R.a[t]=x[h][v[h]--];h=prev;}R qm;Y g=Qy(1,Qi.g),real=R.g-Qi.g-co*(R.c-Qi.c)-g*q7(R.e-Qi.e);X real;}}Q3 Loom{G Wo=8;Q9 small(mH A[4],c=0;jA{mf=Qv m5,j=0;m0(;j<c mQ{G z=A[j]Z Z2[z][x]||V[z].r<=zr)Qf;}if(j==c m8 c==4)m3 A[c++]=x;}}mn}Qa run(Y E){Y D=mc;if(D+.01>=E||!small())X;Qi=Qv Z!zT d(Q1))X;
G A=1 z2 zT q cm A*=zT b[i]+1;G H=A<(E-D)*25.e6?n:m2(n,Wo);G C=0 z2 20&&C<2&&mc+.005<E cm{Z9 F;Y I=W9(H,F,E-.003)Z why)Qf;if(I>1.e-8&&F.c<=B&&F.Qg()>Ja+1.e-13){Qi=F qz C=0 mY{if(H==n)Qf;H=m2(n,H*2);++C;}}(Qa)mc;}}Qa fluxCredit(mH d[2]mk;J z=0;z<2;z++){Zy short a[mw;mE mk,m mk,b=0;G h=ceil(-.65*Q2);jF J qZ<topK[i];t++mH j=nbr[i][t],x=z?j:i;if(W[md>=h)a[x][k[x]++]=z?i:j;}Wf<N>A,s;Qd B=[&](Qd&&f,m9)->Q9{if(s[i])m3 s[i]=1;J qZ<k[i];t++mH j=m7[t]Z!m[j]){m[j]=i;mn}}J qZ<k[i];t++mH j=m7[t]Z f(f,m[j])){m[j]=i;mn}}m3};jF{s=A Z!B(B,i)){A=s;b++;}mh b*100<3*n)X;jF d[z][i]+=A[i],d[!z][i]-=A[m[mA;}G r=lround(.775*Q2)z9 me<=n zq J mo<=n qa W[md+=r*(d[0][i]+d[1][j])mM chained(Y Qr){if(mb)X;zQ initW();fluxCredit();W4::r()z2 4096 cm{noise[i]=-log(-log((i+.5)/4096.));noise[i+4096]=-log(-log((4095.+(i+.5)/4096.)/4096.));}Y N=mc,U=heat*Q2;jD zh]];G I=0,F=0;ll m=0;Y now=N;Q5(Qb m8(chains&15)==0 zX;mh now>=Qr)X;Y B=(now-N)/(Qr-N);Flux::capture(B)Z Flux::Q&&B>=Flux::late){Z9 current=Qi;Y old=Ja;Loom::run(Qr);Flux::final(Qr);Qi=Ja>old+1e-12?Qv:current;X4();jD zh]];Flux::Q=0;now=mc;if(now>=Qr)X;B=(now-N)/(Qr-N);}Repair r{};r.e=Xn(qU);G tour=(ctrl&2)?Xn(tourMax):3;J mo<tour mQ{G d=Xn(qU);Qd w=[](mE){X W[m4[k]][m4[k+mG;}Z w(d)<w(r.e))r.e=d;}++chains;G lo=n,hi=0;G C=(ctrl&2)?dmin+Xn(dband):4+Xn(14);Wr o[64];l::Book v;Wh(l::l,2,l::Ka);Qd L=mC e){mf=m4[e],y=m4[e+1];G*p=&W[ms;v.mark(*p,-l::S*(1+l::f));};Y T=(ctrl&1)?U:Q2*(heat*(1.-B)+.006*B);Z9 keep,origin=Qi;Y orig=Qi.Qg();Y V=-1e100;G z=0;f::Pending A{};h::Hold wait{},saved{}z9 qe<C qV{r.beta=(k+1==C)?0.:wide+qd*(wPeak-wide);r.temp=Q2*gumb*(1.-roll*B)*qd;r.coeff=Qi.g*Vd;l::f=k;r.R(wait,k+2<C,k);r.scan(zm k&&K&&o[k-1].b==o[k-1].c&&l::Ka[0]&&Xn(100)<rescueProb){Qd p=&o[k-1]Z K>1){Kh<1>(r,p);Kh<-1>(r,p);}q3 mL&1)Kh<1>(r,p);cc Kh<-1>(r,p);mh Xn(100)<probChord&&((mL&1)?Kh<1>(r):Kh<-1>(r))){mh k)Site::e(r.e,r.J8)Z A.V5){X8 Q3 f;Y O=A.Xv+Qy(0.,r.J8);Q9 u=O+margin*Q2<A.alt+Site::bonus(A.Kn)Z mode==2)u=u&&k<=2;if(mode==3)u=u&&B>.42;if(u){A.j(v);wait=saved;--k;r.Xt=A.h;r.H=A.Kn;r.J8=A.alt;r.q=-1.e100;++A.Q6;}A.V5=Q1;mh r.J8<-1e10)Qf;Y J1=Qi.Qg();G oldSize=v.c;l::f=k;saved=wait;Wr q=r.Xt;o[k]=q;q.e();L(q.
a);L(q.b);L(q.d)Z q.b!=q.c)L(q.c);lo=m2(lo,q.a);hi=Qy(hi,q.d);q.f();++steps;Qd M=mC i){G&w=W[m4[mA[m4[qG]];v.post(w);W1[m4[mA=w;};M(q.a);M(q.d);M(qs c)Z q.b!=q.c)M(qs b)qz r.e=r.H Z(h::mode&1)&&k+1<C)wait.apply(q,r.e);Y val=Qi.Qg();W4::sample(r.e,val)Z val>V){keep=Qi;V=val;z=k+1;mh f::mode&&A.Q6<f::e&&r.J8-r.q<f::spread*Q2&&k+1<C){Y Xv=(val-J1)*J6;if(Xv<r.q-f::f*Q2){A.e=q;A.h=r.D;A.l=oldSize;A.Xv=Xv;A.Kn=r.E;A.alt=r.q-f::j*r.temp*3.;A.V5 zl}mh(steps&63)==0 zX;if(now>=Qr)Qf;}if(ctrl&4){Y P=(val-orig)*J6-m2(0,W[m4[r.e]][m4[r.e+mG)Z(h::mode&4)&&k+1<C)P+=wait.b(zm P<-(cut*Q2+branchTax*T)&&!A.V5)Qf;}}v.f(zm W4::b)W4::l(W4::b>=C);++F;if(z&&V>orig+T/J6*logt[mL&65535]){Qi=keep;if(V!=orig)++I mY{Qi=origin;mh(ctrl&1)&&F>=cperiod){Y Ks=W0*pow(1.-B,coolPow)+targetEnd;U=X3(U*exp(speed*(Ks-Y(I)/F)),.004*Q2,tmax*Q2);I=F=0;mh(ctrl&8)&&Qi.Qg()<Ja-24.*T/J6){Qi=Qv;lo=0;hi=n;mh hi>lo m8(hi-lo)*12>n)X4();cc t(lo+1,hi)z9 i=lo;i<=hi cm zh]];}W4::s(qE Q3 Fray{X8 Q3 Flux;G f[N],bound[N],slack[N],w[mw,ht[CAP*8];ll must[N],D,E,arcs,H;K5 by[N];Qk Pick{ll Qg;U Js;G Xw,k;}Qu[CAP*2];G cutoff(mK,Qc K5&C){G d=t-1;m0(;;mH b=w[t][d],A=0 z2 8 cm A+=__builtin_popcountll(C m5&by[b]m5);G B=t-1-(b-slack[b])+A;if(B==slack[b])X b;if(B<0||B>=d)X 0;d=B;}}Q9 W9(Y Qr,G Q,Q9 A,ll F){++D;Xo*C=GA,*s=GB;Xo&K=C[0];K={};G Xc[N],l[N],o[N],p[N],M mk;jA{f[i]=i;o[i]=A?mz p:mz o;p[i]=A?mz o:mz p;}sort(f+1,f+qU,[&]zI G z=o[x]*p[y]-o[y]*p[x];X z?z<0:x<y;});jD{cnt[i]=0;ck[i]={};Jj[i]={};by[i]={};}U L=0,B=479811351;ll m=Cbase;op[0]=0;jA{mf=f[i];Xc[x]=i;bound[i]=A?qU-zr:zn;mB=A?qU-zn:zr;++M[bound[mA;Jj[mB]qp;by[bound[i]]qp;if(!(i&31))K.Xd[i/32]=L;op[i]=(U(p[x])<<32)+o[x];m+=ll(G(L))*p[x];L+=op[i];B^=B<<13;B^=B>>7;B^=B<<17;Kt[i]=B;K.J9 qp;K.Js^=Kt[i];}jA{mf=f[i];must[i]z6 qt<i mQ{mJ=f[j]Z bound[i]<=qA||(A?anc[ms:Z2[ms))must[i]+=o[x]*p[y]-o[y]*p[x];}m+=must[i];Qc Qd&prev=A?V[x]q0:m1 Xd;if(prev zN)K.Xm qp;zx prev){mg=Xc[y]Z!mP=i;}}M[i]+=M zu;slack[i]=i-M[i]z9 mo<8 mQ{Jj[i].ql|=Jj zu.ql;by[i].ql|=by zu.ql;}mh m>F)m3 m0(mK=n;t;--t)J d=0;d qC d)w[t][d]=slack[t]<=d?t:w[t+1][d]z9 zY{m9=
j*8+mj k)qb:0);}G R=1,sz=8;Q5(sz<8*Q)sz*=2;X1[0].dc=m;jE{if(mb zO I=0;ll W=F;cg(ht,0,sz*Jh(G));Qd S=[&](){++H;K4(Qu,Qu+Q,Qu+I,[](Qc Pick&a,Qc Pick&b){X a.Qg==b.Qg?a.Js<b.Js:a.Qg<b.Qg;});W=Qu[Q].Qg;I=Q;cg(ht,0,sz*Jh(G))z9 mo<I mQ{G u=Qu[j].Js&(sz-1)zc ht[u])u=(u+1)&(sz-1);ht[u]=j+1;}}z9 g=0;g<R;++g m8!(g&63)&&mb)m3 Qd&z=C[g];G b=cutoff(t,qY);++E z2 8 cm{U P=z.Xm m5&Jj[t]m5&by[b]m5;Q5(P){mE=i*64+ma P);P&=P-1;++arcs;U a=J1(z,k);ll K1=ll(mZ)-must[k];ll v=X1[g].dc+K1;if(v>W)Q0;U O=z.Js^Kt[k];G u=O&(sz-1)zc ht[u]){Qd&old=Qu[ht[u]-1]Z old.Js==O){K5 x=qY,y=C[old.Xw].J9;x.e(k);y.e(old.k)Z!memcmp(&x,&y,Jh x))Qf;}u=(u+1)&(sz-1);mh!ht[u]){ht[u]=++I;Qu[I-1]={v,O,g,k};}q3 v<Qu[ht[u]-1].Qg)Qu[ht[u]-1]={v,O,g,k}Z I==Q*2)S(qE mh!I)m3 if(I>Q)S();R=I;J mo<I mQ{Qd u=Qu[j];mE=u.k;links[t][j]=(u.Xw<<9)|k;X1[j].dc=u.Qg;Qd&y=s[j];y=C[u.Xw];y.Js=u.Js;y.J9.e(k);y.Xm.e(k)z9 d=0;d<cnt[k];++d){G v=succ[k][d]Z!y.J9.Zc(ck[v]))y.Xm.set(v);}J d=(k>>5)+1;d<=n/32;++d)y.Xd[d]-=op[k];}Xz(C,s);}Z9 q=Qi;J i=n,h=0;i zA G z=links[i][h];q.a[A?qU-i:i]=f[z&511];h=z>>9;}q qm;if(q.c!=X1[0].dc||q.c>F)m3 Q9 T mk;jA{mf=q m5 Z!x||x>n||T[x]zk jC za!T[y])m3 T[x]zl}Qi=q qz mn}Qa L(Y C){J A:{128,1024,4096})J r=0;r<2;++r m8 Qm||mc>=C)X;W9(C,A,r,A==128?mv:B qE}Q3 Peel{X8 Q3 Flux;Q9 pilot(Qc q9&p,G*H,G*c,Y Qr,Z9&res){cd G Q=11;G n0=p mp,q=0,l[Q]={},a[Q][N],o[Q]mk,C mk,S mk,K[N][Q]={};U n[Q],prod=1;{X8 Q3 Cup;J qf<=n0 zq{Xu[i]=nxt[i]=Ki[i]z6 j=qG;j<=n0;j mS Z2[mD[p zu]][mD[p[j-mG])Ks[i][Ki[i]++]=j;}J i=n0;i;--i)++X5,Z1(i)z9 qf<=n0;i mS Xu[i])nxt[Xu[mA=i;J qf<=n0;i mS!Xu[i]m8 q==Q)m3 J j=i;j;j=nxt[j]){mJ=mD[p[j-mG;o[q][l[q]+1]=o[q][l[q]]+mi o;a[q][l[q]++]=y;}q++;}}G first mk,low[N],high[N]z9 qe<n0;k++m8 k)C[k]=C[k-1]+(p[k]!=p[k-1]+1)Z k&&C[k]!=C[k-1])first[C[k]]=k;S[C[k]]=k;mf=mD[p[k]];low[x]=0;high[x]=n0-1;Q5(low[x]<n0&&!Ky[low[x]]qw(x))low[x]++zc high[x]>=0&&!Ky[high[x]]qw(x))high[x]--;mh q<2 zO m=C[n0-1],D=0,off[Q][Q];jH{n[i]=prod;if(prod>(~U
(0))/(mB+1))m3 prod*=mB+1;J mo<i qa off[md=D,D+=(mB+1)*(qA+1)z9 k:p)m0(mJ=0;y<mB;y mS anc[mD[k]][m7[y]])K[mD[k]][i]=y+1;}Qc ll M=zM 60;if(ll(D)*(m+1)>1300000||m>12||ll(n0+1)*D>4500000 zO R[Q],A=0;jH R[i]=A,A+=mB+1;zW d((m+1)*D),f((m+1)*D),B(m*A*q),mu(B mp);ll tilt mk;Qd P=mC b,m9,G s,mg){X((b*A+R[i]+s)*q+j);};Qd T=mC k,m9,G s,mg,mK){mJ=m7[s];Qd&x=V[y];Q9 A=K[y][j]>t||Qy({s+t,low[y],first[C[k]]})>m2({s+t+n0-mB-qA,high[y],k});X 4000000000LL*A+ll(o[i][s]+H[k]+(q-1)*o[j][t])*x.p+ll(c[k])*x.o;}z9 b=0;b<m;b++mH v=S[b];G gp=c[v]-c[v+1],go=H[v+1]-H[v];jH{ll x z6 z=1;z<=mB;z++){Qd&u=V[m7[z-mG;x+=ll(gp)*u.o-ll(go)*u.p;jL qk!=j)B[P(b,i,z,j)]=-x;}}}G e=m?20:0;J it=0;it<=e;it++){Kz(d mR,d zV,M);Kz(f mR,f zV,M);Kz(mu mR,mu zV,M)z9 qf<q zq J mo<i qa{G w=qA+1,h=off[md;d[h+D*m+mB*w+qA]=f[h]z6 b=m;b>=0;b--)J s=mB;s>=0;s--)m0(mK=qA;t>=0;t--mH r=h+D*b+s*w+t,k=S[b];ll&v=d[r]Z b<m)v=d[r+D]+B[zC]+B[P(b,j,t,i)]Z s<mB)v=m2(v,d[r+w]+T(k,i,s,j,t)zm t<qA)v=m2(v,d[r+1]zS}if(it<e)J b=0;b<m;b++)J s=0;s<=mB;s++)J qZ<=qA;t++mH r=h+D*b+s*w+t,k=S[b],u=zC,v=P(b,j,t,i)Z s<mB)f[r+w]=m2(f[r+w],f[r]+T(k,i,s,j,t)zm t<qA)f[r+1]=m2(f[r+1],f[r]zS ll z=f[r]+B[u]+B[v];f[r+D]=m2(f[r+D],z);z+=d[r+D]-d[h];mu[u]=m2(mu[u],z);mu[v]=m2(mu[v],z);mh mb)m3}J b=m-1;b>=0;b--mH O=S[b]+1;zW u(A),E((q+1)*(O+1),M),suf(E);jH J s=0;s<=mB;s++){jL if(j!=i)u[R[i]+s]-=B[zC];}G W=O+1;E[0]=suf[q*W]z6 qe<q;k++)m0(mJ=0;y<=O;y++mH a=k*W+y,z=(q-k)*W+y;if(E[a]!=M)J s=0;s<=m2(l[k],O-y);s++)E[a+W+s]=m2(E[a+W+s],E[a]+u[R[k]+s]zm suf[z]!=M)J s=0;s<=m2(l[q-1-k],O-y);s++)suf[z-W+s]=m2(suf[z-W+s],suf[z]+u[R[q-1-k]+s]);}tilt[b]=tilt[b+1]+E[q*W+O]Z it==e)Q0;jH J s=0;s<=mB;s++){ll h=M;J v=0;v+s<=O;v mS E[i*W+v]!=M&&suf[(qG)*W+O-s-v]!=M)h=m2(h,E[i*W+v]+suf[(qG)*W+O-s-v]zm h==M)Q0;ll avg=h+u[R[i]+s]-E[q*W+O];jL qk!=j)avg+=mu[zC];jL
qk!=j){mE=zC;ll z=(avg/q-mu[k])/(m+1);B[k]+=z;if(abs(B[k])>(zM 45))m3}}}}zW().Xz(f);zW().Xz(d);zW cal((n0+1)*D)z9 qf<q zq J mo<i qa{G w=qA+1,h=off[md;J k=n0-1;k>=0;k--mH b=C[k],hole=S[b]==k&&b<m;J s=mB;s>=0;s--)m0(mK=qA;t>=0;t--mH r=h+D*k+s*w+t;Qd get=[&]zI X cal[D*(k+1)+h+x*w+y]+(hole?B[P(b,i,x,j)]+B[P(b,j,y,i)]:0LL);};ll z=get(s,t)Z k==s+t+n0-mB-qA)z+=4000000000000LL;if(s<mB&&Ky[k]qw(m7[s])&&K[m7[s]][j]<=t)z=m2(z,get(s+1,t)+T(k,i,s,j,t)zm t<qA&&Ky[k]qw(ql[t])&&K[ql[t]][i]<=s)z=m2(z,get(s,t+1)zS cal[r]=z;}mh mb)m3}Qk Item{ll Xv;U Xr;G X0,Xw;};Q7<Item>L={{0,0,0,-1}};G ht=m2(n0+2,19);q9 I(1<<ht);Q7<pair<ll,G>>F={{0,0}};G Xh=0 zc!F zN){pop_heap(F mR,F zV);Qd[f,g]=F.Zr();F.Ko(zm L[g].X0<0)Q0;L[g].X0=~L[g].X0;if(!(++Xh&255)&&mb)m3 Item Qi=L[g];mf[Q],k=0,mass=0;jH x[i]=Qi.Xr/n[i]%(mB+1),k+=x[i],mass+=o[i][x[mA;if(k==n0){res=Q8;Q5(k)res.a[p[--k]]=~L[g].X0,g=L[g].Xw;mn}jH if(x[i]<mB){mJ=m7[x[i]]Z!Ky[k]qw(y))Q0;Q9 ok=Qb;jL if(x[j]<K[y][j])ok=Q1 Z!ok)Q0;U Xr=Qi.Xr+n[i];G h=(Xr*0xd15503cb18acdeb7ULL)>>(64-ht)zc I[h]&&L[I[h]].Xr!=Xr)h=(h+1)&((1<<ht)-1);ll fee=Qi.Xv+ll(mass+H[k])*mi p+ll(c[k])*mi o Z!I[h]m8 L mp>=200000){m3}I[h]=L mp;L qW{zM 60,Xr,0,0});}G id=I[h];Qd&u=L[id]Z u.X0<0||u.Xv<=fee)Q0;u={fee,Xr,y,g};G z0=k+1==n0?m:C[k+1],h0=D*(k+1);ll key0=fee*(q-1)+tilt[z0];++x[i]z9 z=1;z<q;z++)J mo<z qa key0+=cal[h0+off[z][j]+x[z]*(qA+1)+x[qO;--x[i]Z F mp>=450000)m3 F.emplace_back(-key0,id);push_heap(F mR,F zV qE m3}ll cb,arcs;G c,done;Q9 leaf(Qc q9&p,Y P){G m=p mp;if(m<=1)mn G F[N],D[N],H[N],T[N],R[N];K5 C;jA F[mD[mA=i;J i:p)C.set(mD[qu;U O=0,A=37499816439ULL;J mo<m mQ{mf=mD[p[qO,l=zr,r=zn;ck[x]={};jC if(C qw(y))ck[x].set(y);cc l=Qy(l,F[y]+1);jJ za!C qw(y))r=m2(r,F[y]-1);T[x]=l;R[x]=r;J qZ<m;++t)if(l<=p[t]&&p[t]<=r)Ky[t].set(x);A^=A<<13;A^=A>>7;A^=A<<17;Kt[x]=A;O^=A;}G o=0,w=0;jA za!C qw(mD[qu)w+=V[mD[mA.p;J i=1,t=0;i qC i){mf=mD[i]Z C qw(x)){D[t]=o;H[t++]=w mY o+=m1 o,w-=zR;}Z9 q;if(pilot(p,D,H,P,q))goto publish;{K5 S mk;J z:p){mJ=mD[z]z9 h:p){mf=mD[h]Z y==x||R[x]>R[y]||anc[ms||anc[y][x])Q0;Q9 g=
Qb;J a:V[y]q0)if(C qw(a)&&!Z2[x][a]&&T[a]<=R[x]){g=Q1;Qf;mh!g)Q0;qy=mi o-m1 o,b=zR-mi p;ll d=ll(mi o)*zR-ll(m1 o)*mi p;if(a<0||b<0 m8 d<=0||m>96)Q0;zt n&&d>=0;++t)if(t!=x&&t!=y){G M=C qw(t)?T[t]:F[t],W=C qw(t)?R[t]:F[t]Z W>Qy(T[x],T[y])&&M<R[x])d+=m2(0LL,ll(a)*V[t].p+ll(b)*V[t].o);}mh d>0||(d==0&&x<y))S[y].set(x);mh mc>=P)m3}Qk Jv{K5 J9;U h;G head;ll val;};Q7<Jv>a,b;Q7<ca>B;Zy G tab[1<<17];G E[N];a.assign(1,Jv{C,O,0,0});B qj;J qZ<m;++t){E[t]=B mp;if(E[t]>12000000)m3 cg(tab,0,Jh tab);b qj;J mo<(G)a mp mQ{if(!(++cb&63)&&mc>=P)m3 Qd&u=ql;K5 I;J z=0;z<8;++z){U f=u.J9.a[z]&Ky[t].a[z]zc f){mJ=z*64+ma f);f&=f-qQ!u.J9.Zc(ck[y]))I.set(y qE J z=0;z<8;++z){U f=I.a[z]zc f){mJ=z*64+ma f);f&=f-qQ I.Zc(S[y]))Q0;++arcs;ll L=u.val+ll(u.head+D[t])*mi p+ll(H[t])*mi o;K5 J9=u.J9;J9.e(y);U h=u.h^Kt[y];G Q=h&131071;Q5(tab[Q]){Qd&v=b[tab[Q]-1]Z h==v.h&&!memcmp(&v.J9,&J9,Jh J9))Qf;Q=(Q+1)&131071;mh!tab[Q]m8 b mp==65536)m3 b qW{J9,h,u.head+mi o,zM 61});tab[Q]=b mp;B qW 0);}mE=tab[Q]-qQ L<b[k].val)b[k].val=L,B[E[t]+k]=(j<<9)|y;}}mh b zN)m3 a.Xz(b);}q=Q8;J i=m-1,k=0;i>=0 zA ca h=B[E[i]+k];q.a[p[mA=h&511;k=h>>9;}}publish:q qm;G K mk;jA{mf=q m5;if(zB K[x]zk jC za!K[y])m3 K[x]=1;mh q.c<mv){Qi=q qz}mn}Qa F(Y C){Q7<Q7<G>>A(1);jA A[0]qW i)zc!A zN&&mc<C){Qd p=Xt(A.Zr());A.Ko();G m=p mp,a=0,b=0,B=0 z2 m cm{G E=n,D z6 j=i;j<m mQ{Qd&v=V[mD[p[qO];E=m2(E,v.l);D=Qy(D,v.r);qk&&E<=p zu)Qf;if(j+1<m&&D>=p[j+1])Q0;G d=m2(j+1-i,m-j-1+i)Z d>B)B=d,a=i,b=j+1;}mh B){A.emplace_back(p mR+a,p mR+b);p.erase(p mR+a,p mR+b);A qW Xt(p))mY{++c;J mo<m mQ Ky[j]={};done+=leaf(p,C qE}}Q3 Trim{G dropped=0;Q9 b zI X zn<mi l||(Z2[x]&anc[y]).any()mM c(){jG{dropped+=erase_if(V[x]q0,mC y){X b(x,y);});erase_if(m1 Xd,mC y){X b(y,x);}qE}Q3 Sweep{X8 I=zP;Qc I BAD=zM 58,Zp=zM 61;G id[N],all[N],Xh,m,Ql[N],at[N],way[N],pa[N];I h[N],u[N],v[N],L[N],R[N],a[mw;Wf<N>Xd[N];Q9 edge zI X!Xd[ms&&!Xd[y][x];}I det zI X I(m1 o)*mi p-I(mi o)*zR;}q9 cycle zI q9 A,B;m0(;x;x=pa[x])A qW x);m0(;y;y=pa[y])B qW y);mK=0;Q5(A mp&&B mp&&A.Zr()==B.Zr()){t=A.Zr();A.Ko();B.Ko()
;}A qW t)zc B mp){A qW B.Zr());B.Ko();}Q5(A mp>4){Q9 C=Q1 z2 G(A mp)&&!C zq J j=i+2;j<G(A mp)qa{za!i&&j+1==G(A mp))Q0;G r=A[i],s=A[j]Z!edge(r,s))Q0;if(h[r]-h[s]==det(r,s))A.erase(A mR+qG,A mR+j);cc A=q9(A mR+i,A mR+j+1);C=Qb;Qf;mh!C)Qf;}X A;}Q9 field(G C,q9&B){m z6 qf<=Xh;i mS all[i]!=C)h[id[++m]=all[mA=Zp;G q[N];jB if(h[mU]==Zp){G b=0,t=0,A=mU;q[t++]=A;h[A]=pa[A]=0;Q5(b<t){mf=q[b++];jK{mJ=id[j]Z!edge(x,y))Q0;I D=h[x]-det(x,y)Z h[y]==Zp)h[y]=D,pa[y]=x,q[t++]=y;q3 h[y]!=D m8!C)B=cycle(x,y);m3}}}}mn}Qa Kd(){jF{mf=mD[i];Xd[x]=anc[x]z9 j=i-1;j>=1;j--){zJ||mi r<=zr){Xd[ms=1;Xd[x]|=Xd[y];}}}G C[N],D[N];jF{mf=mD[i];C[x]=zr;D[x]=zn;J qt<i qa{zJ)C[x]=Qy(C[x],C[y]+1 qE J i=n;i>=1;i--){mf=mD[i]z9 qt<i qa{zJ)D[y]=m2(D[y],D[x]-1 qE Qd B=mC x,m9){X zr==zn||(C[x]==i&&D[x]==i);};Q9 A[N]{};jF{mf=mD[i];A[x]=B(x,i)Z!A[x]){Qd E=Block::support(&x,1);A[x]=E[i]&&E.Q6()==1;}}Xh=0;I o=0,p=0;jF{mf=mD[i]Z A[x])p+=zR;}jF{mf=mD[i]Z A[x]){o+=m1 o;p-=zR;Q0;}all[++Xh]=x;Ql[Xh]=i;L[Xh]=o;R[Xh]=p;}}Qa Wg(mg,mK,G z){Q9 A=j>=t;mE=j+G(A);I l=L[k]+(A?V[z].o:0),r=R[k]+(A?0:V[z].p);jB{mf=mU;a[md=(Ql[k]<zr||zn<Ql[k]||(A?Xd[z][x]:Xd[x][z]))?BAD:(m-j)*h[x]+l*zR+r*m1 o;}}Qa Z1(m9){I d[N];Kj(d,m+1,Zp);Q9 B mk;at[0]=i;mg=0;do{mf=q2,C=0;I A=Zp;B[j]zl J qr)za!B[y]){I D=a[ms-u[x]-v[y]Z D<d[y])d[y]=D,way[y]=j;if(d[y]<A||(d[y]==A&&!at[y]))A=d[y],C=y;}u[i]+=A;J qr m8 B[y])u[at[y]]+=A,v[y]-=A;cc d[y]-=A;}j=C;}Q5(q2);do{mf=way[j];q2=at[x];j=x;}Q5(j);}Q9 emit(G z,mK,Y H){Z9 A=Q8;G B mk,E mk,D mk;if(z)A.a[Ql[t]]=z;jK{if(a[q2][j]==BAD zO x=id[q2];A.a[Ql[j+(j>=t)]]=x;E[x]=j;D[x]=q2;}jF B[A m5]=i;G F=0;m0(;;){Q9 C=Q1;jB{mf=mU;jJ if(B[x]>B[y]mH k=D[y],b=E[y],c=E[x]Z!k||m7[b]+a[k][c]!=m7[c]+a[k][b])m3 Xz(A.a[B[x]],A.a[B[y]]);Xz(B[x],B[y]);Xz(at[b],at[c]);Xz(E[x],E[y]);C zl}mh!C)Qf;if(!(++F&7)&&mc>=H)m3}jF{mf=A m5;if(B[x]!=i||i<zr||i>zn)m3 jC if(B[y]>=i)m3}A qm;Qi=A qz mn}Q3 T{G row[N],
nodes,dive,ways,leaves;I zero,W0,H;Q9 Jt;Y Qr;Q9 check(Qc Z9&p){Q9 A mk;J qt<=n qa{mf=p.ql;if(zB A[x]||j<zr||j>zn)m3 jC za!A[y])m3 A[x]zl}mn}Qk Jv{G l[N],r[N],col[N],Je[N];I U[N],V0[N];Q9 b(m9){I d[N];Kj(d,m+1,Zp);Q9 B mk;mg=0;col[0]=i;do{mf=col[j],C=0;I A=Zp;B[j]zl J qr)za!B[y]m8 l[x]<=y&&y<=r[x]){I D=a[ms-U[x]-V0[y]Z D<d[y])d[y]=D,way[y]=j;mh d[y]<A||(d[y]==A&&!col[y]))A=d[y],C=y;mh A==Zp)m3 U[i]+=A;J qr m8 B[y])U[col[y]]+=A,V0[y]-=A;q3 d[y]<Zp)d[y]-=A;}j=C;}Q5(col[j]);do{mE=way[j];col[j]=col[k];Je[col[qO=j;j=k;}Q5(j);mn}Q9 refresh zI G A[2],s z6 i:{x,y})if(mB>r[i])m3 q3 Je[i]<mB||Je[i]>r[qu{A[s++]=i;col[Je[mA=0;}J qe<s;k mS!b(A[k]))m3 mn}Qa e(mf,I*d)Qc{Kj(d,m+1,Zp);d[qi]=0;Q9 A mk;m0(;;mH j z6 k=1;k<=m;k mS!A[k]&&d[k]<d[j])j=k Z!j)Qf;A[j]zl J k=1;k<=m;k mS!A[k]mH i=col[k]Z mB<=j&&j<=r[i])d[k]=m2(d[k],d[j]+a[md-U[i]-V0[j]qE J k=1;k<=m;k mS k<l[x]||r[x]<k)d[k]=Zp;q3 d[k]<Zp)d[k]+=a[x qI-U[x]-V0[k]mM search(G A);};Q3 A{cd G style=2;G calls;I H;Qk Arc{mf,y;I val=0;Q7<I>F;};Q7<Arc>edges;I J2,initial,A,P,firstCheck;G E,updates,V5;Qa Zt(Qc Jv&B){G p[N];Wh(B.Je,m+1,p)z9 r=0;r<=8;r++){Q9 A=Q1;qn if(p[e.x]>p[e.y])Xz(p[e.x],p[e.y]),A=Qb Z!A){Z9 z=Q8;jB z.a[Ql[p[mA]=mU;if(check(z)){z qm;Qi=z qz++V5;}X;}}}I Qg(Qc Jv&z){I c=zero+A;jB c+=a[z.col[mA[i];X c mM L(Jv&z,Arc&e,I C m8 Jt||qg==C)X;++updates;I B=C-qg;A+=B;qg=C;J i:{e.x,e.y}){z.col[z.Je[mA=0;qT=Zp;J j=z.mB;j<=z.r[i]qa{a[md+=B*j;qT=m2(qT,a[md-z.V0[j]);}B=-B;mh!z.b(e.x)||!z.b(e.y)){Jt=Qb;X;}J2=Qg(z);Zt(z)mM adjust(Jv&z,Arc&e){mf=e.x,y=e.y;Qd A=[&](){X z.qi+1-z.Je[y];}Z(!qg&&A()<=0)||A()==0)X;Qc I E=4000000000LL;I F=qg,C=J2;Qd B=[&](I l){L(z,e,l)Z J2>C)C=J2,F=l;}Z A()<0)B(0)Z A()<=0)X;I l=qg,b=J2;G p=A()z9 qe<6&&A()>0&&qg<E;k++mH s=z.qi,t=z.Je[y];I D=a[x][t]+a[y][s]-a[x][s]-a[y][t];l=qg;b=J2;p=A();B(m2(E,l+Qy(1LL,(D+s-t)/(2*(s-t)))));}J qe<8&&A()<0&&qg>l+1;k++){I r=qg,H=J2;G q=A();I t=X3((H-q*r-b+p*l+(p-q)/2)/(p-q),l+1,r-1);B(t)Z A()>0){l
=t;b=J2;p=A();B(r qE B(F)mM pass(Jv&z,Arc&e,Q9 A){mf=e.x,y=e.y,k=A?y:x;if(z.qi+1==z.Je[y])X;if(z.qi<z.Je[y]&&e.F[z.Je[y]-1]==e.F[z.qi])X;I d[N],D[N]Z style==2)z.e(k,d);cc J s=1;s<=m;s++)d[s]=(s<z.l[k]||s>z.r[k])?Zp:a[k][s]-z.U[k]-z.V0[s];I w=Zp;Q9 B=Q1;J me<=m zq{mg=A?m-i:i;I f=A?e.F[j]:-e.F[j];qk)w=m2(w,f+d[j+G(A)]);D[j]=(A?1:-1)*m2(4000000000LL,w-f);B|=D[j]!=0;mh!B)X;J mo<=m qa e.F[j]+=D[j]z9 i:{x,y}){z.col[z.Je[mA=0;qT=Zp;J j=z.mB;j<=z.r[i]qa{a[md+=i==x?D[j]:-D[j-1];qT=m2(qT,a[md-z.V0[j]);}mh!z.b(x)||!z.b(y)){Jt=Qb;X;}I C=J2;J2=Qg(z)Z J2<C){Jt=Qb;X;}Zt(z);++calls mM O(Jv&z){H=J2;qn{e.F.resize(m+1)z9 mo<=m qa e.F[j]=qg*j;mh!style)X;J p=0;p<10;p++){I b=J2;qn{if(Jt||calls>=240||mb||mv<=W0||mv<=J2)X;pass(z,e,!(p&1));mh p%2&&J2==b&&p>=5)X;}}Qa R(Jv&z,G B){jB J j:V[mU]q0)if(row[j])edges qW{i,row[j]});initial=P=J2=Qg(z);Zt(z);firstCheck=mv;J qe<B;k++){I A=J2;++E;qn{if(Jt||updates>2048||mb||mv==J2||mv<=W0)X;adjust(z,e);mh J2<=A)X;}}}Qa Jv::search(G C){X8 Q3 A;if(Jt||mv<=W0)X;if(C>288||mb){Jt=Qb;X;}dive=Qy(dive,C);++nodes;I N=Qg(*this),D=-qQ N>=mv||N>W0)X;mf=0,y=0;Q9 L=Q1;qn{m9=e.x,j=e.y;if(mB>=r[j])X;I K=Qy(0LL,e.F[qA-1]-e.F[r[mA);G E=Je[i]+1-Je[j];N+=K;I M=E>0?(I(1)<<55)+(qg+1)*E:e.F[Je[j]-1]-e.F[Je[mA-K;if(M>D&&M>0)D=M,x=i,y=j,L=E>0;mh N>=mv||N>W0)X Z!L||C<6)Zt(*this)Z mv<=W0||N>=mv||!x)X;qy=qi,b=Je[y],z=x,t=0;Q9 B=Qb;if(L){t=(a+b)/2;if(t<l[x])t=l[x];B=(t-b>=a-t)mY{G f=m2(r[x],b-1)-a,g=b-Qy(l[y],qH)Z f>=g){z=x;t=a+(f+1)/2;B=Q1 mY{z=y;t=b-g/2;B zl}}J H=0;H<2;H++){Qd w=make_unique<Jv>(*this)Z B^H)w->r[z]=m2(r[z],t-1);cc w->l[z]=Qy(l[z],t);w->l[y]=Qy(w->l[y],w->l[x]+1);w->r[x]=m2(w->r[x],w->r[y]-1);++ways;if(w->refresh(x,y))w->search(C+1)Z Jt||mv<=W0)X;}}Qa P(Y C,I B){Qr=C;W0=B;Qd z=make_unique<Jv>();jK{z->col[j]=q2;z->Je[q2]=j;row[id[qO=j;}zero=mv;jB{z->U[i]=u[i];z->V0[i]=v[i];mf=mU;z->mB=G(lower_bound(Ql+1,Ql+m+1,zr)-Ql);z->r[i]=G(upper_bound(Ql+1,Ql+m+1,zn)-Ql)-1;zero-=a[row[mD[Ql[mA]][i];}A::R(*z,6)Z!Jt&&mv
>W0&&mc<Qr)A::O(*z);cc X;H=A::J2;z->search(0 qE
#pragma GCC push_options
#pragma GCC optimize("O3,no-unroll-loops")
Q3 W{cd G CAP=32,K=8;cd I F=1000000000000000LL,Ze=4LL<<60;G z[K],r,full,Jx,ncut;G Qt;G Qw[N],index[N],marker[N],T[N],old[N];I Jb,pr[N][CAP],nodes;Y stop;Q9 Xa=Q1;Qk Wb{G n,to[K],item[K];I cost[K];Qa add(G A,m9,I c){to[n]=A;item[n]=i;cost[n++]=c;}};Q7<Wb>K2;Q7<I>Xk,w[CAP],W3[CAP],Xq;Q4 I*plane(G q){X Xk.data()+size_t(my ca(q/Qt))*Qt+q%Qt)*Qt qD I*Wg(G q){Zy I tmp[N];I*a=plane(q),*b=Xq.data()+q/Qt*Qt;jB tmp[i]=m2(F,m7+b[qu;X tmp;}Q9 find(G A,G B){q9 C;if(field(0,C)){r=A;mn}if(A==B||mc>=stop)m3 zE C){mE=1;Q5(all[k]!=x)k++;Xz(all[k],all[Xh]);--Xh;Q9 D=find(A+1,B);++Xh;Xz(all[k],all[Xh]zm D){z[A]=x;mn}if(mc>=stop)m3}m3}Qa setup(){full=(1<<r)-1;Qt=m+1;Jx=(full+1)*Qt;K2.resize(Jx);Xk.assign(size_t(r+1)*Qt*Qt,2*F);Xq.assign(Jx,2*F);jB index[mU]=i;J qZ<r;t++)marker[z[t]]=1<<t;J s=0;s<=full;s++){I A=0,B z6 d=0;d<r;d mS s>>d&1)A+=V[z[d]].o;cc B+=V[z[d]].p;jB{mf=mU;Q9 C=Qb;J d=0;d<r;d mS(s>>d&1)?Xd[z[d]][x]:Xd[x][z[d]])C=Q1;if(C)Xq[s*Qt+i]=A*zR+B*m1 o;}J qe<=m;k++mH q=s*Qt+k,j=my ca(s))+k+qQ j>Xh)Q0;J d=0;d<r;d mS!(s>>d&1)){mf=z[d];Q9 C=zr<=Ql[j]&&Ql[j]<=zn z2 r&&C;i mS!(s>>i&1)&&Xd[x][z[mA)C=Q1;if(C)K2[q].add(q+Qt*(1<<d),d,(L[j]+A)*zR+R[j]*m1 o);mh k==m)Q0;if(!(s&(s+1))){I*b=plane(q);jB{mf=mU;if(zr<=Ql[j]&&Ql[j]<=zn)b[i]=(m-k-1)*h[x]+L[j]*zR+R[j]*m1 o;}}}}Jb=mv;G q z6 qt<=Xh qa{mf=all[j]Z!marker[x]){I c=Wg(q)[index[x]]Z c==F)qq;}Jb-=c;Qw[j]=-1;q++mY{G d=mj ca(marker[x]));Qw[j]=d;Wb&t=K2[q];G u=0;Q5(u<t.n&&t.item[u]!=d)u++Z u>=t.n)qq;}Jb-=t.cost[u];q=t.to[u];}mh q!=Jx-1)Xa=Qb;Kj(old,m+1,-1)mM gauge(){I d=v[1];jK v[j]-=d,u[j]+=d;}I W9(mH q=0,k=0;I A=Jb;J qt<=Xh qa{G d=Qw[j]Z d<0){T[++k]=q++;Q0;}Qd&g=K2[q];m9=0;Q5(i<g.n&&g.item[i]!=d)++i;qk>=g.n)qq 0;}A+=g.cost[i];q=g.to[i];mh q!=Jx-1||k!=m)qq 0;}G E[N],C=0;jK if(old[j]!=T[j]){old[j]=T[j];I*b=Wg(T[j]);v[j]=Ze;E[C++]=q2?q2:j;q2=0;jB a[md=b[i],v[j]=m2(v[j],b[i]-u[qu;}J me<C zq Z1(E[qu;gauge();Z9 B=Q8;k z6 qt<=Xh qa{if(Qw[j]>=0)B.a[Ql[qO=z[Qw[qO;cc{k++;B.a[Ql[qO=id[at[k]];A+=a[at[k]qI;}}Q9 D mk,F=Qb;J qt<=n qa{mf=B.ql;F&=!D[x]&&zr<=j&&j<=zn;jC F&=D[y];D[x]
zl}if(F){B qm;if(B.c!=A)qq A;mh B.c<mv){Qi=B qz}}q3 A<mv)Xa=Qb;X A mM cut(mH d=ncut++;w[d].resize(Jx);W3[d].assign(Jx,Ze);W3[d].Zr()=0;pr[0][d]=Jb;jB pr[0][d]+=u[i]z9 q=Jx-2;q>=0;q--){I A=Ze;if(q%Qt!=m){I*b=plane(q),*z=Xq.data()+q/Qt*Qt;I t=Ze;jB t=m2(t,m2(F,b[i]+z[qu-u[qu;w[d][q]=t;if(W3[d][q+1]<Ze)A=t+W3[d][q+1];}Wb&g=K2[q]z9 mo<g.n qa A=m2(A,g.cost[j]+W3[d][g.to[qO);W3[d][q]=A;}}Q9 uncovered(G q,G B m8(++nodes&1023)==0&&(mc>=stop||nodes>5000000))qq Q1;mh q==Jx-1)mn Qd&g=K2[q];Qk Child{I b;mE,Qe;};Child A[K+1];G F z6 i=(q%Qt<m?-1:0);i<g.n zq{G E=i<0?q+1:g.to[i]Z W3[0][E]==Ze)Q0;I D=-Ze;J d=ncut-1;d>=0;d--){I z=pr[B][d]+(i<0?w[d][q]:g.cost[qu+W3[d][E];D=Qy(D,z)Z D>=mv)Qf;}if(D>=mv)Q0;G C=F++zc C&&D<A[C-1].b)A[C]=A[C-1],--C;A[C]={D,i,E};}J mo<F qa{m9=A[j].k;Qw[B+1]=i<0?-1:g.item[i]z9 d=0;d<ncut;d++)pr[B+1][d]=pr[B][d]+(i<0?w[d][q]:g.cost[i]zm uncovered(A[j].Qe,B+1))mn if(Xa)m3}m3}Q9 refit(){mf[N];Wf<N>D;jB{x[i]=id[at[mA;J k=1;k<i;k mS Xd[x[k]][x[i]])m3}Qk Row{I f[2];G via[2];};Q7<Row>v(Jx);v.Zr().f[0]=0;v.Zr().f[1]=Ze;J A=Jx-2;A>=0;A--mH k=A%Qt;Qd&E=v[A];Qd&g=K2[A];Qd H=mC i){X m2(F,plane(A)[at[mA+Xq[A/Qt*Qt+at[mA);}z9 a=0;a<2;a++){E.f[a]=Ze;E.via[a]=-3;if(a&&(k==0||k==m))Q0;Qd C=[&](I sum,G op m8 sum<E.f[a])E.f[a]=sum,E.via[a]=op;}Z k<m){C(v[A+1].f[0]+H(a?k:k+1),-1)Z!a&&k+1<m&&!Xd[x[k+2]][x[k+mG)C(v[A+1].f[1]+H(k+2),-2);}J h=0;h<g.n;h++)C(v[g.to[h]].f[a]+g.cost[h],h qE I c=v[0].f[0]Z c>=Ze/2||Jb+c>=mv zO A=0,a=0,k=0;Z9 B=Q8;G p[N];zt Xh;t++mH h=v[A].via[a]Z h==-3)m3 if(h<0){p[t]=-1;B.a[Ql[t]]=x[h==-2?k+2:a?k:k+1];a=h==-2;A++;k++mY{Qd&g=K2[A];p[t]=g.item[h];B.a[Ql[t]]=z[p[t]];A=g.to[h];}mh A!=Jx-1||a)m3 zt n;t++mH b=B.a[t]Z D[b]||t<V[b].l||t>V[b].r)m3 zx V[b].Xd)za!D[y])m3 D[b]zl}B qm;if(B.c!=Jb+c)m3 Qi=B qz Wh(p+1,Xh,Qw+1);mn}Qa run(Y C){stop=C;Q9 F=Q1;G B[N],E=Xh,A=0;Wh(all,Xh+1,B);q9 D;Q5(A<=K&&!field(0,D)){A++;zE D){m9=1;Q5(i<=Xh&&all[i]!=x)++i
;qk<=Xh)all[i]=all[Xh--];}}Xh=E;Wh(B,Xh+1,all)Z A>K)X;J i=Qy(2,A);i<=K&&!F zq F=find(0,i)Z!F||!r||!m||mc>=C)X;setup()zc mc<C&&!Xa){W9(zm Qm||Xa||mc>=C||ncut>=CAP)Qf;if(refit()m8 Qm)Qf;Q0;}cut(zm!uncovered(0,0))Qf;}qL(Xq);qL(Xk);Q7<Wb>().Xz(K2)z2 ncut zq qL(w[qu,qL(W3[qu;}
#pragma GCC pop_options
}Qa run(Y C){Kd(zm!Xh)X;q9 A;G z=0 Z!field(0,A)){zE A)if(field(x,A)){z=x;Qf;mh!z){W::run(C);X;}}G l=Xh+1,r=l;if(z){l=G(lower_bound(Ql+1,Ql+Xh+1,V[z].l)-Ql);r=G(upper_bound(Ql+1,Ql+Xh+1,V[z].r)-Ql)-1;}Kj(u,m+1,0);Kj(v,m+1,0);Kj(at,m+1,0);jK Wg(j,l,z);jB{Z1(i)Z mc>C)X;}m0(mK=l;t<=r;t++m8 mc>C)X;if(t!=l){I D=v[1];jB{u[i]+=D;v[i]-=D;}mg=t-1,E=q2;q2=0;Wg(j,t,z);v[j]=Zp;jB v[j]=m2(v[j],a[md-u[qu;Z1(E);}Q9 F=emit(z,t,C)Z F&&Qm)X Z!z&&!F&&mc<C)T::P(Z4*.32,B qE}
#pragma GCC push_options
#pragma GCC optimize("O3,no-unroll-loops")
Q3 cfBX{X8 i64=zP;cd G M=505;G n,Q,o[M],p[M],D[M],F[M],S[11][11]{},R[11][11]{};i64 B,Za;std::q9 to[M],topo;Y A(){X::mc;}Q3 Zz{mE,m,h[11];i64 s;Q7<Q7<G>>units;Q9 verify(Qc G*r,G*A){G C[M]={},t=0;i64 c=::Cbase,D z6 qf<=k zq{G b=r[i]-qQ b<0||b>=k)m3 zE units[b]m8 C[x]||++t>::zn||t<::zr)m3 C[x]=t;A[t]=x;c+=D*::zR;D+=::m1 o;}mh t!=::n||c!=s||c>B)m3 m0(mf=1;x<=::n;++x)zx::V[x]q0)if(C[x]>=C[y])m3 mn}Q9 install(Q7<Q7<G>>&&a,G*L,G*H,i64 K,Y P){G b=a mp,c[M]={},N[11]{},C[11]{},U[11]{}Z b<1||b>=n||K>B||A()>=P zO W=0,T[M]z2 b zq zE m7 m8 zB c[x])m3 c[x]=qG;T[x]=++W;mh W!=n)m3 q9 g[11],q;Wf<11>O[11];zf)zx to[x]mH u=c[x],v=c[y]Z u==v m8 T[x]>=T[y])m3 Q0;mh!O[u][v]){O[u].set(v);g[u]qW v);U[v]++;C[v]++;}}J qf<=b;i mS!C[i])q qW i);m0(size_t me<q mp zq{mf=q[i];zx g[x]){L[y]=Qy(L[y],L[x]+1)Z!--C[y])q qW y);}mh q mp!=size_t(b))m3 J i=b-1;i>=0;i--){mf=q[i];zx g[x])H[x]=m2(H[x],H[y]-1)Z L[x]>H[x])m3}J qf<=b zq C[i]=U[i]z9 qt<=b qa{mf z6 qf<=b;i mS!C[i]&&L[i]<=j&&j<=H[i]&&(!x||H[i]<H[x]))x=i Z!x)m3 N[j]=x;C[x]=-1;zx g[x])--C[y];mh A()>=P)m3 units=Xt(a);k=b;s=K;Wh(N+1,k,h+1);G f[M]Z!verify(h,f))m3 J qf<=b zq J qt<=b qa{mf=units zu.Zr(),y=units[j-1].front();S[md=::E[ms.g;R[md=::E[ms.e;}J qt<=b qa{G d=0,l=0,I z6 x:units[j-1]){Za+=i64(d)*::zR;d+=::m1 o;l+=::zR;if(I)Q+=::E[I][x].g;I=x;}o[j]=d;p[j]=l;D[j]=L[j];F[j]=H[j];to[j]=Xt(g[j]);}n=b;J me<=qU zq{S[i][qU]=S[qU][i]=R[i][qU]=R[qU][i]=0;}m=1;mn}}Qk Zj{qy[11]{},Je[11],e[11],T,E;i64 C;Y d;Qa Uo(){a[0]=a[qU]=e[0]=E=0;C=Za;T=Q;jF{mf=m7,u=a zu;qi=i;C+=i64(e zu)*p[x];e[i]=e zu+o[x];T+=S[u][x];E+=R[u][x];}h()qD Qa h(){d=(T>0?log(Y(T)):-10.)-C/Y(B)-q7 E qD Y Fk()Qc{X d;}Q9 b()Qc{Q9 A[11]={};jF{mf=m7;if(zB A[x]||qi!=i||i<D[x]||i>F[x])m3 A[x]zl zx to[x])if(Je[y]<=i)m3}mn}};Q3 N{Qk Zi{q9 a;i64 O=0,P=0;};Q7<Zi>Ji;Q9 e(Y U,Q9 I=Q1 m8 n<20 zO c=2147483647,f=2147483647;zf){c=m2(c,o[x]);f=m2(f,p[x]);}q9 Q[M];G r[M]={},w[M]={},T[M]={},N=0,V=0;Q9 W=Q1;zf){Q[x]=to[x];stable_sort(Q[x]mR,Q[x]zV,[](G u,G v){X i64(p[u])*o[v
]>i64(p[v])*o[u];});}Qd g=[&](Qd&&self,mf)->Q9{za++V%512==0&&A()>=U){W=Qb;m3}zx Q[x])if(T[y]!=N){T[y]=N Z!r[y]||self(self,r[y])){r[y]=x;w[x]=y;mn}if(W)m3}m3};zE topo){++N;g(g,x)Z W)m3}Ji qj;zE topo)za!r[x]){Q7<Zi>q;m0(mJ=x;y;y=w[y]){q qW{{y},o[y],p[y]})zc q mp>1){Qd&a=q[q mp-2],&b=q.Zr(zm a.P*b.O>=b.P*a.O)Qf;a.a.insert(a.a zV,b.a mR,b.a zV);a.O+=b.O;a.P+=b.P;q.Ko(qE m0(Qd&a:q){Zi K;i64 R z6 y:a.a){K.a qW y);K.O+=o[y];K.P+=p[y];R+=i64(p[y])*a.O-i64(o[y])*a.P;if(R>0)m3 za!R){Ji qW Xt(K));K=Zi{};}mh!K.a zN)m3}}if(Ji mp>=size_t(n)||Ji zN||(I&&Ji mp>9)||A()>=U)m3 stable_sort(Ji mR,Ji zV,[](Qc Zi&a,Qc Zi&b){X a.P*b.O>b.P*a.O;});mE=Ji mp,L[11],H[11];i64 C=Za,S z6 qf<=k zq zE Ji zu.a){C+=S*p[x];S+=o[x];mh C>B)m3 i64 m=B-C;m0(Qc Qd&a:Ji){i64 R=0;m0(size_t mo+1<a.a mp qa{mf=a.ql;R+=a.O*p[x]-a.P*o[x]Z R>=0||(zi m)*a.O>=zi-R)*c&&zi m)*a.P>=zi-R)*f))m3}}J i=1,E=1;i<=k;mH j=i;Qc Qd&a=Ji zu;Q5(j<k&&Ji[j].P*a.O==a.P*Ji[j].O)j++Z j<k){Qc Qd&b=Ji[j]Z zi m)*a.O*b.O>=zi a.P*b.O-b.P*a.O)*c*c&&zi m)*a.P*b.P>=zi a.P*b.O-b.P*a.O)*f*f)m3}G d=a.a mp;J v=i;v<=j;v++){Qc Qd&b=Ji[v-1]Z b.a mp!=size_t(d)zO l=E,h=E+(j-i)*d;J qZ<d;t++){mf=b.a[t];l=Qy(l,D[x]-t);h=m2(h,F[x]-t);mh l>h)m3 L[v]=i+(l-E+d-1)/d;H[v]=i+(h-E)/d;if(L[v]>H[v])m3}E+=(j-qG)*d;i=j+1;}Q7<Q7<G>>s(k)z2 k zq s[i]=Xt(Ji[i].a);X Zz::install(Xt(s),L,H,C,U);}}Qa K(m8::Qm||::n<20)X;G S=0,P z6 qf<=::n zq S+=::mz Xd zN,P+=::V[i]q0 zN;if(S>9||P>9)X;n=::n;Q=::Q;B=::B;Za=::Cbase;topo.assign(::top,::top+n);jF{o[i]=::mz o;p[i]=::mz p;D[i]=::mz l;F[i]=::mz r;to[i]=::V[i]q0;mh!N::e(std::m2(::Z4*.21,::mc+.039),Qb)||!Zz::m||n>9)X;G H=0;m0(Qd&W:Zz::units)m0(ca qt<W mp qa H+=::E[W[j-mG[W[qO.e;Zj z;G U[M],R[M],O=0,L=0;i64 I=0;Y A=-1e100;std::Wh(Zz::h+1,n,z.qH);std::sort(z.qH,z.a+qU);do{z.Uo();Y v=z.Fk(zm z.C<=B&&z.b()&&(A<-1e99?Qb:z.T>0&&z.T==O?zi z.C-I)*500000<zi L-z.E)*B:v>A)&&Zz::verify(z.a,U)){A=v;O=z.T;L=z.E;I=z.C;std::Wh(U+1,::n,R+1 qE Q5(std::next_permutation(z.qH,z.a+qU)zm A<-1e99)X;::Z9 a;std::Wh(R+1,::n,a.qH);a qm
;if(a.c==I&&a.c<=::B&&a.g==O&&a.e==L+H){::Qi=a;::retain(qE}
#pragma GCC pop_options
Q3 cfQG{Q9 b(Z9&z){G A[N]{};jF{mf=z m5;if(zB A[x]zk A[x]=i;}zf)jJ if(A[x]>=A[y])m3 z qm;if(z.c<=B){Qi=z qz}mn}Qa c(){::Z9 z;G C mk,E mk,B mk;J qZ<n;t++){mf=top[t];G A=0;jC za!C[y]&&(!A||B[y]>B[A]))A=y;if(A){C[A]=x;B[x]=B[A]+1 mY E[x]=1;}Qk Chunk{G O,P,f,z;};Chunk R[N],s[N];G M=0;zf)if(E[x]mH Q z6 y=x;y;y=C[y]){Chunk w{mi o,mi p,y,y}zc Q&&ll(s[Q-1].O)*w.P>ll(s[Q-1].P)*w.O){Qd&F=s[--Q];w.O+=F.O;w.P+=F.P;w.f=F.f;}s[Q++]=w;}J qe<Q;k++)R[M++]=s[k];}stable_sort(R,R+M,[](Qc Chunk&u,Qc Chunk&v){X ll(u.O)*v.P<ll(v.O)*u.P;});G H[N],S=0 z2 M zq m0(mf=R[i].f;;x=C[x]){z.a[++S]=x;H[x]=S;if(x==R[i].z)Qf;}if(b(z))X;G d mk,L mk;Q9 K mk;jF{d[i]=mz Xd mp;L[mz r]++;}J k=1;k<=n;k++mH D=k,I=0;m0(;D<=n;D mS(I+=L[D])==D-k+1)Qf;mJ=0;jF za!K[i]&&!d[i]&&mz l<=k&&mz r<=D&&(!y||H[i]<H[y]))y=i Z!y)X;z.a[k]=y;K[y]zl L[mi r]--z9 v:V[y]q0)d[v]--;}b(z qE 
#pragma GCC push_options
#pragma GCC optimize("O3,no-unroll-loops")
Q3 cfSplit{X8 u64=std::Zo;X8 u32=std::uint32_t;Zy u64 randstate=1123581321345589ULL;Q4 u32 rnd(){u64 x=randstate;x^=x<<7;x^=x>>9;randstate=x;X u32(x)qD G rn(G n){X u64(rnd())*n>>32 qD Y ru(){X(rnd()+0.5)*2.3283064365386963e-10;}::Z9 s,low;Qa splitMin(Qc G color[]){mf[::N],y[::N],nx=0,ny=0,bID[::N]={},sp[::N]={},so[::N]={};jF{G v=s m5 Z color[v]){y[++ny]=v;bID[v]=ny;sp[ny]=sp[ny-1]+::V[v].p;so[ny]=so[ny-1]+::V[v].o mY{x[++nx]=v;}mh!nx||!ny)X;G cfMnRow[::N]={},mx[::N];Kz(mx,mx+nx+2,ny);J qf<=nx zq{G v=x[i];cfMnRow[i]=Qy(0,::V[v].l-i);mx[i]=m2(ny,::V[v].r-i);J u: ::V[v].Xd)if(bID[u])cfMnRow[i]=Qy(cfMnRow[i],bID[u]);J u: ::V[v]q0)if(bID[u])mx[i]=m2(mx[i],bID[u]-1);}J qt<=ny qa{G v=y[j],L=::V[v].l-j,H=::V[v].r-j Z L>0&&L<=nx)mx[L]=m2(mx[L],j-1)Z H>=0&&H<nx)cfMnRow[H+1]=Qy(cfMnRow[H+1],j);}J i=2;i<=nx zq cfMnRow[i]=Qy(cfMnRow[i],cfMnRow zu);J i=nx-1;i>=1;i--)mx[i]=m2(mx[i],mx[qG]);::ll D[2][::N];D[0][0]=0;cfMnRow[0]=mx[0]=0;Zy ca short Zr[::N][::N];J qf<=nx zq{if(cfMnRow[i]>mx[i])X;mE=cfMnRow zu,arg=k,v=x[i];::ll bestV=9223372036854775807LL;J j=cfMnRow[i];j<=mx[i]qa{m0(;k<=j&&k<=mx zu;k mS D[(i-1)&1 qI<bestV){bestV=D[(i-1)&1 qI;arg=k;}D[i&1][j]=bestV+::ll(::V[v].p)*so[j]-::ll(::V[v].o)*sp[j];Zr[md=arg;}}mg=cfMnRow[nx];J k=j+1;k<=mx[nx];k mS D[nx&1 qI<D[nx&1][j])j=k;G Kz=n,jy=ny;J i=nx;i>=1;i--){Q5(jy>j)s.a[Kz--]=y[jy--];s.a[Kz--]=x[i];j=Zr[md;}Q5(jy>0)s.a[Kz--]=y[jy--];s qm Z s.c<low.c)low=s mM run(m8::Qm||::n<2||!::Sweep::T::check(::Q8))X;low=::Q8;Y now=::mc,Qr=now+(::Z4-now)*.55;s=low;G color[::N]={};J rep=0;rep<4500&&low.c>::B&&::mc<Qr;rep++m8!((rep+1)%50))s=low;G style=rep%6,block=1+rn(Qy(1,n/2)),cut=1+rn(n-1);Y u=ru();G X0=rn(2);jF{G v=s m5 Z style==0)color[v]=(i<=cut);q3 style==1)color[v]=rn(2);q3 style==2)color[v]=((i+cut)/block)&1;q3 style==3 m8 rn(6)==0)X0^=1;color[v]=X0;}q3 style==4)color[v]=(::V[v].p*5.0/(::V[v].o+5.0*::V[v].p)>u);cc color[v]=::V[v].Xd zN||rn(12)==0?rn(2):color[::V[v].Xd[rn(::V[v].Xd mp)]];}splitMin(color);mh low.c<=::B&&::Sweep::T::check(low)){::Qi=low;::retain(qE}
#pragma GCC pop_options
G main(){Z3();mv=zM 62;W5(0.)Z n>1){J me<65536 cm logt[i]=log((i+.5)/65536.)z2 8&&(!Qm||i<2)cm W5(qd*.25)Z!Qm){Density::compute();W5(0.,Qb)Z!Qm)cfBX::K(zm!Qm)cfQG::c(zm!Qm)Sweep::run(Z4*.32)Z!Qm){Qi=Q8;tiled(Z4*.8);mh!Qm)Frame::l(Z4*.81)Z!Qm)Peel::F(Z4*.26)Z!Qm)Fray::L(Z4*.68);if(!Qm)cfSplit::run();}Qi=Q8;X4(zm!Qm)anneal(mc,Z4,Qb)Z Qm&&mc+.002<Z4){Trim::c();zQ lists(Q+n*85000.);Y D=.09;initSpan();Y B=mc;anneal(B,B+(Z4-B)*D,Q1);chained(Z4 qE j::A();Qd&C=Qm?Qv:Q8;jA printf("%d%c",C m5," \n"[i==n]);}
