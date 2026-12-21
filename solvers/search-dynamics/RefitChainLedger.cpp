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
#define Z min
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
#define Qn else
#define Qo pivot
#define Qp constexpr
#define Qq delta
#define Qr end
#define Qs reroute
#define Qt width
#define Qu choices
#define Qv best
#define Qw original
#define Qx mandatory
#define Qy max
#define Qz size
#define J0 cost
#define J1 before
#define J2 lower
#define J3 changed
#define J4 left
#define J5 limit
#define J6 price
#define J7 start
#define J8 highest
#define J9 rest
#define Ja bestVal
#define Jb constant
#define Jc progress
#define Jd unsigned
#define Je pos
#define Jf seen
#define Jh sizeof
#define Ji states
#define Jj release
#define Jk bits
#define Jl depth
#define Jm right
#define Jn cap
#define Jo active
#define Jp prev
#define Jq total
#define Js hash
#define Jt timeout
#define Ju backwards
#define Jv State
#define Jx nstate
#define Jz second
#define X0 last
#define X1 live
#define X2 weak
#define X3 clamp
#define X4 reset
#define X5 stamp
#define X6 state
#define X7 trial
#define X8 using
#define X9 val
#define Xa halted
#define Xb memcpy
#define Xc rank
#define Xd pre
#define Xe Recourse
#define Xf alternate
#define Xg arcHistory
#define Xh num
#define Xi rescue
#define Xj scanned
#define Xk weight
#define Xl after
#define Xm ready
#define Xn pick
#define Xo Group
#define Xp base
#define Xq change
#define Xr key
#define Xs memset
#define Xt move
#define Xu owner
#define Xv paid
#define Xw parent
#define Xx root
#define Xy row
#define Xz swap
#define Z0 trace
#define Z1 augment
#define Z2 desc
#define Z3 read
#define Z4 LIMIT
#define Z5 first
#define Z6 index
#define Z7 slope
#define Z8 tryIt
#define Z9 Plan
#define Za cursor
#define Zb done
#define Zc intersects
#define Zd random
#define Ze Never
#define Zf ceiling
#define Zg discount
#define Zh head
#define Zi mobility
#define Zj need
#define Zk pending
#define Zl priority
#define Zm rightEnd
#define Zn shift
#define Zo uint64_t
#define Zp INF
#define Zq all
#define Zr back
#define Zs backup
#define Zt candidate
#define Zu future
#define Zv high
#define Zw plan
#define Zx rounds
#define Zy static
#define Zz step
#define K0 top
#define K1 extra
#define K2 graph
#define K3 items
#define K4 nth_element
#define K5 Mask
#define K6 mask
#define K7 side
#define K8 stop
#define K9 advance
#define Ka balance
#define Kb forward
#define Kc leftEnd
#define Kd prepare
#define Ke rebuild
#define Kf support
#define Kg witness
#define Kh cross
#define Ki degree
#define Kj fill_n
#define Kk finish
#define Kl lowFirst
#define Km mode
#define Kn otherPivot
#define Ko pop_back
#define Kp rescueMode
#define Kq cf_span_v213
#define Kr table
#define Ks target
#define Kt token
#define Ku used
#define Kw out
#define Kx Pend
#define Ky cand
#define Kz fill
#define W0 goal
#define W1 oldW
#define W2 pool
#define W3 tail
#define W4 Learn
#define W5 construct
#define W6 empty
#define W7 seed0
#define W8 share
#define W9 solve
#define Wa Edge
#define Wb Node
#define Wc attempt
#define Wd band
#define We beam
#define Wf bitset
#define Wg column
#define Wh copy_n
#define Wi follow
#define Wj groups
#define Wk initial
#define Wl length
#define Wm now
#define Wn pref
#define Wo radius
#define Wq task
#define Wr Move
#define Ws accepted
#define Wt diff
#define Wv float
#define Ww heap
#define Wx lost
#define Wy mean
#define Wz must
#define V1 noise
#define V2 recorded
#define V3 stack
#define V4 steps
#define V5 valid
#define V6 wait
#define V9 cutset
#define Va del
#define Vb drop
#define Vc forbid
#define Vd invB
#define Vf load
#define Vg mark
#define Vh regret
#define Vi unique_ptr
#define Vj unselected
#define Vk update
#define Vl widthChord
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
#define M ;if(
#define m3 X Q1;
#define m4 Qi.a
#define m5 .a[i]
#define m6 if(!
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
#define mp .Qz()
#define mq dc=ll(po[d]-po[b])*(pp[b]-pp[a])-ll(po[b
#define ms x][y]
#define mt ;++i)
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
#define mI Y Qr)
#define mJ G y
#define mK G t
#define mL rng()
#define mM ;}Qa
#define mN -Ledger::S/2
#define mO p0)<<1)|((e3>e2)&(p1>p0))|((e1>e0)&(p1<=p0)
#define mP Zj[i].has(j)){Zj[i].set(j);succ[j][cnt[j]++]
#define mQ ;++j)
#define mR .begin()
#define mS ++)if(
#define mU id[i]
#define mV Xv>=0)h-=Ledger::toll[Xv]*Q2;if(h>Jz-K1)audit
#define mW beta*Qy(-250000,Z(0,X2))-coeff*dc+temp*jitter()
#define mX {G h=Z(3,(t-1)/5);K4(a,a+h,a+t,greater<G
#define mY ;}Qn
#define mZ G(op[k]))*G(a>>32)-ll(G(a))*G(op[k]>>32
#define q0 .suc
#define q1 ){Kz(Xy+l,Xy+p+1,neg)
#define q2 at[j]
#define q3 Qn if(
#define q4 Je(b,i,s,j)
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
#define qg e.X9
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
#define qv 1;u<=Qr;++u)Z8(Qo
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
#define qK Ledger::
#define qL Q7<I>().Xz
#define qM }[[gnu::always_inline]]Q4 Qa
#define qN pr[Zz][d]+(i<0?w[d][q]:g.J0
#define qO j]]
#define qP Qf;Q9 bad=Q1;if
#define qQ 1;if(
#define qR +Zz(k,j,t,i,s))
#define qS +Zz(k,i,s,j,t))
#define qT z.U[i]
#define qU n+1
#define qV ;++k)
#define qW .push_back(
#define qX {I d[N];Kj(d,m+1,Zp);Q9 Jf
#define qY z.J9
#define qZ t=0;t
#pragma GCC optimize("O1,no-unroll-loops")
X8 Q3 std;X8 ll=long long;Qp G N=508;Y Z4=4.52;Q4 Y mc{X clock()*(1./CLOCKS_PER_SEC);}Q3 Input{char buf[1<<16];mf=0,y=0;Q4 G Qe(m8 x>=y){x=0;y=(G)fread(buf,1,Jh buf,stdin)M!y)X 0;}X buf[x++];}ll Z3(Q9 f=Q1){G c=Qe();Q5(c<=32&&c)c=Qe();ll a=0;Q5(c>='0'&&c<='9'){a=a*10+c-'0';c=Qe();mh f){mE=1000;a*=k;if(c=='.'){c=Qe();Q5(c>='0'&&c<='9'){k/=10;a+=k*(c-'0');c=Qe(qE}X a;}}Zo seed=14536031621304249141ULL;Q4 uint32_t mL{seed^=seed<<7;seed^=seed>>9;X(uint32_t)seed qD G Xn(G n){X G((Zo(mL)*n)>>32)qD Y qd{X(mL+.5)*0x1p-32;}Qk Wa{G g,e;};Q4 Wa operator+(Wa a,Wa b){X{a.g+b.g,a.e+b.e}qD Wa operator-(Wa a,Wa b){X{a.g-b.g,a.e-b.e};}Qk Wb{G l,r,o,p;q9 Xd,suc;};G n,m;ll B,Cbase;Y Vd;Wb V[N];G Q;Wa E[mw;G K0[N],nt;Wf<N>anc[N],Z2[N];G dl[N];Qk Z9{qy mk;ll c=0;G g=0,e=0;Qa assess(){c=Cbase;g=Q;e=0;ll o=0;jA{mf=m7;c+=o*m1 p;o+=m1 o;Wa s=E[a[i-mG[x];g+=s.g;e+=s.e;}}Y Qg()Qc{X(g==0&&n>1?-60.:log((Y)Qy(g,1)))-c*Vd-q7 e;}}Qi,Qv,Q8;Y Ja=-1e60;Q9 Qm=Q1;Qa Z3(){X8 Input::Z3;n=Z3();ll L=Z3();B=Z3();Vd=1./B;jA{Q+=Z3(1);Wb&h=V[i];h.o=Z3();h.p=Z3();Cbase+=L*h.p+Z3()*h.o;}jA jI E[md.g=Z3(1);jA jI E[md.e=Z3(1);m=Z3();J qf<=m mt{G u=Z3(),v=Z3();V[u]q0 qW v);V[v].Xd qW u);}G cnt[N];jA{mz l=Z3();mz r=Z3()M!(cnt[i]=(G)mz Xd mp))K0[nt++]=i;}J me<n mt{mf=K0[i];m1 l=Qy(m1 l,1+(G)anc[x].Q6());jJ{mi l=Qy(mi l,m1 l+1);anc[y]|=anc[x];anc[y][x]=Qb;m6--cnt[y])K0[nt++]=y;}}J i=n-1;i>=0;--i){mf=K0[i];m1 r=Z(m1 r,n-(G)Z2[x].Q6());jC{mi r=Z(mi r,m1 r-1);Z2[y]|=Z2[x];Z2[y][x]=Qb;}++dl[m1 r];}}Q3 Stitch{Qp G K=32;G h[K][N],r;Qa save(){Wh(Qv.qH,n,h[r++%K]+1);}Qk Jv{Wf<N>b;G Xr,o,l,u;};Qk Cell{Y v;mf;};G link[N][K*K];Qa Kk(m8!Qm||n<2||Qv.g<1||r<2)X;G m=Z(r,K),w=1;Jv p[K]{},s[2][K]{};Cell a[2][K*K];a[0][0]={0.,0};s[0][0].u=1;Y c=Qv.g*Vd,e=Qv.g*.000002;m0(mK=1;t<=n;t++m8!(t&63)&&mc>Z4+.08)X;Jv*old=s[1-(t&1)],*Qe=s[t&1];Cell*f=a[1-(t&1)],*g=a[t&1];G Q6=0,len=0;J me<m;i++){mf=h[i][t];Qd&v=p[i];v.b[x]=1;v.o+=m1 o;v.Xr^=x+x*x*512;mg=0;Q5(j<Q6&&(Qe[j].Xr!=v.Xr||Qe[j].b!=v.b))++j;if(j<Q6)Q0;v.l=len;J b=0;b<w;b++){Qd&z=old[b];mJ=z.Xr^v.Xr,k=y&511 M!k||k>n||y!=k+
k*k*512)Q0;Qd q=z.b;q[k]=qQ q!=v.b)Q0;Y K0=-1.e100;G at=-1;J j=z.l;j<z.u qa{Qd u=E[f[j].x qI;Y d=f[j].v+u.g-e*u.e;if(d>K0)K0=d,at=j;}link[t][len]=(at<<9)|k;g[len++]={K0-c*(ll(z.o)*V[k].p),k};}v.u=len;Qe[Q6++]=v;}w=Q6;}Qd&z=s[n&1][0];Qd*f=a[n&1];mf=z.l;J i=x+1;i<z.u;i mS f[i].v>f[x].v)x=i;Z9 Kw=Qv;J i=n;i;i--mH k=link[i][x];Kw m5=k&511;x=k>>9;}Kw qm;if(Kw.c<=B&&Kw.Qg()>Ja+1.e-14)Qv=Kw,Ja=Kw.Qg(qE Qa retain(m8 Qi.c<mv)Q8=Qi;if(Qi.c<=B){Y v=Qi.Qg()M v>Ja){Qm=Qb;Qv=Qi;Ja=v;Stitch::save(qE}Q3 Density{Qk Arc{G u,rev;ll flow;};Qk Cut{Q7<Arc>adj[N+2];G lev[N+2],Je[N+2],q[N+2];Zy Qp G S=0,T=N;Qa add(mf,mJ,ll Jn){adj[x]qW{y,G(adj[y]mp),Jn});adj[y]qW{x,G(adj[x]mp)-1,0});}Q9 bfs(){Xs(lev,0,Jh lev);lev[0]=1;q[0]=0;G h=0,t=1;Q5(h<t){mf=q[h++];m0(Qd&a:adj[x])if(a.flow>0&&!lev[a.u])lev[a.u]=lev[x]+1,q[t++]=a.u;}X lev[T];}ll push(mf,ll Jn m8 x==T)X Jn;J&k=qi;k<(G)adj[x]mp qV{Arc&a=adj[x qI;if(a.flow>0&&lev[a.u]==lev[x]+1){ll z=push(a.u,Z(Jn,a.flow))M z>0){a.flow-=z;adj[a.u][a.rev].flow+=z;X z;}}}lev[x]=0;X 0 mM run(){Q5(bfs()){Xs(Je,0,Jh Je);Q5(push(S,1LL<<60)>0){}}}};Cut net;G Vg[N],version;Y pr[N];Qa split(Qc q9&s){ll O=0,P=0;++version;m0(mf:s)O+=m1 o,P+=m1 p,Vg[x]=version,net.adj[x]qj;if(s mp>1){net.adj[0]qj;net.adj[N]qj;m0(mf:s){ll z=m1 p*O-m1 o*P;if(z>0)net.add(0,x,z);q3 z<0)net.add(x,N,-z);jC if(Vg[y]==version)net.add(x,y,1LL<<58);}net.run();q9 a,b;m0(mf:s)(net.lev[x]?a:b)qW x)M!a.W6()&&!b.W6()){split(a);split(b);X;}}Y f=5.*P/(O+5.*P);m0(mf:s)pr[x]=f mM compute(){q9 Zq(n);iota(Zq mR,Zq.Qr(),1);split(Zq qE Q9 tile(G l,G r,mI{mE=r-l+qQ k<2||k>20)m3 G id mk,pr[21]={},ok[21]={};qy[21];J me<k mt{mf=m4[l+i];m7=x;id[x]=1<<i;}J me<k mt{mf=m7;jC pr[i]|=id[y];J mo<k mQ if(l+j>=m1 l&&l+j<=m1 r)ok[j]|=1<<i;}Qc G L=1<<k;Qp ll inf=1LL<<61;Zy ll f[1<<20];Zy G poff[1<<20];Zy Jd char from[1<<20];Kz(f+1,f+L,inf);f[0]=0;poff[0]=0;J s=0;s<L-1;++s)if(f[s]!=inf m8(s&8191)==0&&mc>Qr)m3 G v=ok[my s)]&~s;Q5(v){mg=mj v);v&=v-qQ pr[j]&~s)Q0;mK=s|(1<<j);Wb&h=V[ql];ll g=f[s]+ll(poff[s])*h.p;if(g<f[t]){f[t]=g;poff[t]=poff[s]+h.o;from[t]
=j;}}mh f[L-1]==inf)m3 G z=L-1;J i=r;i>=l;--i){mg=from[z];z^=1<<j;m4[i]=ql;}mn}Qa tiled(mI{G rmax=0,l=1;J qf<=n&&mc<Qr mt{rmax=Qy(rmax,V[m4[mA.r)M rmax==i){tile(l,i,Qr);l=qG;}}Qi qm qz}Q3 Block{X8 Bits=Wf<N>;X8 U=Zo;Qk Lot{U free[8]{},X1=0;G Qe[N],Jp[N],Zv=0,Za=0,Xc=0;Qa open(){Qe[0]=1;jE{Qe[t]=t+1;Jp[t]=t-1;G q=t>>6;free[q]|=U(1)<<(t&63);X1|=U(1)<<q;}Jp[qU]=n mM put(mf){G q=x>>6;U Jk=free[q]&(~U(0)<<(x&63))M!Jk){U K6=X1&(~U(0)<<(q+1))M!K6){Zv=qU;X;}q=ma K6);Jk=free[q];}mg=q*64+ma Jk);free[q]^=Jk&-Jk M!free[q])X1^=U(1)<<q;Zv=Qy(Zv,j)M j<=Za){--Xc;if(j==Za)Za=Jp[j];}Qe[Jp[qO=Qe[j];Jp[Qe[qO=Jp[j];}G J7(G d m8 d<=0)X 1;Q5(Xc<d)++Xc,Za=Qe[Za];Q5(Xc>d)--Xc,Za=Jp[Za];X Za+1;}};Bits Kf(Qc G*jobs,mE m8 k<1||k>n)X{};G l=1,r=qU-k;Bits pin,Xd,post;J me<k mt{mf=jobs[i]M pin[x]||Xd[x])X{};l=Qy(l,m1 l-i);r=Z(r,m1 r-i)M l>r)X{};pin.set(x);Xd|=anc[x];post|=Z2[x];}Xd&=~pin;post&=~pin M(Xd&post).any())X{};G Zh[N]{},link[N]{};jA m6 pin[i]m8 Xd[i])l=Qy(l,mz l+1)M post[i])r=Z(r,mz r-k);G d=Xd[i]?1:mz r;link[i]=Zh[d];Zh[d]=i;mh l>r)X{};Lot p;p.open();G m=0,Qq[N]{};J b=1;b qC b){J j=Zh[b];j;j=link[j]){p.put(post[j]?qU:qJ l);++m;}G h=b-k+qQ!m||p.Zv<h)Q0;G lo=p.J7(h-m),hi=Z(b+1,p.Zv);assert(lo>=1&&lo<=hi);++Qq[lo];--Qq[hi+1];}Bits ans;m0(mK=1,v=0;t<=r;++t){v+=Qq[t]M!v&&t>=l)ans.set(t);}X ans;}}Q3 Frame{Qp G K=20;X8 U=Jd;G J4[N],Jm[N],Vh[mw,order[N][K],pred[N][K],Ql[N],Vb[N];ll Ji,arcs,cuts;G Qt;Q9 tighten(mI{jA{m6(i&31)&&mc>Qr)m3 Qd Kf=Block::Kf(&i,1)M Kf.none())m3 qy=1,b=n;Q5(!Kf[a])++a;Q5(!Kf[b])--b;J4[i]=a;Jm[i]=b;}Kz(dl,dl+qU,0);jA{mz l=J4[i];mz r=Jm[i];++dl[Jm[mA;}mn}ll tab[K][2][1024];Q4 ll at(G s,G c,mg){X Vh[order[s][c]][order[s][j]];}Q9 W9(mI{Qt=0;G id mk,Xp mk,Ku=0;Kz(Ql,Ql+qU,0);Kz(Vb,Vb+qU,0);jE{jG if(m1 l==t){G h=mj~U(Ku))M h==K){Qt=K+1;m3}Qt=Qy(Qt,h+1);id[x]=h;Ku|=1<<h;J j=t;j<=m1 r mQ order[j][h]=x;Vb[m1 r]|=1<<h;}Ql[t]=Ku;Ku^=Vb[t];mh mc>Qr||!Qt)m3 ll J2=Cbase;jA J qt<i mQ{G u=mz o*qJ p,v=qJ o*mz p;G Qv=(Z2[md||mz r<=qJ l)?u:(Z2[j][i]||qJ r<=mz l)?v:Z(u,v);J2+=Qv;Vh[md=Qy(0,u-Qv);Vh[j][i]=Qy(0,v-Qv);mh J2>B)m3 Qc G Qz
=1<<Qt,Jk=Qt/2,lo=1<<Jk,hi=Qz>>Jk;G frequency[K+1]={},Jq=0,Zb=0;q9 Xr(Qz);J mo<Qz mQ Xr[j]=frequency[my j)]++;jE{Zb+=my Vb[t]);Xp[t]=Jq;Jq+=frequency[t-Zb];mh mc>Qr)m3 Qp ll inf=1LL<<61;Q7<Jd char>history(Jq);Q7<ll>J0[]={Q7<ll>(Qz,inf),Q7<ll>(Qz,inf)};q9 X1[2];J0[0][0]=J2;X1[0]qW 0);jE{if(mc>Qr)m3 qy=(t-1)&1,b=1-a;X1[b]qj;ll Jb[K];J h=0;h<Qt;++h)if(Ql[t]>>h&1){mf=order[t][h],q=0;jC if(mi r>=t)q|=1<<id[y];pred[t][h]=q;ll z=0;jI if(qJ r>=t)z+=Vh[x][j];Jb[h]=z;J qt<lo mQ tab[h][0][j]=tab[h][0][j&(j-1)]+at(t,h,mj j));J qt<hi mQ tab[h][1][j]=tab[h][1][j&(j-1)]+at(t,h,Jk+mj j));}J s:X1[a]m8!(++Ji&8191)&&mc>Qr)m3 ll Qg=J0[a][s];J0[a][s]=inf;G Qu=Ql[t]&~s,Wz=Qu&Vb[t]M Wz m8 Wz&(Wz-1))Q0;Qu=Wz;}Q5(Qu){G h=mj Qu);Qu&=Qu-qQ pred[t][h]&~s)Q0;G Qe=(s|(1<<h))&~Vb[t];++arcs;ll v=Qg+Jb[h]-tab[h][0][s&(lo-1)]-tab[h][1][s>>Jk]M v>B){++cuts;Q0;mh v>=J0[b][Qe])Q0;if(J0[b][Qe]==inf)X1[b]qW Qe);J0[b][Qe]=v;history[Xp[t]+Xr[Qe]]=h;}mh X1[b].W6())m3}Z9 q=Qi;G s=0;J i=n;i;--i){G h=history[Xp[i]+Xr[s]];q m5=order[i][h];s=(s|Vb[qu^(1<<h);}q qm;if(s||q.c!=J0[n&1][0]||q.c>B)m3 G Xc mk;jA{mf=q m5 M!x||x>n||Xc[x]||m1 l>i||m1 r<i)m3 jC m6 Xc[y])m3 Xc[x]=i;}Qi=q qz mn}Qa Xi(mI{m6 tighten(Qr))X;Qi=Q8;tiled(Qr)M!Qm)W9(Qr qE Y Zl[N];Qa W5(Y V1,Q9 iso=Q1){G cnt[N],rem mk;Y pri[N];ll O[N],P[N];J i=n-1;i>=0;--i){mf=K0[i];O[x]=m1 o;P[x]=m1 p;cnt[x]=m1 Xd mp;Qd&s=V[x]q0;if(s mp>1)sort(s mR,s.Qr(),mC i,mg){X O[i]*P[j]<O[j]*P[i];});m0(mJ:s)if(mi Xd mp==1&&O[x]*P[y]>O[y]*P[x]){O[x]+=O[y];P[x]+=P[y];}Zl[x]=pri[x]=5.*P[x]/(O[x]+5.*P[x])+V1*(qd-.5)M iso)pri[x]=Density::pr[x]+V1*(qd-.5);rem[x]=dl[x];}jE{G J5=t,q=0;Q5(J5<n&&(q+=rem[J5])<J5-t+1)++J5;Y Xr=-1.e80;mf=0;jI m6 cnt[j]&&qJ l<=t&&qJ r<=J5&&pri[j]>Xr){x=j;Xr=pri[j];}assert(x);m4[t]=x;cnt[x]=-1;--rem[m1 r];jJ--cnt[y];}Qi qm qz}G ix[N],po[N],pp[N],Kc[N],Zm[N];G sl[N],sr[N];Wa Wx[N];G tmp[N];Q4 G le(mf){G v=Kc[x]M v)X v;v=m1 l;jC v=Qy(v,ix[y]+1);X Kc[x]=v qD G ri(mf){G v=Zm[x]M v)X v;v=m1 r;jJ v=Z(v,ix[y]-1);X Zm[x]=v qD Qa Ke(G l,G r,Q9 X4=Q1){G*a=m4;J i=l;i<=r mt{mf=m7;Wb&h=V[
x];ix[x]=i;po[i]=po[i-1]+h.o;pp[i]=pp[i-1]+h.p;sl[i]=i-h.l;sr[i]=h.r-i;Wx[i-1]=E[a[i-mG[x]M!X4){J u:h.Xd)Zm[u]=0;J u:h q0)Kc[u]=0;}}Wx[r]=E[a[r]][a[r+1]]mM X4(){Xs(Kc,0,Jh Kc);Xs(Zm,0,Jh Zm);Ke(1,n,Qb)qD Q9 Zn(G b,G c,G d m8!d)mn G*z=d>0?sr:sl;G h=abs(d);J j=b+1;j<=c mQ if(z[j]<h)m3 mn}Q4 Q9 fwd(q6 d m8 b==qH)X ri(m4[b])>=d;J i=b;i>a;--i m8 sr[i]<d-b)m3 J j:V[m4[i]]q0)if(qF>b&&qF<=d)m3}mn}Q4 Q9 rev(qy,G c,G d m8 c+1==d)X le(m4[d])<=qH;J i=c+1;i<=d mt{if(sl[i]<c-a)m3 J j:V[m4[mA.Xd)if(qF>a&&qF<=c)m3}mn}Qk Wr{qy,b,c,d;ll dc;Wa dx;Q4 Q9 ok()Qc{if(b==c m8 b-a<=d-c)X fwd(a,b,d)&&Zn(c,d,a-b);X rev(a,c,d)&&Zn(a,b,d-c);}X fwd(a,b,d)&&rev(a,c,d)&&Zn(b,c,d-c-(b-a))qD Qa eval(mH*p=m4;if(b==c){dx=E[p[a]][p[b+mG+E[p[b]][p[d+mG+E[p[d]][p[qH]]-Wx[a]-Wx[b]-Wx[d];mq]-q8)mY{dx=E[p[a]][p[c+mG+E[p[d]][p[b+mG+E[p[c]][p[qH]]+E[p[b]][p[d+mG-Wx[a]-Wx[b]-Wx[c]-Wx[d];mq]-q8)+ll(po[d]-po[c])*(pp[c]-pp[b])-ll(po[c]-po[b])*(pp[d]-pp[c]qE Q4 Qa apply(mH*p=m4;mf=b-a,y=c-b,z=d-c M!y m8 x<=z){Xb(tmp,p+qH,x*4);memmove(p+qH,p+b+1,z*4);Xb(p+a+z+1,tmp,x*4)mY{Xb(tmp,p+b+1,z*4);memmove(p+a+z+1,p+qH,x*4);Xb(p+qH,tmp,z*4 qE q3 x==z){J qf<=x mt Xz(p[a+i],p[c+i])mY{Xb(tmp,p+qH,x*4);Xb(tmp+x,p+c+1,z*4);memmove(p+a+z+1,p+b+1,y*4);Xb(p+qH,tmp+x,z*4);Xb(p+c+z-x+1,tmp,x*4);}Qi.g+=dx.g;Qi.e+=dx.e;Qi.c+=dc;if(y&&x==z){G u=po[b],v=pp[b];Ke(qH,b);u=po[b]-u;v=pp[b]-v;J k=b+1;k<=c qV{po[k]+=u;pp[k]+=v;}Ke(c+1,d)mY Ke(qH,d qE;Y Q2=1;G topK[N],nbr[mw;Qa lists(Y J6){Y s=0,s2=0;G Q6=0;jA{Qd h=mC j){X E[md.g-J6*q7 E[md.e;};mK=0;jI qk!=j&&!anc[md&&mz l+1<=qJ r&&qJ l<=mz r+1 m8 Z2[md&&(Z2[i]&anc[j]).any())Q0;nbr[i][t++]=j;s+=h(j);s2+=h(j)*h(j);++Q6;}sort(nbr[i],nbr[i]+t,mC x,mJ){X h(x)>h(y);});topK[i]=t;mh Q6)Q2=Qy(50.,sqrt(Qy(0.,s2/Q6-(s/Q6)*(s/Q6))))qD G Kq(G h){mK=mL&7;if(t<2)X h;if(t<5)X Z(h,12)M t==5)X Z(h,4);X 1+Xn(h)qD G Wl(){X 1+mj(mL&0x3fff)|0x4000)qD Q9 suggest(Wr&u,G kind){m9=1+Xn(n),x=m4[i]M kind<4){Q9 dir=
mL&1;G h=dir?ri(x)-i:i-le(x)M h<1)m3 mg=1+Xn(Kq(h))M dir){u.a=i-1;q5 i;u.d=i+j mY{u.a=i-j-1;q5 i-1;u.d=i;mh kind>=2&&j>1 m8 dir)u.c=u.d-1;Qn u.b=u.qH;}}q3 kind<8){qk==n)m3 mg=qG+Xn(Kq(n-i));u.a=i-1;u.d=j;if(kind<6 m8 mL&1)u.c=u.b=Z(i+Wl()-1,j-1);Qn q5 Qy(i,j-Wl())mY{G l=Wl(),r=(mL&1)?l:Wl()M l+r>j-qG)m3 u.b=u.a+l;u.c=u.d-r;}}Qn{mE=topK[x]M!k)m3 G v=nbr[x][Xn(Z(k,8+Xn(48)))];mg=ix[v];qk+1==j)m3 mK=Wl();qk+1<j m8 mL&1){u.a=i;q5 j-1;u.d=Z(n,j+t-1)mY{u.a=Qy(0,i-t);q5 i;u.d=j-1;}}Qn{u.a=j-1;u.d=i;q5(mL&1)?Z(i-1,j+t-1):Qy(j,i-t qE mn}Y logt[65536];Qa anneal(Y J7,Y K8,Q9 J0 m8!(K8>J7))X;Y Wk=J0?2.5e8:Q2*.65;Y terminal=J0?4e4:Q2*.038;J batch=0;;++batch){Y f=(mc-J7)/(K8-J7)M!(f<1.))Qf;Y T=Wk*pow(terminal/Wk,f);J qe<4096 qV{Wr v M!suggest(v,Xn(J0?8:12))||!v.ok())Q0;v.eval()M!J0&&Qi.c+v.dc>B)Q0;Y Wt=J0?-Y(v.dc):v.dx.g-Qy(Qi.g,1000)*(q7 v.dx.e+v.dc*Vd)M Wt<0&&Wt<T*logt[mL&65535])Q0;v.apply()qz if(J0&&Qm)X;}}}alignas(64)G W[mw,W1[N];Y J6;Q3 Mast{G lo[N],hi[N],k0[N],Qq[mw;ll y0[mw;Qa Vf(){m0(mf=1;x<=n;x++mH a=0,b=0;ll z=0;jF qk!=x){G c=mz o*m1 p,d=m1 o*mz p;if(anc[x][i]||mz r<=m1 l){++a;}q3!Z2[x][i]&&m1 r>mz l){Qq[x][b++]=c-d;z+=Qy(0,d-c qE k0[x]=a;lo[x]=Qy(a,m1 l-1);hi[x]=Z(a+b,m1 r-1);sort(Qq[x],Qq[x]+b);y0[x][a]=z;J qZ<b;t++)y0[x][a+t+1]=y0[x][a+t]+Qq[x][t];}}ll cone(mf,mJ){qy=Qy(lo[x],lo[y]-1),b=Z(hi[x],hi[y]-1)M a>b)X 1LL<<55;Q5(a<b){mK=(a+b)/2;if(Qq[x][t-k0[x]]+Qq[y][t+1-k0[y]]<0)a=t+1;Qn b=t;}G d=Z2[ms||m1 r<=mi l?0:Qy(0,m1 o*mi p-mi o*m1 p);X Qy<ll>(d,y0[x][a]+y0[y][qH]-d qE Zo fin[N],fout[N];G wk[mw;Qa initW(){jG jJ{fin[y]|=1ull<<(x&63);fout[x]|=1ull<<(y&63);}J6=Qy(Qi.g,1);G u mk,v mk;Zy Q9 good[mw;jG J qZ<topK[x];++t)good[x][nbr[x][t]]=Qb;m0(mf=0;x qC x)m0(mJ=0;y qC y)W[ms=E[ms.g-lround(q7 J6*E[ms.e);Mast::Vf();m0(mf=1;x<=n;x++)J mo<topK[x]qa{mJ=nbr[x][j];wk[ms=lround(Z(Q2*.47,Mast::cone(x,y)*(J6*Vd*.22)));W[ms-=wk[ms;}J it=0;it<3;++it){jG{qy[N],t=0;m0(mJ=1;y qC y)if(good[ms)a[t++]=W[ms-v[y]M t)mX>());u[x]=a[h];}}m0(mJ=1;y qC y){qy[N],t=0;jG
if(good[ms)a[t++]=W[ms-u[x]M t)mX>());v[y]=a[h];}}}u[0]=-accumulate(v+1,v+qU,0)/n;v[0]=-accumulate(u+1,u+qU,0)/n;m0(mf=0;x qC x)m0(mJ=0;y qC y)W[ms-=u[x]+v[y]-wk[ms;}alignas(64)Wv V1[8192];Q4 Y jitter(){uint32_t u=mL,j=u&4095;if(j==4095)j=4096+((u>>12)&4095);X V1[j];}long long chains,V4,Xj;G spanCap[11][N],maxspan=760,swapprob=97,full=1;Qa initSpan(){J h=0;h<=10;++h)jG spanCap[h][x]=h==10?n:Z(n,2+G(maxspan*(.22+h*.17)/x));}G arcMode=1,arcGate=645,Xg=0,arcExact=5;Y arcMin=.16,arcMax=.395;Qk Arm{G floor[N],Qe[N],mid[N],ok[N];}armF,armR;Q3 Kx{G Km=7,Kq=99,capacity=3;Y Xk=.85,minimum=.10,margin=0.,Zf=.95;Qk Hold{G Q6=0,x[3],y[3];G Je(mg=0)Qc{X j>=Q6?-1:ix[x[qO;}G debt(mg=0)Qc{X j>=Q6?0:Qy(0,-W[x[qO[y[qO);}Y rebate()Qc{Qd v=mC i){X X3(debt(i)-minimum*Q2,0.,Zf*Q2);};X Xk*v(0);}Q9 apply(Qc Wr&q,G&p){G*a=m4;G r[7],m=0,Jp=-1;Qd Xr=mC j){X W1[ql];};J me<Q6 mt{G z=ix[x[mA;if(a[z+1]==y[qu{r[m++]=z;if(Jp<0)Jp=z;}}Q9 J3=Jp>=0&&Xr(Jp)+margin*Q2<Z(0,Xr(p))M J3){p=Jp;}r[m++]=q.a;r[m++]=q.d;r[m++]=qs b;if(q.b!=q.c)r[m++]=qs c;Q6=0;J me<m mt{G z=r[i],v=Xr(z)M z==p||v>=-minimum*Q2)Q0;mg=Q6;if(j==capacity&&W1[x[j-mG<=v)Q0;if(j==capacity)--j;Qn++Q6;Q5(j&&W1[x[j-mG>v){x[j]=x[j-1];y[j]=y[j-1];--j;}x[j]=a[z];y[j]=a[z+1];}X J3;}};}Q3 Ledger{Qp G S=1<<23;G Wm,quota[2]={51,51},Ka[2];Y toll[2]={.30,.08};Q4 G code(mf){X(S/2-x)>>23 qD G age(m9){X i!=Wm qD G lift(G&a,G&b,G&c,G&d,G m){G r=code(m),Ql=age(r)M!Ka[Ql])X-qQ(a==m)+(b==m)+(c==m)+(d==m)>1)X-1;r*=S;a+=m==a?r:0;b+=m==b?r:0;c+=m==c?r:0;d+=m==d?r:0;X Ql;}Qk Entry{G*where,J1;};Qk Book{Entry a[512];G Ku=0;Qa Vg(G&x,G d){a[Ku++]={&x,x};x+=d mM undo(G b=0){Q5(Ku>b){Qd[p,v]=a[--Ku];*p=v;}}Qa post(G&x m8 x<-S/2){G r=code(x),k=age(r);Vg(x,r*S);Vg(Ka[k],-1 qE};}Qk Repair{G f[3],g[3],owed;Y K1=0.,Zg=0.,low,Jn;Q9 Jo;Qa Kd(Qc Kx::Hold&V6,Q9 two,mE=0){owed=V6.Q6;J me<3 mt{f[i]=V6.Je(i);g[i]=Z(250000,V6.debt(i));}Jo=(Kx::Km&2)&&(Kx::Kq<0?owed||k<-1-Kx::Kq:k<Kx::Kq);Zg=two?Kx::Xk:0.;low=Kx::minimum*Q2;Jn=Kx::Zf*Q2;K1=beta*Qy(g[0]+Zg*X3(g[1]-low,0.,Jn),Zg*Jn)+.01 qD Y add(q6 c,G d,mf,mJ,G z,mK=0){G Jp[2]={},s=0;J me<owed&&s<2 mt{G h=f[i]M h!=a&&h!=b&&h!=c&&h!=d)Jp[s++]=g[i];}mg=Z(x,
y),k=Z(z,t),l=Qy(j,k),m=Z(Qy(x,y),Qy(z,t));G one=X3(-Z(j,k),0,250000),two=X3(-Z(l,m),0,250000);G p=Qy({two,Z(Jp[0],one),Jp[1]});X beta*(Qy(0,Jp[0]-one)+Zg*X3(p-low,0.,Jn));}G Qo;Y beta,temp,coeff;Y J8,Jz;Wr Xt,Zs;G Qe,Xf;Q4 Qa offer(Y h,q6 c,G d,G nx m8 h>J8){Jz=J8;Zs=Xt;Xf=Qe;J8=h;Xt.a=a;Xt.b=b;Xt.c=c;Xt.d=d;Qe=nx mY{Jz=h;Zs.a=a;Zs.b=b;Zs.c=c;Zs.d=d;Xf=nx;}}[[gnu::noinline]]Qa audit(Y h,q6 c,G d,mf,mJ,G z,mK,G w m8 Jo m8 h<=Jz-beta*(Qy(0,g[0]-X3(-w,0,250000))+Zg*Jn)-.01)X;h+=add(a,b,c,d,x,y,z,t);mh h>Jz)offer(h,a,b,c,d,b==c?w==x?a:w==y?d:a+d-b:w==x?a:w==y?b:w==z?c:d);qM Z8(q6 d){++Xj;G*p=m4;mf=W[p[a]][p[b+mG,y=W[p[b]][p[d+mG,z=W[p[d]][p[qH]];G X2=Z(x,Z(y,z)),Xv=-qQ X2<mN){G zero=0;Xv=qK lift(x,y,z,zero,X2);X2=Z(x,Z(y,z))M Xv<0||X2<mN)X;}ll mq]-q8)M Qi.c+dc>B)X;Y h=x+y+z-W1[p[a]]-W1[p[b]]-W1[p[d]]-mW;if(mV(h,a,b,b,d,x,y,z,0,X2);qM doSwap(m9,mg){++Xj;G*p=m4;mf=W[p[i-mG[p[qO,y=W[p[qO[p[qG]];G z=W[p[j-mG[p[mA,t=W[p[mA[p[j+mG;G X2=Z(Z(x,y),Z(z,t)),Xv=-qQ X2<mN){Xv=qK lift(x,y,z,t,X2);X2=Z(Z(x,y),Z(z,t))M Xv<0||X2<mN)X;}ll dc=ll(po[j]-po[qu*(pp[j-1]-pp[i-1])-ll(pp[j]-pp[qu*(po[j-1]-po[i-1])M Qi.c+dc>B)X;Y h=x+y+z+t-W1[p[i-mG-W1[p[mA-W1[p[j-mG-W1[p[qO-mW;if(mV(h,i-1,i,j-1,j,x,y,z,t,X2);}template<G K7>Q4 G flank(Arm&f,Qc G*J5,G tau){Qc mf=K7>0?Qo:n-Qo,X0=n-x;G*p=m4;G room[N],block[N],V3[N],in[N];G troom=n,flat=n,mid=n;m0(mK=1;t<=X0;++t){m9=x+t,j=K7>0?i:qU-i;qy=K7>0?i:n-i,b=Qo;G W3=K7>0?W[p[b]][p[qH]]:W[p[a]][p[b+mG;G Zh=K7>0?W[p[a]][p[b+mG:W[p[b]][p[qH]];f.ok[t]=W3-(W1[p[a]]/2)>=tau;in[t]=Zh-(W1[p[a]]/2)>=tau;G J4=K7>0?sl[j]:sr[j],Jm=K7>0?sr[j]:sl[j];room[t]=troom=Z(troom,Jm);f.floor[t]=flat=Z(flat,J4);G z=J4;m0(mJ:(K7>0?V[p[qO.Xd:V[p[j]]q0)mH s=(K7>0?ix[y]:qU-ix[y])-x;if(s>0)z=Z(z,s-1);q3 K7<0)mid=Z(mid,-s);}block[t]=z;if(K7<0)f.mid[t]=Z(mid,flat);}G K0=0,take=X0+1,Qe=X0+1,Q6=0;G Wi[N];m0(mK=X0;t>=1;--t){f.Qe[t]=Qe;if(f.ok[t])Qe=t;Wi[t]=take;if(in[t
])take=t;}f.Qe[0]=Qe;m0(mK=X0-1;t>=1;--t m8 block[t+1]<t)V3[K0++]=t+1;Q5(K0&&block[V3[K0-mG>=t)--K0;G Qr=Z(t+Z(room[t],J5[t]),K0?V3[K0-1]-1:X0);Q6+=Qr-t;if(f.ok[t]m8 K7>0)J u=t+qv,Qo+t,Qo+u);Qn J u=t+qv-u,Qo-t,Qo)mY{if(K7>0)J u=Wi[t];u<=Qr;u=Wi[u])Z8(Qo,Qo+t,Qo+u);Qn J u=Wi[t];u<=Qr;u=Wi[u])Z8(Qo-u,Qo-t,Qo qE X Q6 qD Qa filtered(Qc G*J5){G tau=G(-Q2*(arcMin+qd*(arcMax-arcMin)));G Q6=flank<1>(armF,J5,tau);Q6+=flank<-1>(armR,J5,tau);G Jn=n-Qo;m0(mK=1;t<=Qo;++t){Jn=Z(Jn,armR.mid[t]);Q5(Jn&&armF.floor[Jn]<t)--Jn M!Jn)Qf;G Qr=Z(J5[t],Jn);Q6+=Qr;if(armR.ok[t]){J u=qv-t,Qo,Qo+u)mY J u=armF.Qe[0];u<=Qr;u=armF.Qe[u])Z8(Qo-t,Qo,Qo+u);}Xg=(Xg*15+Q6)/16 mM scan(){Jz=J8=-1e100;Qc G*J5=spanCap[Xn(1000)<full?10:Xn(10)];Qc mf=Qo;G*p=m4;if(Xn(100)<swapprob){J i=Qy(1,x);i<=Z(x+1,n)mt{G l=le(p[qu,r=ri(p[qu;J j=l;j<=r mQ{if(j<i-1 m8 ri(p[j])<i)Q0;doSwap(j,i);mh j>qG m8 le(p[j])>i)Q0;doSwap(i,j qE}mh arcMode==2||(arcMode&&Xg>=arcGate&&Xn(100)>=arcExact)){filtered(J5);X;}ll from=Xj;G Jn=n;Zo K6=0;J b=x+1;b<n;++b){K6|=1ull<<(p[b]&63);Jn=Z(Jn,sr[b])M!Jn)Qf;G Qr=Z(b+Z(Jn,J5[b-x]),n)M le(p[b+1])>x+1)Q0;Z8(x,b,b+1);J d=b+2;d<=Qr;++d m8 sl[d]<b-x)qP(K6&fin[p[d]])J j:V[p[d]].Xd)if(qF>x&&qF<=b){bad=Qb;Qf;mh bad)Qf;Z8(x,b,d qE Jn=n;K6=0;J b=x-1;b>0;--b){K6|=1ull<<(p[b+1]&63);Jn=Z(Jn,sl[b+1])M!Jn)Qf;G beg=Qy(b-Z(Jn,J5[x-b]),0)M ri(p[b])<x)Q0;Z8(b-1,b,x);J a=b-2;a>=beg;--a m8 sr[qH]<x-b)qP(K6&fout[p[qH]])J j:V[p[qH]]q0)if(qF>b&&qF<=x){bad=Qb;Qf;mh bad)Qf;Z8(a,b,x qE Jn=n;J a=x-1;a>=0;--a){Jn=Z(Jn,sr[qH]);J j:V[p[qH]]q0)if(qF>x)Jn=Z(Jn,qF-x-1)M!Jn)Qf;G Qr=Z(n,x+Z(Jn,J5[x-a]));J d=x+1;d<=Qr;++d m8 sl[d]<x-a)Qf;Z8(a,x,d qE Xg=(15*Xg+G(Xj-from))/16;}};G Vl=36,probChord=9,topChord=6;G Kp=3,rescueProb=100;template<G D>Q9 Kh(Repair&f,Qc Wr*Xi=nullptr){Qc mf=D>0?f.Qo:n-f.Qo;G*p=m4;Qd Ql=[](m9){X D>0?i:qU-i;};Qd node=mC i){X p[Ql(i)];};Qd J6=mC i,mg){X D>0?W[p[mA[p[j+mG:W[p[n-qO[p[n-qG]];};Qd rm=[](m9){X D>0?sr[i]:sl[qU-i];};Qd lm=[](m9){X D>0?sl[i]:sr[qU-i];};Qk Chord{qy,c,v,w;Y Xr;};Chord list[10];G Q6=0;Qd K0=mC a,G c m8!rm(qH))X;if(D>0?le(p[c+1])>qH:ri(p[n-c])<
n-a)X;G v=J6(a,c),w=J6(c,a)M Xi){G X2=Z(v,w)M X2>=mN||qK code(X2)!=qK Wm||!qK Ka[0])X;X2==v?v+=qK Wm*qK S:w+=qK Wm*qK S;if(Z(v,w)<mN)X;list[Q6++]={a,c,v,w,0.};X;mh Z(v,w)<mN)X;Y Xr=v+w-J6(a,a)-J6(c,c)-f.beta*Z(0,Z(v,w))*.83+f.temp*jitter()M Q6==topChord&&Xr<=list[Q6-1].Xr)X;G idx=Q6<topChord?Q6++:Q6-1;Q5(idx&&list[idx-1].Xr<Xr){list[idx]=list[idx-1];--idx;}list[idx]={a,c,v,w,Xr};}M Xi){G h[]={Xi->a,Xi->a+Xi->d-Xi->b,Xi->d};J mo<3 mQ J k=j+1;k<3 qV{qy=D>0?h[j]:n-h[k],c=D>0?h[k]:n-h[j]M(Kp==3||x==a||x==c)&&c>=a+2&&c<n)K0(a,c qE q3 x<n){J c=x+2;c<n;++c)K0(x,c);J a=0;a<x-1;++a)K0(a,x);}G ml[N],mr[N];Q9 won=Q1;J u=0;u<Q6;++u){Qd[a,c,v,w,ignore]=list[u];G len=c-a,umax=a,hi=c;J d=c+1;d<=Z(n,c+Vl);++d m8 lm(d)<len)qP(d>c+1)m0(mJ:(D>0?V[node(d)].Xd:V[node(d)]q0)){mK=Ql(ix[y])M t>a&&t<=c){bad=Qb;Qf;}mh bad)Qf;hi=d;mh hi==c)Q0;ml[c]=mr[c]=n;J i=c-1;i>a;--i){ml[i]=Z(ml[qG],lm(qG));mr[i]=Z(mr[qG],rm(qG));}G lim=n;G ox=D>0?po[c]-po[a]:po[n-a]-po[n-c];G px=D>0?pp[c]-pp[a]:pp[n-a]-pp[n-c];J b=qH;b<=Z(c-1,a+Vl);++b){lim=Z(lim,rm(b))M!lim)Qf;m0(mJ:(D>0?V[node(b)]q0:V[node(b)].Xd)){mK=Ql(ix[y])M t<=c)umax=Qy(umax,t);mh umax>b)Q0;G Qr=Z({hi,b+lim,b+len+mr[b]});J d=Qy(c+1,b+len-ml[b]);d<=Qr;++d m8 b==qH&&d==c+1)Q0;G oy=D>0?po[d]-po[b]:po[n-b]-po[n-d];G py=D>0?pp[d]-pp[b]:pp[n-b]-pp[n-d];ll dc=D*(ll(px)*oy-ll(ox)*py)M Qi.c+dc>B)Q0;G m=J6(b,d),t=J6(d,b);G X2=Z(Z(v,w),Z(m,t))M X2<mN)Q0;Y z=v+w+m+t-J6(a,a)-J6(b,b)-J6(c,c)-J6(d,d)-f.coeff*dc-f.beta*Qy(-250000,Z(X2,0))+f.temp*jitter()M Xi){z-=qK toll[0]*Q2;mh f.Jo&&z>f.J8-f.K1)z+=D>0?f.add(a,b,c,d,v,w,m,t):f.add(n-d,n-c,n-b,n-a,v,w,m,t)M z>f.J8){f.Zs=f.Xt;f.Xf=f.Qe;f.Jz=f.J8;f.J8=z;won=Qb;if(D>0){f.Xt.a=a;f.Xt.b=b;f.Xt.c=c;f.Xt.d=d mY{f.Xt.a=n-d;f.Xt.b=n-c;f.Xt.c=n-b;f.Xt.d=n-a;}G where=X2==v?a:X2==w?a+d-b:X2==m?d:a+d-c;f.Qe=D>0?where:n-where;}}}}X won;}Q3 W4{Y Kw[N],in[N];Qk Note{mf,y,w;Y Qg;};Note notes[128];G Q6=0,every=2100,X0=0;G prior[mw;Y rho=.039,Jf=.1,debt=.25,ridge=.03;Qa init(){jD Xb(prior[i],
W[i],Jh W[i])mM sample(mE,Y Qg){mf=m4[k],y=m4[k+1];notes[Q6++]={x,y,prior[ms,Qg}mM Kk(Q9 truncated){Y Zu=notes[Q6-1].Qg;J i=Q6-1;i>=0;--i){Qd[x,y,w,Qg]=notes[i];qk+1<Q6||!truncated){Y gap=(Zu-Qg)*J6;Y estimate=(-w+Kw[x]+in[y])M estimate>Jf*Q2){Y e=X3(gap-estimate,-Q2,Q2);Kw[x]=X3((1.-rho*ridge)*Kw[x]+rho*e,-debt*Q2,debt*Q2);in[y]=X3((1.-rho*ridge)*in[y]+rho*e,-debt*Q2,debt*Q2 qE Zu=Qy(Zu,Qg);}Q6=0 mM sync(m8 V4-X0<every)X;X0=V4;mf[N],y[N];jD x[i]=G(Kw[qu,y[i]=G(in[qu;jD J mo qC j)W[md=prior[md-x[i]-y[j];G*p=m4;jD W1[p[mA=W[p[mA[p[qG]];}}Q3 Flux{Qp G CAP=4096,ITEM=CAP*4,HASH=8192;X8 U=Zo;Qk K5{U a[8]{};Qa set(m9){a[i>>6]|=U(1)<<(i&63)mM Va(m9){a[i>>6]&=~(U(1)<<(i&63));}Q9 has(m9)Qc{X(a[i>>6]>>(i&63))&1;}Q9 Zc(Qc K5&b)Qc{U v=0;J mo<8 mQ v|=ql&b.ql;X v!=0;}};Qk Xo{K5 J9,Xm;U Xd[16],Js;G d,Zh,alt;Q9 anchor;};Qk Label{ll dc;Y X9;Wv Xc;G Jp,group,k,Qe;};Xo GA[CAP],GB[CAP];Label W2[ITEM],X1[CAP];G links[N][CAP],Ql[HASH],K3,Wj;K5 Zj[N],Jj[N],due[N],Ky[N];G succ[mw,cnt[N];U Kt[N],op[N],Kr[64][256];Y w[mw,arc[N],Wy,coef,gate=-1.25,impair=-.22,gamma=-.11,quad=-.016;Q9 rev;G Zx=7;Y Zi=0,freedom=89;Y late=.862;G We=640,Wo=120,J5=12,preserve=1;Q4 G rk(mf){X rev&&x?qU-x:x;}Y tangent;Z9 Xw;G atB[N],rankB[N],preB[N],sucB[N];Q9 weighted=Q1;Y W8=.285,Zn=0.,bval[N];Qa Xf(){Zn=0.;jE{mf=Xw.a[rk(t)],k=rk(ix[x]);atB[t]=k;rankB[k]=t;preB[k]=atB[t-1];sucB[atB[t-mG=k;}sucB[atB[n]]=0;jD{Y v=Qy(Wy,w[i][sucB[mA);bval[i]=v;Zn+=W8*(v-arc[i]qE Q4 Y credit(mE,Qc K5&r){mf=sucB[k];Y a=k==n||r qw(k+1)?arc[k]:Wy;Y b=!x||r qw(x)?bval[k]:Wy;X a+W8*(b-a)qD G diffB(Qc Xo&z,mK,mE){X z.alt+qY qw(atB[t])-(rankB[k]<=t)mM Kd(mH*p=m4;Xo&Xx=GA[0];Xx={};Xx.anchor=Qb;Xx.Zh=0;X1[0]={0,0.,0.f,0,0,0,-1};Wj=1;Y q=q7 Qy(Qi.g,1);coef=Qy(Qi.g,1)*Vd;Wy=0.;U x=1399123439;jD{Jj[i]={};due[i]={};Zj[i]={};Ky[i]={};cnt[i]=0;G u=p[rk(i)];op[i]=rev?(U(V[u].o)<<32)+V[u].p:(U(V[u].p)<<32)+V[u].o;x^=x<<13;x^=x>>7;x^=x<<17;Kt[i]=x;J mo qC j){G v=p[rk(j)];G r=rev?E[v qh.e:E[u][v].e;w[md=(rev?W[v qh:W[u][v])+lround(q7 J6*r)-q*r;if(w[md>=Q2*gate||j==qG)Ky[i].set(j);}arc[i]=w[i][i==n?0:qG];Wy+=arc[i];}Wy=Wy/(qU)+impair*Q2;Xf();jA{G u=p[rk(i)];Qc Wb&h=V[u];due[rev?qU-h.l:h.r]qp;Jj[Qy(
rev?qU-h.r:h.l,i-Wo)]qp;Qc Qd&pred=rev?h q0:h.Xd;if(pred.W6())Xx.Xm qp;J v:pred){mg=rk(ix[v])M!mP=i;}}Xx.J9 qp;Xx.Js^=Kt[i];}X1[0].X9=Zn-credit(0,Xx.J9);m0(mK=2;t qC t)J q=0;q<8;++q)Jj[t].a[q]|=Jj[t-1].a[q];U Jq=0;jI{m6(j&31))Xx.Xd[j/32]=Jq;Jq+=op[j];}J mo<=n/8 mQ J k=1;k<256 qV{m9=j*8+mj k)qb:0 qE Q4 U J1(Qc Xo&g,mE){m9=k>>5,b=i*4;Jd r=Jd(g.J9.a[k>>6]>>(i%2*32))&((1u<<(k&31))-1);X g.Xd[i]+Kr[b][r&255]+Kr[b+1][(r>>8)&255]+Kr[b+2][(r>>16)&255]+Kr[b+3][r>>24];}Q3 Fare{Y W8=.41,Jn=1.25;Wv Zu[mw;Qa init(){jA{mf=m4[rk(i)],r=rev?qU-m1 l:m1 r;ll Qv=0;m0(mK=n;t>=i;--t m8 t<r&&!Zj[t+1]qw(i)){Qv+=ll(G(op[qu)*G(op[t+1]>>32)-ll(G(op[i]>>32))*G(op[t+1]);Qv=Qy(Qv,0LL)mY Qv=0;Zu[t][i]=Wv(W8*Z(Jn*Q2,coef*Qv)qE}Q4 Y subtotal(Qc Xo&g,mK,G Z5 m8 Z5>t)X 0.;Y q=0.;J i=Z5>>6;i<=(t>>6)mt{U Jk=g.J9 m5;qk==t>>6)Jk&=~U(0)>>(63-(t&63));Q5(Jk){q+=Zu[t][64*i+ma Jk)];Jk&=Jk-1;}}X q;}}Q4 Wv trim(m8 K3<=We)X-1e30f;K4(W2,W2+We,W2+K3,[](Qc Label&a,Qc Label&b){X a.Xc>b.Xc;});K3=We;X W2[We].Xc;}Q9 optimize(mI{Kd();Fare::init();Xo*Jo=GA,*Qe=GB;jE{if(mb)m3 K3=0;Wv worst=-1e30f;J g=0;g<Wj;++g m8!(g&255)&&mb)m3 Xo&z=Jo[g];G f=0,Qx=0;J me<8 mt{U Jk=qY m5 M!f&&Jk)f=i*64+ma Jk);U d=Jk&due[t]m5;if(d m8 Qx||(d&(d-1))){Qx=-1;Qf;}Qx=i*64+ma d);}mh Qx<0)Q0;if(t-f>Wo m8 Qx&&Qx!=f)Q0;Qx=f;}Y fare=Fare::subtotal(z,t,f);G d=z.d+qY qw(t);Qd add=mC k){G nd=d-(k<=t),bd=diffB(z,t,k)M Z(nd,bd)>J5)X;U a=J1(z,k);ll Wt=ll(mZ);Y X9=-1e100;G sel=-1;J h=z.Zh;h>=0;h=X1[h].Qe){Y r=X1[h].X9+w[X1[h].k qI;if(r>X9)X9=r,sel=h;}X9-=coef*Wt;if(qY qw(k-1))X9+=(1.-W8)*(Wy-arc[k-1]);G b=preB[k]M qY qw(b))X9+=W8*(Wy-bval[b])M t==n)X9+=w[k][0]-credit(k,qY);Y env=weighted?nd+W8*(bd-nd):Y(Z(nd,bd));Wv Zl=X9+fare-(k<=t?Fare::Zu[t qI:0.f)+Q2*env*(gamma+quad*env)M preserve&&((k==t&&z.anchor)||(k==atB[t]&&!z.alt)))Zl=1e30f;if(Zl<worst)X;W2[K3++]={X1[sel].dc+Wt,X9,Zl,sel,g,k,nd}M K3==ITEM)worst=trim();}M Qx m8 z.Xm qw(Qx)&&Jj[t]qw(Qx))add(Qx)mY{J me<8 mt{U Jk=z.Xm m5&Jj[t]m5 M!Jk)Q0;if(gate>-9.){U can=0;J h=z.Zh;h>=0;h=X1[h].Qe)can|=Ky[X1[h].k]m5;qk==f/64)can|=U(1)<<(f&63);Jk&=can;}Q5(Jk){mE=i*64+ma Jk);Jk&=Jk-1;add(k qE}mh!K3)m3 trim()M t==n)Qf;Xs(Ql,0,Jh
Ql);Wj=0;J h=0;h<K3;++h){Qd u=W2[h];mE=u.k;links[t][h]=(u.Jp<<9)+k;Qc Xo&z=Jo[u.group];K5 r=qY;r.Va(k);U Js=z.Js^Kt[k];G idx=Js&(HASH-1);Q5(Ql[idx]){Qd&old=Qe[Ql[idx]-1]M old.Js==Js&&!memcmp(&old.J9,&r,Jh r))Qf;idx=(idx+1)&(HASH-1);mh!Ql[idx]){Xo&y=Qe[Wj];Ql[idx]=++Wj;y=z;y.Js=Js;y.J9=r;y.alt=diffB(z,t,k);y.d=u.Qe;y.Zh=-1;y.anchor=!y.d;y.Xm.Va(k);J me<cnt[k]mt{G v=succ[k][i]M!r.Zc(Zj[v]))y.Xm.set(v);}J i=(k>>5)+1;i<=n/32 mt y.Xd[i]-=op[k];}Xo&y=Qe[Ql[idx]-1];u.Qe=y.Zh;y.Zh=h;u.X9-=credit(k,r);X1[h]=u;}Xz(Jo,Qe);}tangent=-1e90;G at=-1;J me<K3 mt if(W2[i].X9>tangent&&Qi.c+W2[i].dc<=B)tangent=W2[i].X9,at=i;if(at<0)m3 Z9 X7=Qi;X7.a[rk(n)]=m4[rk(W2[at].k)];J i=n-1,h=W2[at].Jp;i;--i){G z=links[i][h];X7.a[rk(i)]=m4[rk(z&511)];h=z>>9;}X7 qm;if(X7.Qg()>Ja+1e-14){Qv=X7;Ja=X7.Qg();Stitch::save();}mn}Q9 V2=Q1;Qa capture(Y Jc m8!V2&&Jc>=.25){Xw=Qv;V2=Qb;}}Qa final(mI{Y begin=mc;if(begin+.004>=Qr)X;Qi=Qv;X4();Zi=0. M!V2)Xw=Qi;jA{mf=m4[i];Zi+=Z(i-le(x),120)+Z(ri(x)-i,120);}Zi*=.5/n;if(Zi>freedom)X;Y K8=begin+(Qr-begin)*(Zi>53?.55:.92);Y factor=sqrt(480./n)*X3(sqrt((K8-begin)/.49),.25,1.1);G Xp=X3(G(We*factor),64,1800),miss=0;Y pace=0.;J me<Zx mt{Y a=mc,J4=K8-a;if(J4<.004||miss>=3)Qf;rev=i&1;Qi=Qv;X4();weighted=i>=3;We=Xp;qk>=2){We=X3(G(Xp*(.72+qd*.93)),64,2048);Wo=43+Xn(137);gate=-.95-.55*qd;gamma=-.038-.14*qd;impair=-.095-.215*qd;quad=-.004-.018*qd;mh pace>0 m8 J4<pace*74)Qf;We=Z(We,G(Z(3000.,J4*.82/pace)));}Y Vg=Ja M!optimize(K8))Qf;Y speed=(mc-a)/We;pace=pace?.4*pace+.6*speed:speed;if(Ja>Vg+1e-14)miss=0;Qn++miss;}(Qa)mc;}}Q3 Site{Y Qg[N],avg;Y bonus(mK){X X3(.83*Qg[t],-.65*Q2,.65*Q2)mM note(mK,Y Qe){Y y=Qy(0.,Qe)-Qy(0,-W[m4[t]][m4[t+mG);Y a=X3(y,-2.*Q2,2.*Q2);avg+=.0017*(a-avg);Qg[t]+=.116*(a-avg-Qg[t]qE Q3 Xe{G Km=1,maxBack=5;Y margin=.09,faith=.35,trigger=.14,spread=.69;Qk Pending{Wr Qw,other;G Kn,Xp,Q6;Y Xv,alt;Q9 V5;Qa reverse(qK Book&book){book.undo(Xp);qy=Qw.a,b=Qw.b,c=Qw.c,d=Qw.d;Wr m{a,a+d-c,a+d-b,d,0,{}};m.eval();m.apply();J i:{a,b,c,d})W1[m4[mA=W[m4[mA[m4[qG]];--W4::Q6;}};}G ctrl=7;Y heat=.275,gumb=.067,wide=.94;Y W0=.47,tmax=.59,targetEnd=.024,cut=.32;Y coolPow=1.,roll=.50,wPeak=1.012,branchTax=2.3,speed=.8;G dmin=9,dband=43,cperiod=40,tourMax=3;Q3 Cup{Qp G K=4;G Xu[N],Jf[N],X5,nxt[N],Ks[mw,Ki[N];G q,Wq[K][N],Qz[K];Q9 Z1(m9){J qe<Ki[i]qV{mg=
Ks[i qI;if(Jf[j]==X5)Q0 M!Xu[j]){Xu[j]=i;mn}}J qe<Ki[i]qV{mg=Ks[i qI;if(Jf[j]==X5)Q0;Jf[j]=X5;if(Z1(Xu[j])){Xu[j]=i;mn}}m3}Q9 cover(Q9){jA{Xu[i]=nxt[i]=Ki[i]=0;J j=qG;j qC j){mf=m4[i],y=m4[j]M Z2[ms||m1 r<=mi l)Ks[i][Ki[i]++]=j;}}J i=n;i;--i){++X5;Z1(i);}q=0;jA if(Xu[i])nxt[Xu[mA=i;Qn++q;if(q>K||q<2)m3 q=0;jA m6 Xu[qu{Qz[q]=0;J j=i;j;j=nxt[j])Wq[q][++Qz[q]]=m4[j];++q;}mn}}Q3 Loom{X8 Byte=Jd char;Qp Y neg=-1e90;Qp G Jn=80000000;G d[4],x qx,ch[N],r[N],O qx,P qx,lo qx,hi qx;G dep[4]qx,J7 qx,Kk qx,beg[N],L[N],H[N];G bot[mw,K0[mw,X5[mw,rank0[N],J4[4]qx,Jm[4]qx;Qk Arena{G r=0,m=0,c=0;Vi<Y[]>buf;Vi<G[]>addr;Vi<Byte[]>Z0;Qa reserve(q6 t m8 r<a)buf.X4(),buf.X4(new Y[r=a])M m<b)addr.X4(),addr.X4(new G[m=b])M c<t)Z0.X4(),Z0.X4(new Byte[c=t]qE arena;Y a[mw,b[mw,z[mw,w[mw,co;G why,Ji,rows,Ku;Q4 Y fee(m9,mE,mJ){X co*(ll(O[i][d[mA-O[i qI)*mi p-ll(P[i][d[mA-P[i qI)*mi o)mM setup(G rad){G id[]={0,1,2,3};J me<Cup::q mt J mo<i mQ if(Cup::Qz[mU]>Cup::Qz[id[qO)Xz(mU,id[j]);J me<4 mt{d[i]=i<Cup::q?Cup::Qz[mU]:0;J u=1;u<=d[i];++u){mJ=x[i qh=Cup::Wq[mU qh;ch[y]=i;r[y]=u;O[i qh=O[i][u-1]+mi o;P[i qh=P[i][u-1]+mi p;}}J me<4 mt{J u=1;u<=d[i];++u){mJ=x[i qh;lo[i qh=Qy(mi l,lo[i][u-1]+1);J mo<4 mQ dep[md[u]=dep[md[u-1];J p:mi Xd)dep[i][ch[p]qh=Qy(dep[i][ch[p]qh,r[p]);}hi[i][d[mA=n;J u=d[i];u;--u)hi[i][u-1]=Z(V[x[i qh].r,hi[i qh)-1;}G m=0;jA{mJ=m4[i];rank0[y]=i;if(ch[y])beg[++m]=i;}beg[m+1]=qU;J qt<4 mQ{mE=0;J u=0;u<=d[j];++u m8 u>rad)lo[j qh=Qy(lo[j qh,rank0[x[j][u-rad]])M u+rad<d[j])hi[j qh=Z(hi[j qh,rank0[x[j][u+rad+mG-1);Q5(k<d[0]&&dep[0][j][k+1]<=u)++k;J7[j qh=dep[j][0 qh;Kk[j qh=k;}}J qf<4 mt J qt<4 mQ qk!=j){qy=0,b=0;J u=0;u<=d[i];++u){Q5(a<=d[j]&&(hi[j][a]<lo[i qh||a<dep[md[u]))++a;Q5(b<d[j]&&lo[j][b+1]<=hi[i qh&&dep[j][i][b+1]<=u)++b;J4[md[u]=a;Jm[md[u]=b;}}G l=0,h=0;J me<=m mt{Q5(h<d[0]&&lo[0][h+1]-h-1<=i)++h;Q5(l<d[0]&&hi[0][l]-l<i)++l;L[i]=Qy(l,beg[Qy(0,i-rad)]-i);H[i]=Z(h,beg[Z(m,i+rad)+1]-1-i);}Y g=Qy(1,Qi.g);co=g*Vd;Qd J0=mC u,G v){X E[u][v].g-
q7 g*E[u][v].e;};J v=1;v qC v){Y Xp=J0(x[ch[v]][r[v]-1],v);J u=0;u qC u)w[u][v]=J0(u,v)-Xp;}J u=0;u qC u)J qe<=d[0]qV{a[u qI=w[x[0][k]qh;b[u qI=w[u][x[0 qI];z[u qI=fee(0,k,u qE X8 D2[[gnu::vector_size(16)]]=Y;X8 I2[[gnu::vector_size(16)]]=long long;Q4 D2 Vf(Qc Y*p){D2 v;Xb(&v,p,16);X v qD I2 readTag(Qc ll*p){I2 v;Xb(&v,p,16);X v qD Qa store(Qa*p,Qc Qd&v){Xb(p,&v,16)qD D2 mx(D2 x,D2 y){X x>y?x:y;}Y W9(G rad,Z9&Kw,mI{Ji=rows=Ku=why=0 M!Cup::cover(Q1)||Cup::q>4){why=2;X neg;}setup(rad);G K=d[0]+1,A=d[1]+1,B=d[2]+1,C=d[3]+1,sz=B*C*K;arena.reserve(4*sz,A*B*C,Z(Jn,A*sz));Y*buf=arena.buf.get();G*addr=arena.addr.get();Byte*Z0=arena.Z0.get();Xs(X5,-1,Jh X5);G v[4]={},Zz[]={0,0,C,1};J&u=v[1];u<A;++u)J v2=J4[1][2 qh;v2<=Jm[1][2 qh;++v2){v[2]=v2;J v3=Qy(J4[1][3 qh,J4[2][3][v2]),e=Z(Jm[1][3 qh,Jm[2][3][v2]);v3<=e;++v3 m8!(rows++&1023)&&mb){why=1;X neg;}v[3]=v3;G h=u+v2+v3;G l=L[h],p=H[h],id=v2*C+v3;J qf<4 mt{mg=v[i];l=Qy(l,Qy(J7[md,lo[md-h));p=Z(p,Z(Kk[md,hi[md-h));mh l>p)Q0;if(Ji+p-l+1>Jn){why=3;X neg;}addr[u*B*C+id]=Ji-l;Byte*path=Z0+Ji;Ji+=p-l+1;ll tag[N];Xs(tag+l,0,(p-l+1)*Jh(ll));Y*dst=buf+id*K;G X0[]={0,x[1 qh,x[2][v2],x[3][v3]};J qf<4 mt{Y*Xy=dst+i*sz M!v[i]q1 M!h)Xy[0]=0;Q0;}mg=v2-(i==2),k=v3-(i==3)M X5[j qI!=u-(i==1)q1;Q0;}G ll=Qy(l,bot[j qI),rr=Z(p,K0[j qI)M ll>rr q1;Q0;}Kz(Xy+l,Xy+ll,neg);Kz(Xy+rr+1,Xy+p+1,neg);mJ=X0[i];Y f=0;J c=1;c<i;++c)f+=fee(c,v[c],y);Y d1=i==1?0:w[X0[mG[y],d2=i==2?0:w[X0[2]][y],d3=i==3?0:w[X0[3]][y];Y*src=dst-Zz[i]*K;G k0=ll;m0(;k0<rr;k0+=2){mE=k0;D2 e0=Vf(src+k)+Vf(a[y]+k),e1=Vf(src+sz+k)+d1,e2=Vf(src+2*sz+k)+d2,e3=Vf(src+3*sz+k)+d3;D2 p0=mx(e0,e1),p1=mx(e2,e3),e=mx(p0,p1);I2 s=p1>p0;I2 t=(s&2)|((s?(e3>e2):(e1>e0))&1);store(Xy+k,e+Vf(z[y]+k)+f);store(tag+k,readTag(tag+k)|(t<<(i*2)));}J k=k0;k<=rr qV{Y e0=src[k]+a[y qI,e1=src[sz+k]+d1,e2=src[2*sz+k]+d2,e3=src[3*sz+k]+d3;Y p0=Qy(e0,e1),p1=Qy(e2,e3);mK=((p1>mO);Xy[k]=Qy(p0,p1)+z[y qI+f;tag[k]|=t<<(i*2 qE dst[l]=h?neg:0.;path[0]=tag[l];J k=l+1;k<=p qV{Y e0=dst[k-1],e1=dst[sz+
k-1]+b[X0[1]qI,e2=dst[2*sz+k-1]+b[X0[2]qI,e3=dst[3*sz+k-1]+b[X0[3]qI;Y p0=Qy(e0,e1),p1=Qy(e2,e3);path[k-l]=tag[k]|((p1>mO);dst[k]=Qy(p0,p1);}++Ku;X5[v2][v3]=u;bot[v2][v3]=l;K0[v2][v3]=p;}}Y Qv=neg;G h=-1;J me<4 mt if(buf[(qG)*sz-1]>Qv)Qv=buf[(qG)*sz-1],h=i;if(h<0){why=4;X neg;}J me<4 mt v[i]=d[i];Kw=Qi;m0(mK=n;t;--t){G where=addr[(v[1]*B+v[2])*C+v[3]]+v[0];G Jp=(Z0[where]>>(2*h))&3;assert(v[h]>0);Kw.a[t]=x[h][v[h]--];h=Jp;}Kw qm;Y g=Qy(1,Qi.g),real=Kw.g-Qi.g-co*(Kw.c-Qi.c)-g*q7(Kw.e-Qi.e);X real;}}Q3 Loom{G Wo=8;Q9 small(mH V3[4],c=0;jA{mf=Qv m5,j=0;m0(;j<c mQ{G z=V3[j]M Z2[z][x]||V[z].r<=m1 l)Qf;mh j==c m8 c==4)m3 V3[c++]=x;}}mn}Qa run(mI{Y J7=mc;if(J7+.01>=Qr||!small())X;Qi=Qv M!Cup::cover(Q1))X;G Ji=1;J me<Cup::q mt Ji*=Cup::Qz[i]+1;G rad=Ji<(Qr-J7)*25.e6?n:Z(n,Wo);G miss=0;J me<20&&miss<2&&mc+.005<Qr mt{Z9 Kw;Y gain=W9(rad,Kw,Qr-.003)M why)Qf;if(gain>1.e-8&&Kw.c<=B&&Kw.Qg()>Ja+1.e-13){Qi=Kw qz miss=0 mY{if(rad==n)Qf;rad=Z(n,rad*2);++miss;}}(Qa)mc;}}Qa fluxCredit(mH d[2]mk;J z=0;z<2;z++){Zy short a[mw;mE mk,m mk,b=0;G h=ceil(-.65*Q2);jF J qZ<topK[i];t++mH j=nbr[i][t],x=z?j:i;if(W[md>=h)a[x][k[x]++]=z?i:j;}Wf<N>dead,s;Qd dfs=[&](Qd&&f,m9)->Q9{if(s[i])m3 s[i]=1;J qZ<k[i];t++mH j=m7[t]M!m[j]){m[j]=i;mn}}J qZ<k[i];t++mH j=m7[t]M f(f,m[j])){m[j]=i;mn}}m3};jF{s=dead M!dfs(dfs,i)){dead=s;b++;}mh b*100<3*n)X;jF d[z][i]+=dead[i],d[!z][i]-=dead[m[mA;}G r=lround(.775*Q2);J me<=n;i++)J mo<=n qa W[md+=r*(d[0][i]+d[1][j])mM chained(mI{if(mb)X;Qi=Qv;X4();initW();fluxCredit();W4::init();J me<4096 mt{V1[i]=-log(-log((i+.5)/4096.));V1[i+4096]=-log(-log((4095.+(i+.5)/4096.)/4096.));}Y J7=mc,blockT=heat*Q2;jD W1[m4[mA=W[m4[mA[m4[qG]];G Ws=0,Wc=0;ll X5=0;Y Wm=J7;Q5(Qb m8(chains&15)==0||Xj-X5>=250000){Wm=mc;X5=Xj;mh Wm>=Qr)X;Y Jc=(Wm-J7)/(Qr-J7);Flux::capture(Jc)M Flux::Zx&&Jc>=Flux::late){Z9 current=Qi;Y old=Ja;Loom::run(Qr);Flux::final(Qr);Qi=Ja>old+1e-12?Qv:current;X4();jD W1[m4[mA=W[m4[mA[m4[qG]];Flux::Zx=0;Wm=mc;if(Wm>=Qr)X;Jc=(Wm-J7)/(Qr-J7);}Repair r{};r.Qo=Xn(qU);G tour=(ctrl&2)?Xn(tourMax):3;J mo<tour mQ{G d=Xn(qU);Qd w=[](mE){X W[m4[k]][m4[k+mG;}M w(d)<w(r.Qo))r.Qo=d;}++chains;G lo=n,hi=0;G Jl=(ctrl&2)?dmin+Xn(dband):4+
Xn(14);Wr trail[64];qK Book book;Wh(qK quota,2,qK Ka);Qd Vc=mC e){mf=m4[e],y=m4[e+1];G*p=&W[ms;book.Vg(*p,-qK S*(1+qK Wm));};Y T=(ctrl&1)?blockT:Q2*(heat*(1.-Jc)+.006*Jc);Z9 keep,origin=Qi;Y orig=Qi.Qg();Y kbest=-1e100;G J3=0;Xe::Pending Qs{};Kx::Hold V6{},saved{};J qe<Jl qV{r.beta=(k+1==Jl)?0.:wide+qd*(wPeak-wide);r.temp=Q2*gumb*(1.-roll*Jc)*qd;r.coeff=Qi.g*Vd;qK Wm=k;r.Kd(V6,k+2<Jl,k);r.scan()M k&&Kp&&trail[k-1].b==trail[k-1].c&&qK Ka[0]&&Xn(100)<rescueProb){Qd p=&trail[k-1]M Kp>1){Kh<1>(r,p);Kh<-1>(r,p);}q3 mL&1)Kh<1>(r,p);Qn Kh<-1>(r,p);mh Xn(100)<probChord&&((mL&1)?Kh<1>(r):Kh<-1>(r))){mh k)Site::note(r.Qo,r.J8)M Qs.V5){X8 Q3 Xe;Y continuation=Qs.Xv+Qy(0.,r.J8);Q9 Zr=continuation+margin*Q2<Qs.alt+Site::bonus(Qs.Kn)M Km==2)Zr=Zr&&k<=2;if(Km==3)Zr=Zr&&Jc>.42;if(Zr){Qs.reverse(book);V6=saved;--k;r.Xt=Qs.other;r.Qe=Qs.Kn;r.J8=Qs.alt;r.Jz=-1.e100;++Qs.Q6;}Qs.V5=Q1;mh r.J8<-1e10)Qf;Y J1=Qi.Qg();G oldSize=book.Ku;qK Wm=k;saved=V6;Wr q=r.Xt;trail[k]=q;q.eval();Vc(q.a);Vc(q.b);Vc(q.d)M q.b!=q.c)Vc(q.c);lo=Z(lo,q.a);hi=Qy(hi,q.d);q.apply();++V4;Qd Vk=mC i){G&w=W[m4[mA[m4[qG]];book.post(w);W1[m4[mA=w;};Vk(q.a);Vk(q.d);Vk(qs c)M q.b!=q.c)Vk(qs b)qz r.Qo=r.Qe M(Kx::Km&1)&&k+1<Jl)V6.apply(q,r.Qo);Y X9=Qi.Qg();W4::sample(r.Qo,X9)M X9>kbest){keep=Qi;kbest=X9;J3=k+1;mh Xe::Km&&Qs.Q6<Xe::maxBack&&r.J8-r.Jz<Xe::spread*Q2&&k+1<Jl){Y Xv=(X9-J1)*J6;if(Xv<r.Jz-Xe::trigger*Q2){Qs.Qw=q;Qs.other=r.Zs;Qs.Xp=oldSize;Qs.Xv=Xv;Qs.Kn=r.Xf;Qs.alt=r.Jz-Xe::faith*r.temp*3.;Qs.V5=Qb;}mh(V4&63)==0||Xj-X5>=250000){Wm=mc;X5=Xj;if(Wm>=Qr)Qf;mh ctrl&4){Y residual=(X9-orig)*J6-Z(0,W[m4[r.Qo]][m4[r.Qo+mG)M(Kx::Km&4)&&k+1<Jl)residual+=V6.rebate()M residual<-(cut*Q2+branchTax*T)&&!Qs.V5)Qf;}}book.undo()M W4::Q6)W4::Kk(W4::Q6>=Jl);++Wc;if(J3&&kbest>orig+T/J6*logt[mL&65535]){Qi=keep;if(kbest!=orig)++Ws mY{Qi=origin;mh(ctrl&1)&&Wc>=cperiod){Y Ks=W0*pow(1.-Jc,coolPow)+targetEnd;blockT=X3(blockT*exp(speed*(Ks-Y(Ws)/Wc)),.004*Q2,tmax*Q2);Ws=Wc=0;mh(ctrl&8)&&Qi.Qg()<Ja-24.*T/J6){Qi=Qv;lo=0;hi=n;mh hi>lo m8(hi-lo)*12>n)X4();Qn Ke(lo+1,hi);J i=lo;i<=hi mt W1[m4[mA=W[m4[mA[m4[qG]];}W4::sync(qE Q3 Fray{X8 Q3 Flux;G Wq[N],bound[N],slack[N],Z5[mw,ht[CAP*8];ll Wz[N],passes,Ji,arcs,trims;K5 by[N];Qk Pick{ll Qg;U Js;G Xw,k;}Qu[CAP*2];G cutoff(mK,Qc K5&J9){G d=t-1;m0(;;mH b=Z5[t][d],Vj=0;J me<8 mt Vj+=__builtin_popcountll(J9 m5&by[b]m5);G Q6=t-1-(b-slack[b])+Vj;if(Q6
==slack[b])X b;if(Q6<0||Q6>=d)X 0;d=Q6;}}Q9 W9(Y Qr,G Jn,Q9 Ju,ll Zf){++passes;Xo*Jo=GA,*Qe=GB;Xo&Xx=Jo[0];Xx={};G Xc[N],l[N],o[N],p[N],freq mk;jA{Wq[i]=i;o[i]=Ju?mz p:mz o;p[i]=Ju?mz o:mz p;}sort(Wq+1,Wq+qU,mC x,mJ){G z=o[x]*p[y]-o[y]*p[x];X z?z<0:x<y;});jD{cnt[i]=0;Zj[i]={};Jj[i]={};by[i]={};}U Jq=0,W7=479811351;ll low=Cbase;op[0]=0;jA{mf=Wq[i];Xc[x]=i;bound[i]=Ju?qU-m1 l:m1 r;mB=Ju?qU-m1 r:m1 l;++freq[bound[mA;Jj[mB]qp;by[bound[i]]qp;m6(i&31))Xx.Xd[i/32]=Jq;op[i]=(U(p[x])<<32)+o[x];low+=ll(G(Jq))*p[x];Jq+=op[i];W7^=W7<<13;W7^=W7>>7;W7^=W7<<17;Kt[i]=W7;Xx.J9 qp;Xx.Js^=Kt[i];}jA{mf=Wq[i];Wz[i]=0;J qt<i mQ{mJ=Wq[j]M bound[i]<=qA||(Ju?anc[ms:Z2[ms))Wz[i]+=o[x]*p[y]-o[y]*p[x];}low+=Wz[i];Qc Qd&Jp=Ju?V[x]q0:m1 Xd;if(Jp.W6())Xx.Xm qp;m0(mJ:Jp){mg=Xc[y]M!mP=i;}}freq[i]+=freq[i-1];slack[i]=i-freq[i];J mo<8 mQ{Jj[i].ql|=Jj[i-1].ql;by[i].ql|=by[i-1].ql;}mh low>Zf)m3 m0(mK=n;t;--t)J d=0;d qC d)Z5[t][d]=slack[t]<=d?t:Z5[t+1][d];J mo<=n/8 mQ J k=1;k<256 qV{m9=j*8+mj k)qb:0);}G Q6=1,sz=8;Q5(sz<8*Jn)sz*=2;X1[0].dc=low;jE{if(mb)m3 G Xh=0;ll worst=Zf;Xs(ht,0,sz*Jh(G));Qd prune=[&](){++trims;K4(Qu,Qu+Jn,Qu+Xh,[](Qc Pick&a,Qc Pick&b){X a.Qg==b.Qg?a.Js<b.Js:a.Qg<b.Qg;});worst=Qu[Jn].Qg;Xh=Jn;Xs(ht,0,sz*Jh(G));J mo<Xh mQ{G u=Qu[j].Js&(sz-1);Q5(ht[u])u=(u+1)&(sz-1);ht[u]=j+1;}};J g=0;g<Q6;++g m8!(g&63)&&mb)m3 Qd&z=Jo[g];G b=cutoff(t,qY);++Ji;J me<8 mt{U K6=z.Xm m5&Jj[t]m5&by[b]m5;Q5(K6){mE=i*64+ma K6);K6&=K6-1;++arcs;U a=J1(z,k);ll K1=ll(mZ)-Wz[k];ll v=X1[g].dc+K1;if(v>worst)Q0;U Js=z.Js^Kt[k];G u=Js&(sz-1);Q5(ht[u]){Qd&old=Qu[ht[u]-1]M old.Js==Js){K5 x=qY,y=Jo[old.Xw].J9;x.Va(k);y.Va(old.k)M!memcmp(&x,&y,Jh x))Qf;}u=(u+1)&(sz-1);mh!ht[u]){ht[u]=++Xh;Qu[Xh-1]={v,Js,g,k};}q3 v<Qu[ht[u]-1].Qg)Qu[ht[u]-1]={v,Js,g,k}M Xh==Jn*2)prune(qE mh!Xh)m3 if(Xh>Jn)prune();Q6=Xh;J mo<Xh mQ{Qd u=Qu[j];mE=u.k;links[t][j]=(u.Xw<<9)|k;X1[j].dc=u.Qg;Qd&y=Qe[j];y=Jo[u.Xw];y.Js=u.Js;y.J9.Va(k);y.Xm.Va(k);J d=0;d<cnt[k];++d){G v=succ[k][d]M!y.J9.Zc(Zj[v]))y.Xm.set(v);}J d=(k>>5)+1;d<=n/32
;++d)y.Xd[d]-=op[k];}Xz(Jo,Qe);}Z9 q=Qi;J i=n,h=0;i;--i){G z=links[i][h];q.a[Ju?qU-i:i]=Wq[z&511];h=z>>9;}q qm;if(q.c!=X1[0].dc||q.c>Zf)m3 Q9 Jf mk;jA{mf=q m5 M!x||x>n||Jf[x]||m1 l>i||m1 r<i)m3 jC m6 Jf[y])m3 Jf[x]=Qb;}Qi=q qz mn}Qa find(mI{J Jn:{128,1024,4096})J r=0;r<2;++r m8 Qm||mb)X;W9(Qr,Jn,r,Jn==128?mv:B qE}Q3 Peel{X8 Q3 Flux;Q9 pilot(Qc q9&p,G*J1,G*Xl,Y Qr,Z9&res){Qp G Q=11;G n0=p mp,q=0,l[Q]={},a[Q][N],o[Q]mk,Wd mk,Ql mk,need0[N][Q]={};U Xk[Q],prod=1;{X8 Q3 Cup;J qf<=n0;i++){Xu[i]=nxt[i]=Ki[i]=0;J j=qG;j<=n0;j mS Z2[mD[p[i-mG][mD[p[j-mG])Ks[i][Ki[i]++]=j;}J i=n0;i;--i)++X5,Z1(i);J qf<=n0;i mS Xu[i])nxt[Xu[mA=i;J qf<=n0;i mS!Xu[i]m8 q==Q)m3 J j=i;j;j=nxt[j]){mJ=mD[p[j-mG;o[q][l[q]+1]=o[q][l[q]]+mi o;a[q][l[q]++]=y;}q++;}}G Z5 mk,low[N],Zv[N];J qe<n0;k++m8 k)Wd[k]=Wd[k-1]+(p[k]!=p[k-1]+1)M k&&Wd[k]!=Wd[k-1])Z5[Wd[k]]=k;Ql[Wd[k]]=k;mf=mD[p[k]];low[x]=0;Zv[x]=n0-1;Q5(low[x]<n0&&!Ky[low[x]]qw(x))low[x]++;Q5(Zv[x]>=0&&!Ky[Zv[x]]qw(x))Zv[x]--;mh q<2)m3 G m=Wd[n0-1],D=0,off[Q][Q];jH{Xk[i]=prod;if(prod>(~U(0))/(mB+1))m3 prod*=mB+1;J mo<i qa off[md=D,D+=(mB+1)*(qA+1);J k:p)m0(mJ=0;y<mB;y mS anc[mD[k]][m7[y]])need0[mD[k]][i]=y+1;}Qc ll Zp=1LL<<60;if(ll(D)*(m+1)>1300000||m>12||ll(n0+1)*D>4500000)m3 G Xp[Q],Kq=0;jH Xp[i]=Kq,Kq+=mB+1;Q7<ll>d((m+1)*D),f((m+1)*D),J0(m*Kq*q),mu(J0 mp);ll tilt mk;Qd Je=mC b,m9,G s,mg){X((b*Kq+Xp[i]+s)*q+j);};Qd Zz=mC k,m9,G s,mg,mK){mJ=m7[s];Qd&x=V[y];Q9 fail=need0[y][j]>t||Qy({s+t,low[y],Z5[Wd[k]]})>Z({s+t+n0-mB-qA,Zv[y],k});X 4000000000LL*fail+ll(o[i][s]+J1[k]+(q-1)*o[j][t])*x.p+ll(Xl[k])*x.o;};J b=0;b<m;b++mH v=Ql[b];G gp=Xl[v]-Xl[v+1],go=J1[v+1]-J1[v];jH{ll x=0;J z=1;z<=mB;z++){Qd&u=V[m7[z-mG;x+=ll(gp)*u.o-ll(go)*u.p;jL qk!=j)J0[Je(b,i,z,j)]=-x;}}}G Zx=m?20:0;J it=0;it<=Zx;it++){Kz(d mR,d.Qr(),Zp);Kz(f mR,f.Qr(),Zp);Kz(mu mR,mu.Qr(),Zp);J qf<q;i++)J mo<i qa{G w=qA+1,h=off[md;d[h+D*m+mB*w+qA]=f[h]=0;J b=m;b>=0;b--)J s=mB;s>=0;s--)m0(mK=qA;t>=0;t--mH r=h+D*b+s*w+t,k=Ql[b];ll&v=
d[r]M b<m)v=d[r+D]+J0[q4]+J0[Je(b,j,t,i)]M s<mB)v=Z(v,d[r+w]qS;if(t<qA)v=Z(v,d[r+1]qR;mh it<Zx)J b=0;b<m;b++)J s=0;s<=mB;s++)J qZ<=qA;t++mH r=h+D*b+s*w+t,k=Ql[b],u=q4,v=Je(b,j,t,i)M s<mB)f[r+w]=Z(f[r+w],f[r]qS;if(t<qA)f[r+1]=Z(f[r+1],f[r]qR;ll z=f[r]+J0[u]+J0[v];f[r+D]=Z(f[r+D],z);z+=d[r+D]-d[h];mu[u]=Z(mu[u],z);mu[v]=Z(mu[v],z);mh mb)m3}J b=m-1;b>=0;b--mH lim=Ql[b]+1;Q7<ll>u(Kq),Wn((q+1)*(lim+1),Zp),suf(Wn);jH J s=0;s<=mB;s++){jL if(j!=i)u[Xp[i]+s]-=J0[q4];}G W=lim+1;Wn[0]=suf[q*W]=0;J qe<q;k++)m0(mJ=0;y<=lim;y++mH a=k*W+y,z=(q-k)*W+y;if(Wn[a]!=Zp)J s=0;s<=Z(l[k],lim-y);s++)Wn[a+W+s]=Z(Wn[a+W+s],Wn[a]+u[Xp[k]+s])M suf[z]!=Zp)J s=0;s<=Z(l[q-1-k],lim-y);s++)suf[z-W+s]=Z(suf[z-W+s],suf[z]+u[Xp[q-1-k]+s]);}tilt[b]=tilt[b+1]+Wn[q*W+lim]M it==Zx)Q0;jH J s=0;s<=mB;s++){ll h=Zp;J v=0;v+s<=lim;v mS Wn[i*W+v]!=Zp&&suf[(qG)*W+lim-s-v]!=Zp)h=Z(h,Wn[i*W+v]+suf[(qG)*W+lim-s-v])M h==Zp)Q0;ll avg=h+u[Xp[i]+s]-Wn[q*W+lim];jL qk!=j)avg+=mu[q4];jL qk!=j){mE=q4;ll z=(avg/q-mu[k])/(m+1);J0[k]+=z;if(abs(J0[k])>(1LL<<45))m3}}}}Q7<ll>().Xz(f);Q7<ll>().Xz(d);Q7<ll>cal((n0+1)*D);J qf<q;i++)J mo<i qa{G w=qA+1,h=off[md;J k=n0-1;k>=0;k--mH b=Wd[k],hole=Ql[b]==k&&b<m;J s=mB;s>=0;s--)m0(mK=qA;t>=0;t--mH r=h+D*k+s*w+t;Qd get=mC x,mJ){X cal[D*(k+1)+h+x*w+y]+(hole?J0[Je(b,i,x,j)]+J0[Je(b,j,y,i)]:0LL);};ll z=get(s,t)M k==s+t+n0-mB-qA)z+=4000000000000LL;if(s<mB&&Ky[k]qw(m7[s])&&need0[m7[s]][j]<=t)z=Z(z,get(s+1,t)qS;if(t<qA&&Ky[k]qw(ql[t])&&need0[ql[t]][i]<=s)z=Z(z,get(s,t+1)qR;cal[r]=z;}mh mb)m3}Qk Item{ll Xv;U Xr;G X0,Xw;};Q7<Item>Xy={{0,0,0,-1}};G ht=Z(n0+2,19);q9 Z6(1<<ht);Q7<pair<ll,G>>Ww={{0,0}};G Xh=0;Q5(!Ww.W6()){pop_heap(Ww mR,Ww.Qr());Qd[f,g]=Ww.Zr();Ww.Ko()M Xy[g].X0<0)Q0;Xy[g].X0=~Xy[g].X0;m6(++Xh&255)&&mb)m3 Item Qi=Xy[g];mf[Q],k=0,mass=0;jH x[i]=Qi.Xr/Xk[i]%(mB+1),k+=x[i],mass+=o[i][x[mA;if(k==n0){res=Q8;Q5(k)res.a[p[--k]]=~Xy[g].X0,g=Xy[g].Xw;mn}jH if
(x[i]<mB){mJ=m7[x[i]]M!Ky[k]qw(y))Q0;Q9 ok=Qb;jL if(x[j]<need0[y][j])ok=Q1 M!ok)Q0;U Xr=Qi.Xr+Xk[i];G h=(Xr*0xd15503cb18acdeb7ULL)>>(64-ht);Q5(Z6[h]&&Xy[Z6[h]].Xr!=Xr)h=(h+1)&((1<<ht)-1);ll fee=Qi.Xv+ll(mass+J1[k])*mi p+ll(Xl[k])*mi o M!Z6[h]m8 Xy mp>=200000){m3}Z6[h]=Xy mp;Xy qW{1LL<<60,Xr,0,0});}G id=Z6[h];Qd&u=Xy[id]M u.X0<0||u.Xv<=fee)Q0;u={fee,Xr,y,g};G z0=k+1==n0?m:Wd[k+1],h0=D*(k+1);ll key0=fee*(q-1)+tilt[z0];++x[i];J z=1;z<q;z++)J mo<z qa key0+=cal[h0+off[z][j]+x[z]*(qA+1)+x[qO;--x[i]M Ww mp>=450000)m3 Ww.emplace_back(-key0,id);push_heap(Ww mR,Ww.Qr()qE m3}ll Ji,arcs;G parts,Zb;Q9 leaf(Qc q9&p,mI{G m=p mp;if(m<=1)mn G Xc[N],J1[N],Xl[N],lo[N],hi[N];K5 Zq;jA Xc[mD[mA=i;J i:p)Zq.set(mD[qu;U Js=0,Zd=37499816439ULL;J mo<m mQ{mf=mD[p[qO,l=m1 l,r=m1 r;Zj[x]={};jC if(Zq qw(y))Zj[x].set(y);Qn l=Qy(l,Xc[y]+1);jJ m6 Zq qw(y))r=Z(r,Xc[y]-1);lo[x]=l;hi[x]=r;J qZ<m;++t)if(l<=p[t]&&p[t]<=r)Ky[t].set(x);Zd^=Zd<<13;Zd^=Zd>>7;Zd^=Zd<<17;Kt[x]=Zd;Js^=Zd;}G o=0,w=0;jA m6 Zq qw(mD[qu)w+=V[mD[mA.p;J i=1,t=0;i qC i){mf=mD[i]M Zq qw(x)){J1[t]=o;Xl[t++]=w mY o+=m1 o,w-=m1 p;}Z9 q;if(pilot(p,J1,Xl,Qr,q))goto publish;{K5 dom mk;J z:p){mJ=mD[z];J h:p){mf=mD[h]M y==x||hi[x]>hi[y]||anc[ms||anc[y][x])Q0;Q9 ok=Qb;J a:V[y]q0)if(Zq qw(a)&&!Z2[x][a]&&lo[a]<=hi[x]){ok=Q1;Qf;mh!ok)Q0;qy=mi o-m1 o,b=m1 p-mi p;ll d=ll(mi o)*m1 p-ll(m1 o)*mi p;if(a<0||b<0 m8 d<=0||m>96)Q0;m0(mK=1;t<=n&&d>=0;++t)if(t!=x&&t!=y){G bottom=Zq qw(t)?lo[t]:Xc[t],K0=Zq qw(t)?hi[t]:Xc[t]M K0>Qy(lo[x],lo[y])&&bottom<hi[x])d+=Z(0LL,ll(a)*V[t].p+ll(b)*V[t].o);}mh d>0||(d==0&&x<y))dom[y].set(x);mh mb)m3}Qk Jv{K5 J9;U h;G Zh;ll X9;};Q7<Jv>a,b;Q7<Jd>Z0;Zy G tab[1<<17];G J7[N];a.assign(1,Jv{Zq,Js,0,0});Z0 qj;J qZ<m;++t){J7[t]=Z0 mp;if(J7[t]>12000000)m3 Xs(tab,0,Jh tab);b qj;J mo<(G)a mp mQ{m6(++Ji&63)&&mb)m3 Qd&u=ql;K5 Xm;J z=0;z<8;++z){U f=u.J9.a[z]&Ky[t].a[z];Q5(f){mJ=z*64+ma f);f&=f-qQ!u.J9.Zc(Zj[y]))Xm.set(y qE J z=0;z<8;++z){U f=Xm.a[z];Q5(f){mJ=z*64+ma f);f&=f-qQ Xm.Zc(dom[y]))Q0;++arcs;ll Qg=u.X9+ll(u.Zh+J1[t])*mi p+ll(Xl[t])*mi o;K5 J9=u.J9;J9.Va(y);U h=u.h^Kt[y];G id=h&131071;Q5(tab[id]){Qd&v=b[tab[id]-1
]M h==v.h&&!memcmp(&v.J9,&J9,Jh J9))Qf;id=(id+1)&131071;mh!tab[id]m8 b mp==65536)m3 b qW{J9,h,u.Zh+mi o,1LL<<61});tab[id]=b mp;Z0 qW 0);}mE=tab[id]-qQ Qg<b[k].X9)b[k].X9=Qg,Z0[J7[t]+k]=(j<<9)|y;}}mh b.W6())m3 a.Xz(b);}q=Q8;J i=m-1,k=0;i>=0;--i){Jd h=Z0[J7[i]+k];q.a[p[mA=h&511;k=h>>9;}}publish:q qm;G Jf mk;jA{mf=q m5;if(x<1||x>n||Jf[x]||m1 l>i||m1 r<i)m3 jC m6 Jf[y])m3 Jf[x]=1;mh q.c<mv){Qi=q qz}mn}Qa run(mI{Q7<Q7<G>>Zk(1);jA Zk[0]qW i);Q5(!Zk.W6()&&mc<Qr){Qd p=Xt(Zk.Zr());Zk.Ko();G m=p mp,a=0,b=0,Qv=0;J me<m mt{G lo=n,hi=0;J j=i;j<m mQ{Qd&v=V[mD[p[qO];lo=Z(lo,v.l);hi=Qy(hi,v.r);qk&&lo<=p[i-1])Qf;if(j+1<m&&hi>=p[j+1])Q0;G d=Z(j+1-i,m-j-1+i)M d>Qv)Qv=d,a=i,b=j+1;}mh Qv){Zk.emplace_back(p mR+a,p mR+b);p.erase(p mR+a,p mR+b);Zk qW Xt(p))mY{++parts;J mo<m mQ Ky[j]={};Zb+=leaf(p,Qr qE}}Q3 Trim{G dropped=0;Q9 K1(mf,mJ){X m1 r<mi l||(Z2[x]&anc[y]).any()mM run(){jG{dropped+=erase_if(V[x]q0,mC y){X K1(x,y);});erase_if(m1 Xd,mC y){X K1(y,x);}qE}Q3 Sweep{X8 I=long long;Qc I BAD=1LL<<58,Zp=1LL<<61;G id[N],Zq[N],Xh,m,Ql[N],at[N],way[N],pa[N];I h[N],u[N],v[N],L[N],R[N],a[mw;Wf<N>Xd[N];Q9 edge(mf,mJ){X!Xd[ms&&!Xd[y][x];}I det(mf,mJ){X I(m1 o)*mi p-I(mi o)*m1 p;}q9 cycle(mf,mJ){q9 J4,Jm;m0(;x;x=pa[x])J4 qW x);m0(;y;y=pa[y])Jm qW y);mK=0;Q5(J4 mp&&Jm mp&&J4.Zr()==Jm.Zr()){t=J4.Zr();J4.Ko();Jm.Ko();}J4 qW t);Q5(Jm mp){J4 qW Jm.Zr());Jm.Ko();}Q5(J4 mp>4){Q9 Zb=Q1;J me<G(J4 mp)&&!Zb;i++)J j=i+2;j<G(J4 mp)qa{m6 i&&j+1==G(J4 mp))Q0;G r=J4[i],s=J4[j]M!edge(r,s))Q0;if(h[r]-h[s]==det(r,s))J4.erase(J4 mR+qG,J4 mR+j);Qn J4=q9(J4 mR+i,J4 mR+j+1);Zb=Qb;Qf;mh!Zb)Qf;}X J4;}Q9 field(G omit,q9&Kg){m=0;J qf<=Xh;i mS Zq[i]!=omit)h[id[++m]=Zq[mA=Zp;G q[N];jB if(h[mU]==Zp){G b=0,t=0,Xx=mU;q[t++]=Xx;h[Xx]=pa[Xx]=0;Q5(b<t){mf=q[b++];jK{mJ=id[j]M!edge(x,y))Q0;I hj=h[x]-det(x,y)M h[y]==Zp)h[y]=hj,pa[y]=x,q[t++]=y;q3 h[y]!=hj m8!omit)Kg=cycle(x,y);m3}}}}mn}Qa Kd(){jF{mf=mD[i];Xd[x]=anc[x];J j=i-1;j>=1;j--){mJ=mD[j]M Xd[ms||mi r<=m1 l){Xd[ms=1;Xd[x]|=Xd[y];}}}G xcL[N],xcR[N];jF{mf=mD[i];xcL[x]=m1 l;xcR[x]=m1 r;J qt<i qa{mJ=mD[j]M Xd[ms)xcL[x]=Qy(xcL[x],xcL[
y]+1 qE J i=n;i>=1;i--){mf=mD[i];J qt<i qa{mJ=mD[j]M Xd[ms)xcR[y]=Z(xcR[y],xcR[x]-1 qE Qd xcFixed=mC x,m9){X m1 l==m1 r||(xcL[x]==i&&xcR[x]==i);};Q9 cfP[N]{};jF{mf=mD[i];cfP[x]=xcFixed(x,i)M!cfP[x]){Qd cfS=Block::Kf(&x,1);cfP[x]=cfS[i]&&cfS.Q6()==1;}}Xh=0;I o=0,p=0;jF{mf=mD[i]M cfP[x])p+=m1 p;}jF{mf=mD[i]M cfP[x]){o+=m1 o;p-=m1 p;Q0;}Zq[++Xh]=x;Ql[Xh]=i;L[Xh]=o;R[Xh]=p;}}Qa Wg(mg,mK,G z){Q9 Xl=j>=t;mE=j+G(Xl);I l=L[k]+(Xl?V[z].o:0),r=R[k]+(Xl?0:V[z].p);jB{mf=mU;a[md=(Ql[k]<m1 l||m1 r<Ql[k]||(Xl?Xd[z][x]:Xd[x][z]))?BAD:(m-j)*h[x]+l*m1 p+r*m1 o;}}Qa Z1(m9)qX mk;at[0]=i;mg=0;do{mf=q2,Qe=0;I Qq=Zp;Jf[j]=Qb;J qr)m6 Jf[y]){I X9=a[ms-u[x]-v[y]M X9<d[y])d[y]=X9,way[y]=j;if(d[y]<Qq||(d[y]==Qq&&!at[y]))Qq=d[y],Qe=y;}u[i]+=Qq;J qr m8 Jf[y])u[at[y]]+=Qq,v[y]-=Qq;Qn d[y]-=Qq;}j=Qe;}Q5(q2);do{mf=way[j];q2=at[x];j=x;}Q5(j);}Q9 emit(G z,mK,mI{Z9 X7=Q8;G Je mk,ix0 mk,Z6 mk;if(z)X7.a[Ql[t]]=z;jK{if(a[q2][j]==BAD)m3 mf=id[q2];X7.a[Ql[j+(j>=t)]]=x;ix0[x]=j;Z6[x]=q2;}jF Je[X7 m5]=i;G cnt=0;m0(;;){Q9 J3=Q1;jB{mf=mU;jJ if(qi>Je[y]mH k=Z6[y],b=ix0[y],c=ix0[x]M!k||m7[b]+a[k][c]!=m7[c]+a[k][b])m3 Xz(X7.a[qi],X7.a[Je[y]]);Xz(qi,Je[y]);Xz(at[b],at[c]);Xz(ix0[x],ix0[y]);J3=Qb;}mh!J3)Qf;m6(++cnt&7)&&mb)m3}jF{mf=X7 m5;if(qi!=i||i<m1 l||i>m1 r)m3 jC if(Je[y]>=i)m3}X7 qm;Qi=X7 qz mn}Q3 RankCut{G Xy[N],nodes,dive,ways,leaves;I zero,W0,Z5;Q9 Jt;Y Qr;Q9 check(Qc Z9&p){Q9 Jf mk;J qt<=n qa{mf=p.ql;if(x<1||x>n||Jf[x]||j<m1 l||j>m1 r)m3 jC m6 Jf[y])m3 Jf[x]=Qb;}mn}Qk Jv{G l[N],r[N],col[N],Je[N];I U[N],V0[N];Q9 K9(m9)qX mk;mg=0;col[0]=i;do{mf=col[j],Qe=0;I Qq=Zp;Jf[j]=Qb;J qr)m6 Jf[y]m8 l[x]<=y&&y<=r[x]){I X9=a[ms-U[x]-V0[y]M X9<d[y])d[y]=X9,way[y]=j;mh d[y]<Qq||(d[y]==Qq&&!col[y]))Qq=d[y],Qe=y;mh Qq==Zp)m3 U[i]+=Qq;J qr m8 Jf[y])U[col[y]]+=Qq,V0[y]-=Qq;q3 d[y]<Zp)d[y]-=Qq;}j=Qe;}Q5(col[j]);do{mE=way[j];col[j]=col[k];Je[col[qO=j;j=k;}Q5(j);mn}Q9 refresh(mf,mJ){G rem[2],s=0;J i:{x,y})if(mB>r[i])m3 q3 Je[i]<mB||Je[i]>r[qu{rem[s++]=i;col[Je[mA=0;}J qe<s;k mS!K9(rem[k]))m3 mn}Qa penalties(mf,I*d)Qc{Kj(d,m+1,Zp);
d[qi]=0;Q9 Zb mk;m0(;;mH j=0;J k=1;k<=m;k mS!Zb[k]&&d[k]<d[j])j=k M!j)Qf;Zb[j]=Qb;J k=1;k<=m;k mS!Zb[k]mH i=col[k]M mB<=j&&j<=r[i])d[k]=Z(d[k],d[j]+a[md-U[i]-V0[j]qE J k=1;k<=m;k mS k<l[x]||r[x]<k)d[k]=Zp;q3 d[k]<Zp)d[k]+=a[x qI-U[x]-V0[k]mM search(G Jl);};Q3 Price{Qp G style=2;G calls;I J1;Qk Arc{mf,y;I X9=0;Q7<I>F;};Q7<Arc>edges;I J2,Wk,offset,peak,firstCheck;G sweeps,updates,V5;Qa Zt(Qc Jv&st){G p[N];Wh(st.Je,m+1,p);J r=0;r<=8;r++){Q9 J3=Q1;qn if(p[e.x]>p[e.y])Xz(p[e.x],p[e.y]),J3=Qb M!J3){Z9 z=Q8;jB z.a[Ql[p[mA]=mU;if(check(z)){z qm;Qi=z qz++V5;}X;}}}I Qg(Qc Jv&z){I c=zero+offset;jB c+=a[z.col[mA[i];X c mM moveTo(Jv&z,Arc&e,I lambda m8 Jt||qg==lambda)X;++updates;I Qq=lambda-qg;offset+=Qq;qg=lambda;J i:{e.x,e.y}){z.col[z.Je[mA=0;qT=Zp;J j=z.mB;j<=z.r[i]qa{a[md+=Qq*j;qT=Z(qT,a[md-z.V0[j]);}Qq=-Qq;mh!z.K9(e.x)||!z.K9(e.y)){Jt=Qb;X;}J2=Qg(z);Zt(z)mM adjust(Jv&z,Arc&e){mf=e.x,y=e.y;Qd Z7=[&](){X z.qi+1-z.Je[y];}M(!qg&&Z7()<=0)||Z7()==0)X;Qc I Jn=4000000000LL;I K0=qg,Zv=J2;Qd test=[&](I l){moveTo(z,e,l)M J2>Zv)Zv=J2,K0=l;}M Z7()<0)test(0)M Z7()<=0)X;I l=qg,b=J2;G p=Z7();J qe<6&&Z7()>0&&qg<Jn;k++mH s=z.qi,t=z.Je[y];I Kh=a[x][t]+a[y][s]-a[x][s]-a[y][t];l=qg;b=J2;p=Z7();test(Z(Jn,l+Qy(1LL,(Kh+s-t)/(2*(s-t)))));}J qe<8&&Z7()<0&&qg>l+1;k++){I r=qg,b1=J2;G q=Z7();I t=X3((b1-q*r-b+p*l+(p-q)/2)/(p-q),l+1,r-1);test(t)M Z7()>0){l=t;b=J2;p=Z7();test(r qE test(K0)mM pass(Jv&z,Arc&e,Q9 Kb){mf=e.x,y=e.y,k=Kb?y:x;if(z.qi+1==z.Je[y])X;if(z.qi<z.Je[y]&&e.F[z.Je[y]-1]==e.F[z.qi])X;I d[N],Va[N]M style==2)z.penalties(k,d);Qn J s=1;s<=m;s++)d[s]=(s<z.l[k]||s>z.r[k])?Zp:a[k][s]-z.U[k]-z.V0[s];I w=Zp;Q9 Xq=Q1;J me<=m;i++mH j=Kb?m-i:i;I f=Kb?e.F[j]:-e.F[j];qk)w=Z(w,f+d[j+G(Kb)]);Va[j]=(Kb?1:-1)*Z(4000000000LL,w-f);Xq|=Va[j]!=0;mh!Xq)X;J mo<=m qa e.F[j]+=Va[j];J i:{x,y}){z.col[z.Je[mA=0;qT=Zp;J j=z.mB;j<=z.r[i]qa{a[md+=i==x?Va[j]:-Va[j-1];qT=Z(qT,a[md-z.V0[j]);}mh!z.K9(x)||!z.K9(y)){Jt=Qb;X;}I previous=J2;J2=Qg(z)M J2<previous){Jt=Qb;X;}Zt(z);++calls mM V4(Jv&z){J1=J2;qn{e.
F.resize(m+1);J mo<=m qa e.F[j]=qg*j;mh!style)X;J p=0;p<10;p++){I b=J2;qn{if(Jt||calls>=240||mb||mv<=W0||mv<=J2)X;pass(z,e,!(p&1));mh p%2&&J2==b&&p>=5)X;}}Qa run(Jv&z,G J5){jB J j:V[mU]q0)if(Xy[j])edges qW{i,Xy[j]});Wk=peak=J2=Qg(z);Zt(z);firstCheck=mv;J qe<J5;k++){I J1=J2;++sweeps;qn{if(Jt||updates>2048||mb||mv==J2||mv<=W0)X;adjust(z,e);mh J2<=J1)X;}}}Qa Jv::search(G Jl){X8 Q3 Price;if(Jt||mv<=W0)X;if(Jl>288||mb){Jt=Qb;X;}dive=Qy(dive,Jl);++nodes;I lb=Qg(*this),bestCut=-qQ lb>=mv||lb>W0)X;mf=0,y=0;Q9 bad=Q1;qn{m9=e.x,j=e.y;if(mB>=r[j])X;I Zj=Qy(0LL,e.F[qA-1]-e.F[r[mA);G Wt=Je[i]+1-Je[j];lb+=Zj;I Xr=Wt>0?(I(1)<<55)+(qg+1)*Wt:e.F[Je[j]-1]-e.F[Je[mA-Zj;if(Xr>bestCut&&Xr>0)bestCut=Xr,x=i,y=j,bad=Wt>0;mh lb>=mv||lb>W0)X M!bad||Jl<6)Zt(*this)M mv<=W0||lb>=mv||!x)X;qy=qi,b=Je[y],z=x,t=0;Q9 Kl=Qb;if(bad){t=(a+b)/2;if(t<l[x])t=l[x];Kl=(t-b>=a-t)mY{G f=Z(r[x],b-1)-a,g=b-Qy(l[y],qH)M f>=g){z=x;t=a+(f+1)/2;Kl=Q1 mY{z=y;t=b-g/2;Kl=Qb;}}J pass=0;pass<2;pass++){Qd w=make_unique<Jv>(*this)M Kl^pass)w->r[z]=Z(r[z],t-1);Qn w->l[z]=Qy(l[z],t);w->l[y]=Qy(w->l[y],w->l[x]+1);w->r[x]=Z(w->r[x],w->r[y]-1);++ways;if(w->refresh(x,y))w->search(Jl+1)M Jt||mv<=W0)X;}}Qa run(Y K8,I cutoff){Qr=K8;W0=cutoff;Qd z=make_unique<Jv>();jK{z->col[j]=q2;z->Je[q2]=j;Xy[id[qO=j;}zero=mv;jB{z->U[i]=u[i];z->V0[i]=v[i];mf=mU;z->mB=G(lower_bound(Ql+1,Ql+m+1,m1 l)-Ql);z->r[i]=G(upper_bound(Ql+1,Ql+m+1,m1 r)-Ql)-1;zero-=a[Xy[mD[Ql[mA]][i];}Price::run(*z,6)M!Jt&&mv>W0&&mc<Qr)Price::V4(*z);Qn X;Z5=Price::J2;z->search(0 qE
#pragma GCC push_options
#pragma GCC optimize("O3,no-unroll-loops")
Q3 Lattice{Qp G CAP=32,K=8;Qp I F=1000000000000000LL,Ze=4LL<<60;G z[K],r,full,Jx,ncut;G Qt;G Qw[N],Z6[N],marker[N],Km[N],old[N];I Jb,pr[N][CAP],nodes;Y K8;Q9 Xa=Q1;Qk Wb{G n,to[K],item[K];I J0[K];Qa add(G dest,m9,I c){to[n]=dest;item[n]=i;J0[n++]=c;}};Q7<Wb>K2;Q7<I>Xk,w[CAP],W3[CAP],Xq;Q4 I*plane(G q){X Xk.data()+size_t(my Jd(q/Qt))*Qt+q%Qt)*Qt qD I*Wg(G q){Zy I tmp[N];I*a=plane(q),*b=Xq.data()+q/Qt*Qt;jB tmp[i]=Z(F,m7+b[qu;X tmp;}Q9 find(G Jl,G J5){q9 fail;if(field(0,fail)){r=Jl;mn}if(Jl==J5||mc>=K8)m3 m0(mf:fail){mE=1;Q5(Zq[k]!=x)k++;Xz(Zq[k],Zq[Xh]);--Xh;Q9 ok=find(Jl+1,J5);++Xh;Xz(Zq[k],Zq[Xh])M ok){z[Jl]=x;mn}if(mc>=K8)m3}m3}Qa setup(){full=(1<<r)-1;Qt=m+1;Jx=(full+1)*Qt;K2.resize(Jx);Xk.assign(size_t(r+1)*Qt*Qt,2*F);Xq.assign(Jx,2*F);jB Z6[mU]=i;J qZ<r;t++)marker[z[t]]=1<<t;J s=0;s<=full;s++){I prefix=0,suffix=0;J d=0;d<r;d mS s>>d&1)prefix+=V[z[d]].o;Qn suffix+=V[z[d]].p;jB{mf=mU;Q9 ok=Qb;J d=0;d<r;d mS(s>>d&1)?Xd[z[d]][x]:Xd[x][z[d]])ok=Q1;if(ok)Xq[s*Qt+i]=prefix*m1 p+suffix*m1 o;}J qe<=m;k++mH q=s*Qt+k,j=my Jd(s))+k+qQ j>Xh)Q0;J d=0;d<r;d mS!(s>>d&1)){mf=z[d];Q9 ok=m1 l<=Ql[j]&&Ql[j]<=m1 r;J me<r&&ok;i mS!(s>>i&1)&&Xd[x][z[mA)ok=Q1;if(ok)K2[q].add(q+Qt*(1<<d),d,(L[j]+prefix)*m1 p+R[j]*m1 o);mh k==m)Q0;m6(s&(s+1))){I*b=plane(q);jB{mf=mU;if(m1 l<=Ql[j]&&Ql[j]<=m1 r)b[i]=(m-k-1)*h[x]+L[j]*m1 p+R[j]*m1 o;}}}}Jb=mv;G q=0;J qt<=Xh qa{mf=Zq[j]M!marker[x]){I c=Wg(q)[Z6[x]]M c==F)qq;}Jb-=c;Qw[j]=-1;q++mY{G d=mj Jd(marker[x]));Qw[j]=d;Wb&t=K2[q];G u=0;Q5(u<t.n&&t.item[u]!=d)u++M u>=t.n)qq;}Jb-=t.J0[u];q=t.to[u];}mh q!=Jx-1)Xa=Qb;Kj(old,m+1,-1)mM gauge(){I d=v[1];jK v[j]-=d,u[j]+=d;}I W9(mH q=0,k=0;I Jq=Jb;J qt<=Xh qa{G d=Qw[j]M d<0){Km[++k]=q++;Q0;}Qd&g=K2[q];m9=0;Q5(i<g.n&&g.item[i]!=d)++i;qk>=g.n)qq 0;}Jq+=g.J0[i];q=g.to[i];mh q!=Jx-1||k!=m)qq 0;}G Va[N],J3=0;jK if(old[j]!=Km[j]){old[j]=Km[j];I*b=Wg(Km[j]);v[j]=Ze;Va[J3++]=q2?q2:j;q2=0;jB a[md=b[i],v[j]=Z(v[j],b[i]-u[qu;}J me<J3;i++)Z1(Va[qu;gauge();Z9 Zw=Q8;k=0;J qt<=Xh qa{if(Qw[j]>=0)Zw.a[Ql[qO=z[Qw[qO;Qn{k++;Zw.a[Ql[qO=id[at[k]];Jq+=a[at[k]qI;}}Q9 Jf mk,
ok=Qb;J qt<=n qa{mf=Zw.ql;ok&=!Jf[x]&&m1 l<=j&&j<=m1 r;jC ok&=Jf[y];Jf[x]=Qb;mh ok){Zw qm;if(Zw.c!=Jq)qq Jq;mh Zw.c<mv){Qi=Zw qz}}q3 Jq<mv)Xa=Qb;X Jq mM cut(mH d=ncut++;w[d].resize(Jx);W3[d].assign(Jx,Ze);W3[d].Zr()=0;pr[0][d]=Jb;jB pr[0][d]+=u[i];J q=Jx-2;q>=0;q--){I Qv=Ze;if(q%Qt!=m){I*b=plane(q),*z=Xq.data()+q/Qt*Qt;I t=Ze;jB t=Z(t,Z(F,b[i]+z[qu-u[qu;w[d][q]=t;if(W3[d][q+1]<Ze)Qv=t+W3[d][q+1];}Wb&g=K2[q];J mo<g.n qa Qv=Z(Qv,g.J0[j]+W3[d][g.to[qO);W3[d][q]=Qv;}}Q9 uncovered(G q,G Zz m8(++nodes&1023)==0&&(mc>=K8||nodes>5000000))qq Q1;mh q==Jx-1)mn Qd&g=K2[q];Qk Child{I X9;mE,Qe;};Child opts[K+1];G k0=0;J i=(q%Qt<m?-1:0);i<g.n;i++mH to=i<0?q+1:g.to[i]M W3[0][to]==Ze)Q0;I mx=-Ze;J d=ncut-1;d>=0;d--){I z=qN[qu+W3[d][to];mx=Qy(mx,z)M mx>=mv)Qf;mh mx>=mv)Q0;G Je=k0++;Q5(Je&&mx<opts[Je-1].X9)opts[Je]=opts[Je-1],--Je;opts[Je]={mx,i,to};}J mo<k0 qa{m9=opts[j].k;Qw[Zz+1]=i<0?-1:g.item[i];J d=0;d<ncut;d++)pr[Zz+1][d]=qN[qu;if(uncovered(opts[j].Qe,Zz+1))mn if(Xa)m3}m3}Q9 refit(){mf[N];Wf<N>Zb;jB{x[i]=id[at[mA;J k=1;k<i;k mS Xd[x[k]][x[mA)m3}Qk Row{I f[2];G via[2];};Q7<Row>v(Jx);v.Zr().f[0]=0;v.Zr().f[1]=Ze;J X6=Jx-2;X6>=0;X6--mH k=X6%Qt;Qd&Xy=v[X6];Qd&g=K2[X6];Qd pay=mC i){X Z(F,plane(X6)[at[mA+Xq[X6/Qt*Qt+at[mA);};J a=0;a<2;a++){Xy.f[a]=Ze;Xy.via[a]=-3;if(a&&(k==0||k==m))Q0;Qd offer=[&](I sum,G op m8 sum<Xy.f[a])Xy.f[a]=sum,Xy.via[a]=op;}M k<m){offer(v[X6+1].f[0]+pay(a?k:k+1),-1)M!a&&k+1<m&&!Xd[x[k+2]][x[k+mG)offer(v[X6+1].f[1]+pay(k+2),-2);}J h=0;h<g.n;h++)offer(v[g.to[h]].f[a]+g.J0[h],h qE I c=v[0].f[0]M c>=Ze/2||Jb+c>=mv)m3 G X6=0,a=0,k=0;Z9 Zw=Q8;G p[N];m0(mK=1;t<=Xh;t++mH h=v[X6].via[a]M h==-3)m3 if(h<0){p[t]=-1;Zw.a[Ql[t]]=x[h==-2?k+2:a?k:k+1];a=h==-2;X6++;k++mY{Qd&g=K2[X6];p[t]=g.item[h];Zw.a[Ql[t]]=z[p[t]];X6=g.to[h];}mh X6!=Jx-1||a)m3 m0(mK=1;t<=n;t++mH b=Zw.a[t]M Zb[b]||t<V[b].l||t>V[b].r)m3 m0(mJ:V[b].Xd)m6 Zb[y])m3 Zb[b]=Qb;}Zw qm;if(Zw.c!=Jb+c)m3 Qi=Zw qz Wh(p+1,Xh,Qw+1);mn}Qa run(mI{K8=Qr;Q9 ok=Q1;G saved[N],oldn=Xh,V9=0;Wh(Zq,Xh+1,saved);q9 fail;Q5(V9<=K
&&!field(0,fail)){V9++;m0(mf:fail){m9=1;Q5(i<=Xh&&Zq[i]!=x)++i;qk<=Xh)Zq[i]=Zq[Xh--];}}Xh=oldn;Wh(saved,Xh+1,Zq)M V9>K)X;J i=Qy(2,V9);i<=K&&!ok;i++)ok=find(0,i)M!ok||!r||!m||mb)X;setup();Q5(mc<Qr&&!Xa){W9()M Qm||Xa||mb||ncut>=CAP)Qf;if(refit()m8 Qm)Qf;Q0;}cut()M!uncovered(0,0))Qf;}qL(Xq);qL(Xk);Q7<Wb>().Xz(K2);J me<ncut;i++)qL(w[qu,qL(W3[qu;}
#pragma GCC pop_options
}Qa run(mI{Kd()M!Xh)X;q9 Kg;G z=0 M!field(0,Kg)){m0(mf:Kg)if(field(x,Kg)){z=x;Qf;mh!z){Lattice::run(Qr);X;}}G l=Xh+1,r=l;if(z){l=G(lower_bound(Ql+1,Ql+Xh+1,V[z].l)-Ql);r=G(upper_bound(Ql+1,Ql+Xh+1,V[z].r)-Ql)-1;}Kj(u,m+1,0);Kj(v,m+1,0);Kj(at,m+1,0);jK Wg(j,l,z);jB{Z1(i)M mc>Qr)X;}m0(mK=l;t<=r;t++m8 mc>Qr)X;if(t!=l){I Zn=v[1];jB{u[i]+=Zn;v[i]-=Zn;}mg=t-1,free=q2;q2=0;Wg(j,t,z);v[j]=Zp;jB v[j]=Z(v[j],a[md-u[qu;Z1(free);}Q9 ok=emit(z,t,Qr)M ok&&Qm)X M!z&&!ok&&mc<Qr)RankCut::run(Z4*.32,B qE}Q3 cfQG{Q9 accept(Z9&z){G Je[N]{};jF{mf=z m5;if(x<1||x>n||qi||m1 l>i||m1 r<i)m3 qi=i;}m0(mf=1;x<=n;x++)jJ if(qi>=Je[y])m3 z qm;if(z.c<=B){Qi=z qz}mn}Qa run(){::Z9 z;G link mk,Z5 mk,dist mk;J qZ<n;t++){mf=K0[t];G which=0;jC m6 link[y]&&(!which||dist[y]>dist[which]))which=y;if(which){link[which]=x;dist[x]=dist[which]+1 mY Z5[x]=1;}Qk Chunk{G O,P,f,z;};Chunk Jr[N],s[N];G Xh=0;m0(mf=1;x<=n;x mS Z5[x]mH sz=0;m0(mJ=x;y;y=link[y]){Chunk w{mi o,mi p,y,y};Q5(sz&&ll(s[sz-1].O)*w.P>ll(s[sz-1].P)*w.O){Qd&X0=s[--sz];w.O+=X0.O;w.P+=X0.P;w.f=X0.f;}s[sz++]=w;}J qe<sz;k++)Jr[Xh++]=s[k];}stable_sort(Jr,Jr+Xh,[](Qc Chunk&u,Qc Chunk&v){X ll(u.O)*v.P<ll(v.O)*u.P;});G Xc[N],cnt=0;J me<Xh;i++)m0(mf=Jr[i].f;;x=link[x]){z.a[++cnt]=x;Xc[x]=cnt;if(x==Jr[i].z)Qf;mh accept(z))X;G d mk,due mk;Q9 Ku mk;jF{d[i]=mz Xd mp;due[mz r]++;}J k=1;k<=n;k++mH Jn=k,usedDue=0;m0(;Jn<=n;Jn mS(usedDue+=due[Jn])==Jn-k+1)Qf;mJ=0;jF m6 Ku[i]&&!d[i]&&mz l<=k&&mz r<=Jn&&(!y||Xc[i]<Xc[y]))y=i M!y)X;z.a[k]=y;Ku[y]=Qb;due[mi r]--;J v:V[y]q0)d[v]--;}accept(z qE G main(){Z3();mv=1LL<<62;W5(0.)M n>1){J me<65536 mt logt[i]=log((i+.5)/65536.);J me<8&&(!Qm||i<2)mt W5(qd*.25)M!Qm){Density::compute();W5(0.,Qb)M!Qm)cfQG::run()M!Qm)Sweep::run(Z4*.32)M!Qm){Qi=Q8;tiled(Z4*.8);mh!Qm)Frame::Xi(Z4*.81)M!Qm)Peel::run(Z4*.26)M!Qm)Fray::find(Z4*.68);}Qi=Q8;X4()M!Qm)anneal(mc,Z4,Qb)M Qm&&mc+.002<Z4){Trim::run();Qi=Qv;X4();lists(Q+n*85000.);Y fr=.09;initSpan();Y Wm=mc;anneal(Wm,Wm+(Z4-Wm)*fr,Q1);chained(Z4 qE Stitch::Kk();Qd&res=Qm?Qv:Q8;jA printf("%d%c",res m5," \n"[i==n]);}
