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
#define Q9 void
#define Qa bool
#define Qb auto
#define Qc true
#define Qd const
#define Qe value
#define Qf next
#define Qg break
#define Qh feasible
#define Qi cur
#define Qk struct
#define Qm slot
#define Qn else
#define Qo pivot
#define Qp best
#define Qq constexpr
#define Qr delta
#define Qs end
#define Qu width
#define Qv choices
#define Qw max
#define Qx bestVal
#define Qy original
#define Qz mandatory
#define J0 size
#define J1 cost
#define J2 before
#define J3 lower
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
#define Ji sizeof
#define Jj states
#define Jk release
#define Jl bits
#define Jm depth
#define Jn right
#define Jo cap
#define Jq active
#define Jr prev
#define Js total
#define Jt base
#define Ju hash
#define Jv timeout
#define Jw backwards
#define Jx State
#define Jy nstate
#define Jz reset
#define X1 second
#define X2 last
#define X3 live
#define X4 weak
#define X5 clamp
#define X6 stamp
#define X7 state
#define X8 trial
#define X9 using
#define Xa val
#define Xb halted
#define Xc memcpy
#define Xd pre
#define Xe rank
#define Xf LIMIT
#define Xg Recourse
#define Xh alternate
#define Xi Plan
#define Xj arcHistory
#define Xk finish
#define Xl num
#define Xm rescue
#define Xn scanned
#define Xo weight
#define Xp after
#define Xq ready
#define Xr pick
#define Xs Group
#define Xt change
#define Xu desc
#define Xv key
#define Xw memset
#define Xx move
#define Xy need
#define Xz owner
#define Z0 paid
#define Z1 parent
#define Z2 root
#define Z3 row
#define Z4 swap
#define Z5 trace
#define Z6 augment
#define Z8 first
#define Z9 index
#define Zb tryIt
#define Zc cursor
#define Zd done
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
#define Kk Move
#define Kl cross
#define Km degree
#define Kn fill_n
#define Ko lowFirst
#define Kp mode
#define Kq otherPivot
#define Kr pop_back
#define Ks rescueMode
#define Kt span
#define Ku table
#define Kv target
#define Kw token
#define Kx used
#define Kz out
#define W0 Pend
#define W1 cand
#define W2 fill
#define W3 goal
#define W4 invB
#define W5 oldW
#define W6 pool
#define W8 Learn
#define W9 construct
#define Wb score
#define Wc seed0
#define Wd share
#define We solve
#define Wf Edge
#define Wg Node
#define Wh attempt
#define Wi band
#define Wj beam
#define Wk column
#define Wl copy_n
#define Wn groups
#define Wo initial
#define Wp length
#define Wq now
#define Wr pref
#define Ws radius
#define Wt task
#define Wu accepted
#define Wv diff
#define Wx float
#define Wy heap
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
#define jG for(int y:V[x]. suc)
#define jH for(int x=1;x<=n;++x)
#define jI for(int i=0;i<q;i++)
#define jJ for(int j=1;j<=n;++j)
#define jK for(int j=1;j<=m;j++)
#define jL for(int j=0;j<q;j++)
#define m0 J(G
#define m1 V[x].
#define m2 ;if(
#define m3 X Q1;
#define m4 Qi. a
#define m5 . a[i]
#define m6 if(!
#define m7 a[i]
#define m8 ){if(
#define m9 G i
#define ma cpu()
#define mb i][j]
#define md __builtin_ctzll(
#define me V[y].
#define mf G x
#define mg G j
#define mh }if(
#define mi __builtin_ctz(
#define mj Qi.
#define mk [N]={}
#define mm X Qc;
#define mo . J0()
#define mp dc=ll(po[d]-po[b])*(pp[b]-pp[a])-ll(po[b
#define mq N][N]
#define ms x][y]
#define mt V[i].
#define mv ;++i)
#define mw Q8. c
#define my __builtin_popcount(
#define mz l[i]
#define mA [&](G
#define mB >=Qs)X
#define mC G k
#define mD i]]
#define mE Q8. a
#define mF [j]
#define mG G t
#define mH ++)if(
#define mI ){G
#define mK 1]]
#define mL Y Qs)
#define mM ;}Q9
#define mN rng()
#define mO -Ledger::S/2
#define mQ p0)<<1)|((e3>e2)&(p1>p0))|((e1>e0)&(p1<=p0)
#define mR Xy[i]. has(j)){Xy[i]. set(j);succ[j][cnt[j]++]
#define mS ;++j)
#define mT . begin()
#define mU ;}Qn
#define mV .000002*
#define mW . suc
#define mY i=1;i
#define mZ Z0>=0)h-=Ledger::toll[Z0]*Q2;if(h>X1-K3)audit
#define q0 beta*Qw(-250000,Z(0,X4))-coeff*dc+temp*jitter()
#define q2 {G h=Z(3,(t-1)/5);K6(a,a+h,a+t,greater<G
#define q3 if(i
#define q4 [j][u]
#define q5 ;j++)
#define q6 . Qe()
#define q7 . assess()
#define q8 G(op[k]))*G(a>>32)-ll(G(a))*G(op[k]>>32
#define q9 ){W2(Z3+l,Z3+p+1,neg)
#define qb at[j]
#define qc Qn if(
#define qd Je(b,i,s,j)
#define qe u. b=u. c=
#define qf ][u]
#define qg G a,G b,G
#define qh . set(i)
#define qi po[a])*(pp[d]-pp[b]
#define qj l[j]
#define qk Q7<G>
#define qm z. Je
#define qn uni()
#define qo e. Xa
#define qp Je[x]
#define qq . clear()
#define qr . Xd
#define qs . set
#define qt );}}
#define qu a[j]
#define qv Qi=Qp;Jz()
#define qw i])
#define qx J(Qb&e:edges)
#define qy {Xb=Qc;X
#define qA q. a+q. d-q.
#define qC 1;u<=Qs;++u)Zb(Qo
#define qD . has
#define qE n+1
#define qF [4][N]
#define qG G a
#define qH ;retain();
#define qI }}Q3
#define qJ i+1
#define qK f. Xx.
#define qL ][k]
#define qM <=n;++
#define qN ;}Q4
#define qO )Q0;G
#define qP ix[j]
#define qQ a+1
#define qR V[j].
#define qS Ledger::
#define qT Q7<I>(). Z4
#define qU }[[gnu::always_inline]]Q4 Q9
#define qV pr[K1][d]+(i<0?w[d][q]:g. J1
#define qW j]]
#define qX [N];G
#define qY Qg;Qa bad=Q1;if
#define qZ 1;if(
#define z1 m0 i=0;i
#define z2 m0 j=0;j
#define z3 =0;m0
#define z4 m1 r
#define z5 ;m0
#define z6 m4[mD=W[m4[mD[m4[i+mK;
#define z7 m0 i
#define z8 ma>=Qs)m3
#define z9 m1 l
#define za m0 t
#define zb )m2
#define zc {z. col[qm[mD=0;z. U[i]=Zq;m0 j=z. mz;j<=z. r
#define zd m0 j
#define ze n/8 mS m0 k=1;k<256;++k){m9=j*8+mi k);Ku[j][k]=Ku[j][k&(k-1)]+(i<=n?op[i]:0);}
#define zf m3 jC m6 Jf[y])m3 Jf[x]=
#define zg m0 mY
#define zh m0 s=0;s
#define zi m0 k=0;k
#define zj Km[i];++k){mg=Kv[i qL m2 Jf[j]==X6)Q0
#define zk m1 p
#define zl m1 o
#define zm (mf,G y)
#define zn Qf=0;I Qr=Zq;Jf[j]=Qc;m0 y=1;y<=m;y++)m6 Jf[y]
#define zo m0 u
#define zp [p[a+mK
#define zq m5 m2
#define zr m0 j=1;j
#define zs z. U[i]=Z(z. U[i],m7 mF-z. V0[j
#define zt m9){I d[N];Kn(d,m+1,Zq);Qa Jf mk;
#define zu [p[a]][p[b+mK
#define zv . a[z];Q5(f){G y=z*64+md f);f&=f
#define zw x=0;x qM x)m0 y=0;y qM y)W[ms
#define zx 0||Xn-X6>=250000){Wq=ma;X6=Xn
#define zy y]m2 Xa<d[y])d[y]=Xa,way[y]=j;
#define zz q6>Qx+1.e-14)Qp
#define zA +K1(k,j,t,i,s))
#define zB &&ma
#define zC ](m9){X
#define zD . push_back(
#define zE z. Jb
#define zF r. Qo
#define zG jA{mf
#define zH d[y]
#define zI Q7<ll>
#define zJ G*p=m4
#define zK . back()
#define zL read()
#define zM ;Y p0=Qw(e0,e1),p1=Qw(e2,e3);
#define zN Z2. Jb qh;Z2. Ju^=Kw[i];
#define zO Z(Jo
#define zP K1(k,i,s,j,t)
#define zQ =follow[t];u<=Qs;u=follow[u])Zb(Qo
#define zR 0;t<k[i];t++){mg=m7[t]m2
#define zS +rho*e,-debt*Q2,debt*Q2)
#define zT ){Jv=Qc;X;
#define zU x,y
#define zV mm}Q9
#define zW mI r=h+D*b+s*w+t,k=Qm[b
#define zX long long
#define zY k-1]
#define zZ ix[y]
#define p2 i>=0;--i)
#define p3 i;j++mI w=qj+1,h=off[mb
#define p4 i-1
#define p5 ht[u]
#define p6 [gnu::vector_size(16)]]
#define p7 Z3[g]. X2
#define p8 Qa ok
#define p9 =1;u<=d[i];++u){G y=x[i qf
#define pb 1LL<<
#define pc . empty()
#define pd ){Qb
#define pe {bad=Qc;Qg;mh bad)Qg;Zb(
#define pf z. Zj;h>=0;h=X3[h]. Qf
#define pg z*4);memmove(p+a+z+1,p
#define ph tab[h]
#define pi mj g
#define pj me o
#define pk j]m2
#define pl i;--i){G z=links[i][h]
#define pm free[q]
#define pn e. F
#define pq d<=Qs;++d m8
#define ps Ze(Xy[v]))y. Xq qs(v);
#define pt slope()
#define pu Qq G
#define pv Qm[idx]
#define pw side>0
#define pz Jo)Qg;G Qs=Z
#define pA ;Q5(
#define pB tab[id]
#define pC run(
#define pD qg c,G d,mf,G y,G z,mG
#define pE m2!Qh)
#define pF k=1;k<=m;k++)m6 Zd[k]
#define pG if(good[ms)a[t++]=W[ms-
#define pH i]+=Qr;m0 y=1;y<=m;y++m8 Jf[y]
#define pI [p[b]][p[d+mK
#define pJ Qw(0,
#define pK G(upper_bound(Qm+1,Qm
#define pL G(lower_bound(Qm+1,Qm
#define pM Cup::
#define pN ;jB{mf=id[i]
#define pO ||x>n||Jf[x]||
#define pP z. a[++t]=p
#define pQ q7 m2
#define pR m0 z=0;z
#define pS list[idx
#define pT j]=i;mm}
#define pU i]={};
#define pV Zy. a[Qm
#define pW Zr qD
#define pX tail[d]
#define pY U(1)<<
#define pZ reroute.
#define JA ;Qb
#define JB v[i]
#define JC suf[(qJ)*W+lim-s-v]
#define JD o[x]*p[y]-o[y]*p[x];
#define JE apply(
X9 Q3 std;X9 ll=zX;pu N=508;Y Xf=4.52;Q4 Y ma{X clock()*(1./CLOCKS_PER_SEC);}Q3 Input{char buf[1<<16];mf=0,y=0;Q4 G Qf(m8 x>=y){x=0;y=(G)fread(buf,1,Ji buf,stdin)m2!y)X 0;}X buf[x++];}ll read(Qa f=Q1){G c=Qf()pA c<=32&&c)c=Qf();ll a=0;Q5(c>='0'&&c<='9'){a=a*10+c-'0';c=Qf();mh f){mC=1000;a*=k;if(c=='.'){c=Qf()pA c>='0'&&c<='9'){k/=10;a+=k*(c-'0');c=Qf(qt}X a;}}Zp seed=14536031621304249141ULL;Q4 uint32_t mN{seed^=seed<<7;seed^=seed>>9;X(uint32_t)seed qN G Xr(G n){X G((Zp(mN)*n)>>32)qN Y qn{X(mN+.5)*0x1p-32;}Qk Wf{G g,e;};Q4 Wf operator+(Wf a,Wf b){X{a. g+b. g,a. e+b. e}qN Wf operator-(Wf a,Wf b){X{a. g-b. g,a. e-b. e};}Qk Wg{G l,r,o,p;qk Xd,suc;};G n,m;ll B,Cbase;Y W4;Wg V qX Q;Wf E[mq;G K2[N],nt;Zu<N>anc[N],Xu qX dl[N];Qk Xi{qG mk;ll c=0;G g=0,e=0;Q9 assess(){c=Cbase;g=Q;e=0;ll o=0;zG=m7;c+=o*zk;o+=zl;Wf s=E[a[i-mK[x];g+=s. g;e+=s. e;}}Y Qe()Qd{X(g==0&&n>1?-60.:log((Y)Qw(g,1)))-c*W4-mV e;}}Qi,Qp,Q8;Y Qx=-1e60;Qa Qh=Q1;Q9 zL{X9 Input::read;n=zL;ll L=zL;B=zL;W4=1./B;jA{Q+=read(1);Wg&h=V[i];h. o=zL;h. p=zL;Cbase+=L*h. p+zL*h. o;}jA jJ E[mb. g=read(1);jA jJ E[mb. e=read(1);m=zL z5 mY<=m mv{G u=zL,v=zL;V[u]mW zD v);V[v]qr zD u);}G cnt[N];jA{mt l=zL;mt r=read(zb!(cnt[i]=(G)mt Xd mo))K2[nt++]=i;}z1<n mv{mf=K2[i];z9=Qw(z9,1+(G)anc[x]. Q6());jG{me l=Qw(me l,z9+1);anc[y]|=anc[x];anc[y][x]=Qc m2!--cnt[y])K2[nt++]=y;}}z7=n-1;p2{mf=K2[i];z4=Z(z4,n-(G)Xu[x]. Q6());jC{me r=Z(me r,z4-1);Xu[y]|=Xu[x];Xu[y][x]=Qc;}++dl[z4];qI Stitch{pu K=32;G h[K][N],r;Q9 save(){Wl(Qp. qQ,n,h[r++%K]+1);}Qk Jx{Zu<N>b;G Xv,o,l,u;};Qk Cell{Y v;mf;};G link[N][K*K];Q9 Xk(){m6 Qh||n<2||Qp. g<1||r<2)X;G m=Z(r,K),w=1;Jx p[K]{},s[2][K]{};Cell a[2][K*K];a[0][0]={0.,0};s[0][0]. u=1;Y c=Qp. g*W4,e=Qp. g*.000002;za=1;t<=n;t++){m6(t&63)zB>Xf+.08)X;Jx*old=s[1-(t&1)],*Qf=s[t&1];Cell*f=a[1-(t&1)],*g=a[t&1];G Q6=0,len=0;z1<m;i++){mf=h[i][t]JA&v=p[i];v. b[x]=1;v. o+=zl;v. Xv^=x+x*x*512;mg=0;Q5(j<Q6&&(Qf[j]. Xv!=v. Xv||Qf[j]. b!=v. b))++j;if(j<Q6)Q0;v. l=len;m0 b=0;b<w;b++pd&z=old[b];G y=z. Xv^v. Xv,k=y&511 m2!k||k>n||y!=k+k*k*512)Q0;Qb q=z. b;q[k]=qZ q!=v. b)Q0;Y K2=-1.e100;G at=-1;zd=z. l;j<z. u q5{Qb u=E[f[j]. x qL;Y d=f[j]. v+u. g-e*u. e;if(d>K2)K2=d,at=j;}link[t][len]=(at<<9)|k;g[len++]={K2-c*(ll(z. o)*V[k]. p),k};}v. u=len;Qf[Q6++]=v;}w=Q6;
}Qb&z=s[n&1][0]JA*f=a[n&1];mf=z. l;z7=x+1;i<z. u;i mH f[i]. v>f[x]. v)x=i;Xi Kz=Qp;z7=n;i;i--){mC=link[i][x];Kz m5=k&511;x=k>>9;}Kz pQ Kz. c<=B&&Kz zz=Kz,Qx=Kz q6;}}Q9 retain(m8 mj c<mw)Q8=Qi;if(mj c<=B){Y v=mj Qe(zb v>Qx){Qh=Qc;Qp=Qi;Qx=v;Stitch::save(qt}Q3 Density{Qk Arc{G u,rev;ll flow;};Qk Cut{Q7<Arc>adj[N+2];G lev[N+2],Je[N+2],q[N+2];K0 pu S=0,T=N;Q9 add(mf,G y,ll Jo){adj[x]zD{y,G(adj[y]mo),Jo});adj[y]zD{x,G(adj[x]mo)-1,0});}Qa bfs(){Xw(lev,0,Ji lev);lev[0]=1;q[0]=0;G h=0,t=1;Q5(h<t){mf=q[h++];J(Qb&a:adj[x])if(a. flow>0&&!lev[a. u])lev[a. u]=lev[x]+1,q[t++]=a. u;}X lev[T];}ll push(mf,ll Jo m8 x==T)X Jo;m0&k=qp;k<(G)adj[x]mo;++k){Arc&a=adj[x qL m2 a. flow>0&&lev[a. u]==lev[x]+1){ll z=push(a. u,zO,a. flow)zb z>0){a. flow-=z;adj[a. u][a. rev]. flow+=z;X z;}}}lev[x]=0;X 0 mM pC){Q5(bfs()){Xw(Je,0,Ji Je)pA push(S,pb 60)>0){}}}};Cut net;G Vi[N],version;Y pr[N];Q9 split(Qd qk&s){ll O=0,P=0;++version;m0 x:s)O+=zl,P+=zk,Vi[x]=version,net. adj[x]qq m2 s mo>1){net. adj[0]qq;net. adj[N]qq;m0 x:s){ll z=zk*O-zl*P;if(z>0)net. add(0,x,z);qc z<0)net. add(x,N,-z);jC if(Vi[y]==version)net. add(zU,pb 58);}net. pC);qk a,b;m0 x:s)(net. lev[x]?a:b)zD x)m2!a pc&&!b pc){split(a);split(b);X;}}Y f=5.*P/(O+5.*P)z5 x:s)pr[x]=f mM compute(){qk Zr(n);iota(Zr mT,Zr. Qs(),1);split(Zr);}}Qa tile(G l,G r,mL{mC=r-l+qZ k<2||k>20)m3 G id mk,pr[21]={},ok[21]={};qG[21];z1<k mv{mf=m4[l+i];m7=x;id[x]=1<<i;}z1<k mv{mf=m7;jC pr[i]|=id[y];z2<k mS if(l+j>=z9&&l+j<=z4)ok[j]|=1<<i;}Qd G L=1<<k;Qq ll inf=pb 61;K0 ll f[1<<20];K0 G poff[1<<20];K0 J9 char from[1<<20];W2(f+1,f+L,inf);f[0]=0;poff[0]z3 s=0;s<L-1;++s)if(f[s]!=inf m8(s&8191)==0 zB>Qs)m3 G v=ok[my s)]&~s;Q5(v){mg=mi v);v&=v-qZ pr[j]&~s)Q0;mG=s|(1<<j);Wg&h=V[qu];ll g=f[s]+ll(poff[s])*h. p;if(g<f[t]){f[t]=g;poff[t]=poff[s]+h. o;from[t]=j;}}mh f[L-1]==inf)m3 G z=L-1;z7=r;i>=l;--i){mg=from[z];z^=1<<j;m4[i]=qu;}zV tiled(mL{G rmax=0,l=1;zg<=n zB<Qs mv{rmax=Qw(rmax,V[m4[mD. r)m2 rmax==i){tile(l,i,Qs);l=qJ;}}mj assess()qH}Q3 Block{X9 Bits=Zu<N>;X9 U=Zp;Qk Lot{U free[8]{},X3=0;G Qf[N],Jr[N],Zx=0,Zc=0,Xe=0;Q9 open(){Qf[0]=1;jF{Qf[t]=t+1;Jr[t]=t-1;G q=t>>6;pm|=pY(t&63);X3|=pY q;}Jr[qE]=n mM put(mf){G q=x>>6;U Jl=pm&(~U(0)<<(x&63)zb!Jl){U K8=X3&(~U(0)<<(q+1)zb!K8){Zx=qE;X;}q=md K8);Jl=pm;}mg=q*64+md Jl);pm^=Jl&-Jl m2!pm)X3^=pY q;Zx=Qw(Zx,j)m2 j<=Zc){--Xe;if(j==Zc)Zc=Jr[j];}Qf[Jr[qW=Qf[j];Jr[Qf[qW=Jr[j];}G J8(G d m8 d<=0)X 1;Q5(Xe<d)++Xe,Zc=Qf[Zc]pA Xe>d)--Xe,Zc=Jr[Zc];X Zc+1;}};Bits Ki(Qd G*jobs,mC m8 k<1||k>n)X{};G l=1,r=qE-k;Bits pin,Xd,post;
z1<k mv{mf=jobs[i]m2 pin[x]||Xd[x])X{};l=Qw(l,z9-i);r=Z(r,z4-i)m2 l>r)X{};pin qs(x);Xd|=anc[x];post|=Xu[x];}Xd&=~pin;post&=~pin m2(Xd&post). any())X{};G Zj[N]{},link[N]{};jA m6 pin[i]m8 Xd[i])l=Qw(l,mt l+1)m2 post[i])r=Z(r,mt r-k);G d=Xd[i]?1:mt r;link[i]=Zj[d];Zj[d]=i;mh l>r)X{};Lot p;p. open();G m=0,Qr[N]{}z5 b=1;b qM b){zd=Zj[b];j;j=link[j]){p. put(post[j]?qE:qR l);++m;}G h=b-k+1 m2!m||p. Zx<h qO lo=p. J8(h-m),hi=Z(b+1,p. Zx);assert(lo>=1&&lo<=hi);++Qr[lo];--Qr[hi+1];}Bits ans;za=1,v=0;t<=r;++t){v+=Qr[t]m2!v&&t>=l)ans qs(t);}X ans;qI Frame{pu K=20;X9 U=J9;G J5[N],Jn[N],Vj[mq,order[N][K],pred[N][K],Qm[N],Ve[N];ll Jj,arcs,cuts;G Qu;Qa tighten(mL{jA{m6(i&31)zB>Qs)m3 Qb Ki=Block::Ki(&i,1)m2 Ki. none())m3 qG=1,b=n pA!Ki[a])++a pA!Ki[b])--b;J5[i]=a;Jn[i]=b;}W2(dl,dl+qE,0);jA{mt l=J5[i];mt r=Jn[i];++dl[Jn[mD;}mm}ll tab[K][2][1024];Q4 ll at(G s,G c,mg){X Vj[order[s][c]][order[s]mF];}Qa We(mL{Qu=0;G id mk,Jt mk,Kx=0;W2(Qm,Qm+qE,0);W2(Ve,Ve+qE,0);jF{jH if(z9==t){G h=mi~U(Kx)zb h==K){Qu=K+1;m3}Qu=Qw(Qu,h+1);id[x]=h;Kx|=1<<h;zd=t;j<=z4 mS order[j][h]=x;Ve[z4]|=1<<h;}Qm[t]=Kx;Kx^=Ve[t];mh ma>Qs||!Qu)m3 ll J3=Cbase;jA zr<i mS{G u=mt o*qR p,v=qR o*mt p;G Qp=(Xu[mb||mt r<=qR l)?u:(Xu[j][i]||qR r<=mt l)?v:Z(u,v);J3+=Qp;Vj[mb=pJ u-Qp);Vj[j][i]=pJ v-Qp);mh J3>B)m3 Qd G J0=1<<Qu,Jl=Qu/2,lo=1<<Jl,hi=J0>>Jl;G frequency[K+1]={},Js=0,Zd=0;qk Xv(J0);z2<J0 mS Xv[j]=frequency[my j)]++;jF{Zd+=my Ve[t]);Jt[t]=Js;Js+=frequency[t-Zd];mh ma>Qs)m3 Qq ll inf=pb 61;Q7<J9 char>history(Js);zI J1[]={zI(J0,inf),zI(J0,inf)};qk X3[2];J1[0][0]=J3;X3[0]zD 0);jF{if(ma>Qs)m3 qG=(t-1)&1,b=1-a;X3[b]qq;ll Jc[K]z5 h=0;h<Qu;++h)if(Qm[t]>>h&1){mf=order[t][h],q=0;jC if(me r>=t)q|=1<<id[y];pred[t][h]=q;ll z=0;jJ if(qR r>=t)z+=Vj[x]mF;Jc[h]=z;zr<lo mS ph[0]mF=ph[0][j&(j-1)]+at(t,h,mi j))z5 j=1;j<hi mS ph[1]mF=ph[1][j&(j-1)]+at(t,h,Jl+mi j));}m0 s:X3[a]){m6(++Jj&8191)zB>Qs)m3 ll Qe=J1[a][s];J1[a][s]=inf;G Qv=Qm[t]&~s,V2=Qv&Ve[t]m2 V2 m8 V2&(V2-1))Q0;Qv=V2;}Q5(Qv){G h=mi Qv);Qv&=Qv-qZ pred[t][h]&~s qO Qf=(s|(1<<h))&~Ve[t];++arcs;ll v=Qe+Jc[h]-ph[0][s&(lo-1)]-ph[1][s>>Jl]m2 v>B){++cuts;Q0;mh v>=J1[b][Qf])Q0;if(J1[b][Qf]==inf)X3[b]zD Qf);J1[b][Qf]=v;history[Jt[t]+Xv[Qf]]=h;}mh X3[b]pc)m3}Xi q=Qi;G s z3 i=n;i;--i){G h=history[Jt[i]+Xv[s]];q m5=order[i][h];s=(s|Ve[qw^(1<<h);}q pQ s||q. c!=J1[n&1][0]||q. c>B)m3 G Xe mk;
zG=q zq!x||x>n||Xe[x]||z9>i||z4<i)m3 jC m6 Xe[y])m3 Xe[x]=i;}Qi=q qH zV Xm(mL{m6 tighten(Qs))X;Qi=Q8;tiled(Qs)pE We(Qs);}}Y Zm[N];Q9 W9(Y V3,Qa iso=Q1){G cnt[N],rem mk;Y pri[N];ll O[N],P[N]z5 i=n-1;p2{mf=K2[i];O[x]=zl;P[x]=zk;cnt[x]=m1 Xd mo;Qb&s=m1 suc;if(s mo>1)sort(s mT,s. Qs(),[&](m9,mg){X O[i]*P[j]<O[j]*P[i];})z5 y:s)if(me Xd mo==1&&O[x]*P[y]>O[y]*P[x]){O[x]+=O[y];P[x]+=P[y];}Zm[x]=pri[x]=5.*P[x]/(O[x]+5.*P[x])+V3*(qn-.5)m2 iso)pri[x]=Density::pr[x]+V3*(qn-.5);rem[x]=dl[x];}jF{G J6=t,q=0;Q5(J6<n&&(q+=rem[J6])<J6-t+1)++J6;Y Xv=-1.e80;mf=0;jJ m6 cnt[j]&&qR l<=t&&qR r<=J6&&pri[j]>Xv){x=j;Xv=pri[j];}assert(x);m4[t]=x;cnt[x]=-1;--rem[z4];jG--cnt[y];}mj assess()qH}G ix[N],po[N],pp[N],Ke[N],Zn qX sl[N],sr[N];Wf Wz qX tmp[N];Q4 G le(mf){G v=Ke[x]m2 v)X v;v=z9;jC v=Qw(v,zZ+1);X Ke[x]=v qN G ri(mf){G v=Zn[x]m2 v)X v;v=z4;jG v=Z(v,zZ-1);X Zn[x]=v qN Q9 Kg(G l,G r,Qa Jz=Q1){G*a=m4;z7=l;i<=r mv{mf=m7;Wg&h=V[x];ix[x]=i;po[i]=po[p4]+h. o;pp[i]=pp[p4]+h. p;sl[i]=i-h. l;sr[i]=h. r-i;Wz[p4]=E[a[i-mK[x]m2!Jz){zo:h qr)Zn[u]z3 u:h mW)Ke[u]=0;}}Wz[r]=E[a[r]][a[r+mK mM Jz(){Xw(Ke,0,Ji Ke);Xw(Zn,0,Ji Zn);Kg(1,n,Qc)qN Qa Zo(G b,G c,G d){m6 d)mm G*z=d>0?sr:sl;G h=abs(d)z5 j=b+1;j<=c mS if(z[j]<h)m3 mm}Q4 Qa fwd(qg d m8 b==qQ)X ri(m4[b])>=d;z7=b;i>a;--i m8 sr[i]<d-b)m3 zd:V[m4[mD mW)if(qP>b&&qP<=d)m3}mm}Q4 Qa rev(qG,G c,G d m8 c+1==d)X le(m4[d])<=qQ;z7=c+1;i<=d;++i m8 sl[i]<c-a)m3 zd:V[m4[mD qr)if(qP>a&&qP<=c)m3}mm}Qk Kk{qG,b,c,d;ll dc;Wf dx;Q4 p8()Qd{if(b==c m8 b-a<=d-c)X fwd(a,b,d)&&Zo(c,d,a-b);X rev(a,c,d)&&Zo(a,b,d-c);}X fwd(a,b,d)&&rev(a,c,d)&&Zo(b,c,d-c-(b-a))qN Q9 eval(mI*p=m4;if(b==c){dx=E zu+E pI+E[p[d]]zp-Wz[a]-Wz[b]-Wz[d];mp]-qi)mU{dx=E[p[a]][p[c+mK+E[p[d]][p[b+mK+E[p[c]]zp+E pI-Wz[a]-Wz[b]-Wz[c]-Wz[d];mp]-qi)+ll(po[d]-po[c])*(pp[c]-pp[b])-ll(po[c]-po[b])*(pp[d]-pp[c]qt Q4 Q9 JE mI*p=m4;mf=b-a,y=c-b,z=d-c m2!y m8 x<=z){Xc(tmp,p+qQ,x*4);memmove(p+qQ,p+b+1,z*4);Xc(p+a+z+1,tmp,x*4)mU{Xc(tmp,p+b+1,pg+qQ,x*4);Xc(p+qQ,tmp,z*4);}}qc x==z){zg<=x mv Z4(p[a+i],p[c+qw mU{Xc(tmp,p+qQ,x*4);Xc(tmp+x,p+c+1,pg+b+1,y*4);Xc(p+qQ,tmp+x,z*4);Xc(p+c+z-x+1,tmp,x*4);}pi+=dx. g;mj e+=dx. e;mj c+=dc;if(y&&x==z){G u=po[b],v=pp[b];Kg(qQ,b);u=po[b]-u;v=pp[b]-v;m0 k=b+1;k<=c;++k){po[k]+=u;pp[k]+=v;}Kg(c+1,d)mU Kg(qQ,d qt;Y Q2=1;G topK[N],nbr[mq;Q9 lists(Y J7){Y s=0,s2=0;G Q6=0;
jA{Qb h=[&](mg){X E[mb. g-J7*mV E[mb. e;};mG=0;jJ q3!=j&&!anc[mb&&mt l+1<=qR r&&qR l<=mt r+1 m8 Xu[mb&&(Xu[i]&anc[j]). any())Q0;nbr[i][t++]=j;s+=h(j);s2+=h(j)*h(j);++Q6;}sort(nbr[i],nbr[i]+t,[&]zm{X h(x)>h(y);});topK[i]=t;mh Q6)Q2=Qw(50.,sqrt(Qw(0.,s2/Q6-(s/Q6)*(s/Q6))))qN G Kt(G h){mG=mN&7;if(t<2)X h;if(t<5)X Z(h,12)m2 t==5)X Z(h,4);X 1+Xr(h)qN G Wp(){X 1+mi(mN&0x3fff)|0x4000)qN Qa suggest(Kk&u,G kind){m9=1+Xr(n),x=m4[i]m2 kind<4){Qa dir=mN&1;G h=dir?ri(x)-i:i-le(x)m2 h<1)m3 mg=1+Xr(Kt(h)zb dir){u. a=p4;qe i;u. d=i+j mU{u. a=i-j-1;qe p4;u. d=i;mh kind>=2&&j>1 m8 dir)u. c=u. d-1;Qn u. b=u. qQ;}}qc kind<8 m8 i==n)m3 mg=qJ+Xr(Kt(n-i));u. a=p4;u. d=j;if(kind<6 m8 mN&1)u. c=u. b=Z(i+Wp()-1,j-1);Qn qe Qw(i,j-Wp())mU{G l=Wp(),r=(mN&1)?l:Wp(zb l+r>j-qJ)m3 u. b=u. a+l;u. c=u. d-r;}}Qn{mC=topK[x]m2!k)m3 G v=nbr[x][Xr(Z(k,8+Xr(48)))];mg=ix[v]m2 qJ==j)m3 mG=Wp(zb qJ<j m8 mN&1){u. a=i;qe j-1;u. d=Z(n,j+t-1)mU{u. a=pJ i-t);qe i;u. d=j-1;}}Qn{u. a=j-1;u. d=i;qe(mN&1)?Z(p4,j+t-1):Qw(j,i-t);}}mm}Y logt[65536];Q9 anneal(Y J8,Y Ka,Qa J1){m6(Ka>J8))X;Y Wo=J1?2.5e8:Q2*.65;Y terminal=J1?4e4:Q2*.038;m0 batch=0;;++batch){Y f=(ma-J8)/(Ka-J8)m2!(f<1.))Qg;Y T=Wo*pow(terminal/Wo,f)z5 k=0;k<4096;++k){Kk v m2!suggest(v,Xr(J1?8:12))||!v. ok())Q0;v. eval(zb!J1&&mj c+v. dc>B)Q0;Y Wv=J1?-Y(v. dc):v. dx. g-Qw(pi,1000)*(mV v. dx. e+v. dc*W4)m2 Wv<0&&Wv<T*logt[mN&65535])Q0;v. JE);retain(zb J1&&Qh)X;}}}alignas(64)G W[mq,W5[N];Y J7;Q3 Mast{G lo[N],hi[N],k0[N],Qr[mq;ll y0[mq;Q9 Vh(){m0 x=1;x<=n;x++mI a=0,b=0;ll z=0;jD q3!=x){G c=mt o*zk,d=zl*mt p;if(anc[x][i]||mt r<=z9){++a mU m6 Xu[x][i]&&z4>mt l){Qr[x][b++]=c-d;z+=pJ d-c);}}k0[x]=a;lo[x]=Qw(a,z9-1);hi[x]=Z(a+b,z4-1);sort(Qr[x],Qr[x]+b);y0[x][a]=z;za=0;t<b;t++)y0[x][a+t+1]=y0[x][a+t]+Qr[x][t];}}ll cone zm{qG=Qw(lo[x],lo[y]-1),b=Z(hi[x],hi[y]-1)m2 a>b)X pb 55;Q5(a<b){mG=(a+b)/2;if(Qr[x][t-k0[x]]+Qr[y][t+1-k0[y]]<0)a=t+1;Qn b=t;}G d=Xu[ms||z4<=me l?0:pJ zl*me p-pj*zk);X Qw<ll>(d,y0[x][a]+y0[y][qQ]-d);}}Zp fin[N],fout qX wk[mq;Q9 initW(){jH jG{fin[y]|=1ull<<(x&63);fout[x]|=1ull<<(y&63);}J7=Qw(pi,1);G u mk,v mk;K0 Qa good[mq;jH za=0;t<topK[x];++t)good[x][nbr[x][t]]=Qc;m0 zw=E[ms. g-lround(mV J7*E[ms. e);Mast::Vh()z5 x=1;x<=n;x++)z2<topK[x];j++mI y=nbr[x]mF;wk[ms=lround(Z(Q2*.47,Mast::cone(zU)*(J7*W4*.22)));W[ms-=wk[ms;}m0 it=0;it<3;++it){jH{qG[N],t z3 y=1;y qM y)pG v[y]m2 t)q2>());u[x]=a[h];}}m0 y=1;y qM y){qG[N],t=0;jH pG u[x]m2 t)q2>());v[y]=a[h];}}}u[0]=-accumulate(v+1,v+qE,0)/n;
v[0]=-accumulate(u+1,u+qE,0)/n;m0 zw-=u[x]+v[y]-wk[ms;}alignas(64)Wx V3[8192];Q4 Y jitter(){uint32_t u=mN,j=u&4095;if(j==4095)j=4096+((u>>12)&4095);X V3[j];}zX chains,V7,Xn;G spanCap[11][N],maxspan=760,swapprob=97,full=1;
Q9 initSpan(){m0 h=0;h<=10;++h)jH spanCap[h][x]=h==10?n:Z(n,2+G(maxspan*(.22+h*.17)/x));}G arcMode=1,arcGate=645,Xj=0,arcExact=5;Y arcMin=.16,arcMax=.395;Qk Arm{G floor[N],Qf[N],mid[N],ok[N];}armF,armR;Q3 W0{G Kp=7,Kt=99,capacity=3;Y Xo=.85,minimum=.10,margin=0.,Zh=.95;Qk Hold{G Q6=0,x[3],y[3];G Je(mg=0)Qd{X j>=Q6?-1:ix[x[qW;}G debt(mg=0)Qd{X j>=Q6?0:pJ-W[x[qW[y[qW);}Y rebate()Qd{Qb v=[&zC X5(debt(i)-minimum*Q2,0.,Zh*Q2);};X Xo*v(0);}Qa JE Qd Kk&q,G&p){G*a=m4;G r[7],m=0,Jr=-1;Qb Xv=[&](mg){X W5[qu];};z1<Q6 mv{G z=ix[x[mD m2 a[z+1]==y[qw{r[m++]=z;if(Jr<0)Jr=z;}}Qa J4=Jr>=0&&Xv(Jr)+margin*Q2<Z(0,Xv(p)zb J4){p=Jr;}r[m++]=q. a;r[m++]=q. d;r[m++]=qA b;if(q. b!=q. c)r[m++]=qA c;Q6=0;z1<m mv{G z=r[i],v=Xv(z)m2 z==p||v>=-minimum*Q2)Q0;mg=Q6;if(j==capacity&&W5[x[j-mK<=v)Q0;if(j==capacity)--j;Qn++Q6;Q5(j&&W5[x[j-mK>v){x[j]=x[j-1];y[j]=y[j-1];--j;}x[j]=a[z];y[j]=a[z+1];}X J4;}};}Q3 Ledger{pu S=1<<23;G Wq,quota[2]={51,51},Kc[2];Y toll[2]={.30,.08};Q4 G code(mf){X(S/2-x)>>23 qN G age(m9){X i!=Wq qN G lift(G&a,G&b,G&c,G&d,G m){G r=code(m),Qm=age(r)m2!Kc[Qm])X-1 m2(a==m)+(b==m)+(c==m)+(d==m)>1)X-1;r*=S;a+=m==a?r:0;b+=m==b?r:0;c+=m==c?r:0;d+=m==d?r:0;X Qm;}Qk Entry{G*where,J2;};Qk Book{Entry a[512];G Kx=0;Q9 Vi(G&x,G d){a[Kx++]={&x,x};x+=d mM undo(G b=0){Q5(Kx>b pd[p,v]=a[--Kx];*p=v;}}Q9 post(G&x m8 x<-S/2){G r=code(x),k=age(r);Vi(x,r*S);Vi(Kc[k],-1 qt};}Qk Repair{G f[3],g[3],owed;Y K3=0.,Zi=0.,low,Jo;Qa Jq;Q9 Kf(Qd W0::Hold&V9,Qa two,mC=0){owed=V9. Q6;z1<3 mv{f[i]=V9. Je(i);g[i]=Z(250000,V9. debt(i));}Jq=(W0::Kp&2)&&(W0::Kt<0?owed||k<-1-W0::Kt:k<W0::Kt);Zi=two?W0::Xo:0.;low=W0::minimum*Q2;Jo=W0::Zh*Q2;K3=beta*Qw(g[0]+Zi*X5(g[1]-low,0.,Jo),Zi*Jo)+.01 qN Y add(pD=0){G Jr[2]={},s=0;z1<owed&&s<2 mv{G h=f[i]m2 h!=a&&h!=b&&h!=c&&h!=d)Jr[s++]=g[i];}mg=Z(zU),k=Z(z,t),l=Qw(j,k),m=Z(Qw(zU),Qw(z,t));G one=X5(-Z(j,k),0,250000),two=X5(-Z(l,m),0,250000);G p=Qw({two,Z(Jr[0],one),Jr[1]});X beta*(pJ Jr[0]-one)+Zi*X5(p-low,0.,Jo));}G Qo;Y beta,temp,coeff;Y Ja,X1;Kk Xx,Zt;G Qf,Xh;Q4 Q9 offer(Y h,qg c,G d,G nx m8 h>Ja){X1=Ja;Zt=Xx;Xh=Qf;Ja=h;Xx. a=a;Xx. b=b;Xx. c=c;Xx. d=d;Qf=nx mU{X1=h;Zt. a=a;Zt. b=b;Zt. c=c;Zt. d=d;Xh=nx;}}[[gnu::noinline]]Q9 audit(Y h,pD,G w m8 Jq m8 h<=X1-beta*(pJ g[0]-X5(-w,0,250000))+Zi*Jo)-.01)X;h+=add(a,b,c,d,zU,z,t);mh h>X1)offer(h,a,b,c,d,b==c?w==x?a:w==y?d:a+d-b:w==x?a:w==y?b:w==z?c:d);qU Zb(qg d){++Xn;zJ;mf=W zu,y=W pI,z=W[p[d]]zp;G X4=Z(x,Z(y,z)),Z0=-qZ X4<mO){G zero=0;Z0=qS lift(zU,z,zero,X4);X4=Z(x,Z(y,z)zb Z0<0||X4<mO)X;}
ll mp]-qi)m2 mj c+dc>B)X;Y h=x+y+z-Ck(a)-Ck(b)-Ck(d)-q0 m2 mZ(h,a,b,b,d,zU,z,0,X4);qU doSwap(m9,mg){++Xn;zJ;mf=W[p[i-mK[p[qW,y=W[p[qW[p[i+mK;G z=W[p[j-mK[p[mD,t=W[p[mD[p[j+mK;G X4=Z(Z(zU),Z(z,t)),Z0=-qZ X4<mO){Z0=qS lift(zU,z,t,X4);X4=Z(Z(zU),Z(z,t)zb Z0<0||X4<mO)X;}ll dc=ll(po[j]-po[qw*(pp[j-1]-pp[p4])-ll(pp[j]-pp[qw*(po[j-1]-po[p4]zb mj c+dc>B)X;Y h=x+y+z+t-Ck(p4)-Ck(i)-Ck(j-1)-Ck(j)-q0 m2 mZ(h,p4,i,j-1,j,zU,z,t,X4);}template<G side>Q4 G flank(Arm&f,Qd G*J6,G tau){Qd mf=pw?Qo:n-Qo,X2=n-x;zJ;G room[N],block[N],V6[N],in qX troom=n,flat=n,mid=n;za=1;t<=X2;++t){m9=x+t,j=pw?i:qE-i;qG=pw?i:n-i,b=Qo;G tail=pw?W[p[b]]zp:W zu;G Zj=pw?W zu:W[p[b]]zp;f. ok[t]=tail-(W5[p[a]]/2)>=tau;in[t]=Zj-(W5[p[a]]/2)>=tau;G J5=pw?sl[j]:sr[j],Jn=pw?sr[j]:sl[j];room[t]=troom=Z(troom,Jn);f. floor[t]=flat=Z(flat,J5);G z=J5;m0 y:(pw?V[p[qW qr:V[p[qW mW)mI s=(pw?zZ:qE-zZ)-x;if(s>0)z=Z(z,s-1);qc side<0)mid=Z(mid,-s);}block[t]=z;if(side<0)f. mid[t]=Z(mid,flat);}G K2=0,take=X2+1,Qf=X2+1,Q6=0;G follow[N]z5 t=X2;t>=1;--t){f. Qf[t]=Qf;if(f. ok[t])Qf=t;follow[t]=take;if(in[t])take=t;}f. Qf[0]=Qf;za=X2-1;t>=1;--t m8 block[t+1]<t)V6[K2++]=t+1;Q5(K2&&block[V6[K2-mK>=t)--K2;G Qs=Z(t+Z(room[t],J6[t]),K2?V6[K2-1]-1:X2);Q6+=Qs-t;if(f. ok[t]m8 pw)zo=t+qC,Qo+t,Qo+u);Qn zo=t+qC-u,Qo-t,Qo)mU{if(pw)zo zQ,Qo+t,Qo+u);Qn zo zQ-u,Qo-t,Qo);}}X Q6 qN Q9 filtered(Qd G*J6){G tau=G(-Q2*(arcMin+qn*(arcMax-arcMin)));G Q6=flank<1>(armF,J6,tau);Q6+=flank<-1>(armR,J6,tau);G Jo=n-Qo;za=1;t<=Qo;++t){Jo=zO,armR. mid[t])pA Jo&&armF. floor[Jo]<t)--Jo m2!pz(J6[t],Jo);Q6+=Qs;if(armR. ok[t]){zo=qC-t,Qo,Qo+u)mU zo=armF. Qf[0];u<=Qs;u=armF. Qf[u])Zb(Qo-t,Qo,Qo+u);}Xj=(Xj*15+Q6)/16 mM scan(){X1=Ja=-1e100;Qd G*J6=spanCap[Xr(1000)<full?10:Xr(10)];Qd mf=Qo;zJ;if(Xr(100)<swapprob){z7=Qw(1,x);i<=Z(x+1,n)mv{G l=le(p[qw,r=ri(p[qw;zd=l;j<=r;++j m8 j<p4 m8 ri(p[j])<i)Q0;doSwap(j,i);mh j>qJ m8 le(p[j])>i)Q0;doSwap(i,j qt}mh arcMode==2||(arcMode&&Xj>=arcGate&&Xr(100)>=arcExact)){filtered(J6);X;}ll from=Xn;G Jo=n;Zp K8 z3 b=x+1;b<n;++b){K8|=1ull<<(p[b]&63);Jo=zO,sr[b]zb!pz(b+zO,J6[b-x]),n)m2 le(p[b+1])>x+1)Q0;Zb(x,b,b+1)z5 d=b+2;pq sl[d]<b-x)qY(K8&fin[p[d]])zd:V[p[d]]qr)if(qP>x&&qP<=b)pe x,b,d);}}Jo=n;K8 z3 b=x-1;b>0;--b){K8|=1ull<<(p[b+1]&63);Jo=zO,sl[b+1]zb!Jo)Qg;G beg=Qw(b-zO,J6[x-b]),0)m2 ri(p[b])<x)Q0;
Zb(b-1,b,x)z5 a=b-2;a>=beg;--a m8 sr[qQ]<x-b)qY(K8&fout zp)zd:V zp mW)if(qP>b&&qP<=x)pe a,b,x);}}Jo=n;m0 a=x-1;a>=0;--a){Jo=zO,sr[qQ])z5 j:V zp mW)if(qP>x)Jo=zO,qP-x-1)m2!pz(n,x+zO,J6[x-a]))z5 d=x+1;pq sl[d]<x-a)Qg;Zb(a,x,d);}}Xj=(15*Xj+G(Xn-from))/16;}};G Vn=36,probChord=9,topChord=6;G Ks=3,rescueProb=100;template<G D>Qa Kl(Repair&f,Qd Kk*Xm=nullptr){Qd mf=D>0?f. Qo:n-f. Qo;zJ;Qb Qm=[zC D>0?i:qE-i;}JA node=[&zC p[Qm(i)];}JA J7=[&](m9,mg){X D>0?W[p[mD[p[j+mK:W[p[n-qW[p[n-i+mK;}JA rm=[zC D>0?sr[i]:sl[qE-i];}JA lm=[zC D>0?sl[i]:sr[qE-i];};Qk Chord{qG,c,v,w;Y Xv;};Chord list[10];G Q6=0;Qb K2=mA a,G c){m6 rm(qQ))X;if(D>0?le(p[c+1])>qQ:ri(p[n-c])<n-a)X;G v=J7(a,c),w=J7(c,a)m2 Xm){G X4=Z(v,w)m2 X4>=mO||qS code(X4)!=qS Wq||!qS Kc[0])X;X4==v?v+=qS Wq*qS S:w+=qS Wq*qS S;if(Z(v,w)<mO)X;list[Q6++]={a,c,v,w,0.};X;mh Z(v,w)<mO)X;Y Xv=v+w-J7(a,a)-J7(c,c)-f. beta*Z(0,Z(v,w))*.83+f. temp*jitter(zb Q6==topChord&&Xv<=list[Q6-1]. Xv)X;G idx=Q6<topChord?Q6++:Q6-1;Q5(idx&&pS-1]. Xv<Xv){pS]=pS-1];--idx;}pS]={a,c,v,w,Xv};}m2 Xm){G h[]={Xm->a,Xm->a+Xm->d-Xm->b,Xm->d};z2<3 mS m0 k=j+1;k<3;++k){qG=D>0?h[j]:n-h[k],c=D>0?h[k]:n-h[pk(Ks==3||x==a||x==c)&&c>=a+2&&c<n)K2(a,c);}}qc x<n){m0 c=x+2;c<n;++c)K2(x,c)z5 a=0;a<x-1;++a)K2(a,x);}G ml[N],mr[N];Qa won=Q1;zo=0;u<Q6;++u pd[a,c,v,w,ignore]=list[u];G len=c-a,umax=a,hi=c;m0 d=c+1;d<=Z(n,c+Vn);++d m8 lm(d)<len)qY(d>c+1)m0 y:(D>0?V[node(d)]qr:V[node(d)]mW)){mG=Qm(zZ zb t>a&&t<=c){bad=Qc;Qg;}mh bad)Qg;hi=d;mh hi==c)Q0;ml[c]=mr[c]=n;z7=c-1;i>a;--i){ml[i]=Z(ml[qJ],lm(qJ));mr[i]=Z(mr[qJ],rm(qJ));}G lim=n;G ox=D>0?po[c]-po[a]:po[n-a]-po[n-c];G px=D>0?pp[c]-pp[a]:pp[n-a]-pp[n-c]z5 b=qQ;b<=Z(c-1,a+Vn);++b){lim=Z(lim,rm(b)zb!lim)Qg;m0 y:(D>0?V[node(b)]mW:V[node(b)]qr)){mG=Qm(zZ zb t<=c)umax=Qw(umax,t);mh umax>b qO Qs=Z({hi,b+lim,b+len+mr[b]})z5 d=Qw(c+1,b+len-ml[b]);pq b==qQ&&d==c+1 qO oy=D>0?po[d]-po[b]:po[n-b]-po[n-d];G py=D>0?pp[d]-pp[b]:pp[n-b]-pp[n-d];ll dc=D*(ll(px)*oy-ll(ox)*py)m2 mj c+dc>B qO m=J7(b,d),t=J7(d,b);G X4=Z(Z(v,w),Z(m,t)zb X4<mO)Q0;Y z=v+w+m+t-J7(a,a)-J7(b,b)-J7(c,c)-J7(d,d)-f. coeff*dc-f. beta*Qw(-250000,Z(X4,0))+f. temp*jitter(zb Xm){z-=qS toll[0]*Q2;mh f. Jq&&z>f. Ja-f. K3)z+=D>0?f. add(a,b,c,d,v,w,m,t):f. add(n-d,n-c,n-b,n-a,v,w,m,t)m2 z>f. Ja){f. Zt=f. Xx;f. Xh=f. Qf;f. X1=f. Ja;f. Ja=z;won=Qc;if(D>0){qK a=a;qK b=b;qK c=c;qK d=d mU{qK a=n-d;qK b=n-c;qK c=n-b;qK d=n-a;}G where=X4==v?a:X4==w?a+d-b:X4==m?d:a+d-c;f. Qf=D>0?where:n-where;}}}}X won;}Q3 W8{Y Kz[N],in[N];Qk Note{mf,y,w;Y Qe;};Note notes[128];G Q6=0,every=2100,X2=0;G prior[mq;Y rho=.039,Jf=.1,debt=.25,ridge=.03;
Q9 init(){jE Xc(prior[i],W[i],Ji W[qw mM sample(mC,Y Qe){mf=m4[k],y=m4[k+1];notes[Q6++]={zU,prior[ms,Qe}mM Xk(Qa truncated){Y Zw=notes[Q6-1]. Qe;z7=Q6-1;p2{Qb[zU,w,Qe]=notes[i]m2 qJ<Q6||!truncated){Y gap=(Zw-Qe)*J7;Y estimate=(-w+Kz[x]+in[y]zb estimate>Jf*Q2){Y e=X5(gap-estimate,-Q2,Q2);Kz[x]=X5((1.-rho*ridge)*Kz[x]zS;in[y]=X5((1.-rho*ridge)*in[y]zS;}}Zw=Qw(Zw,Qe);}Q6=0 mM sync(m8 V7-X2<every)X;X2=V7;mf[N],y[N];jE x[i]=G(Kz[qw,y[i]=G(in[qw;jE z2<=n mS W[mb=prior[mb-x[i]-y[j];zJ;jE W5[p[mD=W[p[mD[p[i+mK;qI Flux{pu CAP=4096,ITEM=CAP*4,HASH=8192;X9 U=Zp;Qk K7{U a[8]{};Q9 set(m9){a[i>>6]|=pY(i&63)mM Vd(m9){a[i>>6]&=~(pY(i&63));}Qa has(m9)Qd{X(a[i>>6]>>(i&63))&1;}Qa Ze(Qd K7&b)Qd{U v=0;z2<8 mS v|=qu&b. qu;X v!=0;}};Qk Xs{K7 Jb,Xq;U Xd[16],Ju;G d,Zj,alt;Qa anchor;};Qk Label{ll dc;Y Xa;Wx Xe;G Jr,group,k,Qf;};Xs GA[CAP],GB[CAP];Label W6[ITEM],X3[CAP];G links[N][CAP],Qm[HASH],K5,Wn;K7 Xy[N],Jk[N],due[N],W1 qX succ[mq,cnt[N];U Kw[N],op[N],Ku[64][256];Y w[mq,arc[N],V1,coef,gate=-1.25,impair=-.22,gamma=-.11,quad=-.016;Qa rev;G Zz=7;Y Zk=0,freedom=89;Y late=.862;G Wj=640,Ws=120,J6=12,preserve=1;Q4 G rk(mf){X rev&&x?qE-x:x;}Y tangent;Xi Z1;G atB[N],rankB[N],preB[N],sucB[N];Qa weighted=Q1;Y Wd=.285,Zo=0.,bval[N];Q9 Xh(){Zo=0.;jF{mf=Z1. a[rk(t)],k=rk(ix[x]);atB[t]=k;rankB[k]=t;preB[k]=atB[t-1];sucB[atB[t-mK=k;}sucB[atB[n]]=0;jE{Y v=Qw(V1,w[i][sucB[mD);bval[i]=v;Zo+=Wd*(v-arc[i]qt Q4 Y credit(mC,Qd K7&r){mf=sucB[k];Y a=k==n||r qD(k+1)?arc[k]:V1;Y b=!x||r qD(x)?bval[k]:V1;X a+Wd*(b-a)qN G diffB(Qd Xs&z,mG,mC){X z. alt+zE qD(atB[t])-(rankB[k]<=t)mM Kf(mI*p=m4;Xs&Z2=GA[0];Z2={};Z2. anchor=Qc;Z2. Zj=0;X3[0]={0,0.,0.f,0,0,0,-1};Wn=1;Y q=mV Qw(pi,1);coef=Qw(pi,1)*W4;V1=0.;U x=1399123439;jE{Jk[pU due[pU Xy[pU W1[pU cnt[i]=0;G u=p[rk(i)];op[i]=rev?(U(V[u]. o)<<32)+V[u]. p:(U(V[u]. p)<<32)+V[u]. o;x^=x<<13;x^=x>>7;x^=x<<17;Kw[i]=x;z2<=n mS{G v=p[rk(j)];G r=rev?E[v qf. e:E[u][v]. e;w[mb=(rev?W[v qf:W[u][v])+lround(mV J7*r)-q*r;if(w[mb>=Q2*gate||j==qJ)W1[i]qs(j);}arc[i]=w[i][i==n?0:qJ];V1+=arc[i];}V1=V1/(qE)+impair*Q2;Xh();jA{G u=p[rk(i)];Qd Wg&h=V[u];due[rev?qE-h. l:h. r]qh;Jk[Qw(rev?qE-h. r:h. l,i-Ws)]qh;Qd Qb&pred=rev?h mW:h qr;if(pred pc)Z2. Xq qh;m0 v:pred){mg=rk(ix[v]zb!mR=i;}}zN}X3[0]. Xa=Zo-credit(0,Z2. Jb)z5 t=2;t qM t)m0 q=0;q<8;++q)Jk[t]. a[q]|=Jk[t-1]. a[q];U Js=0;jJ{m6(j&31))Z2 qr[j/32]=Js;Js+=op[j];}z2<=ze
}Q4 U J2(Qd Xs&g,mC){m9=k>>5,b=i*4;J9 r=J9(g. Jb. a[k>>6]>>(i%2*32))&((1u<<(k&31))-1);X g qr[i]+Ku[b][r&255]+Ku[b+1][(r>>8)&255]+Ku[b+2][(r>>16)&255]+Ku[b+3][r>>24];}Q3 Fare{Y Wd=.41,Jo=1.25;Wx Zw[mq;Q9 init(){zG=m4[rk(i)],r=rev?qE-z9:z4;ll Qp z3 t=n;t>=i;--t m8 t<r&&!Xy[t+1]qD(i)){Qp+=ll(G(op[qw)*G(op[t+1]>>32)-ll(G(op[i]>>32))*G(op[t+1]);Qp=Qw(Qp,0LL)mU Qp=0;Zw[t][i]=Wx(Wd*zO*Q2,coef*Qp)qt}Q4 Y subtotal(Qd Xs&g,mG,G Z8 m8 Z8>t)X 0.;Y q=0.;z7=Z8>>6;i<=(t>>6)mv{U Jl=g. Jb zq i==t>>6)Jl&=~U(0)>>(63-(t&63))pA Jl){q+=Zw[t][64*i+md Jl)];Jl&=Jl-1;}}X q;}}Q4 Wx trim(m8 K5<=Wj)X-1e30f;K6(W6,W6+Wj,W6+K5,[](Qd Label&a,Qd Label&b){X a. Xe>b. Xe;});K5=Wj;X W6[Wj]. Xe;}Qa optimize(mL{Kf();Fare::init();Xs*Jq=GA,*Qf=GB;jF{if(z8 K5=0;Wx worst=-1e30f;m0 g=0;g<Wn;++g){m6(g&255)&&z8 Xs&z=Jq[g];G f=0,Qz=0;z1<8 mv{U Jl=zE zq!f&&Jl)f=i*64+md Jl);U d=Jl&due[t]zq d m8 Qz||(d&(d-1))){Qz=-1;Qg;}Qz=i*64+md d);}mh Qz<0)Q0;if(t-f>Ws m8 Qz&&Qz!=f)Q0;Qz=f;}Y fare=Fare::subtotal(z,t,f);G d=z. d+zE qD(t)JA add=mA k){G nd=d-(k<=t),bd=diffB(z,t,k)m2 Z(nd,bd)>J6)X;U a=J2(z,k);ll Wv=ll(q8);Y Xa=-1e100;G sel=-1;m0 h=pf){Y r=X3[h]. Xa+w[X3[h]. k qL m2 r>Xa)Xa=r,sel=h;}Xa-=coef*Wv;if(zE qD(k-1))Xa+=(1.-Wd)*(V1-arc[zY);G b=preB[k]m2 zE qD(b))Xa+=Wd*(V1-bval[b]zb t==n)Xa+=w[k][0]-credit(k,zE);Y env=weighted?nd+Wd*(bd-nd):Y(Z(nd,bd));Wx Zm=Xa+fare-(k<=t?Fare::Zw[t qL:0.f)+Q2*env*(gamma+quad*env)m2 preserve&&((k==t&&z. anchor)||(k==atB[t]&&!z. alt)))Zm=1e30f;if(Zm<worst)X;W6[K5++]={X3[sel]. dc+Wv,Xa,Zm,sel,g,k,nd}m2 K5==ITEM)worst=trim();}m2 Qz m8 z. Xq qD(Qz)&&Jk[t]qD(Qz))add(Qz)mU{z1<8 mv{U Jl=z. Xq m5&Jk[t]zq!Jl)Q0;if(gate>-9.){U can z3 h=pf)can|=W1[X3[h]. k]zq i==f/64)can|=pY(f&63);Jl&=can;}Q5(Jl){mC=i*64+md Jl);Jl&=Jl-1;add(k qt}}m6 K5)m3 trim(zb t==n)Qg;Xw(Qm,0,Ji Qm);Wn z3 h=0;h<K5;++h pd u=W6[h];mC=u. k;links[t][h]=(u. Jr<<9)+k;Qd Xs&z=Jq[u. group];K7 r=zE;r. Vd(k);U Ju=z. Ju^Kw[k];G idx=Ju&(HASH-1)pA pv pd&old=Qf[pv-1]m2 old. Ju==Ju&&!memcmp(&old. Jb,&r,Ji r))Qg;idx=(idx+1)&(HASH-1);}m6 pv){Xs&y=Qf[Wn];pv=++Wn;y=z;y. Ju=Ju;y. Jb=r;y. alt=diffB(z,t,k);y. d=u. Qf;y. Zj=-1;y. anchor=!y. d;y. Xq. Vd(k);z1<cnt[k]mv{G v=succ[k][i]m2!r. ps}z7=(k>>5)+1;i<=n/32 mv y qr[i]-=op[k];}Xs&y=Qf[pv-1];u. Qf=y. Zj;y. Zj=h;u. Xa-=credit(k,r);X3[h]=u;}Z4(Jq,Qf);}tangent=-1e90;G at=-1;z1<K5 mv if(W6[i]. Xa>tangent&&mj c+W6[i]. dc<=B)tangent=W6[i]. Xa,at=i;if(at<0)m3
Xi X8=Qi;X8. a[rk(n)]=m4[rk(W6[at]. k)]z5 i=n-1,h=W6[at]. Jr;pl;X8. a[rk(i)]=m4[rk(z&511)];h=z>>9;}X8 pQ X8 q6>Qx+1e-14){Qp=X8;Qx=X8 q6;Stitch::save();}mm}Qa V5=Q1;Q9 capture(Y Jd){m6 V5&&Jd>=.25){Z1=Qp;V5=Qc;}}Q9 final(mL{Y begin=ma m2 begin+.004 mB;qv;Zk=0. m2!V5)Z1=Qi;zG=m4[i];Zk+=Z(i-le(x),120)+Z(ri(x)-i,120);}Zk*=.5/n;if(Zk>freedom)X;Y Ka=begin+(Qs-begin)*(Zk>53?.55:.92);Y factor=sqrt(480./n)*X5(sqrt((Ka-begin)/.49),.25,1.1);G Jt=X5(G(Wj*factor),64,1800),miss=0;Y pace=0.;z1<Zz mv{Y a=ma,J5=Ka-a;if(J5<.004||miss>=3)Qg;rev=i&1;qv;weighted=i>=3;Wj=Jt;q3>=2){Wj=X5(G(Jt*(.72+qn*.93)),64,2048);Ws=43+Xr(137);gate=-.95-.55*qn;gamma=-.038-.14*qn;impair=-.095-.215*qn;quad=-.004-.018*qn;mh pace>0 m8 J5<pace*74)Qg;Wj=Z(Wj,G(Z(3000.,J5*.82/pace)));}Y Vi=Qx m2!optimize(Ka))Qg;Y speed=(ma-a)/Wj;pace=pace?.4*pace+.6*speed:speed;if(Qx>Vi+1e-14)miss=0;Qn++miss;}(Q9)ma;qI Site{Y Qe[N],avg;Y bonus(mG){X X5(.83*Qe[t],-.65*Q2,.65*Q2)mM note(mG,Y Qf){Y y=Qw(0.,Qf)-pJ-W[m4[t]][m4[t+mK);Y a=X5(y,-2.*Q2,2.*Q2);avg+=.0017*(a-avg);Qe[t]+=.116*(a-avg-Qe[t]qt Q3 Xg{G Kp=1,maxBack=5;Y margin=.09,faith=.35,trigger=.14,spread=.69;Qk Pending{Kk Qy,other;G Kq,Jt,Q6;Y Z0,alt;Qa V8;Q9 reverse(qS Book&book){book. undo(Jt);qG=Qy. a,b=Qy. b,c=Qy. c,d=Qy. d;Kk m{a,a+d-c,a+d-b,d,0,{}};m. eval();m. JE)z5 i:{a,b,c,d})W5[z6--W8::Q6;}};}G ctrl=7;Y heat=.275,gumb=.067,wide=.94;Y W3=.47,tmax=.59,targetEnd=.024,cut=.32;Y coolPow=1.,roll=.50,wPeak=1.012,branchTax=2.3,speed=.8;G dmin=9,dband=43,cperiod=40,tourMax=3;Q3 Cup{pu K=4;G Xz[N],Jf[N],X6,nxt[N],Kv[mq,Km qX q,Wt[K][N],J0[K];Qa Z6(m9){zi<zj m2!Xz[j]){Xz[pT}zi<zj;Jf[j]=X6;if(Z6(Xz[j])){Xz[pT}m3}Qa cover(Qa){jA{Xz[i]=nxt[i]=Km[i]z3 j=qJ;j<=n mS{mf=m4[i],y=m4[pk Xu[ms||z4<=me l)Kv[i][Km[i]++]=j;}}z7=n;i;--i){++X6;Z6(i);}q=0;jA if(Xz[i])nxt[Xz[mD=i;Qn++q;if(q>K||q<2)m3 q=0;jA m6 Xz[qw{J0[q]z3 j=i;j;j=nxt[j])Wt[q][++J0[q]]=m4[j];++q;}mm qI Loom{X9 Byte=J9 char;Qq Y neg=-1e90;pu Jo=80000000;G d[4],x qF,ch[N],r[N],O qF,P qF,lo qF,hi qF;G dep[4]qF,J8 qF,Xk qF,beg[N],L[N],H qX bot[mq,K2[mq,X6[mq,V4[N],J5[4]qF,Jn[4]qF;Qk Arena{G r=0,m=0,c=0;Vk<Y[]>buf;Vk<G[]>addr;Vk<Byte[]>Z5;Q9 reserve(qG,G b,mG m8 r<a)buf. Jz(),buf. Jz(new Y[r=a]zb m<b)addr. Jz(),addr. Jz(new G[m=b]zb c<t)Z5. Jz(),Z5. Jz(new Byte[c=t]qt arena;Y a[mq,b[mq,z[mq,w[mq,co;
G why,Jj,rows,Kx;Q4 Y fee(m9,mC,G y){X co*(ll(O[i][d[mD-O[i qL)*me p-ll(P[i][d[mD-P[i qL)*pj)mM setup(G rad){G id[]={0,1,2,3};z1<pM q mv z2<i mS if(pM J0[id[mD>pM J0[id[qW)Z4(id[i],id[j]);z1<4 mv{d[i]=i<pM q?pM J0[id[mD:0;zo p9=pM Wt[id[mD[u];ch[y]=i;r[y]=u;O[i qf=O[i][u-1]+pj;P[i qf=P[i][u-1]+me p;}}z1<4 mv{zo p9;lo[i qf=Qw(me l,lo[i][u-1]+1);z2<4 mS dep[mb[u]=dep[mb[u-1]z5 p:me Xd)dep[i][ch[p]qf=Qw(dep[i][ch[p]qf,r[p]);}hi[i][d[mD=n;zo=d[i];u;--u)hi[i][u-1]=Z(V[x[i qf]. r,hi[i qf)-1;}G m=0;jA{G y=m4[i];V4[y]=i;if(ch[y])beg[++m]=i;}beg[m+1]=qE;zr<4 mS{mC z3 u=0;u<=d[j];++u m8 u>rad)lo q4=Qw(lo q4,V4[x[j][u-rad]]zb u+rad<d[j])hi q4=Z(hi q4,V4[x[j][u+rad+mK-1)pA k<d[0]&&dep[0]mF[k+1]<=u)++k;J8 q4=dep[j][0 qf;Xk q4=k;}}zg<4 mv zr<4 mS q3!=j){qG=0,b z3 u=0;u<=d[i];++u){Q5(a<=d[j]&&(hi[j][a]<lo[i qf||a<dep[mb[u]))++a;Q5(b<d[j]&&lo[j][b+1]<=hi[i qf&&dep[j][i][b+1]<=u)++b;J5[mb[u]=a;Jn[mb[u]=b;}}G l=0,h=0;z1<=m mv{Q5(h<d[0]&&lo[0][h+1]-h-1<=i)++h;Q5(l<d[0]&&hi[0][l]-l<i)++l;L[i]=Qw(l,beg[pJ i-rad)]-i);H[i]=Z(h,beg[Z(m,i+rad)+1]-1-i);}Y g=Qw(1,pi);co=g*W4;Qb J1=mA u,G v){X E[u][v]. g-mV g*E[u][v]. e;}z5 v=1;v qM v){Y Jt=J1(x[ch[v]][r[v]-1],v)z5 u=0;u qM u)w[u][v]=J1(u,v)-Jt;}zo=0;u qM u)zi<=d[0];++k){a[u qL=w[x[0 qL qf;b[u qL=w[u][x[0 qL];z[u qL=fee(0,k,u);}}X9 D2[p6=Y;X9 I2[p6=zX;Q4 D2 Vh(Qd Y*p){D2 v;Xc(&v,p,16);X v qN I2 readTag(Qd ll*p){I2 v;Xc(&v,p,16);X v qN Q9 store(Q9*p,Qd Qb&v){Xc(p,&v,16)qN D2 mx(D2 x,D2 y){X x>y?x:y;}Y We(G rad,Xi&Kz,mL{Jj=rows=Kx=why=0 m2!pM cover(Q1)||pM q>4){why=2;X neg;}setup(rad);G K=d[0]+1,A=d[1]+1,B=d[2]+1,C=d[3]+1,sz=B*C*K;arena. reserve(4*sz,A*B*C,zO,A*sz));Y*buf=arena. buf. get();G*addr=arena. addr. get();Byte*Z5=arena. Z5. get();Xw(X6,-1,Ji X6);G v[4]={},K1[]={0,0,C,1}z5&u=v[1];u<A;++u)m0 v2=J5[1][2 qf;v2<=Jn[1][2 qf;++v2){v[2]=v2;m0 v3=Qw(J5[1][3 qf,J5[2][3][v2]),e=Z(Jn[1][3 qf,Jn[2][3][v2]);v3<=e;++v3){m6(rows++&1023)zB>=Qs){why=1;X neg;}v[3]=v3;G h=u+v2+v3;G l=L[h],p=H[h],id=v2*C+v3;zg<4 mv{mg=JB;l=Qw(l,Qw(J8[mb,lo[mb-h));p=Z(p,Z(Xk[mb,hi[mb-h));mh l>p)Q0;if(Jj+p-l+1>Jo){why=3;X neg;}addr[u*B*C+id]=Jj-l;Byte*path=Z5+Jj;Jj+=p-l+1;ll tag[N];Xw(tag+l,0,(p-l+1)*Ji(ll));Y*dst=buf+id*K;G X2[]={0,x[1 qf,x[2][v2],x[3][v3]}z5 mY<4 mv{Y*Z3=dst+i*sz m2!JB q9 m2!h)Z3[0]=0;Q0;}mg=v2-(i==2),k=v3-(i==3)m2 X6[j qL!=u-(i==1)q9;Q0;}G ll=Qw(l,bot[j qL),rr=Z(p,K2[j qL)m2 ll>rr q9;Q0;}W2(Z3+l,Z3+ll,neg);W2(Z3+rr+1,Z3+p+1,neg);G y=X2[i];Y f z3 c=1;c<i;++c)f+=fee(c,v[c],y);Y d1=i==1?0:w[X2[mK[y],d2=i==2?0:w[X2[2]][y],d3=i==3?0:w[X2[3]][y];Y*src=dst-K1[i]*K;G k0=ll;J(;k0<rr;k0+=2){mC=k0;D2 e0=Vh(src+k)+Vh(a[y]+k),e1=Vh(src+sz+k)+d1,e2=Vh(src+2*sz+k)+d2,e3=Vh(src+3*sz+k)+d3;
D2 p0=mx(e0,e1),p1=mx(e2,e3),e=mx(p0,p1);I2 s=p1>p0;I2 t=(s&2)|((s?(e3>e2):(e1>e0))&1);store(Z3+k,e+Vh(z[y]+k)+f);store(tag+k,readTag(tag+k)|(t<<(i*2)));}m0 k=k0;k<=rr;++k){Y e0=src[k]+a[y qL,e1=src[sz+k]+d1,e2=src[2*sz+k]+d2,e3=src[3*sz+k]+d3 zM mG=((p1>mQ);Z3[k]=Qw(p0,p1)+z[y qL+f;tag[k]|=t<<(i*2);}}dst[l]=h?neg:0.;path[0]=tag[l]z5 k=l+1;k<=p;++k){Y e0=dst[zY,e1=dst[sz+zY+b[X2[mK[k],e2=dst[2*sz+zY+b[X2[2]qL,e3=dst[3*sz+zY+b[X2[3]qL zM path[k-l]=tag[k]|((p1>mQ);dst[k]=Qw(p0,p1);}++Kx;X6[v2][v3]=u;bot[v2][v3]=l;K2[v2][v3]=p;}}Y Qp=neg;G h=-1;z1<4 mv if(buf[(qJ)*sz-1]>Qp)Qp=buf[(qJ)*sz-1],h=i;if(h<0){why=4;X neg;}z1<4 mv JB=d[i];Kz=Qi;za=n;t;--t){G where=addr[(v[1]*B+v[2])*C+v[3]]+v[0];G Jr=(Z5[where]>>(2*h))&3;assert(v[h]>0);Kz. a[t]=x[h][v[h]--];h=Jr;}Kz q7;Y g=Qw(1,pi),real=Kz. g-pi-co*(Kz. c-mj c)-g*mV(Kz. e-mj e);X real;qI Loom{G Ws=8;Qa small(mI V6[4],c=0;zG=Qp m5,j=0;J(;j<c mS{G z=V6[pk Xu[z][x]||V[z]. r<=z9)Qg;mh j==c m8 c==4)m3 V6[c++]=x;}}zV pC mL{Y J8=ma m2 J8+.01>=Qs||!small())X;Qi=Qp m2!pM cover(Q1))X;G Jj=1;z1<pM q mv Jj*=pM J0[i]+1;G rad=Jj<(Qs-J8)*25.e6?n:Z(n,Ws);G miss=0;z1<20&&miss<2 zB+.005<Qs mv{Xi Kz;Y gain=We(rad,Kz,Qs-.003)m2 why)Qg;if(gain>1.e-8&&Kz. c<=B&&Kz q6>Qx+1.e-13){Qi=Kz qH miss=0 mU{if(rad==n)Qg;rad=Z(n,rad*2);++miss;}}(Q9)ma;}}Q9 fluxCredit(mI d[2]mk;pR<2;z++){K0 short a[mq;mC mk,m mk,b=0;G h=ceil(-.65*Q2);jD za=0;t<topK[i];t++){mg=nbr[i][t],x=z?j:i;if(W[mb>=h)a[x][k[x]++]=z?i:j;}Zu<N>dead,s;Qb dfs=[&](Qb&&f,m9)->Qa{if(s[i])m3 s[i]=1;za=zR!m[j]){m[pT}za=zR f(f,m[j])){m[pT}m3};jD{s=dead m2!dfs(dfs,i)){dead=s;b++;}mh b*100<3*n)X;jD d[z][i]+=dead[i],d[!z][i]-=dead[m[mD;}G r=lround(.775*Q2);z1<=n;i++)z2<=n q5 W[mb+=r*(d[0][i]+d[1]mF)mM chained(Y Qs m8 ma mB;qv;initW();fluxCredit();W8::init();z1<4096 mv{V3[i]=-log(-log((i+.5)/4096.));V3[i+4096]=-log(-log((4095.+(i+.5)/4096.)/4096.));}Y J8=ma,blockT=heat*Q2;jE W5[z6 G Wu=0,Wh=0;ll X6=0;Y Wq=J8;Q5(Qc m8(chains&15)==zx;mh Wq mB;Y Jd=(Wq-J8)/(Qs-J8);Flux::capture(Jd)m2 Flux::Zz&&Jd>=Flux::late){Xi current=Qi;Y old=Qx;Loom::pC Qs);Flux::final(Qs);Qi=Qx>old+1e-12?Qp:current;Jz();jE W5[z6 Flux::Zz=0;Wq=ma m2 Wq mB;Jd=(Wq-J8)/(Qs-J8);}Repair r{};zF=Xr(qE);G tour=(ctrl&2)?Xr(tourMax):3;z2<tour mS{G d=Xr(qE)JA w=[](mC){X W[m4[k]][m4[k+mK;}m2 w(d)<w(zF))zF=d;}++chains;G lo=n,hi=0;G Jm=(ctrl&2)?dmin+Xr(dband):4+Xr(14);Kk trail[64];
qS Book book;Wl(qS quota,2,qS Kc)JA Vf=mA e){mf=m4[e],y=m4[e+1];G*p=&W[ms;book. Vi(*p,-qS S*(1+qS Wq));};Y T=(ctrl&1)?blockT:Q2*(heat*(1.-Jd)+.006*Jd);Xi keep,origin=Qi;Y orig=mj Qe();Y kbest=-1e100;G J4=0;Xg::Pending reroute{};W0::Hold V9{},saved{}z5 k=0;k<Jm;++k){r. beta=(k+1==Jm)?0.:wide+qn*(wPeak-wide);r. temp=Q2*gumb*(1.-roll*Jd)*qn;r. coeff=pi*W4;qS Wq=k;r. Kf(V9,k+2<Jm,k);r. scan(zb k&&Ks&&trail[zY. b==trail[zY. c&&qS Kc[0]&&Xr(100)<rescueProb pd p=&trail[zY m2 Ks>1){Kl<1>(r,p);Kl<-1>(r,p)mU if(mN&1)Kl<1>(r,p);Qn Kl<-1>(r,p);mh Xr(100)<probChord&&((mN&1)?Kl<1>(r):Kl<-1>(r))){mh k)Site::note(zF,r. Ja)m2 pZ V8){X9 Q3 Xg;Y continuation=pZ Z0+Qw(0.,r. Ja);Qa back=continuation+margin*Q2<pZ alt+Site::bonus(pZ Kq)m2 Kp==2)back=back&&k<=2;if(Kp==3)back=back&&Jd>.42;if(back){pZ reverse(book);V9=saved;--k;r. Xx=pZ other;r. Qf=pZ Kq;r. Ja=pZ alt;r. X1=-1.e100;++pZ Q6;}pZ V8=Q1;mh r. Ja<-1e10)Qg;Y J2=mj Qe();G oldSize=book. Kx;qS Wq=k;saved=V9;Kk q=r. Xx;trail[k]=q;q. eval();Vf(q. a);Vf(q. b);Vf(q. d)m2 q. b!=q. c)Vf(q. c);lo=Z(lo,q. a);hi=Qw(hi,q. d);q. JE);++V7;Qb Vm=[&](m9){G&w=W[m4[mD[m4[i+mK;book. post(w);W5[m4[mD=w;};Vm(q. a);Vm(q. d);Vm(qA c)m2 q. b!=q. c)Vm(qA b)qH zF=r. Qf m2(W0::Kp&1)&&k+1<Jm)V9. JE q,zF);Y Xa=mj Qe();W8::sample(zF,Xa)m2 Xa>kbest){keep=Qi;kbest=Xa;J4=k+1;mh Xg::Kp&&pZ Q6<Xg::maxBack&&r. Ja-r. X1<Xg::spread*Q2&&k+1<Jm){Y Z0=(Xa-J2)*J7;if(Z0<r. X1-Xg::trigger*Q2){pZ Qy=q;pZ other=r. Zt;pZ Jt=oldSize;pZ Z0=Z0;pZ Kq=r. Xh;pZ alt=r. X1-Xg::faith*r. temp*3.;pZ V8=Qc;}mh(V7&63)==zx;if(Wq>=Qs)Qg;mh ctrl&4){Y residual=(Xa-orig)*J7-Z(0,W[m4[zF]][m4[zF+mK)m2(W0::Kp&4)&&k+1<Jm)residual+=V9. rebate(zb residual<-(cut*Q2+branchTax*T)&&!pZ V8)Qg;}}book. undo(zb W8::Q6)W8::Xk(W8::Q6>=Jm);++Wh;if(J4&&kbest>orig+T/J7*logt[mN&65535]){Qi=keep;if(kbest!=orig)++Wu mU{Qi=origin;mh(ctrl&1)&&Wh>=cperiod){Y Kv=W3*pow(1.-Jd,coolPow)+targetEnd;blockT=X5(blockT*exp(speed*(Kv-Y(Wu)/Wh)),.004*Q2,tmax*Q2);Wu=Wh=0;mh(ctrl&8)&&mj Qe()<Qx-24.*T/J7){Qi=Qp;lo=0;hi=n;mh hi>lo m8(hi-lo)*12>n)Jz();Qn Kg(lo+1,hi)z5 i=lo;i<=hi mv W5[z6}W8::sync(qt Q3 Fray{X9 Q3 Flux;G Wt[N],bound[N],slack[N],Z8[mq,ht[CAP*8];ll V2[N],passes,Jj,arcs,trims;K7 by[N];Qk Pick{ll Qe;U Ju;G Z1,k;}Qv[CAP*2];G cutoff(mG,Qd K7&Jb){G d=t-1;J(;;mI b=Z8[t][d],Vl=0;z1<8 mv Vl+=__builtin_popcountll(Jb m5&by[b]m5);G Q6=t-1-(b-slack[b])+Vl;if(Q6==slack[b])X b;if(Q6<0||Q6>=d)X 0;d=Q6;}}Qa We(Y Qs,G Jo,Qa Jw,ll Zh){++passes;Xs*Jq=GA,*Qf=GB;
Xs&Z2=Jq[0];Z2={};G Xe[N],l[N],o[N],p[N],freq mk;jA{Wt[i]=i;o[i]=Jw?mt p:mt o;p[i]=Jw?mt o:mt p;}sort(Wt+1,Wt+qE,[&]zm{G z=JD X z?z<0:x<y;});jE{cnt[i]=0;Xy[pU Jk[pU by[pU}U Js=0,Wc=479811351;ll low=Cbase;op[0]=0;zG=Wt[i];Xe[x]=i;bound[i]=Jw?qE-z9:z4;mz=Jw?qE-z4:z9;++freq[bound[mD;Jk[mz]qh;by[bound[mD qh m2!(i&31))Z2 qr[i/32]=Js;op[i]=(U(p[x])<<32)+o[x];low+=ll(G(Js))*p[x];Js+=op[i];Wc^=Wc<<13;Wc^=Wc>>7;Wc^=Wc<<17;Kw[i]=Wc;zN}zG=Wt[i];V2[i]z3 j=1;j<i mS{G y=Wt[pk bound[i]<=qj||(Jw?anc[ms:Xu[ms))V2[i]+=JD}low+=V2[i];Qd Qb&Jr=Jw?m1 suc:m1 Xd;if(Jr pc)Z2. Xq qh;m0 y:Jr){mg=Xe[y]m2!mR=i;}}freq[i]+=freq[p4];slack[i]=i-freq[i];z2<8 mS{Jk[i]. qu|=Jk[p4]. qu;by[i]. qu|=by[p4]. qu;}mh low>Zh)m3 za=n;t;--t)m0 d=0;d qM d)Z8[t][d]=slack[t]<=d?t:Z8[t+1][d];z2<=ze G Q6=1,sz=8;Q5(sz<8*Jo)sz*=2;X3[0]. dc=low;jF{if(z8 G Xl=0;ll worst=Zh;Xw(ht,0,sz*Ji(G))JA prune=[&](){++trims;K6(Qv,Qv+Jo,Qv+Xl,[](Qd Pick&a,Qd Pick&b){X a. Qe==b. Qe?a. Ju<b. Ju:a. Qe<b. Qe;});worst=Qv[Jo]. Qe;Xl=Jo;Xw(ht,0,sz*Ji(G));z2<Xl mS{G u=Qv[j]. Ju&(sz-1)pA p5)u=(u+1)&(sz-1);p5=j+1;}}z5 g=0;g<Q6;++g){m6(g&63)&&z8 Qb&z=Jq[g];G b=cutoff(t,zE);++Jj;z1<8 mv{U K8=z. Xq m5&Jk[t]m5&by[b]m5;Q5(K8){mC=i*64+md K8);K8&=K8-1;++arcs;U a=J2(z,k);ll K3=ll(q8)-V2[k];ll v=X3[g]. dc+K3;if(v>worst)Q0;U Ju=z. Ju^Kw[k];G u=Ju&(sz-1)pA p5 pd&old=Qv[p5-1]m2 old. Ju==Ju){K7 x=zE,y=Jq[old. Z1]. Jb;x. Vd(k);y. Vd(old. k)m2!memcmp(&x,&y,Ji x))Qg;}u=(u+1)&(sz-1);}m6 p5){p5=++Xl;Qv[Xl-1]={v,Ju,g,k}mU if(v<Qv[p5-1]. Qe)Qv[p5-1]={v,Ju,g,k}m2 Xl==Jo*2)prune(qt}m6 Xl)m3 if(Xl>Jo)prune();Q6=Xl;z2<Xl mS{Qb u=Qv[j];mC=u. k;links[t]mF=(u. Z1<<9)|k;X3[j]. dc=u. Qe;Qb&y=Qf[j];y=Jq[u. Z1];y. Ju=u. Ju;y. Jb. Vd(k);y. Xq. Vd(k)z5 d=0;d<cnt[k];++d){G v=succ[k][d]m2!y. Jb. ps}m0 d=(k>>5)+1;d<=n/32;++d)y qr[d]-=op[k];}Z4(Jq,Qf);}Xi q=Qi;z7=n,h=0;pl;q. a[Jw?qE-i:i]=Wt[z&511];h=z>>9;}q pQ q. c!=X3[0]. dc||q. c>Zh)m3 Qa Jf mk;zG=q zq!x pO z9>i||z4<i)zf Qc;}Qi=q qH zV find(mL{m0 Jo:{128,1024,4096})m0 r=0;r<2;++r m8 Qh||ma mB;We(Qs,Jo,r,Jo==128?mw:B qt}Q3 Peel{X9 Q3 Flux;Qa pilot(Qd qk&p,G*J2,G*Xp,Y Qs,Xi&res){pu Q=11;
G n0=p mo,q=0,l[Q]={},a[Q][N],o[Q]mk,Wi mk,Qm mk,need0[N][Q]={};U Xo[Q],prod=1;{X9 Q3 Cup;zg<=n0;i++){Xz[i]=nxt[i]=Km[i]z3 j=qJ;j<=n0;j mH Xu[mE[p[i-mK][mE[p[j-mK])Kv[i][Km[i]++]=j;}z7=n0;i;--i)++X6,Z6(i)z5 mY<=n0;i mH Xz[i])nxt[Xz[mD=i;zg<=n0;i++)m6 Xz[i]m8 q==Q)m3 zd=i;j;j=nxt[j]mI y=mE[p[j-mK;o[q][l[q]+1]=o[q][l[q]]+pj;a[q][l[q]++]=y;}q++;}}G Z8 mk,low[N],Zx[N]z5 k=0;k<n0;k++m8 k)Wi[k]=Wi[zY+(p[k]!=p[zY+1)m2 k&&Wi[k]!=Wi[zY)Z8[Wi[k]]=k;Qm[Wi[k]]=k;mf=mE[p[k]];low[x]=0;Zx[x]=n0-1;Q5(low[x]<n0&&!W1[low[x]]qD(x))low[x]++pA Zx[x]>=0&&!W1[Zx[x]]qD(x))Zx[x]--;mh q<2)m3 G m=Wi[n0-1],D=0,off[Q][Q];jI{Xo[i]=prod;if(prod>(~U(0))/(mz+1))m3 prod*=mz+1;z2<i q5 off[mb=D,D+=(mz+1)*(qj+1)z5 k:p)m0 y=0;y<mz;y mH anc[mE[k]][m7[y]])need0[mE[k]][i]=y+1;}Qd ll Zq=pb 60;if(ll(D)*(m+1)>1300000||m>12||ll(n0+1)*D>4500000)m3 G Jt[Q],Kt=0;jI Jt[i]=Kt,Kt+=mz+1;zI d((m+1)*D),f((m+1)*D),J1(m*Kt*q),mu(J1 mo);ll tilt mk;Qb Je=mA b,m9,G s,mg){X((b*Kt+Jt[i]+s)*q+j);}JA K1=mA k,m9,G s,mg,mG){G y=m7[s]JA&x=V[y];Qa fail=need0[y]mF>t||Qw({s+t,low[y],Z8[Wi[k]]})>Z({s+t+n0-mz-qj,Zx[y],k});X 4000000000LL*fail+ll(o[i][s]+J2[k]+(q-1)*o[j][t])*x. p+ll(Xp[k])*x. o;}z5 b=0;b<m;b++mI v=Qm[b];G gp=Xp[v]-Xp[v+1],go=J2[v+1]-J2[v];jI{ll x z3 z=1;z<=mz;z++pd&u=V[m7[z-mK;x+=ll(gp)*u. o-ll(go)*u. p;jL q3!=j)J1[Je(b,i,z,j)]=-x;}}}G Zz=m?20:0;m0 it=0;it<=Zz;it++){W2(d mT,d. Qs(),Zq);W2(f mT,f. Qs(),Zq);W2(mu mT,mu. Qs(),Zq)z5 mY<q;i++)z2<p3;d[h+D*m+mz*w+qj]=f[h]z3 b=m;b>=0;b--)m0 s=mz;s>=0;s--)za=qj;t>=0;t--zW];ll&v=d[r]m2 b<m)v=d[r+D]+J1[qd]+J1[Je(b,j,t,i)]m2 s<mz)v=Z(v,d[r+w]+zP zb t<qj)v=Z(v,d[r+1]zA;mh it<Zz)m0 b=0;b<m;b++)zh<=mz;s++)za=0;t<=qj;t++zW],u=qd,v=Je(b,j,t,i)m2 s<mz)f[r+w]=Z(f[r+w],f[r]+zP zb t<qj)f[r+1]=Z(f[r+1],f[r]zA;ll z=f[r]+J1[u]+J1[v];f[r+D]=Z(f[r+D],z);z+=d[r+D]-d[h];mu[u]=Z(mu[u],z);mu[v]=Z(mu[v],z);mh z8}m0 b=m-1;b>=0;b--mI lim=Qm[b]+1;zI u(Kt),Wr((q+1)*(lim+1),Zq),suf(Wr);jI zh<=mz;s++){jL if(j!=i)u[Jt[i]+s]-=J1[qd];}G W=lim+1;Wr[0]=suf[q*W]z3 k=0;k<q;k++)m0 y=0;y<=lim;y++mI a=k*W+y,z=(q-k)*W+y;if(Wr[a]!=Zq)zh<=Z(l[k],lim-y);s++)Wr[a+W+s]=Z(Wr[a+W+s],Wr[a]+u[Jt[k]+s]zb suf[z]!=Zq)zh<=Z(l[q-1-k],lim-y);s++)suf[z-W+s]=Z(suf[z-W+s],suf[z]+u[Jt[q-1-k]+s]);}tilt[b]=tilt[b+1]+Wr[q*W+lim]m2 it==Zz)Q0;jI zh<=mz;s++){ll h=Zq;m0 v=0;v+s<=lim;v mH Wr[i*W+v]!=Zq&&JC!=Zq)h=Z(h,Wr[i*W+v]+JC zb h==Zq)Q0;ll avg=h+u[Jt[i]+s]-Wr[q*W+lim];jL q3!=j)avg+=mu[qd];jL q3!=j){mC=qd;ll z=(avg/q-mu[k])/(m+1);J1[k]+=z;if(abs(J1[k])>(pb 45))m3}}}}
zI(). Z4(f);zI(). Z4(d);zI cal((n0+1)*D)z5 mY<q;i++)z2<p3;m0 k=n0-1;k>=0;k--mI b=Wi[k],hole=Qm[b]==k&&b<m;m0 s=mz;s>=0;s--)za=qj;t>=0;t--mI r=h+D*k+s*w+t;Qb get=[&]zm{X cal[D*(k+1)+h+x*w+y]+(hole?J1[Je(b,i,x,j)]+J1[Je(b,j,y,i)]:0LL);};ll z=get(s,t)m2 k==s+t+n0-mz-qj)z+=4000000000000LL;if(s<mz&&W1[k]qD(m7[s])&&need0[m7[s]]mF<=t)z=Z(z,get(s+1,t)+zP zb t<qj&&W1[k]qD(qu[t])&&need0[qu[t]][i]<=s)z=Z(z,get(s,t+1)zA;cal[r]=z;}mh z8}Qk Item{ll Z0;U Xv;G X2,Z1;};Q7<Item>Z3={{0,0,0,-1}};G ht=Z(n0+2,19);qk Z9(1<<ht);Q7<pair<ll,G>>Wy={{0,0}};G Xl=0 pA!Wy pc){pop_heap(Wy mT,Wy. Qs())JA[f,g]=Wy zK;Wy. Kr(zb p7<0)Q0;p7=~p7 m2!(++Xl&255)&&z8 Item Qi=Z3[g];mf[Q],k=0,mass=0;jI x[i]=mj Xv/Xo[i]%(mz+1),k+=x[i],mass+=o[i][x[mD m2 k==n0){res=Q8;Q5(k)res. a[p[--k]]=~p7,g=Z3[g]. Z1;mm}jI if(x[i]<mz mI y=m7[x[mD m2!W1[k]qD(y))Q0;p8=Qc;jL if(x[j]<need0[y]mF)ok=Q1 m2!ok)Q0;U Xv=mj Xv+Xo[i];G h=(Xv*0xd15503cb18acdeb7ULL)>>(64-ht)pA Z9[h]&&Z3[Z9[h]]. Xv!=Xv)h=(h+1)&((1<<ht)-1);ll fee=mj Z0+ll(mass+J2[k])*me p+ll(Xp[k])*pj m2!Z9[h]m8 Z3 mo>=200000){m3}Z9[h]=Z3 mo;Z3 zD{pb 60,Xv,0,0});}G id=Z9[h]JA&u=Z3[id]m2 u. X2<0||u. Z0<=fee)Q0;u={fee,Xv,y,g};G z0=k+1==n0?m:Wi[k+1],h0=D*(k+1);ll key0=fee*(q-1)+tilt[z0];++x[i]z5 z=1;z<q;z++)z2<z q5 key0+=cal[h0+off[z]mF+x[z]*(qj+1)+x[qW;--x[i]m2 Wy mo>=450000)m3 Wy. emplace_back(-key0,id);push_heap(Wy mT,Wy. Qs()qt m3}ll Jj,arcs;G parts,Zd;Qa leaf(Qd qk&p,mL{G m=p mo m2 m<=1)mm G Xe[N],J2[N],Xp[N],lo[N],hi[N];K7 Zr;jA Xe[Q8 m5]=i;z7:p)Zr qs(Q8 m5);U Ju=0,Zf=37499816439ULL;z2<m mS{mf=mE[p[qW,l=z9,r=z4;Xy[x]={};jC if(pW(y))Xy[x]qs(y);Qn l=Qw(l,Xe[y]+1);jG m6 pW(y))r=Z(r,Xe[y]-1);lo[x]=l;hi[x]=r;za=0;t<m;++t)if(l<=p[t]&&p[t]<=r)W1[t]qs(x);Zf^=Zf<<13;Zf^=Zf>>7;Zf^=Zf<<17;Kw[x]=Zf;Ju^=Zf;}G o=0,w=0;jA m6 pW(Q8 m5))w+=V[Q8 m5]. p;z7=1,t=0;i<=n mv{mf=Q8 zq pW(x)){J2[t]=o;Xp[t++]=w mU o+=zl,w-=zk;}Xi q;if(pilot(p,J2,Xp,Qs,q))goto publish;{K7 dom mk;m0 z:p){G y=mE[z]z5 h:p){mf=mE[h]m2 y==x||hi[x]>hi[y]||anc[ms||anc[y][x])Q0;p8=Qc;m0 a:me suc)if(pW(a)&&!Xu[x][a]&&lo[a]<=hi[x]){ok=Q1;Qg;}m6 ok)Q0;qG=pj-zl,b=zk-me p;ll d=ll(pj)*zk-ll(zl)*me p;if(a<0||b<0 m8 d<=0||m>96)Q0;za=1;t<=n&&d>=0;++t)if(t!=x&&t!=y){G bottom=pW(t)?lo[t]:Xe[t],K2=pW(t)?hi[t]:Xe[t]m2 K2>Qw(lo[x],lo[y])&&bottom<hi[x])d+=Z(0LL,ll(a)*V[t]. p+ll(b)*V[t]. o);}mh d>0||(d==0&&x<y))dom[y]qs(x);mh z8}Qk Jx{K7 Jb;U h;G Zj;ll Xa;};Q7<Jx>a,b;Q7<J9>Z5;K0 G tab[1<<17];G J8[N];a. assign(1,Jx{Zr,Ju,0,0});Z5 qq;za=0;t<m;++t){
J8[t]=Z5 mo m2 J8[t]>12000000)m3 Xw(tab,0,Ji tab);b qq;z2<(G)a mo mS{m6(++Jj&63)&&z8 Qb&u=qu;K7 Xq;pR<8;++z){U f=u. Jb. a[z]&W1[t]zv-1 m2!u. Jb. Ze(Xy[y]))Xq qs(y);}}pR<8;++z){U f=Xq zv-qZ Xq. Ze(dom[y]))Q0;++arcs;ll Qe=u. Xa+ll(u. Zj+J2[t])*me p+ll(Xp[t])*pj;K7 Jb=u. Jb;Jb. Vd(y);U h=u. h^Kw[y];G id=h&131071;Q5(pB pd&v=b[pB-1]m2 h==v. h&&!memcmp(&v. Jb,&Jb,Ji Jb))Qg;id=(id+1)&131071;}m6 pB m8 b mo==65536)m3 b zD{Jb,h,u. Zj+pj,pb 61});pB=b mo;Z5 zD 0);}mC=pB-qZ Qe<b[k]. Xa)b[k]. Xa=Qe,Z5[J8[t]+k]=(j<<9)|y;}}mh b pc)m3 a. Z4(b);}q=Q8;z7=m-1,k=0;p2{J9 h=Z5[J8[i]+k];q. a[p[mD=h&511;k=h>>9;}}publish:q q7;G Jf mk;zG=q zq x<1 pO z9>i||z4<i)zf 1;mh q. c<mw){Qi=q qH}zV pC mL{Q7<Q7<G>>Zl(1);jA Zl[0]zD i)pA!Zl pc zB<Qs pd p=Xx(Zl zK);Zl. Kr();G m=p mo,a=0,b=0,Qp=0;z1<m mv{G lo=n,hi z3 j=i;j<m mS{Qb&v=V[mE[p[qW];lo=Z(lo,v. l);hi=Qw(hi,v. r)m2 i&&lo<=p[p4])Qg;if(j+1<m&&hi>=p[j+1]qO d=Z(j+1-i,m-j-1+i)m2 d>Qp)Qp=d,a=i,b=j+1;}mh Qp){Zl. emplace_back(p mT+a,p mT+b);p. erase(p mT+a,p mT+b);Zl zD Xx(p))mU{++parts;z2<m mS W1[j]={};Zd+=leaf(p,Qs qt qI Trim{G dropped=0;Qa K3 zm{X z4<me l||(Xu[x]&anc[y]). any()mM pC){jH{dropped+=erase_if(m1 suc,mA y){X K3(zU);});erase_if(m1 Xd,mA y){X K3(y,x);}qt}Q3 Sweep{X9 I=zX;Qd I BAD=pb 58,Zq=pb 61;G id[N],Zr[N],Xl,m,Qm[N],at[N],way[N],pa[N];I h[N],u[N],v[N],L[N],R[N],a[mq;Zu<N>Xd[N];Qa edge zm{X!Xd[ms&&!Xd[y][x];}I det zm{X I(zl)*me p-I(pj)*zk;}qk cycle zm{qk J5,Jn;J(;x;x=pa[x])J5 zD x);J(;y;y=pa[y])Jn zD y);mG=0;Q5(J5 mo&&Jn mo&&J5 zK==Jn zK){t=J5 zK;J5. Kr();Jn. Kr();}J5 zD t)pA Jn mo){J5 zD Jn zK);Jn. Kr();}Q5(J5 mo>4){Qa Zd=Q1;z1<G(J5 mo)&&!Zd;i++)zd=i+2;j<G(J5 mo)q5{m6 i&&j+1==G(J5 mo)qO r=J5[i],s=J5[pk!edge(r,s))Q0;if(h[r]-h[s]==det(r,s))J5. erase(J5 mT+qJ,J5 mT+j);Qn J5=qk(J5 mT+i,J5 mT+j+1);Zd=Qc;Qg;}m6 Zd)Qg;}X J5;}Qa field(G omit,qk&Kj){m z3 mY<=Xl;i mH Zr[i]!=omit)h[id[++m]=Zr[mD=Zq;G q[N];jB if(h[id[mD==Zq){G b=0,t=0,Z2=id[i];q[t++]=Z2;h[Z2]=pa[Z2]=0;Q5(b<t){mf=q[b++];jK{G y=id[pk!edge(zU))Q0;I hj=h[x]-det(zU)m2 h[y]==Zq)h[y]=hj,pa[y]=x,q[t++]=y;qc h[y]!=hj){m6 omit)Kj=cycle(zU);m3}}}}zV Kf(){Xl=0;I o=0,p=0;jD{mf=Q8 zq z9==z4)p+=zk;}jD{
mf=Q8 m5;Xd[x]=anc[x]z5 j=p4;j>=1;j--mI y=mE[pk Xd[ms||me r<=z9){Xd[ms=1;Xd[x]|=Xd[y];}mh z9==z4){o+=zl;p-=zk;Q0;}Zr[++Xl]=x;Qm[Xl]=i;L[Xl]=o;R[Xl]=p;}}Q9 Wk(mg,mG,G z){Qa Xp=j>=t;mC=j+G(Xp);I l=L[k]+(Xp?V[z]. o:0),r=R[k]+(Xp?0:V[z]. p)pN;m7 mF=(Qm[k]<z9||z4<Qm[k]||(Xp?Xd[z][x]:Xd[x][z]))?BAD:(m-j)*h[x]+l*zk+r*zl;}}Q9 Z6(zt at[0]=i;mg=0;do{mf=qb,zn){I Xa=a[ms-u[x]-v[zy if(zH<Qr||(zH==Qr&&!at[y]))Qr=zH,Qf=y;}u[pH)u[at[y]]+=Qr,v[y]-=Qr;Qn zH-=Qr;}j=Qf;}Q5(qb);do{mf=way[j];qb=at[x];j=x;}Q5(j);}Qa emit(G z,mG,mL{Xi X8=Q8;G Je mk,ix0 mk,Z9 mk m2 z)X8. a[Qm[t]]=z;jK{if(a[qb]mF==BAD)m3 mf=id[qb];X8. a[Qm[j+(j>=t)]]=x;ix0[x]=j;Z9[x]=qb;}jD Je[X8 m5]=i;G cnt=0;J(;;){Qa J4=Q1 pN;jG if(qp>Je[y]){mC=Z9[y],b=ix0[y],c=ix0[x]m2!k||m7[b]+a[k][c]!=m7[c]+a[k][b])m3 Z4(X8. a[qp],X8. a[Je[y]]);Z4(qp,Je[y]);Z4(at[b],at[c]);Z4(ix0[x],ix0[y]);J4=Qc;}}m6 J4)Qg m2!(++cnt&7)&&z8}jD{mf=X8 zq qp!=i||i<z9||i>z4)m3 jC if(Je[y]>=i)m3}X8 q7;Qi=X8 qH mm}Q3 RankCut{G Z3[N],nodes,dive,ways,leaves;I zero,W3,Z8;Qa Jv;Y Qs;Qa check(Qd Xi&p){Qa Jf mk;zr<=n q5{mf=p. qu m2 x<1 pO j<z9||j>z4)zf Qc;}mm}Qk Jx{G l[N],r[N],col[N],Je[N];I U[N],V0[N];Qa Kb(zt mg=0;col[0]=i;do{mf=col[j],zn m8 l[x]<=y&&y<=r[x]){I Xa=a[ms-U[x]-V0[zy mh zH<Qr||(zH==Qr&&!col[y]))Qr=zH,Qf=y;mh Qr==Zq)m3 U[pH)U[col[y]]+=Qr,V0[y]-=Qr;qc zH<Zq)zH-=Qr;}j=Qf;}Q5(col[j]);do{mC=way[j];col[j]=col[k];Je[col[qW=j;j=k;}Q5(j);mm}Qa refresh zm{G rem[2],s z3 i:{zU})if(mz>r[i])m3 qc Je[i]<mz||Je[i]>r[qw{rem[s++]=i;col[Je[mD=0;}zi<s;k++)m6 Kb(rem[k]))m3 zV penalties(mf,I*d)Qd{Kn(d,m+1,Zq);d[qp]=0;Qa Zd mk;J(;;){mg z3 pF&&d[k]<d[j])j=k m2!j)Qg;Zd[j]=Qc;m0 pF){m9=col[k]m2 mz<=j&&j<=r[i])d[k]=Z(d[k],d[j]+m7 mF-U[i]-V0[j]qt m0 k=1;k<=m;k mH k<l[x]||r[x]<k)d[k]=Zq;qc d[k]<Zq)d[k]+=a[x qL-U[x]-V0[k]mM search(G Jm);};Q3 Price{pu style=2;G calls;I J2;Qk Arc{mf,y;I Xa=0;Q7<I>F;};Q7<Arc>edges;I J3,Wo,offset,peak,firstCheck;G sweeps,updates,V8;Q9 Zv(Qd Jx&st){G p[N];Wl(st. Je,m+1,p)z5 r=0;r<=8;r++){Qa J4=Q1;qx if(p[e. x]>p[e. y])Z4(p[e. x],p[e. y]),J4=Qc m2!J4){Xi z=Q8;jB z. a[Qm[p[mD]=id[i];
if(check(z)){z q7;Qi=z qH++V8;}X;}}}I Qe(Qd Jx&z){I c=zero+offset;jB c+=a[z. col[mD[i];X c mM moveTo(Jx&z,Arc&e,I lambda m8 Jv||qo==lambda)X;++updates;I Qr=lambda-qo;offset+=Qr;qo=lambda;z7:{e. x,e. y})zc[i]q5{m7 mF+=Qr*j;zs]);}Qr=-Qr;}m6 z. Kb(e. x)||!z. Kb(e. y)zT}J3=Qe(z);Zv(z)mM adjust(Jx&z,Arc&e){mf=e. zU=e. y;Qb slope=[&](){X qm[x]+1-qm[y];}m2(!qo&&pt<=0)||pt==0)X;Qd I Jo=4000000000LL;I K2=qo,Zx=J3;Qb test=[&](I l){moveTo(z,e,l)m2 J3>Zx)Zx=J3,K2=l;}m2 pt<0)test(0)m2 pt<=0)X;I l=qo,b=J3;G p=pt z5 k=0;k<6&&pt>0&&qo<Jo;k++mI s=qm[x],t=qm[y];I Kl=a[x][t]+a[y][s]-a[x][s]-a[y][t];l=qo;b=J3;p=pt;test(zO,l+Qw(1LL,(Kl+s-t)/(2*(s-t)))));}zi<8&&pt<0&&qo>l+1;k++){I r=qo,b1=J3;G q=pt;I t=X5((b1-q*r-b+p*l+(p-q)/2)/(p-q),l+1,r-1);test(t)m2 pt>0){l=t;b=J3;p=pt;test(r);}}test(K2)mM pass(Jx&z,Arc&e,Qa Kd){mf=e. zU=e. y,k=Kd?y:x;if(qm[x]+1==qm[y])X;if(qm[x]<qm[y]&&pn[qm[y]-1]==pn[qm[x]])X;I d[N],Vd[N]m2 style==2)z. penalties(k,d);Qn m0 s=1;s<=m;s++)d[s]=(s<z. l[k]||s>z. r[k])?Zq:a[k][s]-z. U[k]-z. V0[s];I w=Zq;Qa Xt=Q1;z1<=m;i++){mg=Kd?m-i:i;I f=Kd?pn[j]:-pn[pk i)w=Z(w,f+d[j+G(Kd)]);Vd[j]=(Kd?1:-1)*Z(4000000000LL,w-f);Xt|=Vd[j]!=0;}m6 Xt)X;z2<=m q5 pn[j]+=Vd[j]z5 i:{zU})zc[i]q5{m7 mF+=i==x?Vd[j]:-Vd[j-1];zs]qt m6 z. Kb(x)||!z. Kb(y)zT}I previous=J3;J3=Qe(z)m2 J3<previous zT}Zv(z);++calls mM V7(Jx&z){J2=J3;qx{pn. resize(m+1);z2<=m q5 pn[j]=qo*j;}m6 style)X;m0 p=0;p<10;p++){I b=J3;J(Qb&e:edges m8 Jv||calls>=240||ma>=Qs||mw<=W3||mw<=J3)X;pass(z,e,!(p&1));mh p%2&&J3==b&&p>=5)X;}}Q9 pC Jx&z,G J6){jB zd:V[id[mD mW)if(Z3[j])edges zD{i,Z3[j]});Wo=peak=J3=Qe(z);Zv(z);firstCheck=mw;zi<J6;k++){I J2=J3;++sweeps;J(Qb&e:edges m8 Jv||updates>2048||ma>=Qs||mw==J3||mw<=W3)X;adjust(z,e);mh J3<=J2)X;}}}Q9 Jx::search(G Jm){X9 Q3 Price;if(Jv||mw<=W3)X;if(Jm>288||ma>=Qs zT}dive=Qw(dive,Jm);++nodes;I lb=Qe(*this),bestCut=-qZ lb>=mw||lb>W3)X;mf=0,y=0;Qa bad=Q1;qx{m9=e. x,j=e. y;if(mz>=r[j])X;I Xy=Qw(0LL,pn[qj-1]-pn[r[mD);G Wv=Je[i]+1-Je[j];lb+=Xy;I Xv=Wv>0?(I(1)<<55)+(qo+1)*Wv:pn[Je[j]-1]-pn[Je[mD-Xy;if(Xv>bestCut&&Xv>0)bestCut=Xv,x=i,y=j,bad=Wv>0;mh lb>=mw||lb>W3)X m2!bad||Jm<6)Zv(*this)m2 mw<=W3||lb>=mw||!x)X;qG=qp,b=Je[y],z=x,t=0;Qa Ko=Qc;if(bad){t=(a+b)/2;if(t<l[x])t=l[x];Ko=(t-b>=a-t)mU{G f=Z(r[x],b-1)-a,g=b-Qw(l[y],qQ)m2 f>=g){z=x;t=a+(f+1)/2;Ko=Q1 mU{z=y;t=b-g/2;Ko=Qc;}}m0 pass=0;pass<2;pass++pd w=make_unique<Jx>(*this)m2 Ko^pass)w->r[z]=Z(r[z],t-1);
Qn w->l[z]=Qw(l[z],t);w->l[y]=Qw(w->l[y],w->l[x]+1);w->r[x]=Z(w->r[x],w->r[y]-1);++ways;if(w->refresh(zU))w->search(Jm+1)m2 Jv||mw<=W3)X;}}Q9 pC Y Ka,I cutoff){Qs=Ka;W3=cutoff;Qb z=make_unique<Jx>();jK{z->col[j]=qb;z->Je[qb]=j;Z3[id[qW=j;}zero=mw;jB{z->U[i]=u[i];z->V0[i]=JB;mf=id[i];z->mz=pL+m+1,z9)-Qm);z->r[i]=pK+m+1,z4)-Qm)-1;zero-=a[Z3[mE[Qm[mD]][i];}Price::pC*z,6)m2!Jv&&mw>W3 zB<Qs)Price::V7(*z);Qn X;Z8=Price::J3;z->search(0);qI Lattice{pu CAP=32,K=8;Qq I F=1000000000000000LL,Zg=4LL<<60;G z[K],r,full,Jy,ncut;G Qu;G Qy[N],Z9[N],marker[N],Kp[N],old[N];I Jc,pr[N][CAP],nodes;Y Ka;Qa Xb=Q1;Qk Wg{G n,to[K],item[K];I J1[K];Q9 add(G dest,m9,I c){to[n]=dest;item[n]=i;J1[n++]=c;}};Q7<Wg>K4;Q7<I>Xo,w[CAP],tail[CAP],Xt;Q4 I*plane(G q){X Xo. data()+size_t(my J9(q/Qu))*Qu+q%Qu)*Qu qN I*Wk(G q){K0 I tmp[N];I*a=plane(q),*b=Xt. data()+q/Qu*Qu;jB tmp[i]=Z(F,m7+b[qw;X tmp;}Qa find(G Jm,G J6){qk fail;if(field(0,fail)){r=Jm;mm mh Jm==J6||ma>=Ka)m3 m0 x:fail){mC=1;Q5(Zr[k]!=x)k++;Z4(Zr[k],Zr[Xl]);--Xl;p8=find(Jm+1,J6);++Xl;Z4(Zr[k],Zr[Xl]zb ok){z[Jm]=x;mm mh ma>=Ka)m3}m3}Q9 setup(){full=(1<<r)-1;Qu=m+1;Jy=(full+1)*Qu;K4. resize(Jy);Xo. assign(size_t(r+1)*Qu*Qu,2*F);Xt. assign(Jy,2*F);jB Z9[id[mD=i;za=0;t<r;t++)marker[z[t]]=1<<t;zh<=full;s++){I prefix=0,suffix z3 d=0;d<r;d mH s>>d&1)prefix+=V[z[d]]. o;Qn suffix+=V[z[d]]. p pN;p8=Qc;m0 d=0;d<r;d mH(s>>d&1)?Xd[z[d]][x]:Xd[x][z[d]])ok=Q1;if(ok)Xt[s*Qu+i]=prefix*zk+suffix*zl;}zi<=m;k++mI q=s*Qu+k,j=my J9(s))+k+qZ j>Xl)Q0;m0 d=0;d<r;d++)m6(s>>d&1)){mf=z[d];p8=z9<=Qm[j]&&Qm[j]<=z4;z1<r&&ok;i++)m6(s>>i&1)&&Xd[x][z[mD)ok=Q1;if(ok)K4[q]. add(q+Qu*(1<<d),d,(L[j]+prefix)*zk+R[j]*zl);mh k==m)Q0 m2!(s&(s+1))){I*b=plane(q)pN m2 z9<=Qm[j]&&Qm[j]<=z4)b[i]=(m-k-1)*h[x]+L[j]*zk+R[j]*zl;}}}}Jc=mw;G q z3 j=1;j<=Xl q5{mf=Zr[pk!marker[x]){I c=Wk(q)[Z9[x]]m2 c==F)qy;}Jc-=c;Qy[j]=-1;q++mU{G d=mi J9(marker[x]));Qy[j]=d;Wg&t=K4[q];G u=0;Q5(u<t. n&&t. item[u]!=d)u++m2 u>=t. n)qy;}Jc-=t. J1[u];q=t. to[u];}mh q!=Jy-1)Xb=Qc;Kn(old,m+1,-1)mM gauge(){I d=v[1];jK v[j]-=d,u[j]+=d;}I We(mI q=0,k=0;I Js=Jc;zr<=Xl;j++mI d=Qy[pk d<0){Kp[++k]=q++;Q0;}Qb&g=K4[q];m9=0;Q5(i<g. n&&g. item[i]!=d)++i;q3>=g. n)qy 0;}Js+=g. J1[i];q=g. to[i];mh q!=Jy-1||k!=m)qy 0;}G Vd[N],J4=0;jK if(old[j]!=Kp[j]){old[j]=Kp[j];I*b=Wk(Kp[j]);v[j]=Zg;Vd[J4++]=qb?qb:j;qb=0;jB m7 mF=b[i],v[j]=Z(v[j],b[i]-u[qw;}z1<J4;i++)Z6(Vd[qw;gauge();Xi Zy=Q8;k=0;
zr<=Xl;j++m8 Qy[j]>=0)pV[qW=z[Qy[qW;Qn{k++;pV[qW=id[at[k]];Js+=a[at[k]qL;}}Qa Jf mk,ok=Qc;zr<=n q5{mf=Zy. qu;ok&=!Jf[x]&&z9<=j&&j<=z4;jC ok&=Jf[y];Jf[x]=Qc;mh ok){Zy pQ Zy. c!=Js)qy Js;mh Zy. c<mw){Qi=Zy;retain(qt qc Js<mw)Xb=Qc;X Js mM cut(mI d=ncut++;w[d]. resize(Jy);pX. assign(Jy,Zg);pX zK=0;pr[0][d]=Jc;jB pr[0][d]+=u[i]z5 q=Jy-2;q>=0;q--){I Qp=Zg;if(q%Qu!=m){I*b=plane(q),*z=Xt. data()+q/Qu*Qu;I t=Zg;jB t=Z(t,Z(F,b[i]+z[qw-u[qw;w[d][q]=t;if(pX[q+1]<Zg)Qp=t+pX[q+1];}Wg&g=K4[q];z2<g. n q5 Qp=Z(Qp,g. J1[j]+pX[g. to[qW);pX[q]=Qp;}}Qa uncovered(G q,G K1 m8(++nodes&1023)==0&&(ma>=Ka||nodes>5000000)){Xb=Qc;m3 mh q==Jy-1)mm Qb&g=K4[q];Qk Child{I Xa;mC,Qf;};Child opts[K+1];G k0 z3 i=(q%Qu<m?-1:0);i<g. n;i++mI to=i<0?q+1:g. to[i]m2 tail[0][to]==Zg)Q0;I mx=-Zg;m0 d=ncut-1;d>=0;d--){I z=qV[qw+pX[to];mx=Qw(mx,z)m2 mx>=mw)Qg;mh mx>=mw qO Je=k0++pA Je&&mx<opts[Je-1]. Xa)opts[Je]=opts[Je-1],--Je;opts[Je]={mx,i,to};}z2<k0 q5{m9=opts[j]. k;Qy[K1+1]=i<0?-1:g. item[i]z5 d=0;d<ncut;d++)pr[K1+1][d]=qV[qw m2 uncovered(opts[j]. Qf,K1+1))mm if(Xb)m3}m3}Qa refit(){mf[N];Zu<N>Zd;jB{x[i]=id[at[mD;m0 k=1;k<i;k mH Xd[x[k]][x[mD)m3}Qk Row{I f[2];G via[2];};Q7<Row>v(Jy);v zK. f[0]=0;v zK. f[1]=Zg;m0 X7=Jy-2;X7>=0;X7--){mC=X7%Qu;Qb&Z3=v[X7]JA&g=K4[X7]JA pay=[&zC Z(F,plane(X7)[at[mD+Xt[X7/Qu*Qu+at[mD);}z5 a=0;a<2;a++){Z3. f[a]=Zg;Z3. via[a]=-3;if(a&&(k==0||k==m))Q0;Qb offer=[&](I sum,G op m8 sum<Z3. f[a])Z3. f[a]=sum,Z3. via[a]=op;}m2 k<m){offer(v[X7+1]. f[0]+pay(a?k:k+1),-1)m2!a&&k+1<m&&!Xd[x[k+2]][x[k+mK)offer(v[X7+1]. f[1]+pay(k+2),-2);}m0 h=0;h<g. n;h++)offer(v[g. to[h]]. f[a]+g. J1[h],h);}}I c=v[0]. f[0]m2 c>=Zg/2||Jc+c>=mw)m3 G X7=0,a=0,k=0;Xi Zy=Q8;G p[N]z5 t=1;t<=Xl;t++mI h=v[X7]. via[a]m2 h==-3)m3 if(h<0){p[t]=-1;pV[t]]=x[h==-2?k+2:a?k:k+1];a=h==-2;X7++;k++mU{Qb&g=K4[X7];p[t]=g. item[h];pV[t]]=z[p[t]];X7=g. to[h];}mh X7!=Jy-1||a)m3 za=1;t<=n;t++mI b=Zy. a[t]m2 Zd[b]||t<V[b]. l||t>V[b]. r)m3 m0 y:V[b]qr)m6 Zd[y])m3 Zd[b]=Qc;}Zy pQ Zy. c!=Jc+c)m3 Qi=Zy qH Wl(p+1,Xl,Qy+1);zV pC mL{Ka=Qs;p8=Q1;G saved[N],oldn=Xl,Vc=0;Wl(Zr,Xl+1,saved);qk fail;Q5(Vc<=K&&!field(0,fail)){Vc++z5 x:fail){m9=1;Q5(i<=Xl&&Zr[i]!=x)++i;q3<=Xl)Zr[i]=Zr[Xl--];}}Xl=oldn;Wl(saved,Xl+1,Zr)m2 Vc>K)X;z7=Qw(2,Vc);i<=K&&!ok;i++)ok=find(0,i)m2!ok||!r||!m||ma mB;setup()pA ma<Qs&&!Xb){We(zb Qh||Xb||ma>=Qs||ncut>=CAP)Qg;if(refit()m8 Qh)Qg;Q0;}cut(zb!uncovered(0,0))Qg;}qT(Xt);qT(Xo);Q7<Wg>(). Z4(K4);
z1<ncut;i++)qT(w[qw,qT(tail[qw;}}Q9 pC mL{Kf(zb!Xl)X;qk Kj;G z=0 m2!field(0,Kj)){m0 x:Kj)if(field(x,Kj)){z=x;Qg;}m6 z){Lattice::pC Qs);X;}}G l=Xl+1,r=l;if(z){l=pL+Xl+1,V[z]. l)-Qm);r=pK+Xl+1,V[z]. r)-Qm)-1;}Kn(u,m+1,0);Kn(v,m+1,0);Kn(at,m+1,0);jK Wk(j,l,z);jB{Z6(i)m2 ma>Qs)X;}za=l;t<=r;t++m8 ma>Qs)X;if(t!=l){I Zo=v[1];jB{u[i]+=Zo;JB-=Zo;}mg=t-1,free=qb;qb=0;Wk(j,t,z);v[j]=Zq;jB v[j]=Z(v[j],m7 mF-u[qw;Z6(free);}p8=emit(z,t,Qs)m2 ok&&Qh)X m2!z&&!ok zB<Qs)RankCut::pC Xf*.32,B qt}Q3 Absorb{Qk Lane{G p[N],o[N],Xy[N],m;};Lane a[2];G V4[N];J9 char path[mq[2];Y Wb[mq[2];Y join(Qd Xi&Jt,Zu<N>tag,Xi&result){a[0]. m=a[1]. m=0;jD{mf=Jt m5,u=tag[x];Lane&r=a[u];mC=V4[x]=++r. m;r. p[k]=x;r. o[k]=r. o[zY+zl;G z=0;jC if(tag[y]!=u)z=Qw(z,V4[y]);r. Xy[k]=z;}Y c=Jt. g*W4,d=Jt. g*.000002;G m=a[0]. m,h=a[1]. m;Wb[0][0][0]=Wb[0][0][1]=0.;z1<=m;i++)zd=!i;j<=h q5{zo=0;u<2;u++pd&r=a[u];mC=u?j:i,b=u?i:j,x=r. p[k]JA&Qp=Wb[mb[u];Qp=-1.e80 m2!k||r. Xy[k]>b||z9>i+j||z4<i+j)Q0;G y=i-!u,z=j-u;Qb alt=mA t pd e=E[a[t]. p[t?z:y]][x];X Wb[y][z][t]+e. g-d*e. e;};Y v=alt(0),w=alt(1);path[mb[u]=w>v;Qp=Qw(v,w)-c*zk*(a[0]. o[y]+a[1]. o[z]qt G s=Wb[m][h][1]>Wb[m][h][0];Y gain=Wb[m][h][s]-(Jt. g-Q-d*Jt. e-c*(Jt. c-Cbase)zb gain>1.e-4){z7=n;i;i--pd v=path[m][h][s];result m5=a[s]. p[s?h--:m--];s=v;}result q7;}X gain mM Xk(){m6 Qh||Qp. g<=0||n<2)X;Xi p;zg<=n zB<Xf+.105;i++)zi<2;k++){Zu<N>t m2!k){t qh;m0 x:mt Xd)t qs(x)z5 x:mt suc)t qs(x)mU{t qs(Qp m5);t qs(Qp. a[i%qE]);mh join(Qp,t,p)>.0001&&p. c<=B&&p zz=p,Qx=p q6;}qI LockPair{Y fee[mq,L[N],R qX l[N],r[N],u[N],v[N];Q9 Xk(){m6 Qh||n<5||!Qp. g||ma>Xf+.13)X;qv;zJ,a=0,b=0,c=0,d=0,t=0,h=qE;Y m=pi*W4,o=.0001;jD{mg=qE-i,x=p[i];mz=t m2!sr[i])t=i;r[j]=h m2!sl[j])h=j;u[i]=0;JB=qE;jC u[i]=Qw(u[i],zZ);jG JB=Z(JB,zZ);L[i]=R[i]=-1.e80;m0 k=u[i];k<JB;k mH k<p4||k>i){Kk q=k<i?Kk{k,p4,p4,i}:Kk{p4,i,i,k};q. eval();Y g=fee[i qL=q. dx. g-pi*(mV q. dx. e+q. dc*W4)JA&s=k<i?L[i]:R[i];s=Qw(s,g);}}zg<n zB<Xf+.17;i++)zd=i+2;j<=n;j++m8 r[i]>n&&!qj)Q0;mf=p[i],y=p[pk Xu[ms)Q0;Y w=m*(ll(pj)*zk-ll(zl)*me p);
if(R[i]+L[j]+abs(w)<=o)Q0;pR<2;z++mI A=Qw({qJ,qj,z?0:r[i]}),B=Z({z4,JB-1,r[j]-1,z?r[i]-1:n});G C=Qw({me l-1,u[j],mz}),D=Z({j-2,r[i]-1,z?qj-1:n}zb A>B||C>D qO e=0,f=0;Y g=-1.e80,k=-1.e80;za=A;t<=B;t mH t>j||(t<j-1&&t<z4)){Y q=fee[i][t]+(t>j?w:0.)m2 q>g)g=q,e=t;}za=C;t<=D;t mH t<p4||(t>i&&t>=me l)){Y q=fee[j][t]+(t<i?w:0.)m2 q>k)k=q,f=t;}Y q=g+k-w;if(q>o)o=q,a=i,b=j,c=e,d=f;}mh a){Xi z;mG=0;z1<=n;i++m8 i&&i!=a&&i!=b)pP[i]m2 i==c)pP[a]m2 i==d)pP[b];}z pQ z. c<=B&&z zz=z,Qx=z q6;}}}G main(){zL;mw=pb 62;W9(0.)m2 n>1){z1<65536 mv logt[i]=log((i+.5)/65536.);z1<8&&(!Qh||i<2)mv W9(qn*.25)pE{Density::compute();W9(0.,Qc)pE Sweep::pC Xf*.32)pE{Qi=Q8;tiled(Xf*.8);}m6 Qh)Frame::Xm(Xf*.81)pE Peel::pC Xf*.26)pE Fray::find(Xf*.68);}Qi=Q8;Jz(zb!Qh)anneal(ma,Xf,Qc)m2 Qh zB+.002<Xf){Trim::pC);qv;lists(Q+n*85000.);Y fr=.09;initSpan();Y Wq=ma;anneal(Wq,Wq+(Xf-Wq)*fr,Q1);chained(Xf);}}Stitch::Xk();Absorb::Xk();LockPair::Xk()JA&res=Qh?Qp:Q8;jA printf("%d%c",res m5," \n"[i==n]);}
