#include <functional>
#pragma GCC optimize("O3,unroll-loops")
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
#define Ck(a) oldW[p[a]]
#define G int
#define J for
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
#define Qb auto
#define Qc true
#define Qd const
#define Qe value
#define Qf next
#define Qg break
#define Qi struct
#define Qj cur
#define Qk feasible
#define Qm slot
#define Qn else
#define Qo pivot
#define Qp constexpr
#define Qq best
#define Qr delta
#define Qs end
#define Qu width
#define Qv choices
#define Qw max
#define Qx original
#define Qy mandatory
#define Qz size
#define J0 cost
#define J1 before
#define J2 lower
#define J3 bestVal
#define J4 changed
#define J5 left
#define J6 limit
#define J7 price
#define J8 start
#define J9 unsigned
#define Ja highest
#define Jb rest
#define Jc constant
#define Jd progress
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
#define Jq prev
#define Js total
#define Jt base
#define Ju hash
#define Jv timeout
#define Jw backwards
#define Jx State
#define Jy nstate
#define X0 second
#define X1 last
#define X2 live
#define X3 weak
#define X4 clamp
#define X5 reset
#define X6 stamp
#define X7 state
#define X8 trial
#define X9 using
#define Xa val
#define Xb halted
#define Xc memcpy
#define Xd pre
#define Xe rank
#define Xf Recourse
#define Xg alternate
#define Xh arcHistory
#define Xi num
#define Xj rescue
#define Xk scanned
#define Xl weight
#define Xm after
#define Xn ready
#define Xo Plan
#define Xp pick
#define Xq Group
#define Xr LIMIT
#define Xs change
#define Xt key
#define Xu memset
#define Xv move
#define Xw need
#define Xx owner
#define Xy paid
#define Xz parent
#define Z0 root
#define Z1 row
#define Z2 swap
#define Z3 trace
#define Z4 augment
#define Z5 desc
#define Z7 first
#define Z8 index
#define Za tryIt
#define Zb cursor
#define Zc done
#define Zd finish
#define Ze intersects
#define Zf random
#define Zg Never
#define Zh ceiling
#define Zi discount
#define Zj head
#define Zk mobility
#define Zl pending
#define Zm priority
#define Zn rightEnd
#define Zo shift
#define Zp uint64_t
#define Zq INF
#define Zr all
#define Zt backup
#define Zu bitset
#define Zv candidate
#define Zw future
#define Zx high
#define Zy plan
#define Zz rounds
#define K0 static
#define K1 step
#define K2 top
#define K3 extra
#define K4 graph
#define K5 items
#define K6 nth_element
#define K7 Mask
#define K8 mask
#define Ka stop
#define Kb advance
#define Kc balance
#define Kd forward
#define Ke leftEnd
#define Kf prepare
#define Kg rebuild
#define Ki support
#define Kj witness
#define Kk cross
#define Kl degree
#define Km fill_n
#define Kn lowFirst
#define Ko mode
#define Kp otherPivot
#define Kq pop_back
#define Kr rescueMode
#define Ks span
#define Kt table
#define Ku target
#define Kv token
#define Kw used
#define Ky out
#define Kz Pend
#define W0 cand
#define W1 fill
#define W3 oldW
#define W4 pool
#define W6 Learn
#define W7 construct
#define W9 score
#define Wa seed0
#define Wb share
#define Wc solve
#define Wd Edge
#define We Node
#define Wf attempt
#define Wg band
#define Wh beam
#define Wi column
#define Wj copy_n
#define Wl groups
#define Wm initial
#define Wn length
#define Wo now
#define Wp pref
#define Wq radius
#define Wr task
#define Ws Move
#define Wt accepted
#define Wu diff
#define Ww float
#define Wx heap
#define Wy invB
#define Wz lost
#define V1 mean
#define V2 must
#define V3 noise
#define V4 rank0
#define V5 recorded
#define V6 stack
#define V7 steps
#define V8 valid
#define V9 wait
#define Vc cutset
#define Vd del
#define Ve drop
#define Vf forbid
#define Vh load
#define Vi mark
#define Vj regret
#define Vk unique_ptr
#define Vl unselected
#define Vm update
#define Vn widthChord
#define jA for(int i=1;i<=n;++i)
#define jB for(int i=1;i<=m;i++)
#define jC for(int y:V[x]. pre)
#define jD for(int i=1;i<=n;i++)
#define jE for(int i=0;i<=n;++i)
#define jF for(int t=1;t<=n;++t)
#define jG for(int x=1;x<=n;++x)
#define jH for(int i=0;i<q;i++)
#define jI for(int j=1;j<=n;++j)
#define jJ for(int y:V[x]. suc)
#define jK for(int j=1;j<=m;j++)
#define jL for(int j=0;j<q;j++)
#define m0 J(G
#define m1 V[x].
#define m2 ;if(
#define m3 X Q1;
#define m4 Qj. a
#define m5 . a[i]
#define m6 a[i]
#define m7 if(!
#define m8 ){if(
#define m9 G i
#define ma i][j]
#define mb __builtin_ctzll(
#define md cpu()>=Qs
#define me cpu()
#define mf G x
#define mg G j
#define mh }if(
#define mi V[y].
#define mj __builtin_ctz(
#define mk [N]={}
#define mm Qj.
#define mn X Qc;
#define mp . Qz()
#define mq dc=ll(po[d]-po[b])*(pp[b]-pp[a])-ll(po[b
#define ms N][N]
#define mt x][y]
#define mv V[i].
#define mw ;++i)
#define my Q8. c
#define mz __builtin_popcount(
#define mA [&](G
#define mB i]]
#define mC G k
#define mD l[i]
#define mE Q8. a
#define mF [j]
#define mH 1]]
#define mI ){G
#define mJ Y Qs)
#define mK G t
#define mL ;}Qa
#define mM rng()
#define mN -Ledger::S/2
#define mP p0)<<1)|((e3>e2)&(p1>p0))|((e1>e0)&(p1<=p0)
#define mQ Xw[i]. has(j)){Xw[i]. set(j);succ[j][cnt[j]++]
#define mR ;++j)
#define mS . begin()
#define mT ++)if(
#define mU ;}Qn
#define mV . suc
#define mX Xy>=0)h-=Ledger::toll[Xy]*Q2;if(h>X0-K3)audit
#define mY beta*Qw(-250000,Z(0,X3))-coeff*dc+temp*jitter()
#define mZ {G h=Z(3,(t-1)/5);K6(a,a+h,a+t,greater<G
#define q0 [j][u]
#define q1 G(op[k]))*G(a>>32)-ll(G(a))*G(op[k]>>32
#define q2 ){W1(Z1+l,Z1+p+1,neg)
#define q3 k=0;k
#define q4 i=1;i
#define q5 at[j]
#define q6 Qn if(
#define q7 Je(b,i,s,j)
#define q8 ;j++)
#define q9 u. b=u. c=
#define qa ][u]
#define qb G a,G b,G
#define qc .000002*
#define qd . set(i)
#define qe . assess()
#define qf po[a])*(pp[d]-pp[b]
#define qg Q7<G>
#define qi z. Je
#define qj uni()
#define qk e. Xa
#define ql Je[x]
#define qm . clear()
#define qn . Xd
#define qo . set
#define qp if(i
#define qq a[j]
#define qr . Qe()
#define qs i])
#define qt J(Qb&e:edges)
#define qu );}}
#define qv {Xb=Qc;X
#define qx q. a+q. d-q.
#define qz 1;u<=Qs;++u)Za(Qo
#define qA . has
#define qB [4][N]
#define qC G a
#define qD ;retain();
#define qE l[j]
#define qF f. Xv.
#define qG <=n;++
#define qH ;}Q4
#define qI ix[j]
#define qJ i+1
#define qK a+1
#define qL ][k]
#define qM V[j].
#define qN Ledger::
#define qO Q7<I>(). Z2
#define qP }[[gnu::always_inline]]Q4 Qa
#define qQ pr[K1][d]+(i<0?w[d][q]:g. J0
#define qR n+1
#define qS j]]
#define qT Qg;Q9 bad=Q1;if
#define qU 1;if(
#define qV +K1(k,j,t,i,s))
#define qY [&](
#define qZ ;++k)
#define z1 m0 i=0;i
#define z2 m0 j=0;j
#define z3 =0;m0
#define z4 ;m0
#define z5 m1 r
#define z6 m4[mB=W[m4[mB[m4[i+mH;
#define z7 m0 i
#define z8 m1 l
#define z9 m0 t=0;t
#define za m0 t
#define zb z. col[qi[mB=0;z. U[i]=Zq;m0 j=z. mD;j<=z. r[i]q8{m6
#define zc m3 jC m7 Jf[y])m3 Jf[x]=
#define zd )m2
#define ze m0 j
#define zf m0 q3<Kl[i]qZ{mg=Ku[i qL m2 Jf[j]==X6)Q0
#define zg m0 s=0;s
#define zh m0 q4
#define zi n/8 mR m0 k=1;k<256 qZ{m9=j*8+mj k);Kt[j][k]=Kt[j][k&(k-1)]+(i<=n?op[i]
#define zj mf,G y
#define zk Qf=0;I Qr=Zq;Jf[j]=Qc;m0 y=1;y<=m;y++)m7 Jf[y]
#define zl m1 p
#define zm m1 o
#define zn m0 u
#define zo [p[a+mH
#define zp m5 m2
#define zq m0 j=1;j
#define zr m9){I d[N];Km(d,m+1,Zq);Q9 Jf mk;
#define zs [p[a]][p[b+mH
#define zt . a[z];Q5(f){G y=z*64+mb f);f&=f
#define zu x=0;x qG x)m0 y=0;y qG y)W[mt
#define zv md)m3
#define zw 0||Xk-X6>=250000){Wo=me;X6=Xk
#define zx y]m2 Xa<d[y])d[y]=Xa,way[y]=j;
#define zy . push_back(
#define zz z. Jb
#define zA r. Qo
#define zB me>Qs)m3
#define zC jA{mf
#define zD d[y]
#define zE Qj=Qq;X5()
#define zF Q7<ll>
#define zG . back()
#define zH read()
#define zI ;Y p0=Qw(e0,e1),p1=Qw(e2,e3);
#define zJ Z0. Jb qd;Z0. Ju^=Kv[i];
#define zK Z(Jn
#define zL =follow[t];u<=Qs;u=follow[u])Za(Qo
#define zM +rho*e,-debt*Q2,debt*Q2)
#define zN ){Jv=Qc;X;
#define zO x,y
#define zP mn}Qa
#define zQ mI r=h+D*b+s*w+t,k=Qm[b
#define zR long long
#define zS k-1]
#define zT i>=0;--i)
#define zU i;j++mI w=qE+1,h=off[ma
#define zV ht[u]
#define zW [gnu::vector_size(16)]]
#define zX Z1[g]. X1
#define zY Q9 ok
#define zZ =1;u<=d[i];++u){G y=x[i qa
#define p2 1LL<<
#define p3 . empty()
#define p4 ){Qb
#define p5 {bad=Qc;Qg;mh bad)Qg;Za(
#define p6 z. Zj;h>=0;h=X2[h]. Qf
#define p7 z*4);memmove(p+a+z+1,p
#define p8 tab[h]
#define p9 i;--i){G z=links[i][h]
#define pb free[q]
#define pc e. F
#define pd d<=Qs;++d m8
#define pe [](m9){X D>0
#define pf Ze(Xw[v]))y. Xn qo(v);
#define pg slope()
#define ph Qp G
#define pi Qm[idx]
#define pj side>0
#define pk Jn)Qg;G Qs=Z
#define pl G*p=m4
#define pm ;Q5(
#define pn tab[id]
#define pq run(
#define ps z. U[i]=Z(z. U[i],m6 mF-z. V0[j
#define pt m2!Qk)
#define pu k=1;k<=m;k++)m7 Zc[k]
#define pv if(good[mt)a[t++]=W[mt-
#define pw i]+=Qr;m0 y=1;y<=m;y++m8 Jf[y]
#define pz [p[b]][p[d+mH
#define pA Qw(0,
#define pB G(upper_bound(Qm+1,Qm
#define pC G(lower_bound(Qm+1,Qm
#define pD Cup::
#define pE ;jB{mf=id[i]
#define pF ||x>n||Jf[x]||
#define pG mi o
#define pH list[idx
#define pI k[i];t++){mg=m6[t]m2
#define pJ j]m2
#define pK j]=i;mn}
#define pL i]={};
#define pM Zy. a[Qm
#define pN Zr qA
#define pO tail[d]
#define pP U(1)<<
#define pQ reroute.
#define pR suf[(qJ)*W+lim-s-v]
#define pS o[x]*p[y]-o[y]*p[x];
#define pT apply(
#define pU ;Qb
#define pV |=1ull<<
#define pW r[m++]
#define pX +K1(k,i,s,j,t))m2 t<qE
#define pY q. c
#define pZ my<=goal
#define JA mm g
#define JB mm c+dc>B)X;Y h=x+y+
#define JC mm Qe(
#define JD minimum*Q2
#define JE m0 z=0;z<8;++z){U f=
X9 Q3 std;X9 ll=zR;ph N=508;Y Xr=4.52;Q4 Y me{X clock()*(1./CLOCKS_PER_SEC);}Q3 Input{char buf[1<<16];mf=0,y=0;Q4 G Qf(m8 x>=y){x=0;y=(G)fread(buf,1,Jh buf,stdin)m2!y)X 0;}X buf[x++];}ll read(Q9 f=Q1){G c=Qf()pm c<=32&&c)c=Qf();ll a=0;Q5(c>='0'&&c<='9'){a=a*10+c-'0';c=Qf();mh f){mC=1000;a*=k;if(c=='.'){c=Qf()pm c>='0'&&c<='9'){k/=10;a+=k*(c-'0');c=Qf(qu}X a;}}Zp seed=14536031621304249141ULL;Q4 uint32_t mM{seed^=seed<<7;seed^=seed>>9;X(uint32_t)seed qH G Xp(G n){X G((Zp(mM)*n)>>32)qH Y qj{X(mM+.5)*0x1p-32;}Qi Wd{G g,e;};Q4 Wd operator+(Wd a,Wd b){X{a. g+b. g,a. e+b. e}qH Wd operator-(Wd a,Wd b){X{a. g-b. g,a. e-b. e};}Qi We{G l,r,o,p;qg Xd,suc;};G n,m;ll B,Cbase;Y Wy;We V[N];G Q;Wd E[ms;G K2[N],nt;Zu<N>anc[N],Z5[N];G dl[N];Qi Xo{qC mk;ll c=0;G g=0,e=0;Qa assess(){c=Cbase;g=Q;e=0;ll o=0;zC=m6;c+=o*zl;o+=zm;Wd s=E[a[i-mH[x];g+=s. g;e+=s. e;}}Y Qe()Qd{X(g==0&&n>1?-60.:log((Y)Qw(g,1)))-c*Wy-qc e;}}Qj,Qq,Q8;Y J3=-1e60;Q9 Qk=Q1;Qa zH{X9 Input::read;n=zH;ll L=zH;B=zH;Wy=1./B;jA{Q+=read(1);We&h=V[i];h. o=zH;h. p=zH;Cbase+=L*h. p+zH*h. o;}jA jI E[ma. g=read(1);jA jI E[ma. e=read(1);m=zH z4 q4<=m mw{G u=zH,v=zH;V[u]mV zy v);V[v]qn zy u);}G cnt[N];jA{mv l=zH;mv r=read(zd!(cnt[i]=(G)mv Xd mp))K2[nt++]=i;}z1<n mw{mf=K2[i];z8=Qw(z8,1+(G)anc[x]. Q6());jJ{mi l=Qw(mi l,z8+1);anc[y]|=anc[x];anc[y][x]=Qc m2!--cnt[y])K2[nt++]=y;}}z7=n-1;zT{mf=K2[i];z5=Z(z5,n-(G)Z5[x]. Q6());jC{mi r=Z(mi r,z5-1);Z5[y]|=Z5[x];Z5[y][x]=Qc;}++dl[z5];}}Q3 Stitch{ph K=32;G h[K][N],r;Qa save(){Wj(Qq. qK,n,h[r++%K]+1);}Qi Jx{Zu<N>b;G Xt,o,l,u;};Qi Cell{Y v;mf;};G link[N][K*K];Qa Zd(){m7 Qk||n<2||Qq. g<1||r<2)X;G m=Z(r,K),w=1;Jx p[K]{},s[2][K]{};Cell a[2][K*K];a[0][0]={0.,0};s[0][0]. u=1;Y c=Qq. g*Wy,e=Qq. g*.000002;za=1;t<=n;t++){m7(t&63)&&me>Xr+.08)X;Jx*old=s[1-(t&1)],*Qf=s[t&1];Cell*f=a[1-(t&1)],*g=a[t&1];G Q6=0,len=0;z1<m;i++){mf=h[i][t]pU&v=p[i];v. b[x]=1;v. o+=zm;v. Xt^=x+x*x*512;mg=0;Q5(j<Q6&&(Qf[j]. Xt!=v. Xt||Qf[j]. b!=v. b))++j;if(j<Q6)Q0;v. l=len;m0 b=0;b<w;b++p4&z=old[b];G y=z. Xt^v. Xt,k=y&511 m2!k||k>n||y!=k+k*k*512)Q0;Qb q=z. b;q[k]=qU q!=v. b)Q0;Y K2=-1.e100;G at=-1;ze=z. l;j<z. u q8{Qb u=E[f[j]. x qL;Y d=f[j]. v+u. g-e*u. e;if(d>K2)K2=d,at=j;}link[t][len]=(at<<9)|k;g[len++]={K2-c*(ll(z. o)*V[k]. p),k};}v. u=len;Qf[Q6++]=v;}w=Q6;
}Qb&z=s[n&1][0]pU*f=a[n&1];mf=z. l;z7=x+1;i<z. u;i mT f[i]. v>f[x]. v)x=i;Xo Ky=Qq;z7=n;i;i--){mC=link[i][x];Ky m5=k&511;x=k>>9;}Ky qe m2 Ky. c<=B&&Ky qr>J3+1.e-14)Qq=Ky,J3=Ky qr;}}Qa retain(m8 mm c<my)Q8=Qj;if(mm c<=B){Y v=JC zd v>J3){Qk=Qc;Qq=Qj;J3=v;Stitch::save(qu}Q3 Density{Qi Arc{G u,rev;ll flow;};Qi Cut{Q7<Arc>adj[N+2];G lev[N+2],Je[N+2],q[N+2];K0 ph S=0,T=N;Qa add(zj,ll Jn){adj[x]zy{y,G(adj[y]mp),Jn});adj[y]zy{x,G(adj[x]mp)-1,0});}Q9 bfs(){Xu(lev,0,Jh lev);lev[0]=1;q[0]=0;G h=0,t=1;Q5(h<t){mf=q[h++];J(Qb&a:adj[x])if(a. flow>0&&!lev[a. u])lev[a. u]=lev[x]+1,q[t++]=a. u;}X lev[T];}ll push(mf,ll Jn m8 x==T)X Jn;m0&k=ql;k<(G)adj[x]mp qZ{Arc&a=adj[x qL m2 a. flow>0&&lev[a. u]==lev[x]+1){ll z=push(a. u,zK,a. flow)zd z>0){a. flow-=z;adj[a. u][a. rev]. flow+=z;X z;}}}lev[x]=0;X 0 mL pq){Q5(bfs()){Xu(Je,0,Jh Je)pm push(S,p2 60)>0){}}}};Cut net;G Vi[N],version;Y pr[N];Qa split(Qd qg&s){ll O=0,P=0;++version;m0 x:s)O+=zm,P+=zl,Vi[x]=version,net. adj[x]qm m2 s mp>1){net. adj[0]qm;net. adj[N]qm;m0 x:s){ll z=zl*O-zm*P;if(z>0)net. add(0,x,z);q6 z<0)net. add(x,N,-z);jC if(Vi[y]==version)net. add(zO,p2 58);}net. pq);qg a,b;m0 x:s)(net. lev[x]?a:b)zy x)m2!a p3&&!b p3){split(a);split(b);X;}}Y f=5.*P/(O+5.*P)z4 x:s)pr[x]=f mL compute(){qg Zr(n);iota(Zr mS,Zr. Qs(),1);split(Zr);}}Q9 tile(G l,G r,mJ{mC=r-l+qU k<2||k>20)m3 G id mk,pr[21]={},ok[21]={};qC[21];z1<k mw{mf=m4[l+i];m6=x;id[x]=1<<i;}z1<k mw{mf=m6;jC pr[i]|=id[y];z2<k mR if(l+j>=z8&&l+j<=z5)ok[j]|=1<<i;}Qd G L=1<<k;Qp ll inf=p2 61;K0 ll f[1<<20];K0 G poff[1<<20];K0 J9 char from[1<<20];W1(f+1,f+L,inf);f[0]=0;poff[0]z3 s=0;s<L-1;++s)if(f[s]!=inf m8(s&8191)==0&&zB G v=ok[mz s)]&~s;Q5(v){mg=mj v);v&=v-qU pr[j]&~s)Q0;mK=s|(1<<j);We&h=V[qq];ll g=f[s]+ll(poff[s])*h. p;if(g<f[t]){f[t]=g;poff[t]=poff[s]+h. o;from[t]=j;}}mh f[L-1]==inf)m3 G z=L-1;z7=r;i>=l;--i){mg=from[z];z^=1<<j;m4[i]=qq;}zP tiled(mJ{G rmax=0,l=1;zh<=n&&me<Qs mw{rmax=Qw(rmax,V[m4[mB. r)m2 rmax==i){tile(l,i,Qs);l=qJ;}}mm assess()qD}Q3 Block{X9 Bits=Zu<N>;X9 U=Zp;Qi Lot{U free[8]{},X2=0;G Qf[N],Jq[N],Zx=0,Zb=0,Xe=0;Qa open(){Qf[0]=1;jF{Qf[t]=t+1;Jq[t]=t-1;G q=t>>6;pb|=pP(t&63);X2|=pP q;}Jq[qR]=n mL put(mf){G q=x>>6;U Jk=pb&(~U(0)<<(x&63)zd!Jk){U K8=X2&(~U(0)<<(q+1)zd!K8){Zx=qR;X;}q=mb K8);Jk=pb;}mg=q*64+mb Jk);pb^=Jk&-Jk m2!pb)X2^=pP q;Zx=Qw(Zx,j)m2 j<=Zb){--Xe;if(j==Zb)Zb=Jq[j];}Qf[Jq[qS=Qf[j];Jq[Qf[qS=Jq[j];}G J8(G d m8 d<=0)X 1;Q5(Xe<d)++Xe,Zb=Qf[Zb]pm Xe>d)--Xe,Zb=Jq[Zb];X Zb+1;}};Bits Ki(Qd G*jobs,mC m8 k<1||k>n)X{};G l=1,r=qR-k;Bits pin,Xd,post;
z1<k mw{mf=jobs[i]m2 pin[x]||Xd[x])X{};l=Qw(l,z8-i);r=Z(r,z5-i)m2 l>r)X{};pin qo(x);Xd|=anc[x];post|=Z5[x];}Xd&=~pin;post&=~pin m2(Xd&post). any())X{};G Zj[N]{},link[N]{};jA m7 pin[i]m8 Xd[i])l=Qw(l,mv l+1)m2 post[i])r=Z(r,mv r-k);G d=Xd[i]?1:mv r;link[i]=Zj[d];Zj[d]=i;mh l>r)X{};Lot p;p. open();G m=0,Qr[N]{}z4 b=1;b qG b){ze=Zj[b];j;j=link[j]){p. put(post[j]?qR:qM l);++m;}G h=b-k+1 m2!m||p. Zx<h)Q0;G lo=p. J8(h-m),hi=Z(b+1,p. Zx);assert(lo>=1&&lo<=hi);++Qr[lo];--Qr[hi+1];}Bits ans;za=1,v=0;t<=r;++t){v+=Qr[t]m2!v&&t>=l)ans qo(t);}X ans;}}Q3 Frame{ph K=20;X9 U=J9;G J5[N],Jm[N],Vj[ms,order[N][K],pred[N][K],Qm[N],Ve[N];ll Ji,arcs,cuts;G Qu;Q9 tighten(mJ{jA{m7(i&31)&&zB Qb Ki=Block::Ki(&i,1)m2 Ki. none())m3 qC=1,b=n pm!Ki[a])++a pm!Ki[b])--b;J5[i]=a;Jm[i]=b;}W1(dl,dl+qR,0);jA{mv l=J5[i];mv r=Jm[i];++dl[Jm[mB;}mn}ll tab[K][2][1024];Q4 ll at(G s,G c,mg){X Vj[order[s][c]][order[s]mF];}Q9 Wc(mJ{Qu=0;G id mk,Jt mk,Kw=0;W1(Qm,Qm+qR,0);W1(Ve,Ve+qR,0);jF{jG if(z8==t){G h=mj~U(Kw)zd h==K){Qu=K+1;m3}Qu=Qw(Qu,h+1);id[x]=h;Kw|=1<<h;ze=t;j<=z5 mR order[j][h]=x;Ve[z5]|=1<<h;}Qm[t]=Kw;Kw^=Ve[t];mh me>Qs||!Qu)m3 ll J2=Cbase;jA zq<i mR{G u=mv o*qM p,v=qM o*mv p;G Qq=(Z5[ma||mv r<=qM l)?u:(Z5[j][i]||qM r<=mv l)?v:Z(u,v);J2+=Qq;Vj[ma=pA u-Qq);Vj[j][i]=pA v-Qq);mh J2>B)m3 Qd G Qz=1<<Qu,Jk=Qu/2,lo=1<<Jk,hi=Qz>>Jk;G frequency[K+1]={},Js=0,Zc=0;qg Xt(Qz);z2<Qz mR Xt[j]=frequency[mz j)]++;jF{Zc+=mz Ve[t]);Jt[t]=Js;Js+=frequency[t-Zc];mh zB Qp ll inf=p2 61;Q7<J9 char>history(Js);zF J0[]={zF(Qz,inf),zF(Qz,inf)};qg X2[2];J0[0][0]=J2;X2[0]zy 0);jF{if(zB qC=(t-1)&1,b=1-a;X2[b]qm;ll Jc[K]z4 h=0;h<Qu;++h)if(Qm[t]>>h&1){mf=order[t][h],q=0;jC if(mi r>=t)q|=1<<id[y];pred[t][h]=q;ll z=0;jI if(qM r>=t)z+=Vj[x]mF;Jc[h]=z;zq<lo mR p8[0]mF=p8[0][j&(j-1)]+at(t,h,mj j))z4 j=1;j<hi mR p8[1]mF=p8[1][j&(j-1)]+at(t,h,Jk+mj j));}m0 s:X2[a]){m7(++Ji&8191)&&zB ll Qe=J0[a][s];J0[a][s]=inf;G Qv=Qm[t]&~s,V2=Qv&Ve[t]m2 V2 m8 V2&(V2-1))Q0;Qv=V2;}Q5(Qv){G h=mj Qv);Qv&=Qv-qU pred[t][h]&~s)Q0;G Qf=(s|(1<<h))&~Ve[t];++arcs;ll v=Qe+Jc[h]-p8[0][s&(lo-1)]-p8[1][s>>Jk]m2 v>B){++cuts;Q0;mh v>=J0[b][Qf])Q0;if(J0[b][Qf]==inf)X2[b]zy Qf);J0[b][Qf]=v;history[Jt[t]+Xt[Qf]]=h;}mh X2[b]p3)m3}Xo q=Qj;G s z3 i=n;i;--i){G h=history[Jt[i]+Xt[s]];q m5=order[i][h];s=(s|Ve[qs^(1<<h);}q qe m2 s||pY!=J0[n&1][0]||pY>B)m3 G Xe mk;
zC=q zp!x||x>n||Xe[x]||z8>i||z5<i)m3 jC m7 Xe[y])m3 Xe[x]=i;}Qj=q qD zP Xj(mJ{m7 tighten(Qs))X;Qj=Q8;tiled(Qs)pt Wc(Qs);}}Y Zm[N];Qa W7(Y V3,Q9 iso=Q1){G cnt[N],rem mk;Y pri[N];ll O[N],P[N]z4 i=n-1;zT{mf=K2[i];O[x]=zm;P[x]=zl;cnt[x]=m1 Xd mp;Qb&s=m1 suc;if(s mp>1)sort(s mS,s. Qs(),qY m9,mg){X O[i]*P[j]<O[j]*P[i];})z4 y:s)if(mi Xd mp==1&&O[x]*P[y]>O[y]*P[x]){O[x]+=O[y];P[x]+=P[y];}Zm[x]=pri[x]=5.*P[x]/(O[x]+5.*P[x])+V3*(qj-.5)m2 iso)pri[x]=Density::pr[x]+V3*(qj-.5);rem[x]=dl[x];}jF{G J6=t,q=0;Q5(J6<n&&(q+=rem[J6])<J6-t+1)++J6;Y Xt=-1.e80;mf=0;jI m7 cnt[j]&&qM l<=t&&qM r<=J6&&pri[j]>Xt){x=j;Xt=pri[j];}assert(x);m4[t]=x;cnt[x]=-1;--rem[z5];jJ--cnt[y];}mm assess()qD}G ix[N],po[N],pp[N],Ke[N],Zn[N];G sl[N],sr[N];Wd Wz[N];G tmp[N];Q4 G le(mf){G v=Ke[x]m2 v)X v;v=z8;jC v=Qw(v,ix[y]+1);X Ke[x]=v qH G ri(mf){G v=Zn[x]m2 v)X v;v=z5;jJ v=Z(v,ix[y]-1);X Zn[x]=v qH Qa Kg(G l,G r,Q9 X5=Q1){G*a=m4;z7=l;i<=r mw{mf=m6;We&h=V[x];ix[x]=i;po[i]=po[i-1]+h. o;pp[i]=pp[i-1]+h. p;sl[i]=i-h. l;sr[i]=h. r-i;Wz[i-1]=E[a[i-mH[x]m2!X5){zn:h qn)Zn[u]z3 u:h mV)Ke[u]=0;}}Wz[r]=E[a[r]][a[r+mH mL X5(){Xu(Ke,0,Jh Ke);Xu(Zn,0,Jh Zn);Kg(1,n,Qc)qH Q9 Zo(G b,G c,G d){m7 d)mn G*z=d>0?sr:sl;G h=abs(d)z4 j=b+1;j<=c mR if(z[j]<h)m3 mn}Q4 Q9 fwd(qb d m8 b==qK)X ri(m4[b])>=d;z7=b;i>a;--i m8 sr[i]<d-b)m3 ze:V[m4[mB mV)if(qI>b&&qI<=d)m3}mn}Q4 Q9 rev(qC,G c,G d m8 c+1==d)X le(m4[d])<=qK;z7=c+1;i<=d;++i m8 sl[i]<c-a)m3 ze:V[m4[mB qn)if(qI>a&&qI<=c)m3}mn}Qi Ws{qC,b,c,d;ll dc;Wd dx;Q4 zY()Qd{if(b==c m8 b-a<=d-c)X fwd(a,b,d)&&Zo(c,d,a-b);X rev(a,c,d)&&Zo(a,b,d-c);}X fwd(a,b,d)&&rev(a,c,d)&&Zo(b,c,d-c-(b-a))qH Qa eval(mI*p=m4;if(b==c){dx=E zs+E pz+E[p[d]]zo-Wz[a]-Wz[b]-Wz[d];mq]-qf)mU{dx=E[p[a]][p[c+mH+E[p[d]][p[b+mH+E[p[c]]zo+E pz-Wz[a]-Wz[b]-Wz[c]-Wz[d];mq]-qf)+ll(po[d]-po[c])*(pp[c]-pp[b])-ll(po[c]-po[b])*(pp[d]-pp[c]qu Q4 Qa pT mI*p=m4;mf=b-a,y=c-b,z=d-c m2!y m8 x<=z){Xc(tmp,p+qK,x*4);memmove(p+qK,p+b+1,z*4);Xc(p+a+z+1,tmp,x*4)mU{Xc(tmp,p+b+1,p7+qK,x*4);Xc(p+qK,tmp,z*4);}}q6 x==z){zh<=x mw Z2(p[a+i],p[c+qs mU{Xc(tmp,p+qK,x*4);Xc(tmp+x,p+c+1,p7+b+1,y*4);Xc(p+qK,tmp+x,z*4);Xc(p+c+z-x+1,tmp,x*4);}JA+=dx. g;mm e+=dx. e;mm c+=dc;if(y&&x==z){G u=po[b],v=pp[b];Kg(qK,b);u=po[b]-u;v=pp[b]-v;m0 k=b+1;k<=c qZ{po[k]+=u;pp[k]+=v;}Kg(c+1,d)mU Kg(qK,d qu;Y Q2=1;G topK[N],nbr[ms;Qa lists(Y J7){Y s=0,s2=0;G Q6=0;
jA{Qb h=qY mg){X E[ma. g-J7*qc E[ma. e;};mK=0;jI qp!=j&&!anc[ma&&mv l+1<=qM r&&qM l<=mv r+1 m8 Z5[ma&&(Z5[i]&anc[j]). any())Q0;nbr[i][t++]=j;s+=h(j);s2+=h(j)*h(j);++Q6;}sort(nbr[i],nbr[i]+t,qY zj){X h(x)>h(y);});topK[i]=t;mh Q6)Q2=Qw(50.,sqrt(Qw(0.,s2/Q6-(s/Q6)*(s/Q6))))qH G Ks(G h){mK=mM&7;if(t<2)X h;if(t<5)X Z(h,12)m2 t==5)X Z(h,4);X 1+Xp(h)qH G Wn(){X 1+mj(mM&0x3fff)|0x4000)qH Q9 suggest(Ws&u,G kind){m9=1+Xp(n),x=m4[i]m2 kind<4){Q9 dir=mM&1;G h=dir?ri(x)-i:i-le(x)m2 h<1)m3 mg=1+Xp(Ks(h)zd dir){u. a=i-1;q9 i;u. d=i+j mU{u. a=i-j-1;q9 i-1;u. d=i;mh kind>=2&&j>1 m8 dir)u. c=u. d-1;Qn u. b=u. qK;}}q6 kind<8 m8 i==n)m3 mg=qJ+Xp(Ks(n-i));u. a=i-1;u. d=j;if(kind<6 m8 mM&1)u. c=u. b=Z(i+Wn()-1,j-1);Qn q9 Qw(i,j-Wn())mU{G l=Wn(),r=(mM&1)?l:Wn(zd l+r>j-qJ)m3 u. b=u. a+l;u. c=u. d-r;}}Qn{mC=topK[x]m2!k)m3 G v=nbr[x][Xp(Z(k,8+Xp(48)))];mg=ix[v]m2 qJ==j)m3 mK=Wn(zd qJ<j m8 mM&1){u. a=i;q9 j-1;u. d=Z(n,j+t-1)mU{u. a=pA i-t);q9 i;u. d=j-1;}}Qn{u. a=j-1;u. d=i;q9(mM&1)?Z(i-1,j+t-1):Qw(j,i-t);}}mn}Y logt[65536];Qa anneal(Y J8,Y Ka,Q9 J0){m7(Ka>J8))X;Y Wm=J0?2.5e8:Q2*.65;Y terminal=J0?4e4:Q2*.038;m0 batch=0;;++batch){Y f=(me-J8)/(Ka-J8)m2!(f<1.))Qg;Y T=Wm*pow(terminal/Wm,f)z4 q3<4096 qZ{Ws v m2!suggest(v,Xp(J0?8:12))||!v. ok())Q0;v. eval(zd!J0&&mm c+v. dc>B)Q0;Y Wu=J0?-Y(v. dc):v. dx. g-Qw(JA,1000)*(qc v. dx. e+v. dc*Wy)m2 Wu<0&&Wu<T*logt[mM&65535])Q0;v. pT);retain(zd J0&&Qk)X;}}}alignas(64)G W[ms,W3[N];Y J7;Q3 Mast{G lo[N],hi[N],k0[N],Qr[ms;ll y0[ms;Qa Vh(){m0 x=1;x<=n;x++mI a=0,b=0;ll z=0;jD qp!=x){G c=mv o*zl,d=zm*mv p;if(anc[x][i]||mv r<=z8){++a mU m7 Z5[x][i]&&z5>mv l){Qr[x][b++]=c-d;z+=pA d-c);}}k0[x]=a;lo[x]=Qw(a,z8-1);hi[x]=Z(a+b,z5-1);sort(Qr[x],Qr[x]+b);y0[x][a]=z;z9<b;t++)y0[x][a+t+1]=y0[x][a+t]+Qr[x][t];}}ll cone(zj){qC=Qw(lo[x],lo[y]-1),b=Z(hi[x],hi[y]-1)m2 a>b)X p2 55;Q5(a<b){mK=(a+b)/2;if(Qr[x][t-k0[x]]+Qr[y][t+1-k0[y]]<0)a=t+1;Qn b=t;}G d=Z5[mt||z5<=mi l?0:pA zm*mi p-pG*zl);X Qw<ll>(d,y0[x][a]+y0[y][qK]-d);}}Zp fin[N],fout[N];G wk[ms;Qa initW(){jG jJ{fin[y]pV(x&63);fout[x]pV(y&63);}J7=Qw(JA,1);G u mk,v mk;K0 Q9 good[ms;jG z9<topK[x];++t)good[x][nbr[x][t]]=Qc;m0 zu=E[mt. g-lround(qc J7*E[mt. e);Mast::Vh()z4 x=1;x<=n;x++)z2<topK[x]q8{G y=nbr[x]mF;wk[mt=lround(Z(Q2*.47,Mast::cone(zO)*(J7*Wy*.22)));W[mt-=wk[mt;}m0 it=0;it<3;++it){jG{qC[N],t z3 y=1;y qG y)pv v[y]m2 t)mZ>());u[x]=a[h];}}m0 y=1;y qG y){qC[N],t=0;jG pv u[x]m2 t)mZ>());v[y]=a[h];}}}u[0]=-accumulate(v+1,v+qR,0)/n;
v[0]=-accumulate(u+1,u+qR,0)/n;m0 zu-=u[x]+v[y]-wk[mt;}alignas(64)Ww V3[8192];Q4 Y jitter(){uint32_t u=mM,j=u&4095;if(j==4095)j=4096+((u>>12)&4095);X V3[j];}zR chains,V7,Xk;G spanCap[11][N],maxspan=760,swapprob=97,full=1;
Qa initSpan(){m0 h=0;h<=10;++h)jG spanCap[h][x]=h==10?n:Z(n,2+G(maxspan*(.22+h*.17)/x));}G arcMode=1,arcGate=645,Xh=0,arcExact=5;Y arcMin=.16,arcMax=.395;Qi Arm{G floor[N],Qf[N],mid[N],ok[N];}armF,armR;Q3 Kz{G Ko=7,Ks=99,capacity=3;Y Xl=.85,minimum=.10,margin=0.,Zh=.95;Qi Hold{G Q6=0,x[3],y[3];G Je(mg=0)Qd{X j>=Q6?-1:ix[x[qS;}G debt(mg=0)Qd{X j>=Q6?0:pA-W[x[qS[y[qS);}Y rebate()Qd{Qb v=qY m9){X X4(debt(i)-JD,0.,Zh*Q2);};X Xl*v(0);}Q9 pT Qd Ws&q,G&p){G*a=m4;G r[7],m=0,Jq=-1;Qb Xt=qY mg){X W3[qq];};z1<Q6 mw{G z=ix[x[mB m2 a[z+1]==y[qs{pW=z;if(Jq<0)Jq=z;}}Q9 J4=Jq>=0&&Xt(Jq)+margin*Q2<Z(0,Xt(p)zd J4){p=Jq;}pW=q. a;pW=q. d;pW=qx b;if(q. b!=pY)pW=qx c;Q6=0;z1<m mw{G z=r[i],v=Xt(z)m2 z==p||v>=-JD)Q0;mg=Q6;if(j==capacity&&W3[x[j-mH<=v)Q0;if(j==capacity)--j;Qn++Q6;Q5(j&&W3[x[j-mH>v){x[j]=x[j-1];y[j]=y[j-1];--j;}x[j]=a[z];y[j]=a[z+1];}X J4;}};}Q3 Ledger{ph S=1<<23;G Wo,quota[2]={51,51},Kc[2];Y toll[2]={.30,.08};Q4 G code(mf){X(S/2-x)>>23 qH G age(m9){X i!=Wo qH G lift(G&a,G&b,G&c,G&d,G m){G r=code(m),Qm=age(r)m2!Kc[Qm])X-1 m2(a==m)+(b==m)+(c==m)+(d==m)>1)X-1;r*=S;a+=m==a?r:0;b+=m==b?r:0;c+=m==c?r:0;d+=m==d?r:0;X Qm;}Qi Entry{G*where,J1;};Qi Book{Entry a[512];G Kw=0;Qa Vi(G&x,G d){a[Kw++]={&x,x};x+=d mL undo(G b=0){Q5(Kw>b p4[p,v]=a[--Kw];*p=v;}}Qa post(G&x m8 x<-S/2){G r=code(x),k=age(r);Vi(x,r*S);Vi(Kc[k],-1 qu};}Qi Repair{G f[3],g[3],owed;Y K3=0.,Zi=0.,low,Jn;Q9 Jo;Qa Kf(Qd Kz::Hold&V9,Q9 two,mC=0){owed=V9. Q6;z1<3 mw{f[i]=V9. Je(i);g[i]=Z(250000,V9. debt(i));}Jo=(Kz::Ko&2)&&(Kz::Ks<0?owed||k<-1-Kz::Ks:k<Kz::Ks);Zi=two?Kz::Xl:0.;low=Kz::JD;Jn=Kz::Zh*Q2;K3=beta*Qw(g[0]+Zi*X4(g[1]-low,0.,Jn),Zi*Jn)+.01 qH Y add(qb c,G d,zj,G z,mK=0){G Jq[2]={},s=0;z1<owed&&s<2 mw{G h=f[i]m2 h!=a&&h!=b&&h!=c&&h!=d)Jq[s++]=g[i];}mg=Z(zO),k=Z(z,t),l=Qw(j,k),m=Z(Qw(zO),Qw(z,t));G one=X4(-Z(j,k),0,250000),two=X4(-Z(l,m),0,250000);G p=Qw({two,Z(Jq[0],one),Jq[1]});X beta*(pA Jq[0]-one)+Zi*X4(p-low,0.,Jn));}G Qo;Y beta,temp,coeff;Y Ja,X0;Ws Xv,Zt;G Qf,Xg;Q4 Qa offer(Y h,qb c,G d,G nx m8 h>Ja){X0=Ja;Zt=Xv;Xg=Qf;Ja=h;Xv. a=a;Xv. b=b;Xv. c=c;Xv. d=d;Qf=nx mU{X0=h;Zt. a=a;Zt. b=b;Zt. c=c;Zt. d=d;Xg=nx;}}[[gnu::noinline]]Qa audit(Y h,qb c,G d,zj,G z,mK,G w m8 Jo m8 h<=X0-beta*(pA g[0]-X4(-w,0,250000))+Zi*Jn)-.01)X;h+=add(a,b,c,d,zO,z,t);mh h>X0)offer(h,a,b,c,d,b==c?w==x?a:w==y?d:a+d-b:w==x?a:w==y?b:w==z?c:d);qP Za(qb d){++Xk;pl;mf=W zs,y=W pz,z=W[p[d]]zo;G X3=Z(x,Z(y,z)),Xy=-qU X3<mN){G zero=0;Xy=qN lift(zO,z,zero,X3);X3=Z(x,Z(y,z)zd Xy<0||X3<mN)X;}
ll mq]-qf)m2 JB z-Ck(a)-Ck(b)-Ck(d)-mY m2 mX(h,a,b,b,d,zO,z,0,X3);qP doSwap(m9,mg){++Xk;pl;mf=W[p[i-mH[p[qS,y=W[p[qS[p[i+mH;G z=W[p[j-mH[p[mB,t=W[p[mB[p[j+mH;G X3=Z(Z(zO),Z(z,t)),Xy=-qU X3<mN){Xy=qN lift(zO,z,t,X3);X3=Z(Z(zO),Z(z,t)zd Xy<0||X3<mN)X;}ll dc=ll(po[j]-po[qs*(pp[j-1]-pp[i-1])-ll(pp[j]-pp[qs*(po[j-1]-po[i-1]zd JB z+t-Ck(i-1)-Ck(i)-Ck(j-1)-Ck(j)-mY m2 mX(h,i-1,i,j-1,j,zO,z,t,X3);}template<G side>Q4 G flank(Arm&f,Qd G*J6,G tau){Qd mf=pj?Qo:n-Qo,X1=n-x;pl;G room[N],block[N],V6[N],in[N];G troom=n,flat=n,mid=n;za=1;t<=X1;++t){m9=x+t,j=pj?i:qR-i;qC=pj?i:n-i,b=Qo;G tail=pj?W[p[b]]zo:W zs;G Zj=pj?W zs:W[p[b]]zo;f. ok[t]=tail-(W3[p[a]]/2)>=tau;in[t]=Zj-(W3[p[a]]/2)>=tau;G J5=pj?sl[j]:sr[j],Jm=pj?sr[j]:sl[j];room[t]=troom=Z(troom,Jm);f. floor[t]=flat=Z(flat,J5);G z=J5;m0 y:(pj?V[p[qS qn:V[p[qS mV)mI s=(pj?ix[y]:qR-ix[y])-x;if(s>0)z=Z(z,s-1);q6 side<0)mid=Z(mid,-s);}block[t]=z;if(side<0)f. mid[t]=Z(mid,flat);}G K2=0,take=X1+1,Qf=X1+1,Q6=0;G follow[N]z4 t=X1;t>=1;--t){f. Qf[t]=Qf;if(f. ok[t])Qf=t;follow[t]=take;if(in[t])take=t;}f. Qf[0]=Qf;za=X1-1;t>=1;--t m8 block[t+1]<t)V6[K2++]=t+1;Q5(K2&&block[V6[K2-mH>=t)--K2;G Qs=Z(t+Z(room[t],J6[t]),K2?V6[K2-1]-1:X1);Q6+=Qs-t;if(f. ok[t]m8 pj)zn=t+qz,Qo+t,Qo+u);Qn zn=t+qz-u,Qo-t,Qo)mU{if(pj)zn zL,Qo+t,Qo+u);Qn zn zL-u,Qo-t,Qo);}}X Q6 qH Qa filtered(Qd G*J6){G tau=G(-Q2*(arcMin+qj*(arcMax-arcMin)));G Q6=flank<1>(armF,J6,tau);Q6+=flank<-1>(armR,J6,tau);G Jn=n-Qo;za=1;t<=Qo;++t){Jn=zK,armR. mid[t])pm Jn&&armF. floor[Jn]<t)--Jn m2!pk(J6[t],Jn);Q6+=Qs;if(armR. ok[t]){zn=qz-t,Qo,Qo+u)mU zn=armF. Qf[0];u<=Qs;u=armF. Qf[u])Za(Qo-t,Qo,Qo+u);}Xh=(Xh*15+Q6)/16 mL scan(){X0=Ja=-1e100;Qd G*J6=spanCap[Xp(1000)<full?10:Xp(10)];Qd mf=Qo;pl;if(Xp(100)<swapprob){z7=Qw(1,x);i<=Z(x+1,n)mw{G l=le(p[qs,r=ri(p[qs;ze=l;j<=r;++j m8 j<i-1 m8 ri(p[j])<i)Q0;doSwap(j,i);mh j>qJ m8 le(p[j])>i)Q0;doSwap(i,j qu}mh arcMode==2||(arcMode&&Xh>=arcGate&&Xp(100)>=arcExact)){filtered(J6);X;}ll from=Xk;G Jn=n;Zp K8 z3 b=x+1;b<n;++b){K8 pV(p[b]&63);Jn=zK,sr[b]zd!pk(b+zK,J6[b-x]),n)m2 le(p[b+1])>x+1)Q0;Za(x,b,b+1)z4 d=b+2;pd sl[d]<b-x)qT(K8&fin[p[d]])ze:V[p[d]]qn)if(qI>x&&qI<=b)p5 x,b,d);}}Jn=n;K8 z3 b=x-1;b>0;--b){K8 pV(p[b+1]&63);Jn=zK,sl[b+1]zd!Jn)Qg;G beg=Qw(b-zK,J6[x-b]),0)m2 ri(p[b])<x)Q0;
Za(b-1,b,x)z4 a=b-2;a>=beg;--a m8 sr[qK]<x-b)qT(K8&fout zo)ze:V zo mV)if(qI>b&&qI<=x)p5 a,b,x);}}Jn=n;m0 a=x-1;a>=0;--a){Jn=zK,sr[qK])z4 j:V zo mV)if(qI>x)Jn=zK,qI-x-1)m2!pk(n,x+zK,J6[x-a]))z4 d=x+1;pd sl[d]<x-a)Qg;Za(a,x,d);}}Xh=(15*Xh+G(Xk-from))/16;}};G Vn=36,probChord=9,topChord=6;G Kr=3,rescueProb=100;template<G D>Q9 Kk(Repair&f,Qd Ws*Xj=nullptr){Qd mf=D>0?f. Qo:n-f. Qo;pl;Qb Qm=pe?i:qR-i;}pU node=qY m9){X p[Qm(i)];}pU J7=qY m9,mg){X D>0?W[p[mB[p[j+mH:W[p[n-qS[p[n-i+mH;}pU rm=pe?sr[i]:sl[qR-i];}pU lm=pe?sl[i]:sr[qR-i];};Qi Chord{qC,c,v,w;Y Xt;};Chord list[10];G Q6=0;Qb K2=mA a,G c){m7 rm(qK))X;if(D>0?le(p[c+1])>qK:ri(p[n-c])<n-a)X;G v=J7(a,c),w=J7(c,a)m2 Xj){G X3=Z(v,w)m2 X3>=mN||qN code(X3)!=qN Wo||!qN Kc[0])X;X3==v?v+=qN Wo*qN S:w+=qN Wo*qN S;if(Z(v,w)<mN)X;list[Q6++]={a,c,v,w,0.};X;mh Z(v,w)<mN)X;Y Xt=v+w-J7(a,a)-J7(c,c)-f. beta*Z(0,Z(v,w))*.83+f. temp*jitter(zd Q6==topChord&&Xt<=list[Q6-1]. Xt)X;G idx=Q6<topChord?Q6++:Q6-1;Q5(idx&&pH-1]. Xt<Xt){pH]=pH-1];--idx;}pH]={a,c,v,w,Xt};}m2 Xj){G h[]={Xj->a,Xj->a+Xj->d-Xj->b,Xj->d};z2<3 mR m0 k=j+1;k<3 qZ{qC=D>0?h[j]:n-h[k],c=D>0?h[k]:n-h[pJ(Kr==3||x==a||x==c)&&c>=a+2&&c<n)K2(a,c);}}q6 x<n){m0 c=x+2;c<n;++c)K2(x,c)z4 a=0;a<x-1;++a)K2(a,x);}G ml[N],mr[N];Q9 won=Q1;zn=0;u<Q6;++u p4[a,c,v,w,ignore]=list[u];G len=c-a,umax=a,hi=c;m0 d=c+1;d<=Z(n,c+Vn);++d m8 lm(d)<len)qT(d>c+1)m0 y:(D>0?V[node(d)]qn:V[node(d)]mV)mI t=Qm(ix[y]zd t>a&&t<=c){bad=Qc;Qg;}mh bad)Qg;hi=d;mh hi==c)Q0;ml[c]=mr[c]=n;z7=c-1;i>a;--i){ml[i]=Z(ml[qJ],lm(qJ));mr[i]=Z(mr[qJ],rm(qJ));}G lim=n;G ox=D>0?po[c]-po[a]:po[n-a]-po[n-c];G px=D>0?pp[c]-pp[a]:pp[n-a]-pp[n-c]z4 b=qK;b<=Z(c-1,a+Vn);++b){lim=Z(lim,rm(b)zd!lim)Qg;m0 y:(D>0?V[node(b)]mV:V[node(b)]qn)mI t=Qm(ix[y]zd t<=c)umax=Qw(umax,t);mh umax>b)Q0;G Qs=Z({hi,b+lim,b+len+mr[b]})z4 d=Qw(c+1,b+len-ml[b]);pd b==qK&&d==c+1)Q0;G oy=D>0?po[d]-po[b]:po[n-b]-po[n-d];G py=D>0?pp[d]-pp[b]:pp[n-b]-pp[n-d];ll dc=D*(ll(px)*oy-ll(ox)*py)m2 mm c+dc>B)Q0;G m=J7(b,d),t=J7(d,b);G X3=Z(Z(v,w),Z(m,t)zd X3<mN)Q0;Y z=v+w+m+t-J7(a,a)-J7(b,b)-J7(c,c)-J7(d,d)-f. coeff*dc-f. beta*Qw(-250000,Z(X3,0))+f. temp*jitter(zd Xj){z-=qN toll[0]*Q2;mh f. Jo&&z>f. Ja-f. K3)z+=D>0?f. add(a,b,c,d,v,w,m,t):f. add(n-d,n-c,n-b,n-a,v,w,m,t)m2 z>f. Ja){f. Zt=f. Xv;f. Xg=f. Qf;f. X0=f. Ja;f. Ja=z;won=Qc;if(D>0){qF a=a;qF b=b;qF c=c;qF d=d mU{qF a=n-d;qF b=n-c;qF c=n-b;qF d=n-a;}G where=X3==v?a:X3==w?a+d-b:X3==m?d:a+d-c;f. Qf=D>0?where:n-where;}}}}X won;}Q3 W6{Y Ky[N],in[N];Qi Note{mf,y,w;Y Qe;};Note notes[128];G Q6=0,every=2100,X1=0;G prior[ms;Y rho=.039,Jf=.1,debt=.25,ridge=.03;
Qa init(){jE Xc(prior[i],W[i],Jh W[qs mL sample(mC,Y Qe){mf=m4[k],y=m4[k+1];notes[Q6++]={zO,prior[mt,Qe}mL Zd(Q9 truncated){Y Zw=notes[Q6-1]. Qe;z7=Q6-1;zT{Qb[zO,w,Qe]=notes[i]m2 qJ<Q6||!truncated){Y gap=(Zw-Qe)*J7;Y estimate=(-w+Ky[x]+in[y]zd estimate>Jf*Q2){Y e=X4(gap-estimate,-Q2,Q2);Ky[x]=X4((1.-rho*ridge)*Ky[x]zM;in[y]=X4((1.-rho*ridge)*in[y]zM;}}Zw=Qw(Zw,Qe);}Q6=0 mL sync(m8 V7-X1<every)X;X1=V7;mf[N],y[N];jE x[i]=G(Ky[qs,y[i]=G(in[qs;jE z2<=n mR W[ma=prior[ma-x[i]-y[j];pl;jE W3[p[mB=W[p[mB[p[i+mH;}}Q3 Flux{ph CAP=4096,ITEM=CAP*4,HASH=8192;X9 U=Zp;Qi K7{U a[8]{};Qa set(m9){a[i>>6]|=pP(i&63)mL Vd(m9){a[i>>6]&=~(pP(i&63));}Q9 has(m9)Qd{X(a[i>>6]>>(i&63))&1;}Q9 Ze(Qd K7&b)Qd{U v=0;z2<8 mR v|=qq&b. qq;X v!=0;}};Qi Xq{K7 Jb,Xn;U Xd[16],Ju;G d,Zj,alt;Q9 anchor;};Qi Label{ll dc;Y Xa;Ww Xe;G Jq,group,k,Qf;};Xq GA[CAP],GB[CAP];Label W4[ITEM],X2[CAP];G links[N][CAP],Qm[HASH],K5,Wl;K7 Xw[N],Jj[N],due[N],W0[N];G succ[ms,cnt[N];U Kv[N],op[N],Kt[64][256];Y w[ms,arc[N],V1,coef,gate=-1.25,impair=-.22,gamma=-.11,quad=-.016;Q9 rev;G Zz=7;Y Zk=0,freedom=89;Y late=.862;G Wh=640,Wq=120,J6=12,preserve=1;Q4 G rk(mf){X rev&&x?qR-x:x;}Y tangent;Xo Xz;G atB[N],rankB[N],preB[N],sucB[N];Q9 weighted=Q1;Y Wb=.285,Zo=0.,bval[N];Qa Xg(){Zo=0.;jF{mf=Xz. a[rk(t)],k=rk(ix[x]);atB[t]=k;rankB[k]=t;preB[k]=atB[t-1];sucB[atB[t-mH=k;}sucB[atB[n]]=0;jE{Y v=Qw(V1,w[i][sucB[mB);bval[i]=v;Zo+=Wb*(v-arc[qs;}}Q4 Y credit(mC,Qd K7&r){mf=sucB[k];Y a=k==n||r qA(k+1)?arc[k]:V1;Y b=!x||r qA(x)?bval[k]:V1;X a+Wb*(b-a)qH G diffB(Qd Xq&z,mK,mC){X z. alt+zz qA(atB[t])-(rankB[k]<=t)mL Kf(mI*p=m4;Xq&Z0=GA[0];Z0={};Z0. anchor=Qc;Z0. Zj=0;X2[0]={0,0.,0.f,0,0,0,-1};Wl=1;Y q=qc Qw(JA,1);coef=Qw(JA,1)*Wy;V1=0.;U x=1399123439;jE{Jj[pL due[pL Xw[pL W0[pL cnt[i]=0;G u=p[rk(i)];op[i]=rev?(U(V[u]. o)<<32)+V[u]. p:(U(V[u]. p)<<32)+V[u]. o;x^=x<<13;x^=x>>7;x^=x<<17;Kv[i]=x;z2<=n mR{G v=p[rk(j)];G r=rev?E[v qa. e:E[u][v]. e;w[ma=(rev?W[v qa:W[u][v])+lround(qc J7*r)-q*r;if(w[ma>=Q2*gate||j==qJ)W0[i]qo(j);}arc[i]=w[i][i==n?0:qJ];V1+=arc[i];}V1=V1/(qR)+impair*Q2;Xg();jA{G u=p[rk(i)];Qd We&h=V[u];due[rev?qR-h. l:h. r]qd;Jj[Qw(rev?qR-h. r:h. l,i-Wq)]qd;Qd Qb&pred=rev?h mV:h qn;if(pred p3)Z0. Xn qd;m0 v:pred){mg=rk(ix[v]zd!mQ=i;}}zJ}X2[0]. Xa=Zo-credit(0,Z0. Jb)z4 t=2;t qG t)m0 q=0;q<8;++q)Jj[t]. a[q]|=Jj[t-1]. a[q];U Js=0;jI{m7(j&31))Z0 qn[j/32]=Js;Js+=op[j];}z2<=zi:0);}
}Q4 U J1(Qd Xq&g,mC){m9=k>>5,b=i*4;J9 r=J9(g. Jb. a[k>>6]>>(i%2*32))&((1u<<(k&31))-1);X g qn[i]+Kt[b][r&255]+Kt[b+1][(r>>8)&255]+Kt[b+2][(r>>16)&255]+Kt[b+3][r>>24];}Q3 Fare{Y Wb=.41,Jn=1.25;Ww Zw[ms;Qa init(){zC=m4[rk(i)],r=rev?qR-z8:z5;ll Qq z3 t=n;t>=i;--t m8 t<r&&!Xw[t+1]qA(i)){Qq+=ll(G(op[qs)*G(op[t+1]>>32)-ll(G(op[i]>>32))*G(op[t+1]);Qq=Qw(Qq,0LL)mU Qq=0;Zw[t][i]=Ww(Wb*zK*Q2,coef*Qq)qu}Q4 Y subtotal(Qd Xq&g,mK,G Z7 m8 Z7>t)X 0.;Y q=0.;z7=Z7>>6;i<=(t>>6)mw{U Jk=g. Jb zp i==t>>6)Jk&=~U(0)>>(63-(t&63))pm Jk){q+=Zw[t][64*i+mb Jk)];Jk&=Jk-1;}}X q;}}Q4 Ww trim(m8 K5<=Wh)X-1e30f;K6(W4,W4+Wh,W4+K5,[](Qd Label&a,Qd Label&b){X a. Xe>b. Xe;});K5=Wh;X W4[Wh]. Xe;}Q9 optimize(mJ{Kf();Fare::init();Xq*Jo=GA,*Qf=GB;jF{if(zv K5=0;Ww worst=-1e30f;m0 g=0;g<Wl;++g){m7(g&255)&&zv Xq&z=Jo[g];G f=0,Qy=0;z1<8 mw{U Jk=zz zp!f&&Jk)f=i*64+mb Jk);U d=Jk&due[t]zp d m8 Qy||(d&(d-1))){Qy=-1;Qg;}Qy=i*64+mb d);}mh Qy<0)Q0;if(t-f>Wq m8 Qy&&Qy!=f)Q0;Qy=f;}Y fare=Fare::subtotal(z,t,f);G d=z. d+zz qA(t)pU add=mA k){G nd=d-(k<=t),bd=diffB(z,t,k)m2 Z(nd,bd)>J6)X;U a=J1(z,k);ll Wu=ll(q1);Y Xa=-1e100;G sel=-1;m0 h=p6){Y r=X2[h]. Xa+w[X2[h]. k qL m2 r>Xa)Xa=r,sel=h;}Xa-=coef*Wu;if(zz qA(k-1))Xa+=(1.-Wb)*(V1-arc[zS);G b=preB[k]m2 zz qA(b))Xa+=Wb*(V1-bval[b]zd t==n)Xa+=w[k][0]-credit(k,zz);Y env=weighted?nd+Wb*(bd-nd):Y(Z(nd,bd));Ww Zm=Xa+fare-(k<=t?Fare::Zw[t qL:0.f)+Q2*env*(gamma+quad*env)m2 preserve&&((k==t&&z. anchor)||(k==atB[t]&&!z. alt)))Zm=1e30f;if(Zm<worst)X;W4[K5++]={X2[sel]. dc+Wu,Xa,Zm,sel,g,k,nd}m2 K5==ITEM)worst=trim();}m2 Qy m8 z. Xn qA(Qy)&&Jj[t]qA(Qy))add(Qy)mU{z1<8 mw{U Jk=z. Xn m5&Jj[t]zp!Jk)Q0;if(gate>-9.){U can z3 h=p6)can|=W0[X2[h]. k]zp i==f/64)can|=pP(f&63);Jk&=can;}Q5(Jk){mC=i*64+mb Jk);Jk&=Jk-1;add(k qu}}m7 K5)m3 trim(zd t==n)Qg;Xu(Qm,0,Jh Qm);Wl z3 h=0;h<K5;++h p4 u=W4[h];mC=u. k;links[t][h]=(u. Jq<<9)+k;Qd Xq&z=Jo[u. group];K7 r=zz;r. Vd(k);U Ju=z. Ju^Kv[k];G idx=Ju&(HASH-1)pm pi p4&old=Qf[pi-1]m2 old. Ju==Ju&&!memcmp(&old. Jb,&r,Jh r))Qg;idx=(idx+1)&(HASH-1);}m7 pi){Xq&y=Qf[Wl];pi=++Wl;y=z;y. Ju=Ju;y. Jb=r;y. alt=diffB(z,t,k);y. d=u. Qf;y. Zj=-1;y. anchor=!y. d;y. Xn. Vd(k);z1<cnt[k]mw{G v=succ[k][i]m2!r. pf}z7=(k>>5)+1;i<=n/32 mw y qn[i]-=op[k];}Xq&y=Qf[pi-1];u. Qf=y. Zj;y. Zj=h;u. Xa-=credit(k,r);X2[h]=u;}Z2(Jo,Qf);}tangent=-1e90;G at=-1;z1<K5 mw if(W4[i]. Xa>tangent&&mm c+W4[i]. dc<=B)tangent=W4[i]. Xa,at=i;if(at<0)m3
Xo X8=Qj;X8. a[rk(n)]=m4[rk(W4[at]. k)]z4 i=n-1,h=W4[at]. Jq;p9;X8. a[rk(i)]=m4[rk(z&511)];h=z>>9;}X8 qe m2 X8 qr>J3+1e-14){Qq=X8;J3=X8 qr;Stitch::save();}mn}Q9 V5=Q1;Qa capture(Y Jd){m7 V5&&Jd>=.25){Xz=Qq;V5=Qc;}}Qa final(mJ{Y begin=me m2 begin+.004>=Qs)X;zE;Zk=0. m2!V5)Xz=Qj;zC=m4[i];Zk+=Z(i-le(x),120)+Z(ri(x)-i,120);}Zk*=.5/n;if(Zk>freedom)X;Y Ka=begin+(Qs-begin)*(Zk>53?.55:.92);Y factor=sqrt(480./n)*X4(sqrt((Ka-begin)/.49),.25,1.1);G Jt=X4(G(Wh*factor),64,1800),miss=0;Y pace=0.;z1<Zz mw{Y a=me,J5=Ka-a;if(J5<.004||miss>=3)Qg;rev=i&1;zE;weighted=i>=3;Wh=Jt;qp>=2){Wh=X4(G(Jt*(.72+qj*.93)),64,2048);Wq=43+Xp(137);gate=-.95-.55*qj;gamma=-.038-.14*qj;impair=-.095-.215*qj;quad=-.004-.018*qj;mh pace>0 m8 J5<pace*74)Qg;Wh=Z(Wh,G(Z(3000.,J5*.82/pace)));}Y Vi=J3 m2!optimize(Ka))Qg;Y speed=(me-a)/Wh;pace=pace?.4*pace+.6*speed:speed;if(J3>Vi+1e-14)miss=0;Qn++miss;}(Qa)me;}}Q3 Site{Y Qe[N],avg;Y bonus(mK){X X4(.83*Qe[t],-.65*Q2,.65*Q2)mL note(mK,Y Qf){Y y=Qw(0.,Qf)-pA-W[m4[t]][m4[t+mH);Y a=X4(y,-2.*Q2,2.*Q2);avg+=.0017*(a-avg);Qe[t]+=.116*(a-avg-Qe[t]qu Q3 Xf{G Ko=1,maxBack=5;Y margin=.09,faith=.35,trigger=.14,spread=.69;Qi Pending{Ws Qx,other;G Kp,Jt,Q6;Y Xy,alt;Q9 V8;Qa reverse(qN Book&book){book. undo(Jt);qC=Qx. a,b=Qx. b,c=Qx. c,d=Qx. d;Ws m{a,a+d-c,a+d-b,d,0,{}};m. eval();m. pT)z4 i:{a,b,c,d})W3[z6--W6::Q6;}};}G ctrl=7;Y heat=.275,gumb=.067,wide=.94;Y goal=.47,tmax=.59,targetEnd=.024,cut=.32;Y coolPow=1.,roll=.50,wPeak=1.012,branchTax=2.3,speed=.8;G dmin=9,dband=43,cperiod=40,tourMax=3;Q3 Cup{ph K=4;G Xx[N],Jf[N],X6,nxt[N],Ku[ms,Kl[N];G q,Wr[K][N],Qz[K];Q9 Z4(m9){zf m2!Xx[j]){Xx[pK}zf;Jf[j]=X6;if(Z4(Xx[j])){Xx[pK}m3}Q9 cover(Q9){jA{Xx[i]=nxt[i]=Kl[i]z3 j=qJ;j<=n mR{mf=m4[i],y=m4[pJ Z5[mt||z5<=mi l)Ku[i][Kl[i]++]=j;}}z7=n;i;--i){++X6;Z4(i);}q=0;jA if(Xx[i])nxt[Xx[mB=i;Qn++q;if(q>K||q<2)m3 q=0;jA m7 Xx[qs{Qz[q]z3 j=i;j;j=nxt[j])Wr[q][++Qz[q]]=m4[j];++q;}mn}}Q3 Loom{X9 Byte=J9 char;Qp Y neg=-1e90;ph Jn=80000000;G d[4],x qB,ch[N],r[N],O qB,P qB,lo qB,hi qB;G dep[4]qB,J8 qB,Zd qB,beg[N],L[N],H[N];G bot[ms,K2[ms,X6[ms,V4[N],J5[4]qB,Jm[4]qB;Qi Arena{G r=0,m=0,c=0;Vk<Y[]>buf;Vk<G[]>addr;Vk<Byte[]>Z3;Qa reserve(qC,G b,mK m8 r<a)buf. X5(),buf. X5(new Y[r=a]zd m<b)addr. X5(),addr. X5(new G[m=b]zd c<t)Z3. X5(),Z3. X5(new Byte[c=t]qu arena;Y a[ms,b[ms,z[ms,w[ms,co;
G why,Ji,rows,Kw;Q4 Y fee(m9,mC,G y){X co*(ll(O[i][d[mB-O[i qL)*mi p-ll(P[i][d[mB-P[i qL)*pG)mL setup(G rad){G id[]={0,1,2,3};z1<pD q mw z2<i mR if(pD Qz[id[mB>pD Qz[id[qS)Z2(id[i],id[j]);z1<4 mw{d[i]=i<pD q?pD Qz[id[mB:0;zn zZ=pD Wr[id[mB[u];ch[y]=i;r[y]=u;O[i qa=O[i][u-1]+pG;P[i qa=P[i][u-1]+mi p;}}z1<4 mw{zn zZ;lo[i qa=Qw(mi l,lo[i][u-1]+1);z2<4 mR dep[ma[u]=dep[ma[u-1]z4 p:mi Xd)dep[i][ch[p]qa=Qw(dep[i][ch[p]qa,r[p]);}hi[i][d[mB=n;zn=d[i];u;--u)hi[i][u-1]=Z(V[x[i qa]. r,hi[i qa)-1;}G m=0;jA{G y=m4[i];V4[y]=i;if(ch[y])beg[++m]=i;}beg[m+1]=qR;zq<4 mR{mC z3 u=0;u<=d[j];++u m8 u>rad)lo q0=Qw(lo q0,V4[x[j][u-rad]]zd u+rad<d[j])hi q0=Z(hi q0,V4[x[j][u+rad+mH-1)pm k<d[0]&&dep[0]mF[k+1]<=u)++k;J8 q0=dep[j][0 qa;Zd q0=k;}}zh<4 mw zq<4 mR qp!=j){qC=0,b z3 u=0;u<=d[i];++u){Q5(a<=d[j]&&(hi[j][a]<lo[i qa||a<dep[ma[u]))++a;Q5(b<d[j]&&lo[j][b+1]<=hi[i qa&&dep[j][i][b+1]<=u)++b;J5[ma[u]=a;Jm[ma[u]=b;}}G l=0,h=0;z1<=m mw{Q5(h<d[0]&&lo[0][h+1]-h-1<=i)++h;Q5(l<d[0]&&hi[0][l]-l<i)++l;L[i]=Qw(l,beg[pA i-rad)]-i);H[i]=Z(h,beg[Z(m,i+rad)+1]-1-i);}Y g=Qw(1,JA);co=g*Wy;Qb J0=mA u,G v){X E[u][v]. g-qc g*E[u][v]. e;}z4 v=1;v qG v){Y Jt=J0(x[ch[v]][r[v]-1],v)z4 u=0;u qG u)w[u][v]=J0(u,v)-Jt;}zn=0;u qG u)m0 q3<=d[0]qZ{a[u qL=w[x[0 qL qa;b[u qL=w[u][x[0 qL];z[u qL=fee(0,k,u);}}X9 D2[zW=Y;X9 I2[zW=zR;Q4 D2 Vh(Qd Y*p){D2 v;Xc(&v,p,16);X v qH I2 readTag(Qd ll*p){I2 v;Xc(&v,p,16);X v qH Qa store(Qa*p,Qd Qb&v){Xc(p,&v,16)qH D2 mx(D2 x,D2 y){X x>y?x:y;}Y Wc(G rad,Xo&Ky,mJ{Ji=rows=Kw=why=0 m2!pD cover(Q1)||pD q>4){why=2;X neg;}setup(rad);G K=d[0]+1,A=d[1]+1,B=d[2]+1,C=d[3]+1,sz=B*C*K;arena. reserve(4*sz,A*B*C,zK,A*sz));Y*buf=arena. buf. get();G*addr=arena. addr. get();Byte*Z3=arena. Z3. get();Xu(X6,-1,Jh X6);G v[4]={},K1[]={0,0,C,1}z4&u=v[1];u<A;++u)m0 v2=J5[1][2 qa;v2<=Jm[1][2 qa;++v2){v[2]=v2;m0 v3=Qw(J5[1][3 qa,J5[2][3][v2]),e=Z(Jm[1][3 qa,Jm[2][3][v2]);v3<=e;++v3){m7(rows++&1023)&&md){why=1;X neg;}v[3]=v3;G h=u+v2+v3;G l=L[h],p=H[h],id=v2*C+v3;zh<4 mw{mg=v[i];l=Qw(l,Qw(J8[ma,lo[ma-h));p=Z(p,Z(Zd[ma,hi[ma-h));mh l>p)Q0;if(Ji+p-l+1>Jn){why=3;X neg;}addr[u*B*C+id]=Ji-l;Byte*path=Z3+Ji;Ji+=p-l+1;ll tag[N];Xu(tag+l,0,(p-l+1)*Jh(ll));Y*dst=buf+id*K;G X1[]={0,x[1 qa,x[2][v2],x[3][v3]}z4 q4<4 mw{Y*Z1=dst+i*sz m2!v[i]q2 m2!h)Z1[0]=0;Q0;}mg=v2-(i==2),k=v3-(i==3)m2 X6[j qL!=u-(i==1)q2;Q0;}G ll=Qw(l,bot[j qL),rr=Z(p,K2[j qL)m2 ll>rr q2;Q0;}W1(Z1+l,Z1+ll,neg);W1(Z1+rr+1,Z1+p+1,neg);G y=X1[i];Y f z3 c=1;c<i;++c)f+=fee(c,v[c],y);Y d1=i==1?0:w[X1[mH[y],d2=i==2?0:w[X1[2]][y],d3=i==3?0:w[X1[3]][y];Y*src=dst-K1[i]*K;G k0=ll;J(;k0<rr;k0+=2){mC=k0;D2 e0=Vh(src+k)+Vh(a[y]+k),e1=Vh(src+sz+k)+d1,e2=Vh(src+2*sz+k)+d2,e3=Vh(src+3*sz+k)+d3;
D2 p0=mx(e0,e1),p1=mx(e2,e3),e=mx(p0,p1);I2 s=p1>p0;I2 t=(s&2)|((s?(e3>e2):(e1>e0))&1);store(Z1+k,e+Vh(z[y]+k)+f);store(tag+k,readTag(tag+k)|(t<<(i*2)));}m0 k=k0;k<=rr qZ{Y e0=src[k]+a[y qL,e1=src[sz+k]+d1,e2=src[2*sz+k]+d2,e3=src[3*sz+k]+d3 zI mK=((p1>mP);Z1[k]=Qw(p0,p1)+z[y qL+f;tag[k]|=t<<(i*2);}}dst[l]=h?neg:0.;path[0]=tag[l]z4 k=l+1;k<=p qZ{Y e0=dst[zS,e1=dst[sz+zS+b[X1[mH[k],e2=dst[2*sz+zS+b[X1[2]qL,e3=dst[3*sz+zS+b[X1[3]qL zI path[k-l]=tag[k]|((p1>mP);dst[k]=Qw(p0,p1);}++Kw;X6[v2][v3]=u;bot[v2][v3]=l;K2[v2][v3]=p;}}Y Qq=neg;G h=-1;z1<4 mw if(buf[(qJ)*sz-1]>Qq)Qq=buf[(qJ)*sz-1],h=i;if(h<0){why=4;X neg;}z1<4 mw v[i]=d[i];Ky=Qj;za=n;t;--t){G where=addr[(v[1]*B+v[2])*C+v[3]]+v[0];G Jq=(Z3[where]>>(2*h))&3;assert(v[h]>0);Ky. a[t]=x[h][v[h]--];h=Jq;}Ky qe;Y g=Qw(1,JA),real=Ky. g-JA-co*(Ky. c-mm c)-g*qc(Ky. e-mm e);X real;}}Q3 Loom{G Wq=8;Q9 small(mI V6[4],c=0;zC=Qq m5,j=0;J(;j<c mR{G z=V6[pJ Z5[z][x]||V[z]. r<=z8)Qg;mh j==c m8 c==4)m3 V6[c++]=x;}}zP pq mJ{Y J8=me m2 J8+.01>=Qs||!small())X;Qj=Qq m2!pD cover(Q1))X;G Ji=1;z1<pD q mw Ji*=pD Qz[i]+1;G rad=Ji<(Qs-J8)*25.e6?n:Z(n,Wq);G miss=0;z1<20&&miss<2&&me+.005<Qs mw{Xo Ky;Y gain=Wc(rad,Ky,Qs-.003)m2 why)Qg;if(gain>1.e-8&&Ky. c<=B&&Ky qr>J3+1.e-13){Qj=Ky qD miss=0 mU{if(rad==n)Qg;rad=Z(n,rad*2);++miss;}}(Qa)me;}}Qa fluxCredit(mI d[2]mk;m0 z=0;z<2;z++){K0 short a[ms;mC mk,m mk,b=0;G h=ceil(-.65*Q2);jD z9<topK[i];t++){mg=nbr[i][t],x=z?j:i;if(W[ma>=h)a[x][k[x]++]=z?i:j;}Zu<N>dead,s;Qb dfs=qY Qb&&f,m9)->Q9{if(s[i])m3 s[i]=1;z9<pI!m[j]){m[pK}z9<pI f(f,m[j])){m[pK}m3};jD{s=dead m2!dfs(dfs,i)){dead=s;b++;}mh b*100<3*n)X;jD d[z][i]+=dead[i],d[!z][i]-=dead[m[mB;}G r=lround(.775*Q2);z1<=n;i++)z2<=n q8 W[ma+=r*(d[0][i]+d[1]mF)mL chained(Y Qs m8 md)X;zE;initW();fluxCredit();W6::init();z1<4096 mw{V3[i]=-log(-log((i+.5)/4096.));V3[i+4096]=-log(-log((4095.+(i+.5)/4096.)/4096.));}Y J8=me,blockT=heat*Q2;jE W3[z6 G Wt=0,Wf=0;ll X6=0;Y Wo=J8;Q5(Qc m8(chains&15)==zw;mh Wo>=Qs)X;Y Jd=(Wo-J8)/(Qs-J8);Flux::capture(Jd)m2 Flux::Zz&&Jd>=Flux::late){Xo current=Qj;Y old=J3;Loom::pq Qs);Flux::final(Qs);Qj=J3>old+1e-12?Qq:current;X5();jE W3[z6 Flux::Zz=0;Wo=me m2 Wo>=Qs)X;Jd=(Wo-J8)/(Qs-J8);}Repair r{};zA=Xp(qR);G tour=(ctrl&2)?Xp(tourMax):3;z2<tour mR{G d=Xp(qR)pU w=[](mC){X W[m4[k]][m4[k+mH;}m2 w(d)<w(zA))zA=d;}++chains;G lo=n,hi=0;G Jl=(ctrl&2)?dmin+Xp(dband):4+Xp(14);Ws trail[64];
qN Book book;Wj(qN quota,2,qN Kc)pU Vf=mA e){mf=m4[e],y=m4[e+1];G*p=&W[mt;book. Vi(*p,-qN S*(1+qN Wo));};Y T=(ctrl&1)?blockT:Q2*(heat*(1.-Jd)+.006*Jd);Xo keep,origin=Qj;Y orig=JC);Y kbest=-1e100;G J4=0;Xf::Pending reroute{};Kz::Hold V9{},saved{}z4 q3<Jl qZ{r. beta=(k+1==Jl)?0.:wide+qj*(wPeak-wide);r. temp=Q2*gumb*(1.-roll*Jd)*qj;r. coeff=JA*Wy;qN Wo=k;r. Kf(V9,k+2<Jl,k);r. scan(zd k&&Kr&&trail[zS. b==trail[zS. c&&qN Kc[0]&&Xp(100)<rescueProb p4 p=&trail[zS m2 Kr>1){Kk<1>(r,p);Kk<-1>(r,p)mU if(mM&1)Kk<1>(r,p);Qn Kk<-1>(r,p);mh Xp(100)<probChord&&((mM&1)?Kk<1>(r):Kk<-1>(r))){mh k)Site::note(zA,r. Ja)m2 pQ V8){X9 Q3 Xf;Y continuation=pQ Xy+Qw(0.,r. Ja);Q9 back=continuation+margin*Q2<pQ alt+Site::bonus(pQ Kp)m2 Ko==2)back=back&&k<=2;if(Ko==3)back=back&&Jd>.42;if(back){pQ reverse(book);V9=saved;--k;r. Xv=pQ other;r. Qf=pQ Kp;r. Ja=pQ alt;r. X0=-1.e100;++pQ Q6;}pQ V8=Q1;mh r. Ja<-1e10)Qg;Y J1=JC);G oldSize=book. Kw;qN Wo=k;saved=V9;Ws q=r. Xv;trail[k]=q;q. eval();Vf(q. a);Vf(q. b);Vf(q. d)m2 q. b!=pY)Vf(pY);lo=Z(lo,q. a);hi=Qw(hi,q. d);q. pT);++V7;Qb Vm=qY m9){G&w=W[m4[mB[m4[i+mH;book. post(w);W3[m4[mB=w;};Vm(q. a);Vm(q. d);Vm(qx c)m2 q. b!=pY)Vm(qx b)qD zA=r. Qf m2(Kz::Ko&1)&&k+1<Jl)V9. pT q,zA);Y Xa=JC);W6::sample(zA,Xa)m2 Xa>kbest){keep=Qj;kbest=Xa;J4=k+1;mh Xf::Ko&&pQ Q6<Xf::maxBack&&r. Ja-r. X0<Xf::spread*Q2&&k+1<Jl){Y Xy=(Xa-J1)*J7;if(Xy<r. X0-Xf::trigger*Q2){pQ Qx=q;pQ other=r. Zt;pQ Jt=oldSize;pQ Xy=Xy;pQ Kp=r. Xg;pQ alt=r. X0-Xf::faith*r. temp*3.;pQ V8=Qc;}mh(V7&63)==zw;if(Wo>=Qs)Qg;mh ctrl&4){Y residual=(Xa-orig)*J7-Z(0,W[m4[zA]][m4[zA+mH)m2(Kz::Ko&4)&&k+1<Jl)residual+=V9. rebate(zd residual<-(cut*Q2+branchTax*T)&&!pQ V8)Qg;}}book. undo(zd W6::Q6)W6::Zd(W6::Q6>=Jl);++Wf;if(J4&&kbest>orig+T/J7*logt[mM&65535]){Qj=keep;if(kbest!=orig)++Wt mU{Qj=origin;mh(ctrl&1)&&Wf>=cperiod){Y Ku=goal*pow(1.-Jd,coolPow)+targetEnd;blockT=X4(blockT*exp(speed*(Ku-Y(Wt)/Wf)),.004*Q2,tmax*Q2);Wt=Wf=0;mh(ctrl&8)&&JC)<J3-24.*T/J7){Qj=Qq;lo=0;hi=n;mh hi>lo m8(hi-lo)*12>n)X5();Qn Kg(lo+1,hi)z4 i=lo;i<=hi mw W3[z6}W6::sync(qu Q3 Fray{X9 Q3 Flux;G Wr[N],bound[N],slack[N],Z7[ms,ht[CAP*8];ll V2[N],passes,Ji,arcs,trims;K7 by[N];Qi Pick{ll Qe;U Ju;G Xz,k;}Qv[CAP*2];G cutoff(mK,Qd K7&Jb){G d=t-1;J(;;mI b=Z7[t][d],Vl=0;z1<8 mw Vl+=__builtin_popcountll(Jb m5&by[b]m5);G Q6=t-1-(b-slack[b])+Vl;if(Q6==slack[b])X b;if(Q6<0||Q6>=d)X 0;d=Q6;}}Q9 Wc(Y Qs,G Jn,Q9 Jw,ll Zh){++passes;Xq*Jo=GA,*Qf=GB;
Xq&Z0=Jo[0];Z0={};G Xe[N],l[N],o[N],p[N],freq mk;jA{Wr[i]=i;o[i]=Jw?mv p:mv o;p[i]=Jw?mv o:mv p;}sort(Wr+1,Wr+qR,qY zj){G z=pS X z?z<0:x<y;});jE{cnt[i]=0;Xw[pL Jj[pL by[pL}U Js=0,Wa=479811351;ll low=Cbase;op[0]=0;zC=Wr[i];Xe[x]=i;bound[i]=Jw?qR-z8:z5;mD=Jw?qR-z5:z8;++freq[bound[mB;Jj[l[mB qd;by[bound[mB qd m2!(i&31))Z0 qn[i/32]=Js;op[i]=(U(p[x])<<32)+o[x];low+=ll(G(Js))*p[x];Js+=op[i];Wa^=Wa<<13;Wa^=Wa>>7;Wa^=Wa<<17;Kv[i]=Wa;zJ}zC=Wr[i];V2[i]z3 j=1;j<i mR{G y=Wr[pJ bound[i]<=qE||(Jw?anc[mt:Z5[mt))V2[i]+=pS}low+=V2[i];Qd Qb&Jq=Jw?m1 suc:m1 Xd;if(Jq p3)Z0. Xn qd;m0 y:Jq){mg=Xe[y]m2!mQ=i;}}freq[i]+=freq[i-1];slack[i]=i-freq[i];z2<8 mR{Jj[i]. qq|=Jj[i-1]. qq;by[i]. qq|=by[i-1]. qq;}mh low>Zh)m3 za=n;t;--t)m0 d=0;d qG d)Z7[t][d]=slack[t]<=d?t:Z7[t+1][d];z2<=zi:0);}G Q6=1,sz=8;Q5(sz<8*Jn)sz*=2;X2[0]. dc=low;jF{if(zv G Xi=0;ll worst=Zh;Xu(ht,0,sz*Jh(G))pU prune=qY){++trims;K6(Qv,Qv+Jn,Qv+Xi,[](Qd Pick&a,Qd Pick&b){X a. Qe==b. Qe?a. Ju<b. Ju:a. Qe<b. Qe;});worst=Qv[Jn]. Qe;Xi=Jn;Xu(ht,0,sz*Jh(G));z2<Xi mR{G u=Qv[j]. Ju&(sz-1)pm zV)u=(u+1)&(sz-1);zV=j+1;}}z4 g=0;g<Q6;++g){m7(g&63)&&zv Qb&z=Jo[g];G b=cutoff(t,zz);++Ji;z1<8 mw{U K8=z. Xn m5&Jj[t]m5&by[b]m5;Q5(K8){mC=i*64+mb K8);K8&=K8-1;++arcs;U a=J1(z,k);ll K3=ll(q1)-V2[k];ll v=X2[g]. dc+K3;if(v>worst)Q0;U Ju=z. Ju^Kv[k];G u=Ju&(sz-1)pm zV p4&old=Qv[zV-1]m2 old. Ju==Ju){K7 x=zz,y=Jo[old. Xz]. Jb;x. Vd(k);y. Vd(old. k)m2!memcmp(&x,&y,Jh x))Qg;}u=(u+1)&(sz-1);}m7 zV){zV=++Xi;Qv[Xi-1]={v,Ju,g,k}mU if(v<Qv[zV-1]. Qe)Qv[zV-1]={v,Ju,g,k}m2 Xi==Jn*2)prune(qu}m7 Xi)m3 if(Xi>Jn)prune();Q6=Xi;z2<Xi mR{Qb u=Qv[j];mC=u. k;links[t]mF=(u. Xz<<9)|k;X2[j]. dc=u. Qe;Qb&y=Qf[j];y=Jo[u. Xz];y. Ju=u. Ju;y. Jb. Vd(k);y. Xn. Vd(k)z4 d=0;d<cnt[k];++d){G v=succ[k][d]m2!y. Jb. pf}m0 d=(k>>5)+1;d<=n/32;++d)y qn[d]-=op[k];}Z2(Jo,Qf);}Xo q=Qj;z7=n,h=0;p9;q. a[Jw?qR-i:i]=Wr[z&511];h=z>>9;}q qe m2 pY!=X2[0]. dc||pY>Zh)m3 Q9 Jf mk;zC=q zp!x pF z8>i||z5<i)zc Qc;}Qj=q qD zP find(mJ{m0 Jn:{128,1024,4096})m0 r=0;r<2;++r m8 Qk||md)X;Wc(Qs,Jn,r,Jn==128?my:B qu}Q3 Peel{X9 Q3 Flux;Q9 pilot(Qd qg&p,G*J1,G*Xm,Y Qs,Xo&res){ph Q=11;
G n0=p mp,q=0,l[Q]={},a[Q][N],o[Q]mk,Wg mk,Qm mk,need0[N][Q]={};U Xl[Q],prod=1;{X9 Q3 Cup;zh<=n0;i++){Xx[i]=nxt[i]=Kl[i]z3 j=qJ;j<=n0;j mT Z5[mE[p[i-mH][mE[p[j-mH])Ku[i][Kl[i]++]=j;}z7=n0;i;--i)++X6,Z4(i)z4 q4<=n0;i mT Xx[i])nxt[Xx[mB=i;zh<=n0;i++)m7 Xx[i]m8 q==Q)m3 ze=i;j;j=nxt[j]){G y=mE[p[j-mH;o[q][l[q]+1]=o[q][l[q]]+pG;a[q][l[q]++]=y;}q++;}}G Z7 mk,low[N],Zx[N]z4 q3<n0;k++m8 k)Wg[k]=Wg[zS+(p[k]!=p[zS+1)m2 k&&Wg[k]!=Wg[zS)Z7[Wg[k]]=k;Qm[Wg[k]]=k;mf=mE[p[k]];low[x]=0;Zx[x]=n0-1;Q5(low[x]<n0&&!W0[low[x]]qA(x))low[x]++pm Zx[x]>=0&&!W0[Zx[x]]qA(x))Zx[x]--;mh q<2)m3 G m=Wg[n0-1],D=0,off[Q][Q];jH{Xl[i]=prod;if(prod>(~U(0))/(mD+1))m3 prod*=mD+1;z2<i q8 off[ma=D,D+=(mD+1)*(qE+1)z4 k:p)m0 y=0;y<mD;y mT anc[mE[k]][m6[y]])need0[mE[k]][i]=y+1;}Qd ll Zq=p2 60;if(ll(D)*(m+1)>1300000||m>12||ll(n0+1)*D>4500000)m3 G Jt[Q],Ks=0;jH Jt[i]=Ks,Ks+=mD+1;zF d((m+1)*D),f((m+1)*D),J0(m*Ks*q),mu(J0 mp);ll tilt mk;Qb Je=mA b,m9,G s,mg){X((b*Ks+Jt[i]+s)*q+j);}pU K1=mA k,m9,G s,mg,mK){G y=m6[s]pU&x=V[y];Q9 fail=need0[y]mF>t||Qw({s+t,low[y],Z7[Wg[k]]})>Z({s+t+n0-mD-qE,Zx[y],k});X 4000000000LL*fail+ll(o[i][s]+J1[k]+(q-1)*o[j][t])*x. p+ll(Xm[k])*x. o;}z4 b=0;b<m;b++mI v=Qm[b];G gp=Xm[v]-Xm[v+1],go=J1[v+1]-J1[v];jH{ll x z3 z=1;z<=mD;z++p4&u=V[m6[z-mH;x+=ll(gp)*u. o-ll(go)*u. p;jL qp!=j)J0[Je(b,i,z,j)]=-x;}}}G Zz=m?20:0;m0 it=0;it<=Zz;it++){W1(d mS,d. Qs(),Zq);W1(f mS,f. Qs(),Zq);W1(mu mS,mu. Qs(),Zq)z4 q4<q;i++)z2<zU;d[h+D*m+mD*w+qE]=f[h]z3 b=m;b>=0;b--)m0 s=mD;s>=0;s--)za=qE;t>=0;t--zQ];ll&v=d[r]m2 b<m)v=d[r+D]+J0[q7]+J0[Je(b,j,t,i)]m2 s<mD)v=Z(v,d[r+w]pX)v=Z(v,d[r+1]qV;mh it<Zz)m0 b=0;b<m;b++)zg<=mD;s++)z9<=qE;t++zQ],u=q7,v=Je(b,j,t,i)m2 s<mD)f[r+w]=Z(f[r+w],f[r]pX)f[r+1]=Z(f[r+1],f[r]qV;ll z=f[r]+J0[u]+J0[v];f[r+D]=Z(f[r+D],z);z+=d[r+D]-d[h];mu[u]=Z(mu[u],z);mu[v]=Z(mu[v],z);mh zv}m0 b=m-1;b>=0;b--mI lim=Qm[b]+1;zF u(Ks),Wp((q+1)*(lim+1),Zq),suf(Wp);jH zg<=mD;s++){jL if(j!=i)u[Jt[i]+s]-=J0[q7];}G W=lim+1;Wp[0]=suf[q*W]z3 q3<q;k++)m0 y=0;y<=lim;y++mI a=k*W+y,z=(q-k)*W+y;if(Wp[a]!=Zq)zg<=Z(l[k],lim-y);s++)Wp[a+W+s]=Z(Wp[a+W+s],Wp[a]+u[Jt[k]+s]zd suf[z]!=Zq)zg<=Z(l[q-1-k],lim-y);s++)suf[z-W+s]=Z(suf[z-W+s],suf[z]+u[Jt[q-1-k]+s]);}tilt[b]=tilt[b+1]+Wp[q*W+lim]m2 it==Zz)Q0;jH zg<=mD;s++){ll h=Zq;m0 v=0;v+s<=lim;v mT Wp[i*W+v]!=Zq&&pR!=Zq)h=Z(h,Wp[i*W+v]+pR zd h==Zq)Q0;ll avg=h+u[Jt[i]+s]-Wp[q*W+lim];jL qp!=j)avg+=mu[q7];jL qp!=j){mC=q7;ll z=(avg/q-mu[k])/(m+1);J0[k]+=z;if(abs(J0[k])>(p2 45))m3}}}}
zF(). Z2(f);zF(). Z2(d);zF cal((n0+1)*D)z4 q4<q;i++)z2<zU;m0 k=n0-1;k>=0;k--mI b=Wg[k],hole=Qm[b]==k&&b<m;m0 s=mD;s>=0;s--)za=qE;t>=0;t--mI r=h+D*k+s*w+t;Qb get=qY zj){X cal[D*(k+1)+h+x*w+y]+(hole?J0[Je(b,i,x,j)]+J0[Je(b,j,y,i)]:0LL);};ll z=get(s,t)m2 k==s+t+n0-mD-qE)z+=4000000000000LL;if(s<mD&&W0[k]qA(m6[s])&&need0[m6[s]]mF<=t)z=Z(z,get(s+1,t)pX&&W0[k]qA(qq[t])&&need0[qq[t]][i]<=s)z=Z(z,get(s,t+1)qV;cal[r]=z;}mh zv}Qi Item{ll Xy;U Xt;G X1,Xz;};Q7<Item>Z1={{0,0,0,-1}};G ht=Z(n0+2,19);qg Z8(1<<ht);Q7<pair<ll,G>>Wx={{0,0}};G Xi=0 pm!Wx p3){pop_heap(Wx mS,Wx. Qs())pU[f,g]=Wx zG;Wx. Kq(zd zX<0)Q0;zX=~zX m2!(++Xi&255)&&zv Item Qj=Z1[g];mf[Q],k=0,mass=0;jH x[i]=mm Xt/Xl[i]%(mD+1),k+=x[i],mass+=o[i][x[mB m2 k==n0){res=Q8;Q5(k)res. a[p[--k]]=~zX,g=Z1[g]. Xz;mn}jH if(x[i]<mD){G y=m6[x[mB m2!W0[k]qA(y))Q0;zY=Qc;jL if(x[j]<need0[y]mF)ok=Q1 m2!ok)Q0;U Xt=mm Xt+Xl[i];G h=(Xt*0xd15503cb18acdeb7ULL)>>(64-ht)pm Z8[h]&&Z1[Z8[h]]. Xt!=Xt)h=(h+1)&((1<<ht)-1);ll fee=mm Xy+ll(mass+J1[k])*mi p+ll(Xm[k])*pG m2!Z8[h]m8 Z1 mp>=200000){m3}Z8[h]=Z1 mp;Z1 zy{p2 60,Xt,0,0});}G id=Z8[h]pU&u=Z1[id]m2 u. X1<0||u. Xy<=fee)Q0;u={fee,Xt,y,g};G z0=k+1==n0?m:Wg[k+1],h0=D*(k+1);ll key0=fee*(q-1)+tilt[z0];++x[i]z4 z=1;z<q;z++)z2<z q8 key0+=cal[h0+off[z]mF+x[z]*(qE+1)+x[qS;--x[i]m2 Wx mp>=450000)m3 Wx. emplace_back(-key0,id);push_heap(Wx mS,Wx. Qs()qu m3}ll Ji,arcs;G parts,Zc;Q9 leaf(Qd qg&p,mJ{G m=p mp m2 m<=1)mn G Xe[N],J1[N],Xm[N],lo[N],hi[N];K7 Zr;jA Xe[Q8 m5]=i;z7:p)Zr qo(Q8 m5);U Ju=0,Zf=37499816439ULL;z2<m mR{mf=mE[p[qS,l=z8,r=z5;Xw[x]={};jC if(pN(y))Xw[x]qo(y);Qn l=Qw(l,Xe[y]+1);jJ m7 pN(y))r=Z(r,Xe[y]-1);lo[x]=l;hi[x]=r;z9<m;++t)if(l<=p[t]&&p[t]<=r)W0[t]qo(x);Zf^=Zf<<13;Zf^=Zf>>7;Zf^=Zf<<17;Kv[x]=Zf;Ju^=Zf;}G o=0,w=0;jA m7 pN(Q8 m5))w+=V[Q8 m5]. p;z7=1,t=0;i<=n mw{mf=Q8 zp pN(x)){J1[t]=o;Xm[t++]=w mU o+=zm,w-=zl;}Xo q;if(pilot(p,J1,Xm,Qs,q))goto publish;{K7 dom mk;m0 z:p){G y=mE[z]z4 h:p){mf=mE[h]m2 y==x||hi[x]>hi[y]||anc[mt||anc[y][x])Q0;zY=Qc;m0 a:mi suc)if(pN(a)&&!Z5[x][a]&&lo[a]<=hi[x]){ok=Q1;Qg;}m7 ok)Q0;qC=pG-zm,b=zl-mi p;ll d=ll(pG)*zl-ll(zm)*mi p;if(a<0||b<0 m8 d<=0||m>96)Q0;za=1;t<=n&&d>=0;++t)if(t!=x&&t!=y){G bottom=pN(t)?lo[t]:Xe[t],K2=pN(t)?hi[t]:Xe[t]m2 K2>Qw(lo[x],lo[y])&&bottom<hi[x])d+=Z(0LL,ll(a)*V[t]. p+ll(b)*V[t]. o);}mh d>0||(d==0&&x<y))dom[y]qo(x);mh zv}Qi Jx{K7 Jb;U h;G Zj;ll Xa;};Q7<Jx>a,b;Q7<J9>Z3;K0 G tab[1<<17];G J8[N];a. assign(1,Jx{Zr,Ju,0,0});Z3 qm;z9<m;++t){
J8[t]=Z3 mp m2 J8[t]>12000000)m3 Xu(tab,0,Jh tab);b qm;z2<(G)a mp mR{m7(++Ji&63)&&zv Qb&u=qq;K7 Xn;JE u. Jb. a[z]&W0[t]zt-1 m2!u. Jb. Ze(Xw[y]))Xn qo(y);}}JE Xn zt-qU Xn. Ze(dom[y]))Q0;++arcs;ll Qe=u. Xa+ll(u. Zj+J1[t])*mi p+ll(Xm[t])*pG;K7 Jb=u. Jb;Jb. Vd(y);U h=u. h^Kv[y];G id=h&131071;Q5(pn p4&v=b[pn-1]m2 h==v. h&&!memcmp(&v. Jb,&Jb,Jh Jb))Qg;id=(id+1)&131071;}m7 pn m8 b mp==65536)m3 b zy{Jb,h,u. Zj+pG,p2 61});pn=b mp;Z3 zy 0);}mC=pn-qU Qe<b[k]. Xa)b[k]. Xa=Qe,Z3[J8[t]+k]=(j<<9)|y;}}mh b p3)m3 a. Z2(b);}q=Q8;z7=m-1,k=0;zT{J9 h=Z3[J8[i]+k];q. a[p[mB=h&511;k=h>>9;}}publish:q qe;G Jf mk;zC=q zp x<1 pF z8>i||z5<i)zc 1;mh pY<my){Qj=q qD}zP pq mJ{Q7<Q7<G>>Zl(1);jA Zl[0]zy i)pm!Zl p3&&me<Qs p4 p=Xv(Zl zG);Zl. Kq();G m=p mp,a=0,b=0,Qq=0;z1<m mw{G lo=n,hi z3 j=i;j<m mR{Qb&v=V[mE[p[qS];lo=Z(lo,v. l);hi=Qw(hi,v. r)m2 i&&lo<=p[i-1])Qg;if(j+1<m&&hi>=p[j+1])Q0;G d=Z(j+1-i,m-j-1+i)m2 d>Qq)Qq=d,a=i,b=j+1;}mh Qq){Zl. emplace_back(p mS+a,p mS+b);p. erase(p mS+a,p mS+b);Zl zy Xv(p))mU{++parts;z2<m mR W0[j]={};Zc+=leaf(p,Qs qu}}Q3 Trim{G dropped=0;Q9 K3(zj){X z5<mi l||(Z5[x]&anc[y]). any()mL pq){jG{dropped+=erase_if(m1 suc,mA y){X K3(zO);});erase_if(m1 Xd,mA y){X K3(y,x);}qu}Q3 Sweep{X9 I=zR;Qd I BAD=p2 58,Zq=p2 61;G id[N],Zr[N],Xi,m,Qm[N],at[N],way[N],pa[N];I h[N],u[N],v[N],L[N],R[N],a[ms;Zu<N>Xd[N];Q9 edge(zj){X!Xd[mt&&!Xd[y][x];}I det(zj){X I(zm)*mi p-I(pG)*zl;}qg cycle(zj){qg J5,Jm;J(;x;x=pa[x])J5 zy x);J(;y;y=pa[y])Jm zy y);mK=0;Q5(J5 mp&&Jm mp&&J5 zG==Jm zG){t=J5 zG;J5. Kq();Jm. Kq();}J5 zy t)pm Jm mp){J5 zy Jm zG);Jm. Kq();}Q5(J5 mp>4){Q9 Zc=Q1;z1<G(J5 mp)&&!Zc;i++)ze=i+2;j<G(J5 mp)q8{m7 i&&j+1==G(J5 mp))Q0;G r=J5[i],s=J5[pJ!edge(r,s))Q0;if(h[r]-h[s]==det(r,s))J5. erase(J5 mS+qJ,J5 mS+j);Qn J5=qg(J5 mS+i,J5 mS+j+1);Zc=Qc;Qg;}m7 Zc)Qg;}X J5;}Q9 field(G omit,qg&Kj){m z3 q4<=Xi;i mT Zr[i]!=omit)h[id[++m]=Zr[mB=Zq;G q[N];jB if(h[id[mB==Zq){G b=0,t=0,Z0=id[i];q[t++]=Z0;h[Z0]=pa[Z0]=0;Q5(b<t){mf=q[b++];jK{G y=id[pJ!edge(zO))Q0;I hj=h[x]-det(zO)m2 h[y]==Zq)h[y]=hj,pa[y]=x,q[t++]=y;q6 h[y]!=hj){m7 omit)Kj=cycle(zO);m3}}}}zP Kf(){Xi=0;I o=0,p=0;jD{mf=Q8 zp z8==z5)p+=zl;}jD{
mf=Q8 m5;Xd[x]=anc[x]z4 j=i-1;j>=1;j--){G y=mE[pJ Xd[mt||mi r<=z8){Xd[mt=1;Xd[x]|=Xd[y];}mh z8==z5){o+=zm;p-=zl;Q0;}Zr[++Xi]=x;Qm[Xi]=i;L[Xi]=o;R[Xi]=p;}}Qa Wi(mg,mK,G z){Q9 Xm=j>=t;mC=j+G(Xm);I l=L[k]+(Xm?V[z]. o:0),r=R[k]+(Xm?0:V[z]. p)pE;m6 mF=(Qm[k]<z8||z5<Qm[k]||(Xm?Xd[z][x]:Xd[x][z]))?BAD:(m-j)*h[x]+l*zl+r*zm;}}Qa Z4(zr at[0]=i;mg=0;do{mf=q5,zk){I Xa=a[mt-u[x]-v[zx if(zD<Qr||(zD==Qr&&!at[y]))Qr=zD,Qf=y;}u[pw)u[at[y]]+=Qr,v[y]-=Qr;Qn zD-=Qr;}j=Qf;}Q5(q5);do{mf=way[j];q5=at[x];j=x;}Q5(j);}Q9 emit(G z,mK,mJ{Xo X8=Q8;G Je mk,ix0 mk,Z8 mk m2 z)X8. a[Qm[t]]=z;jK{if(a[q5]mF==BAD)m3 mf=id[q5];X8. a[Qm[j+(j>=t)]]=x;ix0[x]=j;Z8[x]=q5;}jD Je[X8 m5]=i;G cnt=0;J(;;){Q9 J4=Q1 pE;jJ if(ql>Je[y]){mC=Z8[y],b=ix0[y],c=ix0[x]m2!k||m6[b]+a[k][c]!=m6[c]+a[k][b])m3 Z2(X8. a[ql],X8. a[Je[y]]);Z2(ql,Je[y]);Z2(at[b],at[c]);Z2(ix0[x],ix0[y]);J4=Qc;}}m7 J4)Qg m2!(++cnt&7)&&zv}jD{mf=X8 zp ql!=i||i<z8||i>z5)m3 jC if(Je[y]>=i)m3}X8 qe;Qj=X8 qD mn}Q3 RankCut{G Z1[N],nodes,dive,ways,leaves;I zero,goal,Z7;Q9 Jv;Y Qs;Q9 check(Qd Xo&p){Q9 Jf mk;zq<=n q8{mf=p. qq m2 x<1 pF j<z8||j>z5)zc Qc;}mn}Qi Jx{G l[N],r[N],col[N],Je[N];I U[N],V0[N];Q9 Kb(zr mg=0;col[0]=i;do{mf=col[j],zk m8 l[x]<=y&&y<=r[x]){I Xa=a[mt-U[x]-V0[zx mh zD<Qr||(zD==Qr&&!col[y]))Qr=zD,Qf=y;mh Qr==Zq)m3 U[pw)U[col[y]]+=Qr,V0[y]-=Qr;q6 zD<Zq)zD-=Qr;}j=Qf;}Q5(col[j]);do{mC=way[j];col[j]=col[k];Je[col[qS=j;j=k;}Q5(j);mn}Q9 refresh(zj){G rem[2],s z3 i:{zO})if(mD>r[i])m3 q6 Je[i]<mD||Je[i]>r[qs{rem[s++]=i;col[Je[mB=0;}m0 q3<s;k++)m7 Kb(rem[k]))m3 zP penalties(mf,I*d)Qd{Km(d,m+1,Zq);d[ql]=0;Q9 Zc mk;J(;;){mg z3 pu&&d[k]<d[j])j=k m2!j)Qg;Zc[j]=Qc;m0 pu){m9=col[k]m2 mD<=j&&j<=r[i])d[k]=Z(d[k],d[j]+m6 mF-U[i]-V0[j]qu m0 k=1;k<=m;k mT k<l[x]||r[x]<k)d[k]=Zq;q6 d[k]<Zq)d[k]+=a[x qL-U[x]-V0[k]mL search(G Jl);};Q3 Price{ph style=2;G calls;I J1;Qi Arc{mf,y;I Xa=0;Q7<I>F;};Q7<Arc>edges;I J2,Wm,offset,peak,firstCheck;G sweeps,updates,V8;Qa Zv(Qd Jx&st){G p[N];Wj(st. Je,m+1,p)z4 r=0;r<=8;r++){Q9 J4=Q1;qt if(p[e. x]>p[e. y])Z2(p[e. x],p[e. y]),J4=Qc m2!J4){Xo z=Q8;jB z. a[Qm[p[mB]=id[i];
if(check(z)){z qe;Qj=z qD++V8;}X;}}}I Qe(Qd Jx&z){I c=zero+offset;jB c+=a[z. col[mB[i];X c mL moveTo(Jx&z,Arc&e,I lambda m8 Jv||qk==lambda)X;++updates;I Qr=lambda-qk;offset+=Qr;qk=lambda;z7:{e. x,e. y}){zb mF+=Qr*j;ps]);}Qr=-Qr;}m7 z. Kb(e. x)||!z. Kb(e. y)zN}J2=Qe(z);Zv(z)mL adjust(Jx&z,Arc&e){mf=e. zO=e. y;Qb slope=qY){X qi[x]+1-qi[y];}m2(!qk&&pg<=0)||pg==0)X;Qd I Jn=4000000000LL;I K2=qk,Zx=J2;Qb test=qY I l){moveTo(z,e,l)m2 J2>Zx)Zx=J2,K2=l;}m2 pg<0)test(0)m2 pg<=0)X;I l=qk,b=J2;G p=pg z4 q3<6&&pg>0&&qk<Jn;k++mI s=qi[x],t=qi[y];I Kk=a[x][t]+a[y][s]-a[x][s]-a[y][t];l=qk;b=J2;p=pg;test(zK,l+Qw(1LL,(Kk+s-t)/(2*(s-t)))));}m0 q3<8&&pg<0&&qk>l+1;k++){I r=qk,b1=J2;G q=pg;I t=X4((b1-q*r-b+p*l+(p-q)/2)/(p-q),l+1,r-1);test(t)m2 pg>0){l=t;b=J2;p=pg;test(r);}}test(K2)mL pass(Jx&z,Arc&e,Q9 Kd){mf=e. zO=e. y,k=Kd?y:x;if(qi[x]+1==qi[y])X;if(qi[x]<qi[y]&&pc[qi[y]-1]==pc[qi[x]])X;I d[N],Vd[N]m2 style==2)z. penalties(k,d);Qn m0 s=1;s<=m;s++)d[s]=(s<z. l[k]||s>z. r[k])?Zq:a[k][s]-z. U[k]-z. V0[s];I w=Zq;Q9 Xs=Q1;z1<=m;i++){mg=Kd?m-i:i;I f=Kd?pc[j]:-pc[pJ i)w=Z(w,f+d[j+G(Kd)]);Vd[j]=(Kd?1:-1)*Z(4000000000LL,w-f);Xs|=Vd[j]!=0;}m7 Xs)X;z2<=m q8 pc[j]+=Vd[j]z4 i:{zO}){zb mF+=i==x?Vd[j]:-Vd[j-1];ps]qu m7 z. Kb(x)||!z. Kb(y)zN}I previous=J2;J2=Qe(z)m2 J2<previous zN}Zv(z);++calls mL V7(Jx&z){J1=J2;qt{pc. resize(m+1);z2<=m q8 pc[j]=qk*j;}m7 style)X;m0 p=0;p<10;p++){I b=J2;J(Qb&e:edges m8 Jv||calls>=240||md||pZ||my<=J2)X;pass(z,e,!(p&1));mh p%2&&J2==b&&p>=5)X;}}Qa pq Jx&z,G J6){jB ze:V[id[mB mV)if(Z1[j])edges zy{i,Z1[j]});Wm=peak=J2=Qe(z);Zv(z);firstCheck=my;m0 q3<J6;k++){I J1=J2;++sweeps;J(Qb&e:edges m8 Jv||updates>2048||md||my==J2||pZ)X;adjust(z,e);mh J2<=J1)X;}}}Qa Jx::search(G Jl){X9 Q3 Price;if(Jv||pZ)X;if(Jl>288||md zN}dive=Qw(dive,Jl);++nodes;I lb=Qe(*this),bestCut=-qU lb>=my||lb>goal)X;mf=0,y=0;Q9 bad=Q1;qt{m9=e. x,j=e. y;if(mD>=r[j])X;I Xw=Qw(0LL,pc[qE-1]-pc[r[mB);G Wu=Je[i]+1-Je[j];lb+=Xw;I Xt=Wu>0?(I(1)<<55)+(qk+1)*Wu:pc[Je[j]-1]-pc[Je[mB-Xw;if(Xt>bestCut&&Xt>0)bestCut=Xt,x=i,y=j,bad=Wu>0;mh lb>=my||lb>goal)X m2!bad||Jl<6)Zv(*this)m2 pZ||lb>=my||!x)X;qC=ql,b=Je[y],z=x,t=0;Q9 Kn=Qc;if(bad){t=(a+b)/2;if(t<l[x])t=l[x];Kn=(t-b>=a-t)mU{G f=Z(r[x],b-1)-a,g=b-Qw(l[y],qK)m2 f>=g){z=x;t=a+(f+1)/2;Kn=Q1 mU{z=y;t=b-g/2;Kn=Qc;}}m0 pass=0;pass<2;pass++p4 w=make_unique<Jx>(*this)m2 Kn^pass)w->r[z]=Z(r[z],t-1);
Qn w->l[z]=Qw(l[z],t);w->l[y]=Qw(w->l[y],w->l[x]+1);w->r[x]=Z(w->r[x],w->r[y]-1);++ways;if(w->refresh(zO))w->search(Jl+1)m2 Jv||pZ)X;}}Qa pq Y Ka,I cutoff){Qs=Ka;goal=cutoff;Qb z=make_unique<Jx>();jK{z->col[j]=q5;z->Je[q5]=j;Z1[id[qS=j;}zero=my;jB{z->U[i]=u[i];z->V0[i]=v[i];mf=id[i];z->mD=pC+m+1,z8)-Qm);z->r[i]=pB+m+1,z5)-Qm)-1;zero-=a[Z1[mE[Qm[mB]][i];}Price::pq*z,6)m2!Jv&&my>goal&&me<Qs)Price::V7(*z);Qn X;Z7=Price::J2;z->search(0);}}Q3 Lattice{ph CAP=32,K=8;Qp I F=1000000000000000LL,Zg=4LL<<60;G z[K],r,full,Jy,ncut;G Qu;G Qx[N],Z8[N],marker[N],Ko[N],old[N];I Jc,pr[N][CAP],nodes;Y Ka;Q9 Xb=Q1;Qi We{G n,to[K],item[K];I J0[K];Qa add(G dest,m9,I c){to[n]=dest;item[n]=i;J0[n++]=c;}};Q7<We>K4;Q7<I>Xl,w[CAP],tail[CAP],Xs;Q4 I*plane(G q){X Xl. data()+size_t(mz J9(q/Qu))*Qu+q%Qu)*Qu qH I*Wi(G q){K0 I tmp[N];I*a=plane(q),*b=Xs. data()+q/Qu*Qu;jB tmp[i]=Z(F,m6+b[qs;X tmp;}Q9 find(G Jl,G J6){qg fail;if(field(0,fail)){r=Jl;mn mh Jl==J6||me>=Ka)m3 m0 x:fail){mC=1;Q5(Zr[k]!=x)k++;Z2(Zr[k],Zr[Xi]);--Xi;zY=find(Jl+1,J6);++Xi;Z2(Zr[k],Zr[Xi]zd ok){z[Jl]=x;mn mh me>=Ka)m3}m3}Qa setup(){full=(1<<r)-1;Qu=m+1;Jy=(full+1)*Qu;K4. resize(Jy);Xl. assign(size_t(r+1)*Qu*Qu,2*F);Xs. assign(Jy,2*F);jB Z8[id[mB=i;z9<r;t++)marker[z[t]]=1<<t;zg<=full;s++){I prefix=0,suffix z3 d=0;d<r;d mT s>>d&1)prefix+=V[z[d]]. o;Qn suffix+=V[z[d]]. p pE;zY=Qc;m0 d=0;d<r;d mT(s>>d&1)?Xd[z[d]][x]:Xd[x][z[d]])ok=Q1;if(ok)Xs[s*Qu+i]=prefix*zl+suffix*zm;}m0 q3<=m;k++mI q=s*Qu+k,j=mz J9(s))+k+qU j>Xi)Q0;m0 d=0;d<r;d++)m7(s>>d&1)){mf=z[d];zY=z8<=Qm[j]&&Qm[j]<=z5;z1<r&&ok;i++)m7(s>>i&1)&&Xd[x][z[mB)ok=Q1;if(ok)K4[q]. add(q+Qu*(1<<d),d,(L[j]+prefix)*zl+R[j]*zm);mh k==m)Q0 m2!(s&(s+1))){I*b=plane(q)pE m2 z8<=Qm[j]&&Qm[j]<=z5)b[i]=(m-k-1)*h[x]+L[j]*zl+R[j]*zm;}}}}Jc=my;G q z3 j=1;j<=Xi q8{mf=Zr[pJ!marker[x]){I c=Wi(q)[Z8[x]]m2 c==F)qv;}Jc-=c;Qx[j]=-1;q++mU{G d=mj J9(marker[x]));Qx[j]=d;We&t=K4[q];G u=0;Q5(u<t. n&&t. item[u]!=d)u++m2 u>=t. n)qv;}Jc-=t. J0[u];q=t. to[u];}mh q!=Jy-1)Xb=Qc;Km(old,m+1,-1)mL gauge(){I d=v[1];jK v[j]-=d,u[j]+=d;}I Wc(mI q=0,k=0;I Js=Jc;zq<=Xi;j++mI d=Qx[pJ d<0){Ko[++k]=q++;Q0;}Qb&g=K4[q];m9=0;Q5(i<g. n&&g. item[i]!=d)++i;qp>=g. n)qv 0;}Js+=g. J0[i];q=g. to[i];mh q!=Jy-1||k!=m)qv 0;}G Vd[N],J4=0;jK if(old[j]!=Ko[j]){old[j]=Ko[j];I*b=Wi(Ko[j]);v[j]=Zg;Vd[J4++]=q5?q5:j;q5=0;jB m6 mF=b[i],v[j]=Z(v[j],b[i]-u[qs;}z1<J4;i++)Z4(Vd[qs;gauge();Xo Zy=Q8;k=0;
zq<=Xi;j++m8 Qx[j]>=0)pM[qS=z[Qx[qS;Qn{k++;pM[qS=id[at[k]];Js+=a[at[k]qL;}}Q9 Jf mk,ok=Qc;zq<=n q8{mf=Zy. qq;ok&=!Jf[x]&&z8<=j&&j<=z5;jC ok&=Jf[y];Jf[x]=Qc;mh ok){Zy qe m2 Zy. c!=Js)qv Js;mh Zy. c<my){Qj=Zy;retain(qu q6 Js<my)Xb=Qc;X Js mL cut(mI d=ncut++;w[d]. resize(Jy);pO. assign(Jy,Zg);pO zG=0;pr[0][d]=Jc;jB pr[0][d]+=u[i]z4 q=Jy-2;q>=0;q--){I Qq=Zg;if(q%Qu!=m){I*b=plane(q),*z=Xs. data()+q/Qu*Qu;I t=Zg;jB t=Z(t,Z(F,b[i]+z[qs-u[qs;w[d][q]=t;if(pO[q+1]<Zg)Qq=t+pO[q+1];}We&g=K4[q];z2<g. n q8 Qq=Z(Qq,g. J0[j]+pO[g. to[qS);pO[q]=Qq;}}Q9 uncovered(G q,G K1 m8(++nodes&1023)==0&&(me>=Ka||nodes>5000000)){Xb=Qc;m3 mh q==Jy-1)mn Qb&g=K4[q];Qi Child{I Xa;mC,Qf;};Child opts[K+1];G k0 z3 i=(q%Qu<m?-1:0);i<g. n;i++mI to=i<0?q+1:g. to[i]m2 tail[0][to]==Zg)Q0;I mx=-Zg;m0 d=ncut-1;d>=0;d--){I z=qQ[qs+pO[to];mx=Qw(mx,z)m2 mx>=my)Qg;mh mx>=my)Q0;G Je=k0++pm Je&&mx<opts[Je-1]. Xa)opts[Je]=opts[Je-1],--Je;opts[Je]={mx,i,to};}z2<k0 q8{m9=opts[j]. k;Qx[K1+1]=i<0?-1:g. item[i]z4 d=0;d<ncut;d++)pr[K1+1][d]=qQ[qs m2 uncovered(opts[j]. Qf,K1+1))mn if(Xb)m3}m3}Q9 refit(){mf[N];Zu<N>Zc;jB{x[i]=id[at[mB;m0 k=1;k<i;k mT Xd[x[k]][x[mB)m3}Qi Row{I f[2];G via[2];};Q7<Row>v(Jy);v zG. f[0]=0;v zG. f[1]=Zg;m0 X7=Jy-2;X7>=0;X7--){mC=X7%Qu;Qb&Z1=v[X7]pU&g=K4[X7]pU pay=qY m9){X Z(F,plane(X7)[at[mB+Xs[X7/Qu*Qu+at[mB);}z4 a=0;a<2;a++){Z1. f[a]=Zg;Z1. via[a]=-3;if(a&&(k==0||k==m))Q0;Qb offer=qY I sum,G op m8 sum<Z1. f[a])Z1. f[a]=sum,Z1. via[a]=op;}m2 k<m){offer(v[X7+1]. f[0]+pay(a?k:k+1),-1)m2!a&&k+1<m&&!Xd[x[k+2]][x[k+mH)offer(v[X7+1]. f[1]+pay(k+2),-2);}m0 h=0;h<g. n;h++)offer(v[g. to[h]]. f[a]+g. J0[h],h);}}I c=v[0]. f[0]m2 c>=Zg/2||Jc+c>=my)m3 G X7=0,a=0,k=0;Xo Zy=Q8;G p[N]z4 t=1;t<=Xi;t++mI h=v[X7]. via[a]m2 h==-3)m3 if(h<0){p[t]=-1;pM[t]]=x[h==-2?k+2:a?k:k+1];a=h==-2;X7++;k++mU{Qb&g=K4[X7];p[t]=g. item[h];pM[t]]=z[p[t]];X7=g. to[h];}mh X7!=Jy-1||a)m3 za=1;t<=n;t++mI b=Zy. a[t]m2 Zc[b]||t<V[b]. l||t>V[b]. r)m3 m0 y:V[b]qn)m7 Zc[y])m3 Zc[b]=Qc;}Zy qe m2 Zy. c!=Jc+c)m3 Qj=Zy qD Wj(p+1,Xi,Qx+1);zP pq mJ{Ka=Qs;zY=Q1;G saved[N],oldn=Xi,Vc=0;Wj(Zr,Xi+1,saved);qg fail;Q5(Vc<=K&&!field(0,fail)){Vc++z4 x:fail){m9=1;Q5(i<=Xi&&Zr[i]!=x)++i;qp<=Xi)Zr[i]=Zr[Xi--];}}Xi=oldn;Wj(saved,Xi+1,Zr)m2 Vc>K)X;z7=Qw(2,Vc);i<=K&&!ok;i++)ok=find(0,i)m2!ok||!r||!m||md)X;setup()pm me<Qs&&!Xb){Wc(zd Qk||Xb||md||ncut>=CAP)Qg;if(refit()m8 Qk)Qg;Q0;}cut(zd!uncovered(0,0))Qg;}qO(Xs);qO(Xl);Q7<We>(). Z2(K4);
z1<ncut;i++)qO(w[qs,qO(tail[qs;}}Qa pq mJ{Kf(zd!Xi)X;qg Kj;G z=0 m2!field(0,Kj)){m0 x:Kj)if(field(x,Kj)){z=x;Qg;}m7 z){Lattice::pq Qs);X;}}G l=Xi+1,r=l;if(z){l=pC+Xi+1,V[z]. l)-Qm);r=pB+Xi+1,V[z]. r)-Qm)-1;}Km(u,m+1,0);Km(v,m+1,0);Km(at,m+1,0);jK Wi(j,l,z);jB{Z4(i)m2 me>Qs)X;}za=l;t<=r;t++m8 me>Qs)X;if(t!=l){I Zo=v[1];jB{u[i]+=Zo;v[i]-=Zo;}mg=t-1,free=q5;q5=0;Wi(j,t,z);v[j]=Zq;jB v[j]=Z(v[j],m6 mF-u[qs;Z4(free);}zY=emit(z,t,Qs)m2 ok&&Qk)X m2!z&&!ok&&me<Qs)RankCut::pq Xr*.32,B qu}Q3 Absorb{Qi Lane{G p[N],o[N],Xw[N],m;};Lane a[2];G V4[N];J9 char path[ms[2];Y W9[ms[2];Y join(Qd Xo&Jt,Zu<N>tag,Xo&result){a[0]. m=a[1]. m=0;jD{mf=Jt m5,u=tag[x];Lane&r=a[u];mC=V4[x]=++r. m;r. p[k]=x;r. o[k]=r. o[zS+zm;G z=0;jC if(tag[y]!=u)z=Qw(z,V4[y]);r. Xw[k]=z;}Y c=Jt. g*Wy,d=Jt. g*.000002;G m=a[0]. m,h=a[1]. m;W9[0][0][0]=W9[0][0][1]=0.;z1<=m;i++)ze=!i;j<=h q8{zn=0;u<2;u++p4&r=a[u];mC=u?j:i,b=u?i:j,x=r. p[k]pU&Qq=W9[ma[u];Qq=-1.e80 m2!k||r. Xw[k]>b||z8>i+j||z5<i+j)Q0;G y=i-!u,z=j-u;Qb alt=mA t p4 e=E[a[t]. p[t?z:y]][x];X W9[y][z][t]+e. g-d*e. e;};Y v=alt(0),w=alt(1);path[ma[u]=w>v;Qq=Qw(v,w)-c*zl*(a[0]. o[y]+a[1]. o[z]qu G s=W9[m][h][1]>W9[m][h][0];Y gain=W9[m][h][s]-(Jt. g-Q-d*Jt. e-c*(Jt. c-Cbase)zd gain>1.e-4){z7=n;i;i--p4 v=path[m][h][s];result m5=a[s]. p[s?h--:m--];s=v;}result qe;}X gain mL Zd(){m7 Qk||Qq. g<=0||n<2)X;Xo p;zh<=n&&me<Xr+.105;i++)m0 q3<2;k++){Zu<N>t m2!k){t qd;m0 x:mv Xd)t qo(x)z4 x:mv suc)t qo(x)mU{t qo(Qq m5);t qo(Qq. a[i%qR]);mh join(Qq,t,p)>.0001&&p. c<=B&&p qr>J3+1.e-14)Qq=p,J3=p qr;}}}G main(){zH;my=p2 62;W7(0.)m2 n>1){z1<65536 mw logt[i]=log((i+.5)/65536.);z1<8&&(!Qk||i<2)mw W7(qj*.25)pt{Density::compute();W7(0.,Qc)pt Sweep::pq Xr*.32)pt{Qj=Q8;tiled(Xr*.8);}m7 Qk)Frame::Xj(Xr*.81)pt Peel::pq Xr*.26)pt Fray::find(Xr*.68);}Qj=Q8;X5(zd!Qk)anneal(me,Xr,Qc)m2 Qk&&me+.002<Xr){Trim::pq);zE;lists(Q+n*85000.);Y fr=.09;initSpan();Y Wo=me;anneal(Wo,Wo+(Xr-Wo)*fr,Q1);chained(Xr);}}Stitch::Zd();Absorb::Zd()pU&res=Qk?Qq:Q8;jA printf("%d%c",res m5," \n"[i==n]);}
