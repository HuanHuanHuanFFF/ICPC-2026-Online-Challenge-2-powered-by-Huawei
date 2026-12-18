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
#define Q4 while
#define Q5 void
#define Q6 count
#define Q7 inline
#define Q8 cheap
#define Q9 bool
#define Qa vector
#define Qb true
#define Qc const
#define Qd auto
#define Qe next
#define Qf break
#define Qg value
#define Qi cur
#define Qj constexpr
#define Ql struct
#define Qm slot
#define Qn pivot
#define Qo else
#define Qp feasible
#define Qq delta
#define Qr end
#define Qt max
#define Qu choices
#define Qv best
#define Qw mandatory
#define Qx size
#define Qy before
#define Qz cost
#define J0 lower
#define J1 original
#define J2 changed
#define J3 left
#define J4 limit
#define J5 price
#define J6 total
#define J7 start
#define J8 highest
#define J9 rest
#define Ja bestVal
#define Jb progress
#define Jc pos
#define Jd seen
#define Jf sizeof
#define Jg states
#define Jh weight
#define Ji release
#define Jj bits
#define Jk clamp
#define Jl depth
#define Jm right
#define Jn unsigned
#define Jo cap
#define Jp active
#define Jq prev
#define Jr target
#define Js width
#define Ju hash
#define Jv timeout
#define Jw backwards
#define Jx State
#define Jy constant
#define Jz second
#define X0 last
#define X1 live
#define X2 weak
#define X3 reset
#define X4 stamp
#define X5 trial
#define X6 using
#define X7 val
#define X9 halted
#define Xa memcpy
#define Xb rank
#define Xd Recourse
#define Xe alternate
#define Xf arcHistory
#define Xg pre
#define Xh rescue
#define Xi scanned
#define Xj after
#define Xk owner
#define Xl ready
#define Xm pick
#define Xn Group
#define Xo base
#define Xp cross
#define Xq key
#define Xr memset
#define Xs move
#define Xt nstate
#define Xu paid
#define Xv parent
#define Xw root
#define Xx rounds
#define Xy step
#define Xz swap
#define Z0 trace
#define Z1 augment
#define Z2 desc
#define Z4 LIMIT
#define Z5 first
#define Z6 index
#define Z8 tryIt
#define Z9 cursor
#define Za fill
#define Zb intersects
#define Zc random
#define Zd num
#define Ze Plan
#define Zf ceiling
#define Zg discount
#define Zh head
#define Zi mobility
#define Zj need
#define Zk pending
#define Zl priority
#define Zm rightEnd
#define Zn row
#define Zo shift
#define Zp uint64_t
#define Zq INF
#define Zr backup
#define Zs candidate
#define Zt column
#define Zv future
#define Zw high
#define Zx top
#define Zy extra
#define Zz items
#define K0 nth_element
#define K1 Mask
#define K2 mask
#define K4 stop
#define K5 advance
#define K6 balance
#define K7 forward
#define K8 leftEnd
#define K9 prepare
#define Ka rebuild
#define Kb support
#define Kc witness
#define Ke degree
#define Kf done
#define Kg fill_n
#define Kh finish
#define Ki lowFirst
#define Kj mode
#define Kk otherPivot
#define Kl pop_back
#define Kn rescueMode
#define Ko span
#define Kp static
#define Kq table
#define Kr token
#define Ks used
#define Kt all
#define Kv out
#define Kw Pend
#define Kx cand
#define Kz oldW
#define W0 pool
#define W2 Learn
#define W3 Never
#define W4 coeff
#define W5 construct
#define W7 graph
#define W8 seed0
#define W9 share
#define Wa solve
#define Wb Edge
#define Wc Node
#define Wd attempt
#define We band
#define Wf beam
#define Wh groups
#define Wi initial
#define Wj length
#define Wk now
#define Wl pref
#define Wm radius
#define Wo task
#define Wp Move
#define Wq accepted
#define Wr diff
#define Wt float
#define Wu heap
#define Wv invB
#define Ww lost
#define Wx mean
#define Wy must
#define Wz noise
#define V1 recorded
#define V2 stack
#define V3 steps
#define V4 valid
#define V5 wait
#define V7 bitset
#define V9 del
#define Va drop
#define Vb forbid
#define Vd load
#define Ve lround
#define Vf mark
#define Vg regret
#define Vh unique_ptr
#define Vi unselected
#define Vj update
#define Vk widthChord
#define jA for(int i=1;i<=n;++i)
#define jB for(int i=1;i<=n;i++)
#define jC for(int i=1;i<=m;i++)
#define jD for(int y:V[x]. pre)
#define jE for(int x=1;x<=n;++x)
#define jF for(int t=1;t<=n;++t)
#define jG for(int i=0;i<=n;++i)
#define jH for(int y:V[x]. suc)
#define jI for(int i=0;i<q;i++)
#define jJ for(int j=1;j<=n;++j)
#define jK for(int j=0;j<=n;j++)
#define jL for(int t=L[x];t<=R[x];++t)
#define jM for(int j=1;j<=m;j++)
#define jN for(int i=0;i<=n;i++)
#define jO for(int j=0;j<q;j++)
#define m0 V[x].
#define m1 J(G
#define m2 ;if(
#define m3 X Q1;
#define m4 Qi. a
#define m5 a[i]
#define m6 i][j]
#define m7 if(!
#define m8 ){if(
#define m9 G i
#define ma __builtin_ctzll(
#define mb cpu()>=Qr
#define mc cpu()
#define me G j
#define mf [N]={}
#define mg G x
#define mh }if(
#define mi V[y].
#define mj __builtin_ctz(
#define mk Qi.
#define mm N][N]
#define mo X Qb;
#define mp . Qx()
#define mq dc=ll(po[d]-po[b])*(pp[b]-pp[a])-ll(po[b
#define ms ;++i)
#define mt x][y]
#define mv V[i].
#define mw Q8. c
#define my [j]
#define mz l[i]
#define mA Q8. a
#define mB G k
#define mC i]]
#define mD __builtin_popcount(
#define mE G t
#define mF ){G
#define mG }Q5
#define mH x][t]
#define mI Y Qr)
#define mK 1]]
#define mL ;++j)
#define mM rng()
#define mN -Ledger::S/2
#define mO p0)<<1)|((e3>e2)&(p1>p0))|((e1>e0)&(p1<=p0)
#define mP Zj[i]. has(j)){Zj[i]. set(j);succ[j][cnt[j]++]
#define mQ . begin()
#define mS Xu>=0)h-=Ledger::toll[Xu]*Q2;if(h>Jz-Zy)audit
#define mT ++)if(
#define mU {G h=Z(3,(t-1)/5);K0(a,a+h,a+t,greater<G
#define mV G(op[k]))*G(a>>32)-ll(G(a))*G(op[k]>>32
#define mW . suc
#define mX ){Za(Zn+l,Zn+p+1,neg)
#define mY id[i]
#define mZ at[j]
#define q0 a[j]
#define q1 beta*Qt(-250000,Z(0,X2))-W4*dc+temp*jitter()
#define q2 Qo if(
#define q3 Jc(b,i,s,j)
#define q4 ;}Qo
#define q5 u. b=u. c=
#define q6 G a,G b,G
#define q7 ;j++)
#define q8 .000002*
#define q9 po[a])*(pp[d]-pp[b]
#define qb );}}
#define qc z. Jc
#define qd uni()
#define qe i=1;i
#define qf e. X7
#define qg ][u]
#define qh Jc[x]
#define qi . clear()
#define qj i])
#define qk Qa<G>
#define ql n+1
#define qm J(Qd&e:edges)
#define qn . set(i)
#define qo {X9=Qb;X
#define qq q. a+q. d-q.
#define qr mu[i]
#define qt 1;u<=Qr;++u)Z8(Qn
#define qu . has
#define qv ][k]
#define qw [4][N]
#define qx . Xg
#define qy . assess()
#define qz l[j]
#define qA i>=0;--i)
#define qB f. Xs.
#define qC G a
#define qD <=n;++
#define qE ix[j]
#define qF i+1
#define qG a+1
#define qH V[j].
#define qI Ledger::
#define qJ ;}Q7
#define qK ;retain();
#define qL }}Q3
#define qM }[[gnu::always_inline]]Q7 Q5
#define qN pr[Xy][d]+(i<0?w[d][q]:g. Qz
#define qO j]]
#define qP i-1]
#define qQ Qf;Q9 bad=Q1;if
#define qR 1;if(
#define qS +Xy(k,j,t,i,s))
#define qV Qt(1.e-145,z));
#define qW Cup::
#define qX ;++k)
#define qY . push_back(
#define qZ {I d[N];Kg(d,m+1,Zq);Q9 Jd
#define z1 m1 i=0;i
#define z2 =0;m1
#define z3 m1 j=0;j
#define z4 ;m1
#define z5 m0 r
#define z6 m4[mC=W[m4[mC[m4[i+mK;
#define z7 m1 i
#define z8 m0 l
#define z9 m1 t
#define za z. col[qc[mC=0;z. U[i]=Zq;m1 j=z. mz;j<=z. r[i]q7{m5
#define zb m1 j
#define zc . m5 m2
#define zd m3 jD m7 Jd[y])m3 Jd[x]=
#define ze m1 k=0;k
#define zf )m2
#define zg m1 s=0;s
#define zh n/8 mL m1 k=1;k<256 qX{m9=j*8+mj k);Kq[j][k]=Kq[j][k&(k-1)]+(i<=n?op[i]
#define zi m0 p
#define zj m0 o
#define zk (mg,G y)
#define zl Qe=0;I Qq=Zq;Jd[j]=Qb;m1 y=1;y<=m;y++)m7 Jd[y]
#define zm [p[a+mK
#define zn . m5
#define zo m1 u
#define zp m1 j=1;j
#define zq mG run(
#define zr [p[a]][p[b+mK
#define zs [i]qX{me=Jr[i qv m2 Jd[j]==X4)Q0
#define zt . a[z];Q4(f){G y=z*64+ma f);f&=f
#define zu x=0;x qD x)m1 y=0;y qD y)W[mt
#define zv mb)m3
#define zw 0||Xi-X4>=250000){Wk=mc;X4=Xi
#define zx y]m2 X7<d[y])d[y]=X7,way[y]=j;
#define zy z. J9
#define zz r. Qn
#define zA mc>Qr)m3
#define zB jA{mg
#define zC d[y]
#define zD edge[m6
#define zE Qi=Qv;X3()
#define zF Qa<ll>
#define zG [&](
#define zH read()
#define zI ;Y p0=Qt(e0,e1),p1=Qt(e2,e3);
#define zJ Z(Jo
#define zK Xw. J9 qn;Xw. Ju^=Kr[i];
#define zL Qj G
#define zM =follow[t];u<=Qr;u=follow[u])Z8(Qn
#define zN 0;t<k[i];t++){me=m5[t]m2
#define zO +rho*e,-debt*Q2,debt*Q2)
#define zP ){Jv=Qb;X;
#define zQ x,y
#define zR topK[i];k++){me=nbr[i qv;
#define zS mF r=h+D*b+s*w+t,k=Qm[b
#define zT long long
#define zU i;j++mF w=qz+1,h=off[m6
#define zV ht[u]
#define zW [gnu::vector_size(16)]]
#define zX Zn[g]. X0
#define zY Zb(Zj[v]))y. Xl. set(v)
#define zZ Q9 ok
#define p2 =1;u<=d[i];++u){G y=x[i qg
#define p3 1LL<<
#define p4 . set
#define p5 . empty()
#define p6 {bad=Qb;Qf;mh bad)Qf;Z8(
#define p7 z. Zh;h>=0;h=X1[h]. Qe
#define p8 z*4);memmove(p+a+z+1,p
#define p9 tab[h]
#define pb sz+k-1]+b[X0
#define pc qW cover(Q1)
#define pd m2 mk c+dc>B)X;Y h=x+y
#define pe if(i!=j
#define pf i;--i){G z=links[i][h]
#define pg free[q]
#define ph e. F
#define pi d<=Qr;++d m8
#define pj [](m9){X D>0
#define pk slope()
#define pl Qm[idx]
#define pm side>0
#define pn Jo)Qf;G Qr=Z
#define pq G*p=m4
#define ps ;Q4(
#define pt (). Xz
#define pu tab[id]
#define pv z. U[i]=Z(z. U[i],m5 my-z. V0[j
#define pw q6 c,G d,mg,G y,G z,mE
#define pz m2!Qp)
#define pA k=1;k<=m;k++)m7 Kf[k]
#define pB if(good[mt)a[t++]=W[mt-
#define pC i]+=Qq;m1 y=1;y<=m;y++m8 Jd[y]
#define pD [p[b]][p[d+mK
#define pE Qt(0,
#define pF G(upper_bound(Qm+1,Qm
#define pG G(lower_bound(Qm+1,Qm
#define pH ||x>n||Jd[x]||
#define pI setup(
#define pJ ms{mg
#define pK mi o
#define pL log(Qt(
#define pM list[idx
#define pN j]m2
#define pO j]=i;mo}
#define pP i]={};
#define pQ tail[d]
#define pR U(1)<<
#define pS reroute.
#define pT Qg()
#define pU Kt qu
#define pV prob[mH
#define pW . back()
#define pX suf[(qF)*W+lim-s-v]
#define pY o[x]*p[y]-o[y]*p[x];
#define pZ apply(
#define JA |=1ull<<
#define JB r[m++]
#define JC +Xy(k,i,s,j,t))m2 t<qz
#define JD q. c
#define JE mw<=goal
X6 Q3 std;X6 ll=zT;zL N=508;Y Z4=4.52;Q7 Y mc{X clock()*(1./CLOCKS_PER_SEC);}Q3 Input{char buf[1<<16];mg=0,y=0;Q7 G Qe(m8 x>=y){x=0;y=(G)fread(buf,1,Jf buf,stdin)m2!y)X 0;}X buf[x++];}ll read(Q9 f=Q1){G c=Qe()ps c<=32&&c)c=Qe();ll a=0;Q4(c>='0'&&c<='9'){a=a*10+c-'0';c=Qe();mh f){mB=1000;a*=k;if(c=='.'){c=Qe()ps c>='0'&&c<='9'){k/=10;a+=k*(c-'0');c=Qe(qb}X a;}}Zp seed=14536031621304249141ULL;Q7 uint32_t mM{seed^=seed<<7;seed^=seed>>9;X(uint32_t)seed qJ G Xm(G n){X G((Zp(mM)*n)>>32)qJ Y qd{X(mM+.5)*0x1p-32;}Ql Wb{G g,e;};Q7 Wb operator+(Wb a,Wb b){X{a. g+b. g,a. e+b. e}qJ Wb operator-(Wb a,Wb b){X{a. g-b. g,a. e-b. e};}Ql Wc{G l,r,o,p;qk Xg,suc;};G n,m;ll B,Cbase;Y Wv;Wc V[N];G Q;Wb E[mm;G Zx[N],nt;V7<N>anc[N],Z2[N];G dl[N];Ql Ze{qC mf;ll c=0;G g=0,e=0;Q5 assess(){c=Cbase;g=Q;e=0;ll o=0;zB=m5;c+=o*zi;o+=zj;Wb s=E[a[i-mK[x];g+=s. g;e+=s. e;}}Y pT Qc{X(g==0&&n>1?-60.:log((Y)Qt(g,1)))-c*Wv-q8 e;}}Qi,Qv,Q8;Y Ja=-1e60;Q9 Qp=Q1;Q5 zH{X6 Input::read;n=zH;ll L=zH;B=zH;Wv=1./B;jA{Q+=read(1);Wc&h=V[i];h. o=zH;h. p=zH;Cbase+=L*h. p+zH*h. o;}jA jJ E[m6. g=read(1);jA jJ E[m6. e=read(1);m=zH z4 qe<=m ms{G u=zH,v=zH;V[u]mW qY v);V[v]qx qY u);}G cnt[N];jA{mv l=zH;mv r=read(zf!(cnt[i]=(G)mv Xg mp))Zx[nt++]=i;}z1<n pJ=Zx[i];z8=Qt(z8,1+(G)anc[x]. Q6());jH{mi l=Qt(mi l,z8+1);anc[y]|=anc[x];anc[y][x]=Qb m2!--cnt[y])Zx[nt++]=y;}}z7=n-1;qA{mg=Zx[i];z5=Z(z5,n-(G)Z2[x]. Q6());jD{mi r=Z(mi r,z5-1);Z2[y]|=Z2[x];Z2[y][x]=Qb;}++dl[z5];qL Stitch{zL K=32;G h[K][N],r;Q5 save(){copy_n(Qv. qG,n,h[r++%K]+1);}Ql Jx{V7<N>b;G Xq,o,l,u;};Ql Cell{Y v;mg;};G link[N][K*K];Q5 Kh(){m7 Qp||n<2||Qv. g<1||r<2)X;G m=Z(r,K),w=1;Jx p[K]{},s[2][K]{};Cell a[2][K*K];a[0][0]={0.,0};s[0][0]. u=1;Y c=Qv. g*Wv,e=Qv. g*.000002;z9=1;t<=n;t++){m7(t&63)&&mc>Z4+.08)X;Jx*old=s[1-(t&1)],*Qe=s[t&1];Cell*f=a[1-(t&1)],*g=a[t&1];G Q6=0,len=0;z1<m;i++){mg=h[i][t];Qd&v=p[i];v. b[x]=1;v. o+=zj;v. Xq^=x+x*x*512;me=0;Q4(j<Q6&&(Qe[j]. Xq!=v. Xq||Qe[j]. b!=v. b))++j;if(j<Q6)Q0;v. l=len;m1 b=0;b<w;b++){Qd&z=old[b];G y=z. Xq^v. Xq,k=y&511 m2!k||k>n||y!=k+k*k*512)Q0;Qd q=z. b;q[k]=qR q!=v. b)Q0;Y Zx=-1.e100;G at=-1;zb=z. l;j<z. u q7{Qd u=E[f[j]. x qv;Y d=f[j]. v+u. g-e*u. e;if(d>Zx)Zx=d,at=j;}link[t][len]=(at<<9)|k;g[len++]={Zx-c*(ll(z. o)*V[k]. p),k};}v. u=len;Qe[Q6++]=v;}w=Q6;
}Qd&z=s[n&1][0];Qd*f=a[n&1];mg=z. l;z7=x+1;i<z. u;i mT f[i]. v>f[x]. v)x=i;Ze Kv=Qv;z7=n;i;i--){mB=link[i][x];Kv zn=k&511;x=k>>9;}Kv qy m2 Kv. c<=B&&Kv. pT>Ja+1.e-14)Qv=Kv,Ja=Kv. pT;}mG retain(m8 mk c<mw)Q8=Qi;if(mk c<=B){Y v=mk Qg(zf v>Ja){Qp=Qb;Qv=Qi;Ja=v;Stitch::save(qb}Q3 Density{Ql Arc{G u,rev;ll flow;};Ql Cut{Qa<Arc>adj[N+2];G lev[N+2],Jc[N+2],q[N+2];Kp zL S=0,T=N;Q5 add(mg,G y,ll Jo){adj[x]qY{y,G(adj[y]mp),Jo});adj[y]qY{x,G(adj[x]mp)-1,0});}Q9 bfs(){Xr(lev,0,Jf lev);lev[0]=1;q[0]=0;G h=0,t=1;Q4(h<t){mg=q[h++];J(Qd&a:adj[x])if(a. flow>0&&!lev[a. u])lev[a. u]=lev[x]+1,q[t++]=a. u;}X lev[T];}ll push(mg,ll Jo m8 x==T)X Jo;m1&k=qh;k<(G)adj[x]mp qX{Arc&a=adj[x qv m2 a. flow>0&&lev[a. u]==lev[x]+1){ll z=push(a. u,zJ,a. flow)zf z>0){a. flow-=z;adj[a. u][a. rev]. flow+=z;X z;}}}lev[x]=0;X 0;zq){Q4(bfs()){Xr(Jc,0,Jf Jc)ps push(S,p3 60)>0){}}}};Cut net;G Vf[N],version;Y pr[N];Q5 split(Qc qk&s){ll O=0,P=0;++version;m1 x:s)O+=zj,P+=zi,Vf[x]=version,net. adj[x]qi m2 s mp>1){net. adj[0]qi;net. adj[N]qi;m1 x:s){ll z=zi*O-zj*P;if(z>0)net. add(0,x,z);q2 z<0)net. add(x,N,-z);jD if(Vf[y]==version)net. add(zQ,p3 58);}net. run();qk a,b;m1 x:s)(net. lev[x]?a:b)qY x)m2!a p5&&!b p5){split(a);split(b);X;}}Y f=5.*P/(O+5.*P)z4 x:s)pr[x]=f;mG compute(){qk Kt(n);iota(Kt mQ,Kt. Qr(),1);split(Kt);}}Q9 tile(G l,G r,mI{mB=r-l+qR k<2||k>20)m3 G id mf,pr[21]={},ok[21]={};qC[21];z1<k pJ=m4[l+i];m5=x;id[x]=1<<i;}z1<k pJ=m5;jD pr[i]|=id[y];z3<k mL if(l+j>=z8&&l+j<=z5)ok[j]|=1<<i;}Qc G L=1<<k;Qj ll inf=p3 61;Kp ll f[1<<20];Kp G poff[1<<20];Kp Jn char from[1<<20];Za(f+1,f+L,inf);f[0]=0;poff[0]z2 s=0;s<L-1;++s)if(f[s]!=inf m8(s&8191)==0&&zA G v=ok[mD s)]&~s;Q4(v){me=mj v);v&=v-qR pr[j]&~s)Q0;mE=s|(1<<j);Wc&h=V[q0];ll g=f[s]+ll(poff[s])*h. p;if(g<f[t]){f[t]=g;poff[t]=poff[s]+h. o;from[t]=j;}}mh f[L-1]==inf)m3 G z=L-1;z7=r;i>=l;--i){me=from[z];z^=1<<j;m4[i]=q0;}mo mG tiled(mI{G rmax=0,l=1;m1 qe<=n&&mc<Qr ms{rmax=Qt(rmax,V[m4[mC. r)m2 rmax==i){tile(l,i,Qr);l=qF;}}mk assess()qK}Q3 Block{X6 Bits=V7<N>;X6 U=Zp;Ql Lot{U free[8]{},X1=0;G Qe[N],Jq[N],Zw=0,Z9=0,Xb=0;Q5 open(){Qe[0]=1;jF{Qe[t]=t+1;Jq[t]=t-1;G q=t>>6;pg|=pR(t&63);X1|=pR q;}Jq[ql]=n;mG put(mg){G q=x>>6;U Jj=pg&(~U(0)<<(x&63)zf!Jj){U K2=X1&(~U(0)<<(q+1)zf!K2){Zw=ql;X;}q=ma K2);Jj=pg;}me=q*64+ma Jj);pg^=Jj&-Jj m2!pg)X1^=pR q;Zw=Qt(Zw,j)m2 j<=Z9){--Xb;if(j==Z9)Z9=Jq[j];}Qe[Jq[qO=Qe[j];Jq[Qe[qO=Jq[j];}G J7(G d m8 d<=0)X 1;Q4(Xb<d)++Xb,Z9=Qe[Z9]ps Xb>d)--Xb,Z9=Jq[Z9];X Z9+1;}};Bits Kb(Qc G*jobs,mB m8 k<1||k>n)X{};G l=1,r=ql-k;Bits pin,Xg,post;
z1<k pJ=jobs[i]m2 pin[x]||Xg[x])X{};l=Qt(l,z8-i);r=Z(r,z5-i)m2 l>r)X{};pin p4(x);Xg|=anc[x];post|=Z2[x];}Xg&=~pin;post&=~pin m2(Xg&post). any())X{};G Zh[N]{},link[N]{};jA m7 pin[i]m8 Xg[i])l=Qt(l,mv l+1)m2 post[i])r=Z(r,mv r-k);G d=Xg[i]?1:mv r;link[i]=Zh[d];Zh[d]=i;mh l>r)X{};Lot p;p. open();G m=0,Qq[N]{}z4 b=1;b qD b){zb=Zh[b];j;j=link[j]){p. put(post[j]?ql:qH l);++m;}G h=b-k+1 m2!m||p. Zw<h)Q0;G lo=p. J7(h-m),hi=Z(b+1,p. Zw);assert(lo>=1&&lo<=hi);++Qq[lo];--Qq[hi+1];}Bits ans;z9=1,v=0;t<=r;++t){v+=Qq[t]m2!v&&t>=l)ans p4(t);}X ans;qL Frame{zL K=20;X6 U=Jn;G J3[N],Jm[N],Vg[mm,order[N][K],pred[N][K],Qm[N],Va[N];ll Jg,arcs,cuts;G Js;Q9 tighten(mI{jA{m7(i&31)&&zA Qd Kb=Block::Kb(&i,1)m2 Kb. none())m3 qC=1,b=n ps!Kb[a])++a ps!Kb[b])--b;J3[i]=a;Jm[i]=b;}Za(dl,dl+ql,0);jA{mv l=J3[i];mv r=Jm[i];++dl[Jm[mC;}mo}ll tab[K][2][1024];Q7 ll at(G s,G c,me){X Vg[order[s][c]][order[s]my];}Q9 Wa(mI{Js=0;G id mf,Xo mf,Ks=0;Za(Qm,Qm+ql,0);Za(Va,Va+ql,0);jF{jE if(z8==t){G h=mj~U(Ks)zf h==K){Js=K+1;m3}Js=Qt(Js,h+1);id[x]=h;Ks|=1<<h;zb=t;j<=z5 mL order[j][h]=x;Va[z5]|=1<<h;}Qm[t]=Ks;Ks^=Va[t];mh mc>Qr||!Js)m3 ll J0=Cbase;jA zp<i mL{G u=mv o*qH p,v=qH o*mv p;G Qv=(Z2[m6||mv r<=qH l)?u:(Z2[j][i]||qH r<=mv l)?v:Z(u,v);J0+=Qv;Vg[m6=pE u-Qv);Vg[j][i]=pE v-Qv);mh J0>B)m3 Qc G Qx=1<<Js,Jj=Js/2,lo=1<<Jj,hi=Qx>>Jj;G frequency[K+1]={},J6=0,Kf=0;qk Xq(Qx);z3<Qx mL Xq[j]=frequency[mD j)]++;jF{Kf+=mD Va[t]);Xo[t]=J6;J6+=frequency[t-Kf];mh zA Qj ll inf=p3 61;Qa<Jn char>history(J6);zF Qz[]={zF(Qx,inf),zF(Qx,inf)};qk X1[2];Qz[0][0]=J0;X1[0]qY 0);jF{if(zA qC=(t-1)&1,b=1-a;X1[b]qi;ll Jy[K]z4 h=0;h<Js;++h)if(Qm[t]>>h&1){mg=order[t][h],q=0;jD if(mi r>=t)q|=1<<id[y];pred[t][h]=q;ll z=0;jJ if(qH r>=t)z+=Vg[x]my;Jy[h]=z;zp<lo mL p9[0]my=p9[0][j&(j-1)]+at(t,h,mj j))z4 j=1;j<hi mL p9[1]my=p9[1][j&(j-1)]+at(t,h,Jj+mj j));}m1 s:X1[a]){m7(++Jg&8191)&&zA ll Qg=Qz[a][s];Qz[a][s]=inf;G Qu=Qm[t]&~s,Wy=Qu&Va[t]m2 Wy m8 Wy&(Wy-1))Q0;Qu=Wy;}Q4(Qu){G h=mj Qu);Qu&=Qu-qR pred[t][h]&~s)Q0;G Qe=(s|(1<<h))&~Va[t];++arcs;ll v=Qg+Jy[h]-p9[0][s&(lo-1)]-p9[1][s>>Jj]m2 v>B){++cuts;Q0;mh v>=Qz[b][Qe])Q0;if(Qz[b][Qe]==inf)X1[b]qY Qe);Qz[b][Qe]=v;history[Xo[t]+Xq[Qe]]=h;}mh X1[b]p5)m3}Ze q=Qi;G s z2 i=n;i;--i){G h=history[Xo[i]+Xq[s]];q zn=order[i][h];s=(s|Va[qj^(1<<h);}q qy m2 s||JD!=Qz[n&1][0]||JD>B)m3 G Xb mf;
zB=q zc!x||x>n||Xb[x]||z8>i||z5<i)m3 jD m7 Xb[y])m3 Xb[x]=i;}Qi=q qK mo mG Xh(mI{m7 tighten(Qr))X;Qi=Q8;tiled(Qr)pz Wa(Qr);}}Y Zl[N];Q5 W5(Y Wz,Q9 iso=Q1){G cnt[N],rem mf;Y pri[N];ll O[N],P[N]z4 i=n-1;qA{mg=Zx[i];O[x]=zj;P[x]=zi;cnt[x]=m0 Xg mp;Qd&s=m0 suc;if(s mp>1)sort(s mQ,s. Qr(),zG m9,me){X O[i]*P[j]<O[j]*P[i];})z4 y:s)if(mi Xg mp==1&&O[x]*P[y]>O[y]*P[x]){O[x]+=O[y];P[x]+=P[y];}Zl[x]=pri[x]=5.*P[x]/(O[x]+5.*P[x])+Wz*(qd-.5)m2 iso)pri[x]=Density::pr[x]+Wz*(qd-.5);rem[x]=dl[x];}jF{G J4=t,q=0;Q4(J4<n&&(q+=rem[J4])<J4-t+1)++J4;Y Xq=-1.e80;mg=0;jJ m7 cnt[j]&&qH l<=t&&qH r<=J4&&pri[j]>Xq){x=j;Xq=pri[j];}assert(x);m4[t]=x;cnt[x]=-1;--rem[z5];jH--cnt[y];}mk assess()qK}G ix[N],po[N],pp[N],K8[N],Zm[N];G sl[N],sr[N];Wb Ww[N];G tmp[N];Q7 G le(mg){G v=K8[x]m2 v)X v;v=z8;jD v=Qt(v,ix[y]+1);X K8[x]=v qJ G ri(mg){G v=Zm[x]m2 v)X v;v=z5;jH v=Z(v,ix[y]-1);X Zm[x]=v qJ Q5 Ka(G l,G r,Q9 X3=Q1){G*a=m4;z7=l;i<=r pJ=m5;Wc&h=V[x];ix[x]=i;po[i]=po[qP+h. o;pp[i]=pp[qP+h. p;sl[i]=i-h. l;sr[i]=h. r-i;Ww[qP=E[a[i-mK[x]m2!X3){zo:h qx)Zm[u]z2 u:h mW)K8[u]=0;}}Ww[r]=E[a[r]][a[r+mK;mG X3(){Xr(K8,0,Jf K8);Xr(Zm,0,Jf Zm);Ka(1,n,Qb)qJ Q9 Zo(G b,G c,G d){m7 d)mo G*z=d>0?sr:sl;G h=abs(d)z4 j=b+1;j<=c mL if(z[j]<h)m3 mo}Q7 Q9 fwd(q6 d m8 b==qG)X ri(m4[b])>=d;z7=b;i>a;--i m8 sr[i]<d-b)m3 zb:V[m4[mC mW)if(qE>b&&qE<=d)m3}mo}Q7 Q9 rev(qC,G c,G d m8 c+1==d)X le(m4[d])<=qG;z7=c+1;i<=d;++i m8 sl[i]<c-a)m3 zb:V[m4[mC qx)if(qE>a&&qE<=c)m3}mo}Ql Wp{qC,b,c,d;ll dc;Wb dx;Q7 zZ()Qc{if(b==c m8 b-a<=d-c)X fwd(a,b,d)&&Zo(c,d,a-b);X rev(a,c,d)&&Zo(a,b,d-c);}X fwd(a,b,d)&&rev(a,c,d)&&Zo(b,c,d-c-(b-a))qJ Q5 eval(mF*p=m4;if(b==c){dx=E zr+E pD+E[p[d]]zm-Ww[a]-Ww[b]-Ww[d];mq]-q9)q4{dx=E[p[a]][p[c+mK+E[p[d]][p[b+mK+E[p[c]]zm+E pD-Ww[a]-Ww[b]-Ww[c]-Ww[d];mq]-q9)+ll(po[d]-po[c])*(pp[c]-pp[b])-ll(po[c]-po[b])*(pp[d]-pp[c]qb Q7 Q5 pZ mF*p=m4;mg=b-a,y=c-b,z=d-c m2!y m8 x<=z){Xa(tmp,p+qG,x*4);memmove(p+qG,p+b+1,z*4);Xa(p+a+z+1,tmp,x*4)q4{Xa(tmp,p+b+1,p8+qG,x*4);Xa(p+qG,tmp,z*4);}}q2 x==z){m1 qe<=x ms Xz(p[a+i],p[c+qj q4{Xa(tmp,p+qG,x*4);Xa(tmp+x,p+c+1,p8+b+1,y*4);Xa(p+qG,tmp+x,z*4);Xa(p+c+z-x+1,tmp,x*4);}mk g+=dx. g;mk e+=dx. e;mk c+=dc;if(y&&x==z){G u=po[b],v=pp[b];Ka(qG,b);u=po[b]-u;v=pp[b]-v;m1 k=b+1;k<=c qX{po[k]+=u;pp[k]+=v;}Ka(c+1,d)q4 Ka(qG,d qb;Y Q2=1;G topK[N],nbr[mm;Q5 lists(Y J5){Y s=0,s2=0;G Q6=0;
jA{Qd h=zG me){X E[m6. g-J5*q8 E[m6. e;};mE=0;jJ pe&&!anc[m6&&mv l+1<=qH r&&qH l<=mv r+1 m8 Z2[m6&&(Z2[i]&anc[j]). any())Q0;nbr[i][t++]=j;s+=h(j);s2+=h(j)*h(j);++Q6;}sort(nbr[i],nbr[i]+t,[&]zk{X h(x)>h(y);});topK[i]=t;mh Q6)Q2=Qt(50.,sqrt(Qt(0.,s2/Q6-(s/Q6)*(s/Q6))))qJ G Ko(G h){mE=mM&7;if(t<2)X h;if(t<5)X Z(h,12)m2 t==5)X Z(h,4);X 1+Xm(h)qJ G Wj(){X 1+mj(mM&0x3fff)|0x4000)qJ Q9 suggest(Wp&u,G kind){m9=1+Xm(n),x=m4[i]m2 kind<4){Q9 dir=mM&1;G h=dir?ri(x)-i:i-le(x)m2 h<1)m3 me=1+Xm(Ko(h)zf dir){u. a=i-1;q5 i;u. d=i+j q4{u. a=i-j-1;q5 i-1;u. d=i;mh kind>=2&&j>1 m8 dir)u. c=u. d-1;Qo u. b=u. qG;}}q2 kind<8 m8 i==n)m3 me=qF+Xm(Ko(n-i));u. a=i-1;u. d=j;if(kind<6 m8 mM&1)u. c=u. b=Z(i+Wj()-1,j-1);Qo q5 Qt(i,j-Wj())q4{G l=Wj(),r=(mM&1)?l:Wj(zf l+r>j-qF)m3 u. b=u. a+l;u. c=u. d-r;}}Qo{mB=topK[x]m2!k)m3 G v=nbr[x][Xm(Z(k,8+Xm(48)))];me=ix[v]m2 qF==j)m3 mE=Wj(zf qF<j m8 mM&1){u. a=i;q5 j-1;u. d=Z(n,j+t-1)q4{u. a=pE i-t);q5 i;u. d=j-1;}}Qo{u. a=j-1;u. d=i;q5(mM&1)?Z(i-1,j+t-1):Qt(j,i-t);}}mo}Y logt[65536];Q5 anneal(Y J7,Y K4,Q9 Qz){m7(K4>J7))X;Y Wi=Qz?2.5e8:Q2*.65;Y terminal=Qz?4e4:Q2*.038;m1 batch=0;;++batch){Y f=(mc-J7)/(K4-J7)m2!(f<1.))Qf;Y T=Wi*pow(terminal/Wi,f)z4 k=0;k<4096 qX{Wp v m2!suggest(v,Xm(Qz?8:12))||!v. ok())Q0;v. eval(zf!Qz&&mk c+v. dc>B)Q0;Y Wr=Qz?-Y(v. dc):v. dx. g-Qt(mk g,1000)*(q8 v. dx. e+v. dc*Wv)m2 Wr<0&&Wr<T*logt[mM&65535])Q0;v. pZ);retain(zf Qz&&Qp)X;}}}alignas(64)G W[mm,Kz[N];Y J5;Q3 Mast{G lo[N],hi[N],k0[N],Qq[mm;ll y0[mm;Q5 Vd(){m1 x=1;x<=n;x++mF a=0,b=0;ll z=0;jB if(i!=x){G c=mv o*zi,d=zj*mv p;if(anc[x][i]||mv r<=z8){++a q4 m7 Z2[x][i]&&z5>mv l){Qq[x][b++]=c-d;z+=pE d-c);}}k0[x]=a;lo[x]=Qt(a,z8-1);hi[x]=Z(a+b,z5-1);sort(Qq[x],Qq[x]+b);y0[x][a]=z;z9=0;t<b;t++)y0[x][a+t+1]=y0[x][a+t]+Qq[mH;}}ll cone zk{qC=Qt(lo[x],lo[y]-1),b=Z(hi[x],hi[y]-1)m2 a>b)X p3 55;Q4(a<b){mE=(a+b)/2;if(Qq[x][t-k0[x]]+Qq[y][t+1-k0[y]]<0)a=t+1;Qo b=t;}G d=Z2[mt||z5<=mi l?0:pE zj*mi p-pK*zi);X Qt<ll>(d,y0[x][a]+y0[y][qG]-d);}}Zp fin[N],fout[N];G wk[mm;Q5 initW(){jE jH{fin[y]JA(x&63);fout[x]JA(y&63);}J5=Qt(mk g,1);G u mf,v mf;Kp Q9 good[mm;jE z9=0;t<topK[x];++t)good[x][nbr[mH]=Qb;m1 zu=E[mt. g-Ve(q8 J5*E[mt. e);Mast::Vd()z4 x=1;x<=n;x++)z3<topK[x];j++mF y=nbr[x]my;wk[mt=Ve(Z(Q2*.47,Mast::cone(zQ)*(J5*Wv*.22)));W[mt-=wk[mt;}m1 it=0;it<3;++it){jE{qC[N],t z2 y=1;y qD y)pB v[y]m2 t)mU>());u[x]=a[h];}}m1 y=1;y qD y){qC[N],t=0;jE pB u[x]m2 t)mU>());v[y]=a[h];}}}u[0]=-accumulate(v+1,v+ql,0)/n;
v[0]=-accumulate(u+1,u+ql,0)/n;m1 zu-=u[x]+v[y]-wk[mt;}alignas(64)Wt Wz[8192];Q7 Y jitter(){uint32_t u=mM,j=u&4095;if(j==4095)j=4096+((u>>12)&4095);X Wz[j];}zT chains,V3,Xi;G spanCap[11][N],maxspan=760,swapprob=97,full=1;
Q5 initSpan(){m1 h=0;h<=10;++h)jE spanCap[h][x]=h==10?n:Z(n,2+G(maxspan*(.22+h*.17)/x));}G arcMode=1,arcGate=645,Xf=0,arcExact=5;Y arcMin=.16,arcMax=.395;Ql Arm{G floor[N],Qe[N],mid[N],ok[N];}armF,armR;Q3 Kw{G Kj=7,Ko=99,capacity=3;Y Jh=.85,minimum=.10,margin=0.,Zf=.95;Ql Hold{G Q6=0,x[3],y[3];G Jc(me=0)Qc{X j>=Q6?-1:ix[x[qO;}G debt(me=0)Qc{X j>=Q6?0:pE-W[x[qO[y[qO);}Y rebate()Qc{Qd v=zG m9){X Jk(debt(i)-minimum*Q2,0.,Zf*Q2);};X Jh*v(0);}Q9 pZ Qc Wp&q,G&p){G*a=m4;G r[7],m=0,Jq=-1;Qd Xq=zG me){X Kz[q0];};z1<Q6 ms{G z=ix[x[mC m2 a[z+1]==y[qj{JB=z;if(Jq<0)Jq=z;}}Q9 J2=Jq>=0&&Xq(Jq)+margin*Q2<Z(0,Xq(p)zf J2){p=Jq;}JB=q. a;JB=q. d;JB=qq b;if(q. b!=JD)JB=qq c;Q6=0;z1<m ms{G z=r[i],v=Xq(z)m2 z==p||v>=-minimum*Q2)Q0;me=Q6;if(j==capacity&&Kz[x[j-mK<=v)Q0;if(j==capacity)--j;Qo++Q6;Q4(j&&Kz[x[j-mK>v){x[j]=x[j-1];y[j]=y[j-1];--j;}x[j]=a[z];y[j]=a[z+1];}X J2;}};}Q3 Ledger{zL S=1<<23;G Wk,quota[2]={51,51},K6[2];Y toll[2]={.30,.08};Q7 G code(mg){X(S/2-x)>>23 qJ G age(m9){X i!=Wk qJ G lift(G&a,G&b,G&c,G&d,G m){G r=code(m),Qm=age(r)m2!K6[Qm])X-1 m2(a==m)+(b==m)+(c==m)+(d==m)>1)X-1;r*=S;a+=m==a?r:0;b+=m==b?r:0;c+=m==c?r:0;d+=m==d?r:0;X Qm;}Ql Entry{G*where,Qy;};Ql Book{Entry a[512];G Ks=0;Q5 Vf(G&x,G d){a[Ks++]={&x,x};x+=d;mG undo(G b=0){Q4(Ks>b){Qd[p,v]=a[--Ks];*p=v;}mG post(G&x m8 x<-S/2){G r=code(x),k=age(r);Vf(x,r*S);Vf(K6[k],-1 qb};}Ql Repair{G f[3],g[3],owed;Y Zy=0.,Zg=0.,low,Jo;Q9 Jp;Q5 K9(Qc Kw::Hold&V5,Q9 two,mB=0){owed=V5. Q6;z1<3 ms{f[i]=V5. Jc(i);g[i]=Z(250000,V5. debt(i));}Jp=(Kw::Kj&2)&&(Kw::Ko<0?owed||k<-1-Kw::Ko:k<Kw::Ko);Zg=two?Kw::Jh:0.;low=Kw::minimum*Q2;Jo=Kw::Zf*Q2;Zy=beta*Qt(g[0]+Zg*Jk(g[1]-low,0.,Jo),Zg*Jo)+.01 qJ Y add(pw=0){G Jq[2]={},s=0;z1<owed&&s<2 ms{G h=f[i]m2 h!=a&&h!=b&&h!=c&&h!=d)Jq[s++]=g[i];}me=Z(zQ),k=Z(z,t),l=Qt(j,k),m=Z(Qt(zQ),Qt(z,t));G one=Jk(-Z(j,k),0,250000),two=Jk(-Z(l,m),0,250000);G p=Qt({two,Z(Jq[0],one),Jq[1]});X beta*(pE Jq[0]-one)+Zg*Jk(p-low,0.,Jo));}G Qn;Y beta,temp,W4;Y J8,Jz;Wp Xs,Zr;G Qe,Xe;Q7 Q5 offer(Y h,q6 c,G d,G nx m8 h>J8){Jz=J8;Zr=Xs;Xe=Qe;J8=h;Xs. a=a;Xs. b=b;Xs. c=c;Xs. d=d;Qe=nx q4{Jz=h;Zr. a=a;Zr. b=b;Zr. c=c;Zr. d=d;Xe=nx;}}[[gnu::noinline]]Q5 audit(Y h,pw,G w m8 Jp m8 h<=Jz-beta*(pE g[0]-Jk(-w,0,250000))+Zg*Jo)-.01)X;h+=add(a,b,c,d,zQ,z,t);mh h>Jz)offer(h,a,b,c,d,b==c?w==x?a:w==y?d:a+d-b:w==x?a:w==y?b:w==z?c:d);qM Z8(q6 d){++Xi;pq;mg=W zr,y=W pD,z=W[p[d]]zm;G X2=Z(x,Z(y,z)),Xu=-qR X2<mN){G zero=0;Xu=qI lift(zQ,z,zero,X2);X2=Z(x,Z(y,z)zf Xu<0||X2<mN)X;}
ll mq]-q9)pd+z-Ck(a)-Ck(b)-Ck(d)-q1 m2 mS(h,a,b,b,d,zQ,z,0,X2);qM doSwap(m9,me){++Xi;pq;mg=W[p[i-mK[p[qO,y=W[p[qO[p[i+mK;G z=W[p[j-mK[p[mC,t=W[p[mC[p[j+mK;G X2=Z(Z(zQ),Z(z,t)),Xu=-qR X2<mN){Xu=qI lift(zQ,z,t,X2);X2=Z(Z(zQ),Z(z,t)zf Xu<0||X2<mN)X;}ll dc=ll(po[j]-po[qj*(pp[j-1]-pp[qP)-ll(pp[j]-pp[qj*(po[j-1]-po[qP)pd+z+t-Ck(i-1)-Ck(i)-Ck(j-1)-Ck(j)-q1 m2 mS(h,i-1,i,j-1,j,zQ,z,t,X2);}template<G side>Q7 G flank(Arm&f,Qc G*J4,G tau){Qc mg=pm?Qn:n-Qn,X0=n-x;pq;G room[N],block[N],V2[N],in[N];G troom=n,flat=n,mid=n;z9=1;t<=X0;++t){m9=x+t,j=pm?i:ql-i;qC=pm?i:n-i,b=Qn;G tail=pm?W[p[b]]zm:W zr;G Zh=pm?W zr:W[p[b]]zm;f. ok[t]=tail-(Kz[p[a]]/2)>=tau;in[t]=Zh-(Kz[p[a]]/2)>=tau;G J3=pm?sl[j]:sr[j],Jm=pm?sr[j]:sl[j];room[t]=troom=Z(troom,Jm);f. floor[t]=flat=Z(flat,J3);G z=J3;m1 y:(pm?V[p[qO qx:V[p[qO mW)mF s=(pm?ix[y]:ql-ix[y])-x;if(s>0)z=Z(z,s-1);q2 side<0)mid=Z(mid,-s);}block[t]=z;if(side<0)f. mid[t]=Z(mid,flat);}G Zx=0,take=X0+1,Qe=X0+1,Q6=0;G follow[N]z4 t=X0;t>=1;--t){f. Qe[t]=Qe;if(f. ok[t])Qe=t;follow[t]=take;if(in[t])take=t;}f. Qe[0]=Qe;z9=X0-1;t>=1;--t m8 block[t+1]<t)V2[Zx++]=t+1;Q4(Zx&&block[V2[Zx-mK>=t)--Zx;G Qr=Z(t+Z(room[t],J4[t]),Zx?V2[Zx-1]-1:X0);Q6+=Qr-t;if(f. ok[t]m8 pm)zo=t+qt,Qn+t,Qn+u);Qo zo=t+qt-u,Qn-t,Qn)q4{if(pm)zo zM,Qn+t,Qn+u);Qo zo zM-u,Qn-t,Qn);}}X Q6 qJ Q5 filtered(Qc G*J4){G tau=G(-Q2*(arcMin+qd*(arcMax-arcMin)));G Q6=flank<1>(armF,J4,tau);Q6+=flank<-1>(armR,J4,tau);G Jo=n-Qn;z9=1;t<=Qn;++t){Jo=zJ,armR. mid[t])ps Jo&&armF. floor[Jo]<t)--Jo m2!pn(J4[t],Jo);Q6+=Qr;if(armR. ok[t]){zo=qt-t,Qn,Qn+u)q4 zo=armF. Qe[0];u<=Qr;u=armF. Qe[u])Z8(Qn-t,Qn,Qn+u);}Xf=(Xf*15+Q6)/16;mG scan(){Jz=J8=-1e100;Qc G*J4=spanCap[Xm(1000)<full?10:Xm(10)];Qc mg=Qn;pq;if(Xm(100)<swapprob){z7=Qt(1,x);i<=Z(x+1,n)ms{G l=le(p[qj,r=ri(p[qj;zb=l;j<=r;++j m8 j<i-1 m8 ri(p[j])<i)Q0;doSwap(j,i);mh j>qF m8 le(p[j])>i)Q0;doSwap(i,j qb}mh arcMode==2||(arcMode&&Xf>=arcGate&&Xm(100)>=arcExact)){filtered(J4);X;}ll from=Xi;G Jo=n;Zp K2 z2 b=x+1;b<n;++b){K2 JA(p[b]&63);Jo=zJ,sr[b]zf!pn(b+zJ,J4[b-x]),n)m2 le(p[b+1])>x+1)Q0;Z8(x,b,b+1)z4 d=b+2;pi sl[d]<b-x)qQ(K2&fin[p[d]])zb:V[p[d]]qx)if(qE>x&&qE<=b)p6 x,b,d);}}Jo=n;K2 z2 b=x-1;b>0;--b){K2 JA(p[b+1]&63);Jo=zJ,sl[b+1]zf!Jo)Qf;G beg=Qt(b-zJ,J4[x-b]),0)m2 ri(p[b])<x)Q0;
Z8(b-1,b,x)z4 a=b-2;a>=beg;--a m8 sr[qG]<x-b)qQ(K2&fout zm)zb:V zm mW)if(qE>b&&qE<=x)p6 a,b,x);}}Jo=n;m1 a=x-1;a>=0;--a){Jo=zJ,sr[qG])z4 j:V zm mW)if(qE>x)Jo=zJ,qE-x-1)m2!pn(n,x+zJ,J4[x-a]))z4 d=x+1;pi sl[d]<x-a)Qf;Z8(a,x,d);}}Xf=(15*Xf+G(Xi-from))/16;}};G Vk=36,probChord=9,topChord=6;G Kn=3,rescueProb=100;template<G D>Q9 Xp(Repair&f,Qc Wp*Xh=nullptr){Qc mg=D>0?f. Qn:n-f. Qn;pq;Qd Qm=pj?i:ql-i;};Qd node=zG m9){X p[Qm(i)];};Qd J5=zG m9,me){X D>0?W[p[mC[p[j+mK:W[p[n-qO[p[n-i+mK;};Qd rm=pj?sr[i]:sl[ql-i];};Qd lm=pj?sl[i]:sr[ql-i];};Ql Chord{qC,c,v,w;Y Xq;};Chord list[10];G Q6=0;Qd Zx=zG qC,G c){m7 rm(qG))X;if(D>0?le(p[c+1])>qG:ri(p[n-c])<n-a)X;G v=J5(a,c),w=J5(c,a)m2 Xh){G X2=Z(v,w)m2 X2>=mN||qI code(X2)!=qI Wk||!qI K6[0])X;X2==v?v+=qI Wk*qI S:w+=qI Wk*qI S;if(Z(v,w)<mN)X;list[Q6++]={a,c,v,w,0.};X;mh Z(v,w)<mN)X;Y Xq=v+w-J5(a,a)-J5(c,c)-f. beta*Z(0,Z(v,w))*.83+f. temp*jitter(zf Q6==topChord&&Xq<=list[Q6-1]. Xq)X;G idx=Q6<topChord?Q6++:Q6-1;Q4(idx&&pM-1]. Xq<Xq){pM]=pM-1];--idx;}pM]={a,c,v,w,Xq};}m2 Xh){G h[]={Xh->a,Xh->a+Xh->d-Xh->b,Xh->d};z3<3 mL m1 k=j+1;k<3 qX{qC=D>0?h[j]:n-h[k],c=D>0?h[k]:n-h[pN(Kn==3||x==a||x==c)&&c>=a+2&&c<n)Zx(a,c);}}q2 x<n){m1 c=x+2;c<n;++c)Zx(x,c)z4 a=0;a<x-1;++a)Zx(a,x);}G ml[N],mr[N];Q9 won=Q1;zo=0;u<Q6;++u){Qd[a,c,v,w,ignore]=list[u];G len=c-a,umax=a,hi=c;m1 d=c+1;d<=Z(n,c+Vk);++d m8 lm(d)<len)qQ(d>c+1)m1 y:(D>0?V[node(d)]qx:V[node(d)]mW)){mE=Qm(ix[y]zf t>a&&t<=c){bad=Qb;Qf;}mh bad)Qf;hi=d;mh hi==c)Q0;ml[c]=mr[c]=n;z7=c-1;i>a;--i){ml[i]=Z(ml[qF],lm(qF));mr[i]=Z(mr[qF],rm(qF));}G lim=n;G ox=D>0?po[c]-po[a]:po[n-a]-po[n-c];G px=D>0?pp[c]-pp[a]:pp[n-a]-pp[n-c]z4 b=qG;b<=Z(c-1,a+Vk);++b){lim=Z(lim,rm(b)zf!lim)Qf;m1 y:(D>0?V[node(b)]mW:V[node(b)]qx)){mE=Qm(ix[y]zf t<=c)umax=Qt(umax,t);mh umax>b)Q0;G Qr=Z({hi,b+lim,b+len+mr[b]})z4 d=Qt(c+1,b+len-ml[b]);pi b==qG&&d==c+1)Q0;G oy=D>0?po[d]-po[b]:po[n-b]-po[n-d];G py=D>0?pp[d]-pp[b]:pp[n-b]-pp[n-d];ll dc=D*(ll(px)*oy-ll(ox)*py)m2 mk c+dc>B)Q0;G m=J5(b,d),t=J5(d,b);G X2=Z(Z(v,w),Z(m,t)zf X2<mN)Q0;Y z=v+w+m+t-J5(a,a)-J5(b,b)-J5(c,c)-J5(d,d)-f. W4*dc-f. beta*Qt(-250000,Z(X2,0))+f. temp*jitter(zf Xh){z-=qI toll[0]*Q2;mh f. Jp&&z>f. J8-f. Zy)z+=D>0?f. add(a,b,c,d,v,w,m,t):f. add(n-d,n-c,n-b,n-a,v,w,m,t)m2 z>f. J8){f. Zr=f. Xs;f. Xe=f. Qe;f. Jz=f. J8;f. J8=z;won=Qb;if(D>0){qB a=a;qB b=b;qB c=c;qB d=d q4{qB a=n-d;qB b=n-c;qB c=n-b;qB d=n-a;}G where=X2==v?a:X2==w?a+d-b:X2==m?d:a+d-c;f. Qe=D>0?where:n-where;}}}}X won;}Q3 W2{Y Kv[N],in[N];Ql Note{mg,y,w;Y Qg;};Note notes[128];G Q6=0,every=2100,X0=0;G prior[mm;Y rho=.039,Jd=.1,debt=.25,ridge=.03;
Q5 init(){jG Xa(prior[i],W[i],Jf W[qj;mG sample(mB,Y Qg){mg=m4[k],y=m4[k+1];notes[Q6++]={zQ,prior[mt,Qg};mG Kh(Q9 truncated){Y Zv=notes[Q6-1]. Qg;z7=Q6-1;qA{Qd[zQ,w,Qg]=notes[i]m2 qF<Q6||!truncated){Y gap=(Zv-Qg)*J5;Y estimate=(-w+Kv[x]+in[y]zf estimate>Jd*Q2){Y e=Jk(gap-estimate,-Q2,Q2);Kv[x]=Jk((1.-rho*ridge)*Kv[x]zO;in[y]=Jk((1.-rho*ridge)*in[y]zO;}}Zv=Qt(Zv,Qg);}Q6=0;mG sync(m8 V3-X0<every)X;X0=V3;mg[N],y[N];jG x[i]=G(Kv[qj,y[i]=G(in[qj;jG z3<=n mL W[m6=prior[m6-x[i]-y[j];pq;jG Kz[p[mC=W[p[mC[p[i+mK;qL Flux{zL CAP=4096,ITEM=CAP*4,HASH=8192;X6 U=Zp;Ql K1{U a[8]{};Q5 set(m9){a[i>>6]|=pR(i&63);mG V9(m9){a[i>>6]&=~(pR(i&63));}Q9 has(m9)Qc{X(a[i>>6]>>(i&63))&1;}Q9 Zb(Qc K1&b)Qc{U v z2 j=0;j<8 mL v|=q0&b. q0;X v!=0;}};Ql Xn{K1 J9,Xl;U Xg[16],Ju;G d,Zh,alt;Q9 anchor;};Ql Label{ll dc;Y X7;Wt Xb;G Jq,group,k,Qe;};Xn GA[CAP],GB[CAP];Label W0[ITEM],X1[CAP];G links[N][CAP],Qm[HASH],Zz,Wh;K1 Zj[N],Ji[N],due[N],Kx[N];G succ[mm,cnt[N];U Kr[N],op[N],Kq[64][256];Y w[mm,arc[N],Wx,coef,gate=-1.25,impair=-.22,gamma=-.11,quad=-.016;Q9 rev;G Xx=7;Y Zi=0,freedom=89;Y late=.862;G Wf=640,Wm=120,J4=12,preserve=1;Q7 G rk(mg){X rev&&x?ql-x:x;}Y tangent;Ze Xv;G atB[N],rankB[N],preB[N],sucB[N];Q9 weighted=Q1;Y W9=.285,Zo=0.,bval[N];Q5 Xe(){Zo=0.;jF{mg=Xv. a[rk(t)],k=rk(ix[x]);atB[t]=k;rankB[k]=t;preB[k]=atB[t-1];sucB[atB[t-mK=k;}sucB[atB[n]]=0;jG{Y v=Qt(Wx,w[i][sucB[mC);bval[i]=v;Zo+=W9*(v-arc[i]qb Q7 Y credit(mB,Qc K1&r){mg=sucB[k];Y a=k==n||r qu(k+1)?arc[k]:Wx;Y b=!x||r qu(x)?bval[k]:Wx;X a+W9*(b-a)qJ G diffB(Qc Xn&z,mE,mB){X z. alt+zy qu(atB[t])-(rankB[k]<=t);mG K9(mF*p=m4;Xn&Xw=GA[0];Xw={};Xw. anchor=Qb;Xw. Zh=0;X1[0]={0,0.,0.f,0,0,0,-1};Wh=1;Y q=q8 Qt(mk g,1);coef=Qt(mk g,1)*Wv;Wx=0.;U x=1399123439;jG{Ji[pP due[pP Zj[pP Kx[pP cnt[i]=0;G u=p[rk(i)];op[i]=rev?(U(V[u]. o)<<32)+V[u]. p:(U(V[u]. p)<<32)+V[u]. o;x^=x<<13;x^=x>>7;x^=x<<17;Kr[i]=x;z3<=n mL{G v=p[rk(j)];G r=rev?E[v qg. e:E[u][v]. e;w[m6=(rev?W[v qg:W[u][v])+Ve(q8 J5*r)-q*r;if(w[m6>=Q2*gate||j==qF)Kx[i]p4(j);}arc[i]=w[i][i==n?0:qF];Wx+=arc[i];}Wx=Wx/(ql)+impair*Q2;Xe();jA{G u=p[rk(i)];Qc Wc&h=V[u];due[rev?ql-h. l:h. r]qn;Ji[Qt(rev?ql-h. r:h. l,i-Wm)]qn;Qc Qd&pred=rev?h mW:h qx;if(pred p5)Xw. Xl qn;m1 v:pred){me=rk(ix[v]zf!mP=i;}}zK}X1[0]. X7=Zo-credit(0,Xw. J9)z4 t=2;t qD t)m1 q=0;q<8;++q)Ji[t]. a[q]|=Ji[t-1]. a[q];U J6=0;jJ{m7(j&31))Xw qx[j/32]=J6;J6+=op[j];}z3<=zh:0);}
}Q7 U Qy(Qc Xn&g,mB){m9=k>>5,b=i*4;Jn r=Jn(g. J9. a[k>>6]>>(i%2*32))&((1u<<(k&31))-1);X g qx[i]+Kq[b][r&255]+Kq[b+1][(r>>8)&255]+Kq[b+2][(r>>16)&255]+Kq[b+3][r>>24];}Q3 Fare{Y W9=.41,Jo=1.25;Wt Zv[mm;Q5 init(){zB=m4[rk(i)],r=rev?ql-z8:z5;ll Qv z2 t=n;t>=i;--t m8 t<r&&!Zj[t+1]qu(i)){Qv+=ll(G(op[qj)*G(op[t+1]>>32)-ll(G(op[i]>>32))*G(op[t+1]);Qv=Qt(Qv,0LL)q4 Qv=0;Zv[t][i]=Wt(W9*zJ*Q2,coef*Qv)qb}Q7 Y subtotal(Qc Xn&g,mE,G Z5 m8 Z5>t)X 0.;Y q=0.;z7=Z5>>6;i<=(t>>6)ms{U Jj=g. J9 zc i==t>>6)Jj&=~U(0)>>(63-(t&63))ps Jj){q+=Zv[t][64*i+ma Jj)];Jj&=Jj-1;}}X q;}}Q7 Wt trim(m8 Zz<=Wf)X-1e30f;K0(W0,W0+Wf,W0+Zz,[](Qc Label&a,Qc Label&b){X a. Xb>b. Xb;});Zz=Wf;X W0[Wf]. Xb;}Q9 optimize(mI{K9();Fare::init();Xn*Jp=GA,*Qe=GB;jF{if(zv Zz=0;Wt worst=-1e30f;m1 g=0;g<Wh;++g){m7(g&255)&&zv Xn&z=Jp[g];G f=0,Qw=0;z1<8 ms{U Jj=zy zc!f&&Jj)f=i*64+ma Jj);U d=Jj&due[t]zc d m8 Qw||(d&(d-1))){Qw=-1;Qf;}Qw=i*64+ma d);}mh Qw<0)Q0;if(t-f>Wm m8 Qw&&Qw!=f)Q0;Qw=f;}Y fare=Fare::subtotal(z,t,f);G d=z. d+zy qu(t);Qd add=zG mB){G nd=d-(k<=t),bd=diffB(z,t,k)m2 Z(nd,bd)>J4)X;U a=Qy(z,k);ll Wr=ll(mV);Y X7=-1e100;G sel=-1;m1 h=p7){Y r=X1[h]. X7+w[X1[h]. k qv m2 r>X7)X7=r,sel=h;}X7-=coef*Wr;if(zy qu(k-1))X7+=(1.-W9)*(Wx-arc[k-1]);G b=preB[k]m2 zy qu(b))X7+=W9*(Wx-bval[b]zf t==n)X7+=w[k][0]-credit(k,zy);Y env=weighted?nd+W9*(bd-nd):Y(Z(nd,bd));Wt Zl=X7+fare-(k<=t?Fare::Zv[t qv:0.f)+Q2*env*(gamma+quad*env)m2 preserve&&((k==t&&z. anchor)||(k==atB[t]&&!z. alt)))Zl=1e30f;if(Zl<worst)X;W0[Zz++]={X1[sel]. dc+Wr,X7,Zl,sel,g,k,nd}m2 Zz==ITEM)worst=trim();}m2 Qw m8 z. Xl qu(Qw)&&Ji[t]qu(Qw))add(Qw)q4{z1<8 ms{U Jj=z. Xl zn&Ji[t]zc!Jj)Q0;if(gate>-9.){U can z2 h=p7)can|=Kx[X1[h]. k]zc i==f/64)can|=pR(f&63);Jj&=can;}Q4(Jj){mB=i*64+ma Jj);Jj&=Jj-1;add(k qb}}m7 Zz)m3 trim(zf t==n)Qf;Xr(Qm,0,Jf Qm);Wh z2 h=0;h<Zz;++h){Qd u=W0[h];mB=u. k;links[t][h]=(u. Jq<<9)+k;Qc Xn&z=Jp[u. group];K1 r=zy;r. V9(k);U Ju=z. Ju^Kr[k];G idx=Ju&(HASH-1)ps pl){Qd&old=Qe[pl-1]m2 old. Ju==Ju&&!memcmp(&old. J9,&r,Jf r))Qf;idx=(idx+1)&(HASH-1);}m7 pl){Xn&y=Qe[Wh];pl=++Wh;y=z;y. Ju=Ju;y. J9=r;y. alt=diffB(z,t,k);y. d=u. Qe;y. Zh=-1;y. anchor=!y. d;y. Xl. V9(k);z1<cnt[k]ms{G v=succ[k][i]m2!r. zY;}z7=(k>>5)+1;i<=n/32 ms y qx[i]-=op[k];}Xn&y=Qe[pl-1];u. Qe=y. Zh;y. Zh=h;u. X7-=credit(k,r);X1[h]=u;}Xz(Jp,Qe);}tangent=-1e90;G at=-1;z1<Zz ms if(W0[i]. X7>tangent&&mk c+W0[i]. dc<=B)tangent=W0[i]. X7,at=i;if(at<0)m3
Ze X5=Qi;X5. a[rk(n)]=m4[rk(W0[at]. k)]z4 i=n-1,h=W0[at]. Jq;pf;X5. a[rk(i)]=m4[rk(z&511)];h=z>>9;}X5 qy m2 X5. pT>Ja+1e-14){Qv=X5;Ja=X5. pT;Stitch::save();}mo}Q9 V1=Q1;Q5 capture(Y Jb){m7 V1&&Jb>=.25){Xv=Qv;V1=Qb;}mG final(mI{Y begin=mc m2 begin+.004>=Qr)X;zE;Zi=0. m2!V1)Xv=Qi;zB=m4[i];Zi+=Z(i-le(x),120)+Z(ri(x)-i,120);}Zi*=.5/n;if(Zi>freedom)X;Y K4=begin+(Qr-begin)*(Zi>53?.55:.92);Y factor=sqrt(480./n)*Jk(sqrt((K4-begin)/.49),.25,1.1);G Xo=Jk(G(Wf*factor),64,1800),miss=0;Y pace=0.;z1<Xx ms{Y a=mc,J3=K4-a;if(J3<.004||miss>=3)Qf;rev=i&1;zE;weighted=i>=3;Wf=Xo;if(i>=2){Wf=Jk(G(Xo*(.72+qd*.93)),64,2048);Wm=43+Xm(137);gate=-.95-.55*qd;gamma=-.038-.14*qd;impair=-.095-.215*qd;quad=-.004-.018*qd;mh pace>0 m8 J3<pace*74)Qf;Wf=Z(Wf,G(Z(3000.,J3*.82/pace)));}Y Vf=Ja m2!optimize(K4))Qf;Y speed=(mc-a)/Wf;pace=pace?.4*pace+.6*speed:speed;if(Ja>Vf+1e-14)miss=0;Qo++miss;}(Q5)mc;qL Site{Y Qg[N],avg;Y bonus(mE){X Jk(.83*Qg[t],-.65*Q2,.65*Q2);mG note(mE,Y Qe){Y y=Qt(0.,Qe)-pE-W[m4[t]][m4[t+mK);Y a=Jk(y,-2.*Q2,2.*Q2);avg+=.0017*(a-avg);Qg[t]+=.116*(a-avg-Qg[t]qb Q3 Xd{G Kj=1,maxBack=5;Y margin=.09,faith=.35,trigger=.14,spread=.69;Ql Pending{Wp J1,other;G Kk,Xo,Q6;Y Xu,alt;Q9 V4;Q5 reverse(qI Book&book){book. undo(Xo);qC=J1. a,b=J1. b,c=J1. c,d=J1. d;Wp m{a,a+d-c,a+d-b,d,0,{}};m. eval();m. pZ)z4 i:{a,b,c,d})Kz[z6--W2::Q6;}};}G ctrl=7;Y heat=.275,gumb=.067,wide=.94;Y goal=.47,tmax=.59,targetEnd=.024,cut=.32;Y coolPow=1.,roll=.50,wPeak=1.012,branchTax=2.3,speed=.8;G dmin=9,dband=43,cperiod=40,tourMax=3;Q3 Cup{zL K=4;G Xk[N],Jd[N],X4,nxt[N],Jr[mm,Ke[N];G q,Wo[K][N],Qx[K];Q9 Z1(m9){ze<Ke zs m2!Xk[j]){Xk[pO}ze<Ke zs;Jd[j]=X4;if(Z1(Xk[j])){Xk[pO}m3}Q9 cover(Q9){jA{Xk[i]=nxt[i]=Ke[i]z2 j=qF;j<=n mL{mg=m4[i],y=m4[pN Z2[mt||z5<=mi l)Jr[i][Ke[i]++]=j;}}z7=n;i;--i){++X4;Z1(i);}q=0;jA if(Xk[i])nxt[Xk[mC=i;Qo++q;if(q>K||q<2)m3 q=0;jA m7 Xk[qj{Qx[q]z2 j=i;j;j=nxt[j])Wo[q][++Qx[q]]=m4[j];++q;}mo qL Loom{X6 Byte=Jn char;Qj Y neg=-1e90;zL Jo=80000000;G d[4],x qw,ch[N],r[N],O qw,P qw,lo qw,hi qw;G dep[4]qw,J7 qw,Kh qw,beg[N],L[N],H[N];G bot[mm,Zx[mm,X4[mm,rank0[N],J3[4]qw,Jm[4]qw;Ql Arena{G r=0,m=0,c=0;Vh<Y[]>buf;Vh<G[]>addr;Vh<Byte[]>Z0;Q5 reserve(qC,G b,mE m8 r<a)buf. X3(),buf. X3(new Y[r=a]zf m<b)addr. X3(),addr. X3(new G[m=b]zf c<t)Z0. X3(),Z0. X3(new Byte[c=t]qb arena;Y a[mm,b[mm,z[mm,w[mm,co;
G why,Jg,rows,Ks;Q7 Y fee(m9,mB,G y){X co*(ll(O[i][d[mC-O[i qv)*mi p-ll(P[i][d[mC-P[i qv)*pK);mG pI G rad){G id[]={0,1,2,3};z1<qW q ms z3<i mL if(qW Qx[id[mC>qW Qx[id[qO)Xz(mY,id[j]);z1<4 ms{d[i]=i<qW q?qW Qx[id[mC:0;zo p2=qW Wo[id[mC[u];ch[y]=i;r[y]=u;O[i qg=O[i][u-1]+pK;P[i qg=P[i][u-1]+mi p;}}z1<4 ms{zo p2;lo[i qg=Qt(mi l,lo[i][u-1]+1);z3<4 mL dep[m6[u]=dep[m6[u-1]z4 p:mi Xg)dep[i][ch[p]qg=Qt(dep[i][ch[p]qg,r[p]);}hi[i][d[mC=n;zo=d[i];u;--u)hi[i][u-1]=Z(V[x[i qg]. r,hi[i qg)-1;}G m=0;jA{G y=m4[i];rank0[y]=i;if(ch[y])beg[++m]=i;}beg[m+1]=ql;zp<4 mL{mB z2 u=0;u<=d[j];++u m8 u>rad)lo[j qg=Qt(lo[j qg,rank0[x[j][u-rad]]zf u+rad<d[j])hi[j qg=Z(hi[j qg,rank0[x[j][u+rad+mK-1)ps k<d[0]&&dep[0]my[k+1]<=u)++k;J7[j qg=dep[j][0 qg;Kh[j qg=k;}}m1 qe<4 ms zp<4 mL pe){qC=0,b z2 u=0;u<=d[i];++u){Q4(a<=d[j]&&(hi[j][a]<lo[i qg||a<dep[m6[u]))++a;Q4(b<d[j]&&lo[j][b+1]<=hi[i qg&&dep[j][i][b+1]<=u)++b;J3[m6[u]=a;Jm[m6[u]=b;}}G l=0,h=0;z1<=m ms{Q4(h<d[0]&&lo[0][h+1]-h-1<=i)++h;Q4(l<d[0]&&hi[0][l]-l<i)++l;L[i]=Qt(l,beg[pE i-rad)]-i);H[i]=Z(h,beg[Z(m,i+rad)+1]-1-i);}Y g=Qt(1,mk g);co=g*Wv;Qd Qz=zG G u,G v){X E[u][v]. g-q8 g*E[u][v]. e;}z4 v=1;v qD v){Y Xo=Qz(x[ch[v]][r[v]-1],v)z4 u=0;u qD u)w[u][v]=Qz(u,v)-Xo;}zo=0;u qD u)ze<=d[0]qX{a[u qv=w[x[0 qv qg;b[u qv=w[u][x[0 qv];z[u qv=fee(0,k,u);}}X6 D2[zW=Y;X6 I2[zW=zT;Q7 D2 Vd(Qc Y*p){D2 v;Xa(&v,p,16);X v qJ I2 readTag(Qc ll*p){I2 v;Xa(&v,p,16);X v qJ Q5 store(Q5*p,Qc Qd&v){Xa(p,&v,16)qJ D2 mx(D2 x,D2 y){X x>y?x:y;}Y Wa(G rad,Ze&Kv,mI{Jg=rows=Ks=why=0 m2!pc||qW q>4){why=2;X neg;}pI rad);G K=d[0]+1,A=d[1]+1,B=d[2]+1,C=d[3]+1,sz=B*C*K;arena. reserve(4*sz,A*B*C,zJ,A*sz));Y*buf=arena. buf. get();G*addr=arena. addr. get();Byte*Z0=arena. Z0. get();Xr(X4,-1,Jf X4);G v[4]={},Xy[]={0,0,C,1}z4&u=v[1];u<A;++u)m1 v2=J3[1][2 qg;v2<=Jm[1][2 qg;++v2){v[2]=v2;m1 v3=Qt(J3[1][3 qg,J3[2][3][v2]),e=Z(Jm[1][3 qg,Jm[2][3][v2]);v3<=e;++v3){m7(rows++&1023)&&mb){why=1;X neg;}v[3]=v3;G h=u+v2+v3;G l=L[h],p=H[h],id=v2*C+v3;m1 qe<4 ms{me=v[i];l=Qt(l,Qt(J7[m6,lo[m6-h));p=Z(p,Z(Kh[m6,hi[m6-h));mh l>p)Q0;if(Jg+p-l+1>Jo){why=3;X neg;}addr[u*B*C+id]=Jg-l;Byte*path=Z0+Jg;Jg+=p-l+1;ll tag[N];Xr(tag+l,0,(p-l+1)*Jf(ll));Y*dst=buf+id*K;G X0[]={0,x[1 qg,x[2][v2],x[3][v3]}z4 qe<4 ms{Y*Zn=dst+i*sz m2!v[i]mX m2!h)Zn[0]=0;Q0;}me=v2-(i==2),k=v3-(i==3)m2 X4[j qv!=u-(i==1)mX;Q0;}G ll=Qt(l,bot[j qv),rr=Z(p,Zx[j qv)m2 ll>rr mX;Q0;}Za(Zn+l,Zn+ll,neg);Za(Zn+rr+1,Zn+p+1,neg);G y=X0[i];Y f z2 c=1;c<i;++c)f+=fee(c,v[c],y);Y d1=i==1?0:w[X0[mK[y],d2=i==2?0:w[X0[2]][y],d3=i==3?0:w[X0[3]][y];Y*src=dst-Xy[i]*K;G k0=ll;J(;k0<rr;k0+=2){mB=k0;D2 e0=Vd(src+k)+Vd(a[y]+k),e1=Vd(src+sz+k)+d1,e2=Vd(src+2*sz+k)+d2,e3=Vd(src+3*sz+k)+d3;
D2 p0=mx(e0,e1),p1=mx(e2,e3),e=mx(p0,p1);I2 s=p1>p0;I2 t=(s&2)|((s?(e3>e2):(e1>e0))&1);store(Zn+k,e+Vd(z[y]+k)+f);store(tag+k,readTag(tag+k)|(t<<(i*2)));}m1 k=k0;k<=rr qX{Y e0=src[k]+a[y qv,e1=src[sz+k]+d1,e2=src[2*sz+k]+d2,e3=src[3*sz+k]+d3 zI mE=((p1>mO);Zn[k]=Qt(p0,p1)+z[y qv+f;tag[k]|=t<<(i*2);}}dst[l]=h?neg:0.;path[0]=tag[l]z4 k=l+1;k<=p qX{Y e0=dst[k-1],e1=dst[pb[mK[k],e2=dst[2*pb[2]qv,e3=dst[3*pb[3]qv zI path[k-l]=tag[k]|((p1>mO);dst[k]=Qt(p0,p1);}++Ks;X4[v2][v3]=u;bot[v2][v3]=l;Zx[v2][v3]=p;}}Y Qv=neg;G h=-1;z1<4 ms if(buf[(qF)*sz-1]>Qv)Qv=buf[(qF)*sz-1],h=i;if(h<0){why=4;X neg;}z1<4 ms v[i]=d[i];Kv=Qi;z9=n;t;--t){G where=addr[(v[1]*B+v[2])*C+v[3]]+v[0];G Jq=(Z0[where]>>(2*h))&3;assert(v[h]>0);Kv. a[t]=x[h][v[h]--];h=Jq;}Kv qy;Y g=Qt(1,mk g),real=Kv. g-mk g-co*(Kv. c-mk c)-g*q8(Kv. e-mk e);X real;qL Loom{G Wm=8;Q9 small(mF V2[4],c=0;zB=Qv zn,j=0;J(;j<c mL{G z=V2[pN Z2[z][x]||V[z]. r<=z8)Qf;mh j==c m8 c==4)m3 V2[c++]=x;}}mo zq mI{Y J7=mc m2 J7+.01>=Qr||!small())X;Qi=Qv m2!pc)X;G Jg=1;z1<qW q ms Jg*=qW Qx[i]+1;G rad=Jg<(Qr-J7)*25.e6?n:Z(n,Wm);G miss=0;z1<20&&miss<2&&mc+.005<Qr ms{Ze Kv;Y gain=Wa(rad,Kv,Qr-.003)m2 why)Qf;if(gain>1.e-8&&Kv. c<=B&&Kv. pT>Ja+1.e-13){Qi=Kv qK miss=0 q4{if(rad==n)Qf;rad=Z(n,rad*2);++miss;}}(Q5)mc;}mG fluxCredit(mF d[2]mf;m1 z=0;z<2;z++){Kp short a[mm;mB mf,m mf,b=0;G h=ceil(-.65*Q2);jB z9=0;t<topK[i];t++){me=nbr[i][t],x=z?j:i;if(W[m6>=h)a[x][k[x]++]=z?i:j;}V7<N>dead,s;Qd dfs=zG Qd&&f,m9)->Q9{if(s[i])m3 s[i]=1;z9=zN!m[j]){m[pO}z9=zN f(f,m[j])){m[pO}m3};jB{s=dead m2!dfs(dfs,i)){dead=s;b++;}mh b*100<3*n)X;jB d[z][i]+=dead[i],d[!z][i]-=dead[m[mC;}G r=Ve(.775*Q2);jN jK W[m6+=r*(d[0][i]+d[1]my);}Q3 Cal{G L[N],R[N],cl[N],seq[mm,len[N],q;Y Jh[mm,prob[mm,logw[mm;Q5 pI){q=0;pc;jA m7 qW Xk[qj{mB z2 j=i;j;j=qW nxt[j]){mg=m4[j];seq[q][k++]=x;cl[x]=q;}len[q]=k;G l=0,r=ql;z3<k mL{mg=seq[q]my;L[x]=l=Qt(l+1,z8);}zb=k-1;j>=0;--j){mg=seq[q]my;R[x]=r=Z(r-1,z5);}++q;}mG project(){m1 c=0;c<q;++c){z1<len[c]pJ=seq[c][i],y=i?seq[c][qP:0;Y z=i?0:1,J6=0;me=L[y];jL{if(y)Q4(j<t&&j<=R[y])z+=prob[y][j++];J6+=(pV=Jh[mH*qV}Y inv=1./J6;jL pV*=inv;}Y a[N],b[N],*source=a,*Jr=b;G y z2 i=len[c]-1;qA{mg=seq[c][i],j=R[y];Y z=y?0:1,v,J6=0,w z2 t=R[x];t>=L[x];--t m8 y)Q4(j>t&&j>=L[y])z+=source[j--];J6+=(pV*=qV w+=(Jr[t]=Jh[mH*qV}v=1./J6;Y inv=1./w;
jL pV*=v,Jr[t]*=inv;y=x;Xz(source,Jr qb mG fit(){Qj Y mass=2.,rate=.8,Xp=.5;zL Xx=8;Y pay mf,O[N],P[N],s[N],o=0,p=0;jE o+=zj,p+=zi;jF{O[t]=o/n;P[t]=p/n;}Y W4=mass*J5*Wv/Q2;m1 Xy=0;Xy<Xx;++Xy){Y u=0,v=0,so[N],sp[N];jF{so[t]=W4*(u+.5*O[t]);sp[t]=W4*(v+.5*P[t]);u+=O[t];v+=P[t];}jE jL logw[mH=sp[t]*zj-so[t]*zi-pay[t]m2 Xy&&Xp>0)jE jH if(cl[x]!=cl[y]){Y a=0,b=0;me=L[x]z4 t=L[y];t<=R[y]&&t<=R[x];++t){Q4(j<t&&j<=R[x])a+=prob[x][j++];logw[y][t]+=Xp*pL.0001,a));}j=R[y]z4 t=R[x];t>=L[x]&&t>=L[y];--t){Q4(j>t&&j>=L[y])b+=prob[y][j--];logw[mH+=Xp*pL.0001,b)qb jE{Y hi=*max_element(logw[x]+L[x],logw[x]+R[x]+1);jL Jh[mH=exp(Qt(-24.,logw[mH-hi));}project();Za(s+1,s+ql,0.);Za(O+1,O+ql,0.),Za(P+1,P+ql,0.);jE jL{s[t]+=pV;O[t]+=zj*pV,P[t]+=zi*pV;}jF{pay[t]+=rate*pL 1.e-8,s[t])qb qL Odds{Y edge[mm,mu[N],var[N];Q5 calendar(){Cal::pI);Cal::fit();Y s mf,Jr mf;jB{Y v z2 t=Cal::L[i];t<=Cal::R[i];t++){Y a=Cal::prob[i][t];s[t]+=a;qr+=a*t;v+=t*t*a;}var[i]=Qt(16.,v-qr*mu[qj;}{Y q=.5;jB q+=s[i],Jr[i]=q-s[i]*.5;jB{Y t z2 j=Cal::L[i];j<=Cal::R[i]q7 t+=Jr[j]*Cal::prob[m6;qr=.35*qr+.65*t;}}mG scale(){Y a[N],b[N];Za(a,a+ql,1.)z4 h=0;h<=12;h++){Za(b,b+ql,0.);jN jK b[j]+=zD*m5;jK b[j]=1./Qt(b[j],1.e-60);Y c mf;jN{jK{Y q=zD*b[j];c[i]+=q;if(h==12)zD=q*m5;}c[i]*=m5;mh h==12){X;}jB m5*=exp(-.75*Jk(pL c[i],1.e-70)/Qt(c[0],1.e-70)),-2.5,2.5));}mG make(){jB{ze<zR Y t=qr+1.-mu[j];Y a=.3*Z(t*t/(100.+var[i]+var[j]),12.);zD=exp(Jk((W[m6/Q2-a)/.16,-23.,16.));}Qd endpoint=zG Y d){X exp(-1.875*Z(12.,d*d/(100.+var[qj));}m2 mv l==1)edge[0][i]=endpoint(qr-1.)m2 mv r==n)edge[i][0]=endpoint(n-mu[qj;}scale();mG patch(){calendar();make();{Y a mf;jB ze<zR Y q=.55*zD*(mu[j]-qr-1)/(var[i]+var[j]+75.);m5+=var[i]*q;q0-=var[j]*q;}jB qr=Jk(qr+m5,1.,Y(n));make();}Y m=0;jN jK if(zD>0){Qd&p=zD;Y b=-.16*pL.01,1.-p));m+=p*b;p=b;}m/=n+1.;jN jK{Y v=zD-m;if(zD>0){W[m6+=Ve(Q2*v qb}mG chained(Y Qr m8 mb)X;zE;initW();fluxCredit();Odds::patch();W2::init();z1<4096 ms{Wz[i]=-log(-log((i+.5)/4096.));Wz[i+4096]=-log(-log((4095.+(i+.5)/4096.)/4096.));}Y J7=mc,blockT=heat*Q2;jG Kz[z6 G Wq=0,Wd=0;ll X4=0;Y Wk=J7;Q4(Qb m8(chains&15)==zw;mh Wk>=Qr)X;Y Jb=(Wk-J7)/(Qr-J7);Flux::capture(Jb)m2 Flux::Xx&&Jb>=Flux::late){
Ze current=Qi;Y old=Ja;Loom::run(Qr);Flux::final(Qr);Qi=Ja>old+1e-12?Qv:current;X3();jG Kz[z6 Flux::Xx=0;Wk=mc m2 Wk>=Qr)X;Jb=(Wk-J7)/(Qr-J7);}Repair r{};zz=Xm(ql);G tour=(ctrl&2)?Xm(tourMax):3;z3<tour mL{G d=Xm(ql);Qd w=[](mB){X W[m4[k]][m4[k+mK;}m2 w(d)<w(zz))zz=d;}++chains;G lo=n,hi=0;G Jl=(ctrl&2)?dmin+Xm(dband):4+Xm(14);Wp trail[64];qI Book book;copy_n(qI quota,2,qI K6);Qd Vb=zG G e){mg=m4[e],y=m4[e+1];G*p=&W[mt;book. Vf(*p,-qI S*(1+qI Wk));};Y T=(ctrl&1)?blockT:Q2*(heat*(1.-Jb)+.006*Jb);Ze keep,origin=Qi;Y orig=mk pT;Y kbest=-1e100;G J2=0;Xd::Pending reroute{};Kw::Hold V5{},saved{}z4 k=0;k<Jl qX{r. beta=(k+1==Jl)?0.:wide+qd*(wPeak-wide);r. temp=Q2*gumb*(1.-roll*Jb)*qd;r. W4=mk g*Wv;qI Wk=k;r. K9(V5,k+2<Jl,k);r. scan(zf k&&Kn&&trail[k-1]. b==trail[k-1]. c&&qI K6[0]&&Xm(100)<rescueProb){Qd p=&trail[k-1]m2 Kn>1){Xp<1>(r,p);Xp<-1>(r,p);}q2 mM&1)Xp<1>(r,p);Qo Xp<-1>(r,p);mh Xm(100)<probChord&&((mM&1)?Xp<1>(r):Xp<-1>(r))){mh k)Site::note(zz,r. J8)m2 pS V4){X6 Q3 Xd;Y continuation=pS Xu+Qt(0.,r. J8);Q9 back=continuation+margin*Q2<pS alt+Site::bonus(pS Kk)m2 Kj==2)back=back&&k<=2;if(Kj==3)back=back&&Jb>.42;if(back){pS reverse(book);V5=saved;--k;r. Xs=pS other;r. Qe=pS Kk;r. J8=pS alt;r. Jz=-1.e100;++pS Q6;}pS V4=Q1;mh r. J8<-1e10)Qf;Y Qy=mk pT;G oldSize=book. Ks;qI Wk=k;saved=V5;Wp q=r. Xs;trail[k]=q;q. eval();Vb(q. a);Vb(q. b);Vb(q. d)m2 q. b!=JD)Vb(JD);lo=Z(lo,q. a);hi=Qt(hi,q. d);q. pZ);++V3;Qd Vj=zG m9){G&w=W[m4[mC[m4[i+mK;book. post(w);Kz[m4[mC=w;};Vj(q. a);Vj(q. d);Vj(qq c)m2 q. b!=JD)Vj(qq b)qK zz=r. Qe m2(Kw::Kj&1)&&k+1<Jl)V5. pZ q,zz);Y X7=mk pT;W2::sample(zz,X7)m2 X7>kbest){keep=Qi;kbest=X7;J2=k+1;mh Xd::Kj&&pS Q6<Xd::maxBack&&r. J8-r. Jz<Xd::spread*Q2&&k+1<Jl){Y Xu=(X7-Qy)*J5;if(Xu<r. Jz-Xd::trigger*Q2){pS J1=q;pS other=r. Zr;pS Xo=oldSize;pS Xu=Xu;pS Kk=r. Xe;pS alt=r. Jz-Xd::faith*r. temp*3.;pS V4=Qb;}mh(V3&63)==zw;if(Wk>=Qr)Qf;mh ctrl&4){Y residual=(X7-orig)*J5-Z(0,W[m4[zz]][m4[zz+mK)m2(Kw::Kj&4)&&k+1<Jl)residual+=V5. rebate(zf residual<-(cut*Q2+branchTax*T)&&!pS V4)Qf;}}book. undo(zf W2::Q6)W2::Kh(W2::Q6>=Jl);++Wd;if(J2&&kbest>orig+T/J5*logt[mM&65535]){Qi=keep;if(kbest!=orig)++Wq q4{Qi=origin;mh(ctrl&1)&&Wd>=cperiod){Y Jr=goal*pow(1.-Jb,coolPow)+targetEnd;blockT=Jk(blockT*exp(speed*(Jr-Y(Wq)/Wd)),.004*Q2,tmax*Q2);Wq=Wd=0;mh(ctrl&8)&&mk pT<Ja-24.*T/J5){Qi=Qv;lo=0;hi=n;mh hi>lo m8(hi-lo)*12>n)X3();Qo Ka(lo+1,hi)z4 i=lo;i<=hi ms Kz[z6}W2::sync(qb Q3 Fray{
X6 Q3 Flux;G Wo[N],bound[N],slack[N],Z5[mm,ht[CAP*8];ll Wy[N],passes,Jg,arcs,trims;K1 by[N];Ql Pick{ll Qg;U Ju;G Xv,k;}Qu[CAP*2];G cutoff(mE,Qc K1&J9){G d=t-1;J(;;mF b=Z5[t][d],Vi=0;z1<8 ms Vi+=__builtin_popcountll(J9 zn&by[b]zn);G Q6=t-1-(b-slack[b])+Vi;if(Q6==slack[b])X b;if(Q6<0||Q6>=d)X 0;d=Q6;}}Q9 Wa(Y Qr,G Jo,Q9 Jw,ll Zf){++passes;Xn*Jp=GA,*Qe=GB;Xn&Xw=Jp[0];Xw={};G Xb[N],l[N],o[N],p[N],freq mf;jA{Wo[i]=i;o[i]=Jw?mv p:mv o;p[i]=Jw?mv o:mv p;}sort(Wo+1,Wo+ql,[&]zk{G z=pY X z?z<0:x<y;});jG{cnt[i]=0;Zj[pP Ji[pP by[pP}U J6=0,W8=479811351;ll low=Cbase;op[0]=0;zB=Wo[i];Xb[x]=i;bound[i]=Jw?ql-z8:z5;mz=Jw?ql-z5:z8;++freq[bound[mC;Ji[mz]qn;by[bound[mC qn m2!(i&31))Xw qx[i/32]=J6;op[i]=(U(p[x])<<32)+o[x];low+=ll(G(J6))*p[x];J6+=op[i];W8^=W8<<13;W8^=W8>>7;W8^=W8<<17;Kr[i]=W8;zK}zB=Wo[i];Wy[i]z2 j=1;j<i mL{G y=Wo[pN bound[i]<=qz||(Jw?anc[mt:Z2[mt))Wy[i]+=pY}low+=Wy[i];Qc Qd&Jq=Jw?m0 suc:m0 Xg;if(Jq p5)Xw. Xl qn;m1 y:Jq){me=Xb[y]m2!mP=i;}}freq[i]+=freq[qP;slack[i]=i-freq[i];z3<8 mL{Ji[i]. q0|=Ji[qP. q0;by[i]. q0|=by[qP. q0;}mh low>Zf)m3 z9=n;t;--t)m1 d=0;d qD d)Z5[t][d]=slack[t]<=d?t:Z5[t+1][d];z3<=zh:0);}G Q6=1,sz=8;Q4(sz<8*Jo)sz*=2;X1[0]. dc=low;jF{if(zv G Zd=0;ll worst=Zf;Xr(ht,0,sz*Jf(G));Qd prune=zG){++trims;K0(Qu,Qu+Jo,Qu+Zd,[](Qc Pick&a,Qc Pick&b){X a. Qg==b. Qg?a. Ju<b. Ju:a. Qg<b. Qg;});worst=Qu[Jo]. Qg;Zd=Jo;Xr(ht,0,sz*Jf(G));z3<Zd mL{G u=Qu[j]. Ju&(sz-1)ps zV)u=(u+1)&(sz-1);zV=j+1;}}z4 g=0;g<Q6;++g){m7(g&63)&&zv Qd&z=Jp[g];G b=cutoff(t,zy);++Jg;z1<8 ms{U K2=z. Xl zn&Ji[t]zn&by[b]zn;Q4(K2){mB=i*64+ma K2);K2&=K2-1;++arcs;U a=Qy(z,k);ll Zy=ll(mV)-Wy[k];ll v=X1[g]. dc+Zy;if(v>worst)Q0;U Ju=z. Ju^Kr[k];G u=Ju&(sz-1)ps zV){Qd&old=Qu[zV-1]m2 old. Ju==Ju){K1 x=zy,y=Jp[old. Xv]. J9;x. V9(k);y. V9(old. k)m2!memcmp(&x,&y,Jf x))Qf;}u=(u+1)&(sz-1);}m7 zV){zV=++Zd;Qu[Zd-1]={v,Ju,g,k};}q2 v<Qu[zV-1]. Qg)Qu[zV-1]={v,Ju,g,k}m2 Zd==Jo*2)prune(qb}m7 Zd)m3 if(Zd>Jo)prune();Q6=Zd;z3<Zd mL{Qd u=Qu[j];mB=u. k;links[t]my=(u. Xv<<9)|k;X1[j]. dc=u. Qg;Qd&y=Qe[j];y=Jp[u. Xv];y. Ju=u. Ju;y. J9. V9(k);y. Xl. V9(k)z4 d=0;d<cnt[k];++d){G v=succ[k][d]m2!y. J9. zY;}m1 d=(k>>5)+1;d<=n/32;++d)y qx[d]-=op[k];}Xz(Jp,Qe);}Ze q=Qi;z7=n,h=0;pf;q. a[Jw?ql-i:i]=Wo[z&511];h=z>>9;}
q qy m2 JD!=X1[0]. dc||JD>Zf)m3 Q9 Jd mf;zB=q zc!x pH z8>i||z5<i)zd Qb;}Qi=q qK mo mG find(mI{m1 Jo:{128,1024,4096})m1 r=0;r<2;++r m8 Qp||mb)X;Wa(Qr,Jo,r,Jo==128?mw:B qb}Q3 Peel{X6 Q3 Flux;Q9 pilot(Qc qk&p,G*Qy,G*Xj,Y Qr,Ze&res){zL Q=11;G n0=p mp,q=0,l[Q]={},a[Q][N],o[Q]mf,We mf,Qm mf,need0[N][Q]={};U Jh[Q],prod=1;{X6 Q3 Cup;m1 qe<=n0;i++){Xk[i]=nxt[i]=Ke[i]z2 j=qF;j<=n0;j mT Z2[mA[p[i-mK][mA[p[j-mK])Jr[i][Ke[i]++]=j;}z7=n0;i;--i)++X4,Z1(i)z4 qe<=n0;i mT Xk[i])nxt[Xk[mC=i;m1 qe<=n0;i++)m7 Xk[i]m8 q==Q)m3 zb=i;j;j=nxt[j]mF y=mA[p[j-mK;o[q][l[q]+1]=o[q][l[q]]+pK;a[q][l[q]++]=y;}q++;}}G Z5 mf,low[N],Zw[N]z4 k=0;k<n0;k++m8 k)We[k]=We[k-1]+(p[k]!=p[k-1]+1)m2 k&&We[k]!=We[k-1])Z5[We[k]]=k;Qm[We[k]]=k;mg=mA[p[k]];low[x]=0;Zw[x]=n0-1;Q4(low[x]<n0&&!Kx[low[x]]qu(x))low[x]++ps Zw[x]>=0&&!Kx[Zw[x]]qu(x))Zw[x]--;mh q<2)m3 G m=We[n0-1],D=0,off[Q][Q];jI{Jh[i]=prod;if(prod>(~U(0))/(mz+1))m3 prod*=mz+1;z3<i q7 off[m6=D,D+=(mz+1)*(qz+1)z4 k:p)m1 y=0;y<mz;y mT anc[mA[k]][m5[y]])need0[mA[k]][i]=y+1;}Qc ll Zq=p3 60;if(ll(D)*(m+1)>1300000||m>12||ll(n0+1)*D>4500000)m3 G Xo[Q],Ko=0;jI Xo[i]=Ko,Ko+=mz+1;zF d((m+1)*D),f((m+1)*D),Qz(m*Ko*q),mu(Qz mp);ll tilt mf;Qd Jc=zG G b,m9,G s,me){X((b*Ko+Xo[i]+s)*q+j);};Qd Xy=zG mB,m9,G s,me,mE){G y=m5[s];Qd&x=V[y];Q9 fail=need0[y]my>t||Qt({s+t,low[y],Z5[We[k]]})>Z({s+t+n0-mz-qz,Zw[y],k});X 4000000000LL*fail+ll(o[i][s]+Qy[k]+(q-1)*o[j][t])*x. p+ll(Xj[k])*x. o;}z4 b=0;b<m;b++mF v=Qm[b];G gp=Xj[v]-Xj[v+1],go=Qy[v+1]-Qy[v];jI{ll x z2 z=1;z<=mz;z++){Qd&u=V[m5[z-mK;x+=ll(gp)*u. o-ll(go)*u. p;jO pe)Qz[Jc(b,i,z,j)]=-x;}}}G Xx=m?20:0;m1 it=0;it<=Xx;it++){Za(d mQ,d. Qr(),Zq);Za(f mQ,f. Qr(),Zq);Za(mu mQ,mu. Qr(),Zq)z4 qe<q;i++)z3<zU;d[h+D*m+mz*w+qz]=f[h]z2 b=m;b>=0;b--)m1 s=mz;s>=0;s--)z9=qz;t>=0;t--zS];ll&v=d[r]m2 b<m)v=d[r+D]+Qz[q3]+Qz[Jc(b,j,t,i)]m2 s<mz)v=Z(v,d[r+w]JC)v=Z(v,d[r+1]qS;mh it<Xx)m1 b=0;b<m;b++)zg<=mz;s++)z9=0;t<=qz;t++zS],u=q3,v=Jc(b,j,t,i)m2 s<mz)f[r+w]=Z(f[r+w],f[r]JC)f[r+1]=Z(f[r+1],f[r]qS;ll z=f[r]+Qz[u]+Qz[v];f[r+D]=Z(f[r+D],z);z+=d[r+D]-d[h];mu[u]=Z(mu[u],z);mu[v]=Z(mu[v],z);mh zv}m1 b=m-1;b>=0;b--mF lim=Qm[b]+1;zF u(Ko),Wl((q+1)*(lim+1),Zq),suf(Wl);jI zg<=mz;s++){jO if(j!=i)u[Xo[i]+s]-=Qz[q3];}G W=lim+1;Wl[0]=suf[q*W]z2 k=0;k<q;k++)m1 y=0;y<=lim;y++mF a=k*W+y,z=(q-k)*W+y;if(Wl[a]!=Zq)zg<=Z(l[k],lim-y);s++)Wl[a+W+s]=Z(Wl[a+W+s],Wl[a]+u[Xo[k]+s]zf suf[z]!=Zq)zg<=Z(l[q-1-k],lim-y);s++)
suf[z-W+s]=Z(suf[z-W+s],suf[z]+u[Xo[q-1-k]+s]);}tilt[b]=tilt[b+1]+Wl[q*W+lim]m2 it==Xx)Q0;jI zg<=mz;s++){ll h=Zq;m1 v=0;v+s<=lim;v mT Wl[i*W+v]!=Zq&&pX!=Zq)h=Z(h,Wl[i*W+v]+pX zf h==Zq)Q0;ll avg=h+u[Xo[i]+s]-Wl[q*W+lim];jO pe)avg+=mu[q3];jO pe){mB=q3;ll z=(avg/q-mu[k])/(m+1);Qz[k]+=z;if(abs(Qz[k])>(p3 45))m3}}}}zF pt(f);zF pt(d);zF cal((n0+1)*D)z4 qe<q;i++)z3<zU;m1 k=n0-1;k>=0;k--mF b=We[k],hole=Qm[b]==k&&b<m;m1 s=mz;s>=0;s--)z9=qz;t>=0;t--mF r=h+D*k+s*w+t;Qd get=[&]zk{X cal[D*(k+1)+h+x*w+y]+(hole?Qz[Jc(b,i,x,j)]+Qz[Jc(b,j,y,i)]:0LL);};ll z=get(s,t)m2 k==s+t+n0-mz-qz)z+=4000000000000LL;if(s<mz&&Kx[k]qu(m5[s])&&need0[m5[s]]my<=t)z=Z(z,get(s+1,t)JC&&Kx[k]qu(q0[t])&&need0[q0[t]][i]<=s)z=Z(z,get(s,t+1)qS;cal[r]=z;}mh zv}Ql Item{ll Xu;U Xq;G X0,Xv;};Qa<Item>Zn={{0,0,0,-1}};G ht=Z(n0+2,19);qk Z6(1<<ht);Qa<pair<ll,G>>Wu={{0,0}};G Zd=0 ps!Wu p5){pop_heap(Wu mQ,Wu. Qr());Qd[f,g]=Wu pW;Wu. Kl(zf zX<0)Q0;zX=~zX m2!(++Zd&255)&&zv Item Qi=Zn[g];mg[Q],k=0,mass=0;jI x[i]=mk Xq/Jh[i]%(mz+1),k+=x[i],mass+=o[i][x[mC m2 k==n0){res=Q8;Q4(k)res. a[p[--k]]=~zX,g=Zn[g]. Xv;mo}jI if(x[i]<mz mF y=m5[x[mC m2!Kx[k]qu(y))Q0;zZ=Qb;jO if(x[j]<need0[y]my)ok=Q1 m2!ok)Q0;U Xq=mk Xq+Jh[i];G h=(Xq*0xd15503cb18acdeb7ULL)>>(64-ht)ps Z6[h]&&Zn[Z6[h]]. Xq!=Xq)h=(h+1)&((1<<ht)-1);ll fee=mk Xu+ll(mass+Qy[k])*mi p+ll(Xj[k])*pK m2!Z6[h]m8 Zn mp>=200000){m3}Z6[h]=Zn mp;Zn qY{p3 60,Xq,0,0});}G id=Z6[h];Qd&u=Zn[id]m2 u. X0<0||u. Xu<=fee)Q0;u={fee,Xq,y,g};G z0=k+1==n0?m:We[k+1],h0=D*(k+1);ll key0=fee*(q-1)+tilt[z0];++x[i]z4 z=1;z<q;z++)z3<z q7 key0+=cal[h0+off[z]my+x[z]*(qz+1)+x[qO;--x[i]m2 Wu mp>=450000)m3 Wu. emplace_back(-key0,id);push_heap(Wu mQ,Wu. Qr()qb m3}ll Jg,arcs;G parts,Kf;Q9 leaf(Qc qk&p,mI{G m=p mp m2 m<=1)mo G Xb[N],Qy[N],Xj[N],lo[N],hi[N];K1 Kt;jA Xb[Q8 zn]=i;z7:p)Kt p4(Q8 zn);U Ju=0,Zc=37499816439ULL;z3<m mL{mg=mA[p[qO,l=z8,r=z5;Zj[x]={};jD if(pU(y))Zj[x]p4(y);Qo l=Qt(l,Xb[y]+1);jH m7 pU(y))r=Z(r,Xb[y]-1);lo[x]=l;hi[x]=r;z9=0;t<m;++t)if(l<=p[t]&&p[t]<=r)Kx[t]p4(x);Zc^=Zc<<13;Zc^=Zc>>7;Zc^=Zc<<17;Kr[x]=Zc;Ju^=Zc;}G o=0,w=0;jA m7 pU(Q8 zn))w+=V[Q8 zn]. p;z7=1,t=0;i<=n pJ=Q8 zc pU(x)){Qy[t]=o;Xj[t++]=w q4 o+=zj,w-=zi;}Ze q;if(pilot(p,Qy,Xj,Qr,q))goto publish;{K1 dom mf;m1 z:p){G y=mA[z]z4 h:p){mg=mA[h]m2 y==x||hi[x]>hi[y]||anc[mt||anc[y][x])Q0;zZ=Qb;m1 a:mi suc)if(pU(a)&&!Z2[x][a]&&lo[a]<=hi[x]){ok=Q1;Qf;}m7 ok)Q0;qC=pK-zj,b=zi-mi p;ll d=ll(pK)*zi-ll(zj)*mi p;if(a<0||b<0 m8 d<=0||m>96)Q0;
z9=1;t<=n&&d>=0;++t)if(t!=x&&t!=y){G bottom=pU(t)?lo[t]:Xb[t],Zx=pU(t)?hi[t]:Xb[t]m2 Zx>Qt(lo[x],lo[y])&&bottom<hi[x])d+=Z(0LL,ll(a)*V[t]. p+ll(b)*V[t]. o);}mh d>0||(d==0&&x<y))dom[y]p4(x);mh zv}Ql Jx{K1 J9;U h;G Zh;ll X7;};Qa<Jx>a,b;Qa<Jn>Z0;Kp G tab[1<<17];G J7[N];a. assign(1,Jx{Kt,Ju,0,0});Z0 qi;z9=0;t<m;++t){J7[t]=Z0 mp m2 J7[t]>12000000)m3 Xr(tab,0,Jf tab);b qi;z3<(G)a mp mL{m7(++Jg&63)&&zv Qd&u=q0;K1 Xl;m1 z=0;z<8;++z){U f=u. J9. a[z]&Kx[t]zt-1 m2!u. J9. Zb(Zj[y]))Xl p4(y);}}m1 z=0;z<8;++z){U f=Xl zt-qR Xl. Zb(dom[y]))Q0;++arcs;ll Qg=u. X7+ll(u. Zh+Qy[t])*mi p+ll(Xj[t])*pK;K1 J9=u. J9;J9. V9(y);U h=u. h^Kr[y];G id=h&131071;Q4(pu){Qd&v=b[pu-1]m2 h==v. h&&!memcmp(&v. J9,&J9,Jf J9))Qf;id=(id+1)&131071;}m7 pu m8 b mp==65536)m3 b qY{J9,h,u. Zh+pK,p3 61});pu=b mp;Z0 qY 0);}mB=pu-qR Qg<b[k]. X7)b[k]. X7=Qg,Z0[J7[t]+k]=(j<<9)|y;}}mh b p5)m3 a. Xz(b);}q=Q8;z7=m-1,k=0;qA{Jn h=Z0[J7[i]+k];q. a[p[mC=h&511;k=h>>9;}}publish:q qy;G Jd mf;zB=q zc x<1 pH z8>i||z5<i)zd 1;mh JD<mw){Qi=q qK}mo zq mI{Qa<Qa<G>>Zk(1);jA Zk[0]qY i)ps!Zk p5&&mc<Qr){Qd p=Xs(Zk pW);Zk. Kl();G m=p mp,a=0,b=0,Qv=0;z1<m ms{G lo=n,hi z2 j=i;j<m mL{Qd&v=V[mA[p[qO];lo=Z(lo,v. l);hi=Qt(hi,v. r)m2 i&&lo<=p[qP)Qf;if(j+1<m&&hi>=p[j+1])Q0;G d=Z(j+1-i,m-j-1+i)m2 d>Qv)Qv=d,a=i,b=j+1;}mh Qv){Zk. emplace_back(p mQ+a,p mQ+b);p. erase(p mQ+a,p mQ+b);Zk qY Xs(p))q4{++parts;z3<m mL Kx[j]={};Kf+=leaf(p,Qr qb qL Trim{G dropped=0;Q9 Zy zk{X z5<mi l||(Z2[x]&anc[y]). any();zq){jE{dropped+=erase_if(m0 suc,zG G y){X Zy(zQ);});erase_if(m0 Xg,zG G y){X Zy(y,x);}qb}Q3 Sweep{X6 I=zT;Qc I BAD=p3 58,Zq=p3 61;G id[N],Kt[N],Zd,m,Qm[N],at[N],way[N],pa[N];I h[N],u[N],v[N],L[N],R[N],a[mm;V7<N>Xg[N];Q9 edge zk{X!Xg[mt&&!Xg[y][x];}I det zk{X I(zj)*mi p-I(pK)*zi;}qk cycle zk{qk J3,Jm;J(;x;x=pa[x])J3 qY x);J(;y;y=pa[y])Jm qY y);mE=0;Q4(J3 mp&&Jm mp&&J3 pW==Jm pW){t=J3 pW;J3. Kl();Jm. Kl();}J3 qY t)ps Jm mp){J3 qY Jm pW);Jm. Kl();}Q4(J3 mp>4){Q9 Kf=Q1;z1<G(J3 mp)&&!Kf;i++)zb=i+2;j<G(J3 mp)q7{m7 i&&j+1==G(J3 mp))Q0;G r=J3[i],s=J3[pN!edge(r,s))Q0;if(h[r]-h[s]==det(r,s))J3. erase(J3 mQ+qF,J3 mQ+j);Qo J3=qk(J3 mQ+i,J3 mQ+j+1);Kf=Qb;Qf;}m7 Kf)Qf;}X J3;}Q9 field(G omit,qk&Kc){m z2 qe<=Zd;i mT Kt[i]!=omit)h[id[++m]=Kt[mC=Zq;
G q[N];jC if(h[id[mC==Zq){G b=0,t=0,Xw=mY;q[t++]=Xw;h[Xw]=pa[Xw]=0;Q4(b<t){mg=q[b++];jM{G y=id[pN!edge(zQ))Q0;I hj=h[x]-det(zQ)m2 h[y]==Zq)h[y]=hj,pa[y]=x,q[t++]=y;q2 h[y]!=hj){m7 omit)Kc=cycle(zQ);m3}}}}mo mG K9(){Zd=0;I o=0,p=0;jB{mg=Q8 zc z8==z5)p+=zi;}jB{mg=Q8 zn;Xg[x]=anc[x]z4 j=i-1;j>=1;j--mF y=mA[pN Xg[mt||mi r<=z8){Xg[mt=1;Xg[x]|=Xg[y];}mh z8==z5){o+=zj;p-=zi;Q0;}Kt[++Zd]=x;Qm[Zd]=i;L[Zd]=o;R[Zd]=p;}mG Zt(me,mE,G z){Q9 Xj=j>=t;mB=j+G(Xj);I l=L[k]+(Xj?V[z]. o:0),r=R[k]+(Xj?0:V[z]. p);jC{mg=mY;m5 my=(Qm[k]<z8||z5<Qm[k]||(Xj?Xg[z][x]:Xg[x][z]))?BAD:(m-j)*h[x]+l*zi+r*zj;}mG Z1(m9)qZ mf;at[0]=i;me=0;do{mg=mZ,zl){I X7=a[mt-u[x]-v[zx if(zC<Qq||(zC==Qq&&!at[y]))Qq=zC,Qe=y;}u[pC)u[at[y]]+=Qq,v[y]-=Qq;Qo zC-=Qq;}j=Qe;}Q4(mZ);do{mg=way[j];mZ=at[x];j=x;}Q4(j);}Q9 emit(G z,mE,mI{Ze X5=Q8;G Jc mf,ix0 mf,Z6 mf m2 z)X5. a[Qm[t]]=z;jM{if(a[mZ]my==BAD)m3 mg=id[mZ];X5. a[Qm[j+(j>=t)]]=x;ix0[x]=j;Z6[x]=mZ;}jB Jc[X5 zn]=i;G cnt=0;J(;;){Q9 J2=Q1;jC{mg=mY;jH if(qh>Jc[y]){mB=Z6[y],b=ix0[y],c=ix0[x]m2!k||m5[b]+a[k][c]!=m5[c]+a[k][b])m3 Xz(X5. a[qh],X5. a[Jc[y]]);Xz(qh,Jc[y]);Xz(at[b],at[c]);Xz(ix0[x],ix0[y]);J2=Qb;}}m7 J2)Qf m2!(++cnt&7)&&zv}jB{mg=X5 zc qh!=i||i<z8||i>z5)m3 jD if(Jc[y]>=i)m3}X5 qy;Qi=X5 qK mo}Q3 RankCut{G Zn[N],nodes,dive,ways,leaves;I zero,goal,Z5;Q9 Jv;Y Qr;Q9 check(Qc Ze&p){Q9 Jd mf;zp<=n q7{mg=p. q0 m2 x<1 pH j<z8||j>z5)zd Qb;}mo}Ql Jx{G l[N],r[N],col[N],Jc[N];I U[N],V0[N];Q9 K5(m9)qZ mf;me=0;col[0]=i;do{mg=col[j],zl m8 l[x]<=y&&y<=r[x]){I X7=a[mt-U[x]-V0[zx mh zC<Qq||(zC==Qq&&!col[y]))Qq=zC,Qe=y;mh Qq==Zq)m3 U[pC)U[col[y]]+=Qq,V0[y]-=Qq;q2 zC<Zq)zC-=Qq;}j=Qe;}Q4(col[j]);do{mB=way[j];col[j]=col[k];Jc[col[qO=j;j=k;}Q4(j);mo}Q9 refresh zk{G rem[2],s z2 i:{zQ})if(mz>r[i])m3 q2 Jc[i]<mz||Jc[i]>r[qj{rem[s++]=i;col[Jc[mC=0;}ze<s;k++)m7 K5(rem[k]))m3 mo mG penalties(mg,I*d)Qc{Kg(d,m+1,Zq);d[qh]=0;Q9 Kf mf;J(;;){me z2 pA&&d[k]<d[j])j=k m2!j)Qf;Kf[j]=Qb;m1 pA){m9=col[k]m2 mz<=j&&j<=r[i])d[k]=Z(d[k],d[j]+m5 my-U[i]-V0[j]qb m1 k=1;k<=m;k mT k<l[x]||r[x]<k)d[k]=Zq;q2 d[k]<Zq)d[k]+=a[x qv-U[x]-V0[k];mG search(G Jl);
};Q3 Price{zL style=2;G calls;I Qy;Ql Arc{mg,y;I X7=0;Qa<I>F;};Qa<Arc>edges;I J0,Wi,offset,peak,firstCheck;G sweeps,updates,V4;Q5 Zs(Qc Jx&st){G p[N];copy_n(st. Jc,m+1,p)z4 r=0;r<=8;r++){Q9 J2=Q1;qm if(p[e. x]>p[e. y])Xz(p[e. x],p[e. y]),J2=Qb m2!J2){Ze z=Q8;jC z. a[Qm[p[mC]=mY m2 check(z)){z qy;Qi=z qK++V4;}X;}}}I Qg(Qc Jx&z){I c=zero+offset;jC c+=a[z. col[mC[i];X c;mG moveTo(Jx&z,Arc&e,I lambda m8 Jv||qf==lambda)X;++updates;I Qq=lambda-qf;offset+=Qq;qf=lambda;z7:{e. x,e. y}){za my+=Qq*j;pv]);}Qq=-Qq;}m7 z. K5(e. x)||!z. K5(e. y)zP}J0=Qg(z);Zs(z);mG adjust(Jx&z,Arc&e){mg=e. zQ=e. y;Qd slope=zG){X qc[x]+1-qc[y];}m2(!qf&&pk<=0)||pk==0)X;Qc I Jo=4000000000LL;I Zx=qf,Zw=J0;Qd test=zG I l){moveTo(z,e,l)m2 J0>Zw)Zw=J0,Zx=l;}m2 pk<0)test(0)m2 pk<=0)X;I l=qf,b=J0;G p=pk z4 k=0;k<6&&pk>0&&qf<Jo;k++mF s=qc[x],t=qc[y];I Xp=a[mH+a[y][s]-a[x][s]-a[y][t];l=qf;b=J0;p=pk;test(zJ,l+Qt(1LL,(Xp+s-t)/(2*(s-t)))));}ze<8&&pk<0&&qf>l+1;k++){I r=qf,b1=J0;G q=pk;I t=Jk((b1-q*r-b+p*l+(p-q)/2)/(p-q),l+1,r-1);test(t)m2 pk>0){l=t;b=J0;p=pk;test(r);}}test(Zx);mG pass(Jx&z,Arc&e,Q9 K7){mg=e. zQ=e. y,k=K7?y:x;if(qc[x]+1==qc[y])X;if(qc[x]<qc[y]&&ph[qc[y]-1]==ph[qc[x]])X;I d[N],V9[N]m2 style==2)z. penalties(k,d);Qo m1 s=1;s<=m;s++)d[s]=(s<z. l[k]||s>z. r[k])?Zq:a[k][s]-z. U[k]-z. V0[s];I w=Zq;Q9 change=Q1;z1<=m;i++){me=K7?m-i:i;I f=K7?ph[j]:-ph[pN i)w=Z(w,f+d[j+G(K7)]);V9[j]=(K7?1:-1)*Z(4000000000LL,w-f);change|=V9[j]!=0;}m7 change)X;z3<=m q7 ph[j]+=V9[j]z4 i:{zQ}){za my+=i==x?V9[j]:-V9[j-1];pv]qb m7 z. K5(x)||!z. K5(y)zP}I previous=J0;J0=Qg(z)m2 J0<previous zP}Zs(z);++calls;mG V3(Jx&z){Qy=J0;qm{ph. resize(m+1);z3<=m q7 ph[j]=qf*j;}m7 style)X;m1 p=0;p<10;p++){I b=J0;J(Qd&e:edges m8 Jv||calls>=240||mb||JE||mw<=J0)X;pass(z,e,!(p&1));mh p%2&&J0==b&&p>=5)X;}zq Jx&z,G J4){jC zb:V[id[mC mW)if(Zn[j])edges qY{i,Zn[j]});Wi=peak=J0=Qg(z);Zs(z);firstCheck=mw;ze<J4;k++){I Qy=J0;++sweeps;J(Qd&e:edges m8 Jv||updates>2048||mb||mw==J0||JE)X;adjust(z,e);mh J0<=Qy)X;}}mG Jx::search(G Jl){X6 Q3 Price;if(Jv||JE)X;if(Jl>288||mb zP}dive=Qt(dive,Jl);++nodes;I lb=Qg(*this),bestCut=-qR lb>=mw||lb>goal)X;mg=0,y=0;Q9 bad=Q1;qm{m9=e. x,j=e. y;if(mz>=r[j])X;I Zj=Qt(0LL,ph[qz-1]-ph[r[mC);G Wr=Jc[i]+1-Jc[j];lb+=Zj;I Xq=Wr>0?(I(1)<<55)+(qf+1)*Wr:ph[Jc[j]-1]-ph[Jc[mC-Zj;if(Xq>bestCut&&Xq>0)bestCut=Xq,x=i,y=j,bad=Wr>0;
mh lb>=mw||lb>goal)X m2!bad||Jl<6)Zs(*this)m2 JE||lb>=mw||!x)X;qC=qh,b=Jc[y],z=x,t=0;Q9 Ki=Qb;if(bad){t=(a+b)/2;if(t<l[x])t=l[x];Ki=(t-b>=a-t)q4{G f=Z(r[x],b-1)-a,g=b-Qt(l[y],qG)m2 f>=g){z=x;t=a+(f+1)/2;Ki=Q1 q4{z=y;t=b-g/2;Ki=Qb;}}m1 pass=0;pass<2;pass++){Qd w=make_unique<Jx>(*this)m2 Ki^pass)w->r[z]=Z(r[z],t-1);Qo w->l[z]=Qt(l[z],t);w->l[y]=Qt(w->l[y],w->l[x]+1);w->r[x]=Z(w->r[x],w->r[y]-1);++ways;if(w->refresh(zQ))w->search(Jl+1)m2 Jv||JE)X;}zq Y K4,I cutoff){Qr=K4;goal=cutoff;Qd z=make_unique<Jx>();jM{z->col[j]=mZ;z->Jc[mZ]=j;Zn[id[qO=j;}zero=mw;jC{z->U[i]=u[i];z->V0[i]=v[i];mg=mY;z->mz=pG+m+1,z8)-Qm);z->r[i]=pF+m+1,z5)-Qm)-1;zero-=a[Zn[mA[Qm[mC]][i];}Price::run(*z,6)m2!Jv&&mw>goal&&mc<Qr)Price::V3(*z);Qo X;Z5=Price::J0;z->search(0);qL Lattice{zL CAP=32,K=6;Qj I F=1000000000000000LL,W3=4LL<<60;G z[K],r,full,Xt,ncut;G Js;G J1[N],Z6[N],marker[N],Kj[N],old[N];I Jy,pr[N][CAP],nodes;Y K4;Q9 X9=Q1;Ql Wc{G n,to[K],item[K];I Qz[K];Q5 add(G dest,m9,I c){to[n]=dest;item[n]=i;Qz[n++]=c;}};Qa<Wc>W7;Qa<I>Jh,w[CAP],tail[CAP];Q7 I*Zt(mB){X Jh. data()+size_t(k)*Js;}Q9 find(G Jl,G J4){qk fail;if(field(0,fail)){r=Jl;mo mh Jl==J4||mc>=K4)m3 m1 x:fail){mB=1;Q4(Kt[k]!=x)k++;Xz(Kt[k],Kt[Zd]);--Zd;zZ=find(Jl+1,J4);++Zd;Xz(Kt[k],Kt[Zd]zf ok){z[Jl]=x;mo mh mc>=K4)m3}m3 mG pI){full=(1<<r)-1;Js=m+1;Xt=(full+1)*Js;W7. resize(Xt);Jh. assign(size_t(Xt)*Js,F);jC Z6[id[mC=i;z9=0;t<r;t++)marker[z[t]]=1<<t;zg<=full;s++){I prefix=0,suffix z2 d=0;d<r;d mT s>>d&1)prefix+=V[z[d]]. o;Qo suffix+=V[z[d]]. p;ze<=m;k++mF q=s*Js+k,j=mD Jn(s))+k+qR j>Zd)Q0;m1 d=0;d<r;d++)m7(s>>d&1)){mg=z[d];zZ=z8<=Qm[j]&&Qm[j]<=z5;z1<r&&ok;i++)m7(s>>i&1)&&Xg[x][z[mC)ok=Q1;if(ok)W7[q]. add(q+Js*(1<<d),d,(L[j]+prefix)*zi+R[j]*zj);mh k==m)Q0;I*a=Zt(q);jC{mg=mY;zZ=z8<=Qm[j]&&Qm[j]<=z5;m1 d=0;d<r&&ok;d mT(s>>d&1)?Xg[z[d]][x]:Xg[x][z[d]])ok=Q1;if(ok)m5=(m-k-1)*h[x]+(L[j]+prefix)*zi+(R[j]+suffix)*zj;}}}Jy=mw;G q z2 j=1;j<=Zd q7{mg=Kt[pN!marker[x]){I c=Zt(q)[Z6[x]]m2 c==F)qo;}Jy-=c;J1[j]=-1;q++q4{G d=mj Jn(marker[x]));J1[j]=d;Wc&t=W7[q];G u=0;Q4(u<t. n&&t. item[u]!=d)u++m2 u>=t. n)qo;}Jy-=t. Qz[u];q=t. to[u];}mh q!=Xt-1)X9=Qb;Kg(old,m+1,-1);mG gauge(){I d=v[1];jM v[j]-=d,u[j]+=d;}I Wa(mF q=0,k=0;I J6=Jy;zp<=Zd;j++mF d=J1[pN d<0){Kj[++k]=q++;Q0;}Qd&g=W7[q];m9=0;Q4(i<g. n&&g. item[i]!=d)++i;if(i>=g. n)qo 0;}J6+=g. Qz[i];q=g. to[i];mh q!=Xt-1||k!=m)qo 0;}G V9[N],J2=0;jM if(old[j]!=Kj[j]){old[j]=Kj[j];I*b=Zt(Kj[j]);v[j]=W3;V9[J2++]=mZ?mZ:j;mZ=0;
jC m5 my=b[i],v[j]=Z(v[j],b[i]-u[qj;}z1<J2;i++)Z1(V9[qj;gauge();Ze plan=Q8;k z2 j=1;j<=Zd;j++m8 J1[j]>=0)plan. a[Qm[qO=z[J1[qO;Qo{k++;plan. a[Qm[qO=id[at[k]];J6+=a[at[k]qv;}}Q9 Jd mf,ok=Qb;zp<=n q7{mg=plan. q0;ok&=!Jd[x]&&z8<=j&&j<=z5;jD ok&=Jd[y];Jd[x]=Qb;mh ok){plan qy m2 plan. c!=J6)qo J6;mh plan. c<mw){Qi=plan;retain(qb q2 J6<mw)X9=Qb;X J6;mG cut(mF d=ncut++;w[d]. resize(Xt);pQ. assign(Xt,W3);pQ pW=0;pr[0][d]=Jy;jC pr[0][d]+=u[i]z4 q=Xt-2;q>=0;q--){I Qv=W3;if(q%Js!=m){I*b=Zt(q);I t=W3;jC t=Z(t,b[i]-u[qj;w[d][q]=t;if(pQ[q+1]<W3)Qv=t+pQ[q+1];}Wc&g=W7[q];z3<g. n q7 Qv=Z(Qv,g. Qz[j]+pQ[g. to[qO);pQ[q]=Qv;}}Q9 uncovered(G q,G Xy m8(++nodes&1023)==0&&(mc>=K4||nodes>5000000)){X9=Qb;m3 mh q==Xt-1)mo Qd&g=W7[q];Ql Child{I X7;mB,Qe;};Child opts[K+1];G k0 z2 i=(q%Js<m?-1:0);i<g. n;i++mF to=i<0?q+1:g. to[i]m2 tail[0][to]==W3)Q0;I mx=-W3;m1 d=ncut-1;d>=0;d--){I z=qN[qj+pQ[to];mx=Qt(mx,z)m2 mx>=mw)Qf;mh mx>=mw)Q0;G Jc=k0++ps Jc&&mx<opts[Jc-1]. X7)opts[Jc]=opts[Jc-1],--Jc;opts[Jc]={mx,i,to};}z3<k0 q7{m9=opts[j]. k;J1[Xy+1]=i<0?-1:g. item[i]z4 d=0;d<ncut;d++)pr[Xy+1][d]=qN[qj m2 uncovered(opts[j]. Qe,Xy+1))mo if(X9)m3}m3 zq mI{K4=Qr;zZ=Q1;z7=2;i<=K&&!ok;i++)ok=find(0,i)m2!ok||!r||!m||mb)X;pI)ps mc<Qr&&!X9){Wa(zf Qp||X9||mb||ncut>=CAP)Qf;cut(zf!uncovered(0,0))Qf;}Qa<I>pt(Jh);Qa<Wc>pt(W7);z1<ncut;i++)Qa<I>pt(w[qj,Qa<I>pt(tail[qj;}zq mI{K9(zf!Zd)X;qk Kc;G z=0 m2!field(0,Kc)){m1 x:Kc)if(field(x,Kc)){z=x;Qf;}m7 z){Lattice::run(Qr);X;}}G l=Zd+1,r=l;if(z){l=pG+Zd+1,V[z]. l)-Qm);r=pF+Zd+1,V[z]. r)-Qm)-1;}Kg(u,m+1,0);Kg(v,m+1,0);Kg(at,m+1,0);jM Zt(j,l,z);jC{Z1(i)m2 mc>Qr)X;}z9=l;t<=r;t++m8 mc>Qr)X;if(t!=l){I Zo=v[1];jC{u[i]+=Zo;v[i]-=Zo;}me=t-1,free=mZ;mZ=0;Zt(j,t,z);v[j]=Zq;jC v[j]=Z(v[j],m5 my-u[qj;Z1(free);}zZ=emit(z,t,Qr)m2 ok&&Qp)X m2!z&&!ok&&mc<Qr)RankCut::run(Z4*.32,B qb}G main(){zH;mw=p3 62;W5(0.)m2 n>1){z1<65536 ms logt[i]=log((i+.5)/65536.);z1<8&&(!Qp||i<2)ms W5(qd*.25)pz{Density::compute();W5(0.,Qb)pz Sweep::run(Z4*.32)pz{Qi=Q8;tiled(Z4*.8);}m7 Qp)Frame::Xh(Z4*.81)pz Peel::run(Z4*.26)pz Fray::find(Z4*.68);}Qi=Q8;X3(zf!Qp)anneal(mc,Z4,Qb)m2 Qp&&mc+.002<Z4){Trim::run();zE;lists(Q+n*85000.);Y fr=.09;initSpan();Y Wk=mc;anneal(Wk,Wk+(Z4-Wk)*fr,Q1);chained(Z4);}}Stitch::Kh();Qd&res=Qp?Qv:Q8;jA printf("%d%c",res zn," \n"[i==n]);}
