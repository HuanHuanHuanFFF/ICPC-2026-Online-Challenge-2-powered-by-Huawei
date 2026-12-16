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
#define Qb true
#define Qc const
#define Qd auto
#define Qe next
#define Qf break
#define Qg value
#define Qi cur
#define Qk struct
#define Ql slot
#define Qm pivot
#define Qn else
#define Qo feasible
#define Qp constexpr
#define Qq delta
#define Qr end
#define Qs reroute
#define Qt choices
#define Qu best
#define Qv width
#define Qw mandatory
#define Qx max
#define Qy size
#define Qz before
#define J0 cost
#define J1 lower
#define J2 original
#define J3 changed
#define J4 left
#define J5 limit
#define J6 price
#define J7 start
#define J8 highest
#define J9 rest
#define Ja bestVal
#define Jb progress
#define Jc unsigned
#define Jd pos
#define Je seen
#define Jg sizeof
#define Jh states
#define Ji release
#define Jj bits
#define Jk depth
#define Jl right
#define Jm cap
#define Jn active
#define Jo prev
#define Jp total
#define Jr hash
#define Js timeout
#define Jt backwards
#define Ju State
#define Jv constant
#define Jw second
#define Jx last
#define Jy live
#define Jz weak
#define X0 clamp
#define X1 reset
#define X2 stamp
#define X3 trial
#define X4 using
#define X5 val
#define X7 halted
#define X8 memcpy
#define X9 rank
#define Xb Recourse
#define Xc alternate
#define Xd arcHistory
#define Xe pre
#define Xf rescue
#define Xg scanned
#define Xh weight
#define Xi after
#define Xj ready
#define Xk num
#define Xl pick
#define Xm Group
#define Xn base
#define Xo key
#define Xp memset
#define Xq move
#define Xr nstate
#define Xs owner
#define Xt paid
#define Xu parent
#define Xv root
#define Xw swap
#define Xx trace
#define Xy augment
#define Xz desc
#define Z0 read
#define Z1 LIMIT
#define Z2 first
#define Z3 index
#define Z4 slope
#define Z5 tryIt
#define Z6 change
#define Z7 cursor
#define Z8 intersects
#define Z9 random
#define Za Plan
#define Zb ceiling
#define Zc discount
#define Zd head
#define Ze mobility
#define Zf need
#define Zg pending
#define Zh priority
#define Zi rightEnd
#define Zj row
#define Zk shift
#define Zl uint64_t
#define Zm INF
#define Zn all
#define Zo backup
#define Zp candidate
#define Zq future
#define Zr high
#define Zs rounds
#define Zt static
#define Zu step
#define Zv top
#define Zw extra
#define Zx items
#define Zy nth_element
#define Zz Mask
#define K0 mask
#define K1 side
#define K2 stop
#define K3 advance
#define K4 balance
#define K5 forward
#define K6 leftEnd
#define K7 prepare
#define K8 rebuild
#define K9 support
#define Ka witness
#define Kb back
#define Kc cross
#define Kd degree
#define Ke done
#define Kf fill_n
#define Kg finish
#define Kh lowFirst
#define Ki mode
#define Kj otherPivot
#define Kk pop_back
#define Kl rescueMode
#define Km span
#define Kn table
#define Ko target
#define Kp token
#define Kq used
#define Ks out
#define Kt Pend
#define Ku cand
#define Kv fill
#define Kw goal
#define Kx oldW
#define Ky pool
#define Kz tail
#define W0 Learn
#define W1 Never
#define W2 construct
#define W3 empty
#define W4 graph
#define W5 seed0
#define W6 share
#define W7 solve
#define W8 Edge
#define W9 Node
#define Wa attempt
#define Wb band
#define Wc beam
#define Wd column
#define We follow
#define Wf groups
#define Wg initial
#define Wh length
#define Wi now
#define Wj pref
#define Wk radius
#define Wm task
#define Wn Move
#define Wo accepted
#define Wp diff
#define Wr float
#define Ws heap
#define Wt lost
#define Wu mean
#define Wv must
#define Ww noise
#define Wx recorded
#define Wy stack
#define Wz steps
#define V1 valid
#define V2 wait
#define V4 bitset
#define V6 copy_n
#define V7 cutset
#define V8 del
#define V9 drop
#define Va forbid
#define Vb invB
#define Vd load
#define Ve mark
#define Vf regret
#define Vg unique_ptr
#define Vh unselected
#define Vi update
#define Vj widthChord
#define jA for(int i=1;i<=n;++i)
#define jB for(int i=1;i<=m;i++)
#define jC for(int y:V[x]. pre)
#define jD for(int i=0;i<=n;++i)
#define jE for(int t=1;t<=n;++t)
#define jF for(int i=1;i<=n;i++)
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
#define m4 Qi. a
#define m5 . a[i]
#define m6 a[i]
#define m7 if(!
#define m8 ){if(
#define m9 G i
#define ma __builtin_ctzll(
#define mb cpu()>=Qr
#define mc cpu()
#define md i][j]
#define me i=0;i
#define mf G x
#define mg G j
#define mh V[y].
#define mi }if(
#define mj __builtin_ctz(
#define mk [N]={}
#define mm Qi.
#define mn j=0;j
#define mo X Qb;
#define mp . Qy()
#define mq dc=ll(po[d]-po[b])*(pp[b]-pp[a])-ll(po[b
#define ms x][y]
#define mt ;++i)
#define mv N][N]
#define mw __builtin_popcount(
#define my V[i].
#define mz Q8. c
#define mA l[i]
#define mB Q8. a
#define mC i]]
#define mD [&](G
#define mE G k
#define mF [j]
#define mG Y Qr)
#define mH 1]]
#define mI G y
#define mJ rng()
#define mK G t
#define mL ;}Qa
#define mM -Ledger::S/2
#define mN ){G
#define mO p0)<<1)|((e3>e2)&(p1>p0))|((e1>e0)&(p1<=p0)
#define mP Zf[i]. has(j)){Zf[i]. set(j);succ[j][cnt[j]++]
#define mQ ;++j)
#define mR . begin()
#define mS }Qa
#define mT id[i]
#define mU Xt>=0)h-=Ledger::toll[Xt]*Q2;if(h>Jw-Zw)audit
#define mV beta*Qx(-250000,Z(0,Jz))-coeff*dc+temp*jitter()
#define mW ++)if(
#define mX {G h=Z(3,(t-1)/5);Zy(a,a+h,a+t,greater<G
#define mY G(op[k]))*G(a>>32)-ll(G(a))*G(op[k]>>32
#define mZ . suc
#define q0 ){Kv(Zj+l,Zj+p+1,neg)
#define q1 at[j]
#define q2 Qn if(
#define q3 Jd(b,i,s,j)
#define q4 ;}Qn
#define q5 u. b=u. c=
#define q6 G a,G b,G
#define q7 .000002*
#define q8 po[a])*(pp[d]-pp[b]
#define q9 Q7<G>
#define qa ;j++)
#define qb ;Kn[j][k]=Kn[j][k&(k-1)]+(i<=n?op[i]
#define qc z. Jd
#define qd uni()
#define qe k=0;k
#define qf i=1;i
#define qg e. X5
#define qh ][u]
#define qi Jd[x]
#define qj . clear()
#define qk if(i
#define ql a[j]
#define qm J(Qd&e:edges)
#define qn . set(i)
#define qo {X7=Qb;X
#define qp y=1;y<=m;y++
#define qq q. a+q. d-q.
#define qr j=1;j
#define qs i])
#define qt 1;u<=Qr;++u)Z5(Qm
#define qu . has
#define qv [4][N]
#define qw . Xe
#define qx . assess()
#define qy l[j]
#define qz f. Xq.
#define qA G a
#define qB <=n;++
#define qC ;}Q4
#define qD );}}
#define qE ix[j]
#define qF i+1
#define qG a+1
#define qH ][k]
#define qI V[j].
#define qJ Ledger::
#define qK Q7<I>(). Xw
#define qL ;retain();
#define qM }[[gnu::always_inline]]Q4 Qa
#define qN pr[Zu][d]+(i<0?w[d][q]:g. J0
#define qO j]]
#define qP Qf;Q9 bad=Q1;if
#define qQ 1;if(
#define qR +Zu(k,j,t,i,s))
#define qS +Zu(k,i,s,j,t))
#define qT z. U[i]
#define qU n+1
#define qV ;++k)
#define qW . push_back(
#define qX {I d[N];Kf(d,m+1,Zm);Q9 Je
#define qY z. J9
#define qZ t=0;t
X4 Q3 std;X4 ll=long long;Qp G N=508;Y Z1=4.52;Q4 Y mc{X clock()*(1./CLOCKS_PER_SEC);}Q3 Input{char buf[1<<16];mf=0,y=0;Q4 G Qe(m8 x>=y){x=0;y=(G)fread(buf,1,Jg buf,stdin)m2!y)X 0;}X buf[x++];}ll Z0(Q9 f=Q1){G c=Qe();Q5(c<=32&&c)c=Qe();ll a=0;Q5(c>='0'&&c<='9'){a=a*10+c-'0';c=Qe();mi f){mE=1000;a*=k;if(c=='.'){c=Qe();Q5(c>='0'&&c<='9'){k/=10;a+=k*(c-'0');c=Qe(qD}X a;}}Zl seed=14536031621304249141ULL;Q4 uint32_t mJ{seed^=seed<<7;seed^=seed>>9;X(uint32_t)seed qC G Xl(G n){X G((Zl(mJ)*n)>>32)qC Y qd{X(mJ+.5)*0x1p-32;}Qk W8{G g,e;};Q4 W8 operator+(W8 a,W8 b){X{a. g+b. g,a. e+b. e}qC W8 operator-(W8 a,W8 b){X{a. g-b. g,a. e-b. e};}Qk W9{G l,r,o,p;q9 Xe,suc;};G n,m;ll B,Cbase;Y Vb;W9 V[N];G Q;W8 E[mv;G Zv[N],nt;V4<N>anc[N],Xz[N];G dl[N];Qk Za{qA mk;ll c=0;G g=0,e=0;Qa assess(){c=Cbase;g=Q;e=0;ll o=0;jA{mf=m6;c+=o*m1 p;o+=m1 o;W8 s=E[a[i-mH[x];g+=s. g;e+=s. e;}}Y Qg()Qc{X(g==0&&n>1?-60.:log((Y)Qx(g,1)))-c*Vb-q7 e;}}Qi,Qu,Q8;Y Ja=-1e60;Q9 Qo=Q1;Qa Z0(){X4 Input::Z0;n=Z0();ll L=Z0();B=Z0();Vb=1./B;jA{Q+=Z0(1);W9&h=V[i];h. o=Z0();h. p=Z0();Cbase+=L*h. p+Z0()*h. o;}jA jI E[md. g=Z0(1);jA jI E[md. e=Z0(1);m=Z0();m0 qf<=m mt{G u=Z0(),v=Z0();V[u]mZ qW v);V[v]qw qW u);}G cnt[N];jA{my l=Z0();my r=Z0()m2!(cnt[i]=(G)my Xe mp))Zv[nt++]=i;}m0 me<n mt{mf=Zv[i];m1 l=Qx(m1 l,1+(G)anc[x]. Q6());jJ{mh l=Qx(mh l,m1 l+1);anc[y]|=anc[x];anc[y][x]=Qb m2!--cnt[y])Zv[nt++]=y;}}m0 i=n-1;i>=0;--i){mf=Zv[i];m1 r=Z(m1 r,n-(G)Xz[x]. Q6());jC{mh r=Z(mh r,m1 r-1);Xz[y]|=Xz[x];Xz[y][x]=Qb;}++dl[m1 r];}}Q3 Stitch{Qp G K=32;G h[K][N],r;Qa save(){V6(Qu. qG,n,h[r++%K]+1);}Qk Ju{V4<N>b;G Xo,o,l,u;};Qk Cell{Y v;mf;};G link[N][K*K];Qa Kg(){m7 Qo||n<2||Qu. g<1||r<2)X;G m=Z(r,K),w=1;Ju p[K]{},s[2][K]{};Cell a[2][K*K];a[0][0]={0.,0};s[0][0]. u=1;Y c=Qu. g*Vb,e=Qu. g*.000002;m0 t=1;t<=n;t++){m7(t&63)&&mc>Z1+.08)X;Ju*old=s[1-(t&1)],*Qe=s[t&1];Cell*f=a[1-(t&1)],*g=a[t&1];G Q6=0,len=0;m0 me<m;i++){mf=h[i][t];Qd&v=p[i];v. b[x]=1;v. o+=m1 o;v. Xo^=x+x*x*512;mg=0;Q5(j<Q6&&(Qe[j]. Xo!=v. Xo||Qe[j]. b!=v. b))++j;if(j<Q6)Q0;v. l=len;m0 b=0;b<w;b++){Qd&z=old[b];mI=z. Xo^v. Xo,k=y&511 m2!k||k>n||y!=k+k*k*512)Q0;Qd q=z. b;q[k]=qQ q!=v. b)Q0;Y Zv=-1.e100;G at=-1;m0 j=z. l;j<z. u qa{Qd u=E[f[j]. x qH;Y d=f[j]. v+u. g-e*u. e;if(d>Zv)Zv=d,at=j;}link[t][len]=(at<<9)|k;g[len++]={Zv-c*(ll(z. o)*V[k]. p),k};}v. u=len;Qe[Q6++]=v;}w=Q6;
}Qd&z=s[n&1][0];Qd*f=a[n&1];mf=z. l;m0 i=x+1;i<z. u;i mW f[i]. v>f[x]. v)x=i;Za Ks=Qu;m0 i=n;i;i--){mE=link[i][x];Ks m5=k&511;x=k>>9;}Ks qx m2 Ks. c<=B&&Ks. Qg()>Ja+1.e-14)Qu=Ks,Ja=Ks. Qg();}mS retain(m8 mm c<mz)Q8=Qi;if(mm c<=B){Y v=mm Qg()m2 v>Ja){Qo=Qb;Qu=Qi;Ja=v;Stitch::save(qD}Q3 Density{Qk Arc{G u,rev;ll flow;};Qk Cut{Q7<Arc>adj[N+2];G lev[N+2],Jd[N+2],q[N+2];Zt Qp G S=0,T=N;Qa add(mf,mI,ll Jm){adj[x]qW{y,G(adj[y]mp),Jm});adj[y]qW{x,G(adj[x]mp)-1,0});}Q9 bfs(){Xp(lev,0,Jg lev);lev[0]=1;q[0]=0;G h=0,t=1;Q5(h<t){mf=q[h++];J(Qd&a:adj[x])if(a. flow>0&&!lev[a. u])lev[a. u]=lev[x]+1,q[t++]=a. u;}X lev[T];}ll push(mf,ll Jm m8 x==T)X Jm;m0&k=qi;k<(G)adj[x]mp qV{Arc&a=adj[x qH m2 a. flow>0&&lev[a. u]==lev[x]+1){ll z=push(a. u,Z(Jm,a. flow))m2 z>0){a. flow-=z;adj[a. u][a. rev]. flow+=z;X z;}}}lev[x]=0;X 0 mL run(){Q5(bfs()){Xp(Jd,0,Jg Jd);Q5(push(S,1LL<<60)>0){}}}};Cut net;G Ve[N],version;Y pr[N];Qa split(Qc q9&s){ll O=0,P=0;++version;m0 x:s)O+=m1 o,P+=m1 p,Ve[x]=version,net. adj[x]qj m2 s mp>1){net. adj[0]qj;net. adj[N]qj;m0 x:s){ll z=m1 p*O-m1 o*P;if(z>0)net. add(0,x,z);q2 z<0)net. add(x,N,-z);jC if(Ve[y]==version)net. add(x,y,1LL<<58);}net. run();q9 a,b;m0 x:s)(net. lev[x]?a:b)qW x)m2!a. W3()&&!b. W3()){split(a);split(b);X;}}Y f=5.*P/(O+5.*P);m0 x:s)pr[x]=f mL compute(){q9 Zn(n);iota(Zn mR,Zn. Qr(),1);split(Zn);}}Q9 tile(G l,G r,mG{mE=r-l+qQ k<2||k>20)m3 G id mk,pr[21]={},ok[21]={};qA[21];m0 me<k mt{mf=m4[l+i];m6=x;id[x]=1<<i;}m0 me<k mt{mf=m6;jC pr[i]|=id[y];m0 mn<k mQ if(l+j>=m1 l&&l+j<=m1 r)ok[j]|=1<<i;}Qc G L=1<<k;Qp ll inf=1LL<<61;Zt ll f[1<<20];Zt G poff[1<<20];Zt Jc char from[1<<20];Kv(f+1,f+L,inf);f[0]=0;poff[0]=0;m0 s=0;s<L-1;++s)if(f[s]!=inf m8(s&8191)==0&&mc>Qr)m3 G v=ok[mw s)]&~s;Q5(v){mg=mj v);v&=v-qQ pr[j]&~s)Q0;mK=s|(1<<j);W9&h=V[ql];ll g=f[s]+ll(poff[s])*h. p;if(g<f[t]){f[t]=g;poff[t]=poff[s]+h. o;from[t]=j;}}mi f[L-1]==inf)m3 G z=L-1;m0 i=r;i>=l;--i){mg=from[z];z^=1<<j;m4[i]=ql;}mo mS tiled(mG{G rmax=0,l=1;m0 qf<=n&&mc<Qr mt{rmax=Qx(rmax,V[m4[mC. r)m2 rmax==i){tile(l,i,Qr);l=qF;}}mm assess()qL}Q3 Block{X4 Bits=V4<N>;X4 U=Zl;Qk Lot{U free[8]{},Jy=0;G Qe[N],Jo[N],Zr=0,Z7=0,X9=0;Qa open(){Qe[0]=1;jE{Qe[t]=t+1;Jo[t]=t-1;G q=t>>6;free[q]|=U(1)<<(t&63);Jy|=U(1)<<q;}Jo[qU]=n mL put(mf){G q=x>>6;U Jj=free[q]&(~U(0)<<(x&63))m2!Jj){U K0=Jy&(~U(0)<<(q+1))m2!K0){Zr=qU;X;}q=ma K0);Jj=free[q];}mg=q*64+ma Jj);free[q]^=Jj&-Jj m2!free[q])Jy^=U(1)<<q;Zr=Qx(Zr,j)m2 j<=Z7){--X9;if(j==Z7)Z7=Jo[j];}Qe[Jo[qO=Qe[j];Jo[Qe[qO=Jo[j];}G J7(G d m8 d<=0)X 1;Q5(X9<d)++X9,Z7=Qe[Z7];Q5(X9>d)--X9,Z7=Jo[Z7];X Z7+1;}};Bits K9(Qc G*jobs,mE m8 k<1||k>n)X{};G l=1,r=qU-k;Bits pin,Xe,post;
m0 me<k mt{mf=jobs[i]m2 pin[x]||Xe[x])X{};l=Qx(l,m1 l-i);r=Z(r,m1 r-i)m2 l>r)X{};pin. set(x);Xe|=anc[x];post|=Xz[x];}Xe&=~pin;post&=~pin m2(Xe&post). any())X{};G Zd[N]{},link[N]{};jA m7 pin[i]m8 Xe[i])l=Qx(l,my l+1)m2 post[i])r=Z(r,my r-k);G d=Xe[i]?1:my r;link[i]=Zd[d];Zd[d]=i;mi l>r)X{};Lot p;p. open();G m=0,Qq[N]{};m0 b=1;b qB b){m0 j=Zd[b];j;j=link[j]){p. put(post[j]?qU:qI l);++m;}G h=b-k+1 m2!m||p. Zr<h)Q0;G lo=p. J7(h-m),hi=Z(b+1,p. Zr);assert(lo>=1&&lo<=hi);++Qq[lo];--Qq[hi+1];}Bits ans;m0 t=1,v=0;t<=r;++t){v+=Qq[t]m2!v&&t>=l)ans. set(t);}X ans;}}Q3 Frame{Qp G K=20;X4 U=Jc;G J4[N],Jl[N],Vf[mv,order[N][K],pred[N][K],Ql[N],V9[N];ll Jh,arcs,cuts;G Qv;Q9 tighten(mG{jA{m7(i&31)&&mc>Qr)m3 Qd K9=Block::K9(&i,1)m2 K9. none())m3 qA=1,b=n;Q5(!K9[a])++a;Q5(!K9[b])--b;J4[i]=a;Jl[i]=b;}Kv(dl,dl+qU,0);jA{my l=J4[i];my r=Jl[i];++dl[Jl[mC;}mo}ll tab[K][2][1024];Q4 ll at(G s,G c,mg){X Vf[order[s][c]][order[s]mF];}Q9 W7(mG{Qv=0;G id mk,Xn mk,Kq=0;Kv(Ql,Ql+qU,0);Kv(V9,V9+qU,0);jE{jG if(m1 l==t){G h=mj~U(Kq))m2 h==K){Qv=K+1;m3}Qv=Qx(Qv,h+1);id[x]=h;Kq|=1<<h;m0 j=t;j<=m1 r mQ order[j][h]=x;V9[m1 r]|=1<<h;}Ql[t]=Kq;Kq^=V9[t];mi mc>Qr||!Qv)m3 ll J1=Cbase;jA m0 qr<i mQ{G u=my o*qI p,v=qI o*my p;G Qu=(Xz[md||my r<=qI l)?u:(Xz[j][i]||qI r<=my l)?v:Z(u,v);J1+=Qu;Vf[md=Qx(0,u-Qu);Vf[j][i]=Qx(0,v-Qu);mi J1>B)m3 Qc G Qy=1<<Qv,Jj=Qv/2,lo=1<<Jj,hi=Qy>>Jj;G frequency[K+1]={},Jp=0,Ke=0;q9 Xo(Qy);m0 mn<Qy mQ Xo[j]=frequency[mw j)]++;jE{Ke+=mw V9[t]);Xn[t]=Jp;Jp+=frequency[t-Ke];mi mc>Qr)m3 Qp ll inf=1LL<<61;Q7<Jc char>history(Jp);Q7<ll>J0[]={Q7<ll>(Qy,inf),Q7<ll>(Qy,inf)};q9 Jy[2];J0[0][0]=J1;Jy[0]qW 0);jE{if(mc>Qr)m3 qA=(t-1)&1,b=1-a;Jy[b]qj;ll Jv[K];m0 h=0;h<Qv;++h)if(Ql[t]>>h&1){mf=order[t][h],q=0;jC if(mh r>=t)q|=1<<id[y];pred[t][h]=q;ll z=0;jI if(qI r>=t)z+=Vf[x]mF;Jv[h]=z;m0 qr<lo mQ tab[h][0]mF=tab[h][0][j&(j-1)]+at(t,h,mj j));m0 qr<hi mQ tab[h][1]mF=tab[h][1][j&(j-1)]+at(t,h,Jj+mj j));}m0 s:Jy[a]){m7(++Jh&8191)&&mc>Qr)m3 ll Qg=J0[a][s];J0[a][s]=inf;G Qt=Ql[t]&~s,Wv=Qt&V9[t]m2 Wv m8 Wv&(Wv-1))Q0;Qt=Wv;}Q5(Qt){G h=mj Qt);Qt&=Qt-qQ pred[t][h]&~s)Q0;G Qe=(s|(1<<h))&~V9[t];++arcs;ll v=Qg+Jv[h]-tab[h][0][s&(lo-1)]-tab[h][1][s>>Jj]m2 v>B){++cuts;Q0;mi v>=J0[b][Qe])Q0;if(J0[b][Qe]==inf)Jy[b]qW Qe);J0[b][Qe]=v;history[Xn[t]+Xo[Qe]]=h;}mi Jy[b]. W3())m3}Za q=Qi;G s=0;m0 i=n;i;--i){G h=history[Xn[i]+Xo[s]];q m5=order[i][h];s=(s|V9[qs^(1<<h);}q qx m2 s||q. c!=J0[n&1][0]||q. c>B)m3 G X9 mk;
jA{mf=q m5 m2!x||x>n||X9[x]||m1 l>i||m1 r<i)m3 jC m7 X9[y])m3 X9[x]=i;}Qi=q qL mo mS Xf(mG{m7 tighten(Qr))X;Qi=Q8;tiled(Qr)m2!Qo)W7(Qr);}}Y Zh[N];Qa W2(Y Ww,Q9 iso=Q1){G cnt[N],rem mk;Y pri[N];ll O[N],P[N];m0 i=n-1;i>=0;--i){mf=Zv[i];O[x]=m1 o;P[x]=m1 p;cnt[x]=m1 Xe mp;Qd&s=m1 suc;if(s mp>1)sort(s mR,s. Qr(),[&](m9,mg){X O[i]*P[j]<O[j]*P[i];});m0 y:s)if(mh Xe mp==1&&O[x]*P[y]>O[y]*P[x]){O[x]+=O[y];P[x]+=P[y];}Zh[x]=pri[x]=5.*P[x]/(O[x]+5.*P[x])+Ww*(qd-.5)m2 iso)pri[x]=Density::pr[x]+Ww*(qd-.5);rem[x]=dl[x];}jE{G J5=t,q=0;Q5(J5<n&&(q+=rem[J5])<J5-t+1)++J5;Y Xo=-1.e80;mf=0;jI m7 cnt[j]&&qI l<=t&&qI r<=J5&&pri[j]>Xo){x=j;Xo=pri[j];}assert(x);m4[t]=x;cnt[x]=-1;--rem[m1 r];jJ--cnt[y];}mm assess()qL}G ix[N],po[N],pp[N],K6[N],Zi[N];G sl[N],sr[N];W8 Wt[N];G tmp[N];Q4 G le(mf){G v=K6[x]m2 v)X v;v=m1 l;jC v=Qx(v,ix[y]+1);X K6[x]=v qC G ri(mf){G v=Zi[x]m2 v)X v;v=m1 r;jJ v=Z(v,ix[y]-1);X Zi[x]=v qC Qa K8(G l,G r,Q9 X1=Q1){G*a=m4;m0 i=l;i<=r mt{mf=m6;W9&h=V[x];ix[x]=i;po[i]=po[i-1]+h. o;pp[i]=pp[i-1]+h. p;sl[i]=i-h. l;sr[i]=h. r-i;Wt[i-1]=E[a[i-mH[x]m2!X1){m0 u:h qw)Zi[u]=0;m0 u:h mZ)K6[u]=0;}}Wt[r]=E[a[r]][a[r+mH mL X1(){Xp(K6,0,Jg K6);Xp(Zi,0,Jg Zi);K8(1,n,Qb)qC Q9 Zk(G b,G c,G d){m7 d)mo G*z=d>0?sr:sl;G h=abs(d);m0 j=b+1;j<=c mQ if(z[j]<h)m3 mo}Q4 Q9 fwd(q6 d m8 b==qG)X ri(m4[b])>=d;m0 i=b;i>a;--i m8 sr[i]<d-b)m3 m0 j:V[m4[mC mZ)if(qE>b&&qE<=d)m3}mo}Q4 Q9 rev(qA,G c,G d m8 c+1==d)X le(m4[d])<=qG;m0 i=c+1;i<=d;++i m8 sl[i]<c-a)m3 m0 j:V[m4[mC qw)if(qE>a&&qE<=c)m3}mo}Qk Wn{qA,b,c,d;ll dc;W8 dx;Q4 Q9 ok()Qc{if(b==c m8 b-a<=d-c)X fwd(a,b,d)&&Zk(c,d,a-b);X rev(a,c,d)&&Zk(a,b,d-c);}X fwd(a,b,d)&&rev(a,c,d)&&Zk(b,c,d-c-(b-a))qC Qa eval(mN*p=m4;if(b==c){dx=E[p[a]][p[b+mH+E[p[b]][p[d+mH+E[p[d]][p[a+mH-Wt[a]-Wt[b]-Wt[d];mq]-q8)q4{dx=E[p[a]][p[c+mH+E[p[d]][p[b+mH+E[p[c]][p[a+mH+E[p[b]][p[d+mH-Wt[a]-Wt[b]-Wt[c]-Wt[d];mq]-q8)+ll(po[d]-po[c])*(pp[c]-pp[b])-ll(po[c]-po[b])*(pp[d]-pp[c]qD Q4 Qa apply(mN*p=m4;mf=b-a,y=c-b,z=d-c m2!y m8 x<=z){X8(tmp,p+qG,x*4);memmove(p+qG,p+b+1,z*4);X8(p+a+z+1,tmp,x*4)q4{X8(tmp,p+b+1,z*4);memmove(p+a+z+1,p+qG,x*4);X8(p+qG,tmp,z*4);}}q2 x==z){m0 qf<=x mt Xw(p[a+i],p[c+qs q4{X8(tmp,p+qG,x*4);X8(tmp+x,p+c+1,z*4);memmove(p+a+z+1,p+b+1,y*4);X8(p+qG,tmp+x,z*4);X8(p+c+z-x+1,tmp,x*4);}mm g+=dx. g;mm e+=dx. e;mm c+=dc;if(y&&x==z){G u=po[b],v=pp[b];K8(qG,b);u=po[b]-u;v=pp[b]-v;m0 k=b+1;k<=c qV{po[k]+=u;pp[k]+=v;}K8(c+1,d)q4 K8(qG,d qD;Y Q2=1;G topK[N],nbr[mv;Qa lists(Y J6){Y s=0,s2=0;G Q6=0;
jA{Qd h=[&](mg){X E[md. g-J6*q7 E[md. e;};mK=0;jI qk!=j&&!anc[md&&my l+1<=qI r&&qI l<=my r+1 m8 Xz[md&&(Xz[i]&anc[j]). any())Q0;nbr[i][t++]=j;s+=h(j);s2+=h(j)*h(j);++Q6;}sort(nbr[i],nbr[i]+t,[&](mf,mI){X h(x)>h(y);});topK[i]=t;mi Q6)Q2=Qx(50.,sqrt(Qx(0.,s2/Q6-(s/Q6)*(s/Q6))))qC G Km(G h){mK=mJ&7;if(t<2)X h;if(t<5)X Z(h,12)m2 t==5)X Z(h,4);X 1+Xl(h)qC G Wh(){X 1+mj(mJ&0x3fff)|0x4000)qC Q9 suggest(Wn&u,G kind){m9=1+Xl(n),x=m4[i]m2 kind<4){Q9 dir=mJ&1;G h=dir?ri(x)-i:i-le(x)m2 h<1)m3 mg=1+Xl(Km(h))m2 dir){u. a=i-1;q5 i;u. d=i+j q4{u. a=i-j-1;q5 i-1;u. d=i;mi kind>=2&&j>1 m8 dir)u. c=u. d-1;Qn u. b=u. qG;}}q2 kind<8 m8 i==n)m3 mg=qF+Xl(Km(n-i));u. a=i-1;u. d=j;if(kind<6 m8 mJ&1)u. c=u. b=Z(i+Wh()-1,j-1);Qn q5 Qx(i,j-Wh())q4{G l=Wh(),r=(mJ&1)?l:Wh()m2 l+r>j-qF)m3 u. b=u. a+l;u. c=u. d-r;}}Qn{mE=topK[x]m2!k)m3 G v=nbr[x][Xl(Z(k,8+Xl(48)))];mg=ix[v]m2 qF==j)m3 mK=Wh()m2 qF<j m8 mJ&1){u. a=i;q5 j-1;u. d=Z(n,j+t-1)q4{u. a=Qx(0,i-t);q5 i;u. d=j-1;}}Qn{u. a=j-1;u. d=i;q5(mJ&1)?Z(i-1,j+t-1):Qx(j,i-t);}}mo}Y logt[65536];Qa anneal(Y J7,Y K2,Q9 J0){m7(K2>J7))X;Y Wg=J0?2.5e8:Q2*.65;Y terminal=J0?4e4:Q2*.038;m0 batch=0;;++batch){Y f=(mc-J7)/(K2-J7)m2!(f<1.))Qf;Y T=Wg*pow(terminal/Wg,f);m0 qe<4096 qV{Wn v m2!suggest(v,Xl(J0?8:12))||!v. ok())Q0;v. eval()m2!J0&&mm c+v. dc>B)Q0;Y Wp=J0?-Y(v. dc):v. dx. g-Qx(mm g,1000)*(q7 v. dx. e+v. dc*Vb)m2 Wp<0&&Wp<T*logt[mJ&65535])Q0;v. apply();retain()m2 J0&&Qo)X;}}}alignas(64)G W[mv,Kx[N];Y J6;Q3 Mast{G lo[N],hi[N],k0[N],Qq[mv;ll y0[mv;Qa Vd(){m0 x=1;x<=n;x++mN a=0,b=0;ll z=0;jF qk!=x){G c=my o*m1 p,d=m1 o*my p;if(anc[x][i]||my r<=m1 l){++a q4 m7 Xz[x][i]&&m1 r>my l){Qq[x][b++]=c-d;z+=Qx(0,d-c);}}k0[x]=a;lo[x]=Qx(a,m1 l-1);hi[x]=Z(a+b,m1 r-1);sort(Qq[x],Qq[x]+b);y0[x][a]=z;m0 qZ<b;t++)y0[x][a+t+1]=y0[x][a+t]+Qq[x][t];}}ll cone(mf,mI){qA=Qx(lo[x],lo[y]-1),b=Z(hi[x],hi[y]-1)m2 a>b)X 1LL<<55;Q5(a<b){mK=(a+b)/2;if(Qq[x][t-k0[x]]+Qq[y][t+1-k0[y]]<0)a=t+1;Qn b=t;}G d=Xz[ms||m1 r<=mh l?0:Qx(0,m1 o*mh p-mh o*m1 p);X Qx<ll>(d,y0[x][a]+y0[y][qG]-d);}}Zl fin[N],fout[N];G wk[mv;Qa initW(){jG jJ{fin[y]|=1ull<<(x&63);fout[x]|=1ull<<(y&63);}J6=Qx(mm g,1);G u mk,v mk;Zt Q9 good[mv;jG m0 qZ<topK[x];++t)good[x][nbr[x][t]]=Qb;m0 x=0;x qB x)m0 y=0;y qB y)W[ms=E[ms. g-lround(q7 J6*E[ms. e);Mast::Vd();m0 x=1;x<=n;x++)m0 mn<topK[x]qa{mI=nbr[x]mF;wk[ms=lround(Z(Q2*.47,Mast::cone(x,y)*(J6*Vb*.22)));W[ms-=wk[ms;}m0 it=0;it<3;++it){jG{qA[N],t=0;m0 y=1;y qB y)if(good[ms)a[t++]=W[ms-v[y]m2 t)mX>());u[x]=a[h];}}m0 y=1;y qB y){qA[N],t=0;jG if(good[ms)a[t++]=W[ms-u[x]m2 t)mX>());v[y]=a[h];}}}u[0]=-accumulate(v+1,v+qU,0)/n;
v[0]=-accumulate(u+1,u+qU,0)/n;m0 x=0;x qB x)m0 y=0;y qB y)W[ms-=u[x]+v[y]-wk[ms;}alignas(64)Wr Ww[8192];Q4 Y jitter(){uint32_t u=mJ,j=u&4095;if(j==4095)j=4096+((u>>12)&4095);X Ww[j];}long long chains,Wz,Xg;G spanCap[11][N],maxspan=760,swapprob=97,full=1;
Qa initSpan(){m0 h=0;h<=10;++h)jG spanCap[h][x]=h==10?n:Z(n,2+G(maxspan*(.22+h*.17)/x));}G arcMode=1,arcGate=645,Xd=0,arcExact=5;Y arcMin=.16,arcMax=.395;Qk Arm{G floor[N],Qe[N],mid[N],ok[N];}armF,armR;Q3 Kt{G Ki=7,Km=99,capacity=3;Y Xh=.85,minimum=.10,margin=0.,Zb=.95;Qk Hold{G Q6=0,x[3],y[3];G Jd(mg=0)Qc{X j>=Q6?-1:ix[x[qO;}G debt(mg=0)Qc{X j>=Q6?0:Qx(0,-W[x[qO[y[qO);}Y rebate()Qc{Qd v=[&](m9){X X0(debt(i)-minimum*Q2,0.,Zb*Q2);};X Xh*v(0);}Q9 apply(Qc Wn&q,G&p){G*a=m4;G r[7],m=0,Jo=-1;Qd Xo=[&](mg){X Kx[ql];};m0 me<Q6 mt{G z=ix[x[mC m2 a[z+1]==y[qs{r[m++]=z;if(Jo<0)Jo=z;}}Q9 J3=Jo>=0&&Xo(Jo)+margin*Q2<Z(0,Xo(p))m2 J3){p=Jo;}r[m++]=q. a;r[m++]=q. d;r[m++]=qq b;if(q. b!=q. c)r[m++]=qq c;Q6=0;m0 me<m mt{G z=r[i],v=Xo(z)m2 z==p||v>=-minimum*Q2)Q0;mg=Q6;if(j==capacity&&Kx[x[j-mH<=v)Q0;if(j==capacity)--j;Qn++Q6;Q5(j&&Kx[x[j-mH>v){x[j]=x[j-1];y[j]=y[j-1];--j;}x[j]=a[z];y[j]=a[z+1];}X J3;}};}Q3 Ledger{Qp G S=1<<23;G Wi,quota[2]={51,51},K4[2];Y toll[2]={.30,.08};Q4 G code(mf){X(S/2-x)>>23 qC G age(m9){X i!=Wi qC G lift(G&a,G&b,G&c,G&d,G m){G r=code(m),Ql=age(r)m2!K4[Ql])X-1 m2(a==m)+(b==m)+(c==m)+(d==m)>1)X-1;r*=S;a+=m==a?r:0;b+=m==b?r:0;c+=m==c?r:0;d+=m==d?r:0;X Ql;}Qk Entry{G*where,Qz;};Qk Book{Entry a[512];G Kq=0;Qa Ve(G&x,G d){a[Kq++]={&x,x};x+=d mL undo(G b=0){Q5(Kq>b){Qd[p,v]=a[--Kq];*p=v;}mS post(G&x m8 x<-S/2){G r=code(x),k=age(r);Ve(x,r*S);Ve(K4[k],-1 qD};}Qk Repair{G f[3],g[3],owed;Y Zw=0.,Zc=0.,low,Jm;Q9 Jn;Qa K7(Qc Kt::Hold&V2,Q9 two,mE=0){owed=V2. Q6;m0 me<3 mt{f[i]=V2. Jd(i);g[i]=Z(250000,V2. debt(i));}Jn=(Kt::Ki&2)&&(Kt::Km<0?owed||k<-1-Kt::Km:k<Kt::Km);Zc=two?Kt::Xh:0.;low=Kt::minimum*Q2;Jm=Kt::Zb*Q2;Zw=beta*Qx(g[0]+Zc*X0(g[1]-low,0.,Jm),Zc*Jm)+.01 qC Y add(q6 c,G d,mf,mI,G z,mK=0){G Jo[2]={},s=0;m0 me<owed&&s<2 mt{G h=f[i]m2 h!=a&&h!=b&&h!=c&&h!=d)Jo[s++]=g[i];}mg=Z(x,y),k=Z(z,t),l=Qx(j,k),m=Z(Qx(x,y),Qx(z,t));G one=X0(-Z(j,k),0,250000),two=X0(-Z(l,m),0,250000);G p=Qx({two,Z(Jo[0],one),Jo[1]});X beta*(Qx(0,Jo[0]-one)+Zc*X0(p-low,0.,Jm));}G Qm;Y beta,temp,coeff;Y J8,Jw;Wn Xq,Zo;G Qe,Xc;Q4 Qa offer(Y h,q6 c,G d,G nx m8 h>J8){Jw=J8;Zo=Xq;Xc=Qe;J8=h;Xq. a=a;Xq. b=b;Xq. c=c;Xq. d=d;Qe=nx q4{Jw=h;Zo. a=a;Zo. b=b;Zo. c=c;Zo. d=d;Xc=nx;}}[[gnu::noinline]]Qa audit(Y h,q6 c,G d,mf,mI,G z,mK,G w m8 Jn m8 h<=Jw-beta*(Qx(0,g[0]-X0(-w,0,250000))+Zc*Jm)-.01)X;h+=add(a,b,c,d,x,y,z,t);mi h>Jw)offer(h,a,b,c,d,b==c?w==x?a:w==y?d:a+d-b:w==x?a:w==y?b:w==z?c:d);qM Z5(q6 d){++Xg;G*p=m4;mf=W[p[a]][p[b+mH,y=W[p[b]][p[d+mH,z=W[p[d]][p[a+mH;G Jz=Z(x,Z(y,z)),Xt=-qQ Jz<mM){G zero=0;Xt=qJ lift(x,y,z,zero,Jz);Jz=Z(x,Z(y,z))m2 Xt<0||Jz<mM)X;}
ll mq]-q8)m2 mm c+dc>B)X;Y h=x+y+z-Ck(a)-Ck(b)-Ck(d)-mV m2 mU(h,a,b,b,d,x,y,z,0,Jz);qM doSwap(m9,mg){++Xg;G*p=m4;mf=W[p[i-mH[p[qO,y=W[p[qO[p[i+mH;G z=W[p[j-mH[p[mC,t=W[p[mC[p[j+mH;G Jz=Z(Z(x,y),Z(z,t)),Xt=-qQ Jz<mM){Xt=qJ lift(x,y,z,t,Jz);Jz=Z(Z(x,y),Z(z,t))m2 Xt<0||Jz<mM)X;}ll dc=ll(po[j]-po[qs*(pp[j-1]-pp[i-1])-ll(pp[j]-pp[qs*(po[j-1]-po[i-1])m2 mm c+dc>B)X;Y h=x+y+z+t-Ck(i-1)-Ck(i)-Ck(j-1)-Ck(j)-mV m2 mU(h,i-1,i,j-1,j,x,y,z,t,Jz);}template<G K1>Q4 G flank(Arm&f,Qc G*J5,G tau){Qc mf=K1>0?Qm:n-Qm,Jx=n-x;G*p=m4;G room[N],block[N],Wy[N],in[N];G troom=n,flat=n,mid=n;m0 t=1;t<=Jx;++t){m9=x+t,j=K1>0?i:qU-i;qA=K1>0?i:n-i,b=Qm;G Kz=K1>0?W[p[b]][p[a+mH:W[p[a]][p[b+mH;G Zd=K1>0?W[p[a]][p[b+mH:W[p[b]][p[a+mH;f. ok[t]=Kz-(Kx[p[a]]/2)>=tau;in[t]=Zd-(Kx[p[a]]/2)>=tau;G J4=K1>0?sl[j]:sr[j],Jl=K1>0?sr[j]:sl[j];room[t]=troom=Z(troom,Jl);f. floor[t]=flat=Z(flat,J4);G z=J4;m0 y:(K1>0?V[p[qO qw:V[p[qO mZ)mN s=(K1>0?ix[y]:qU-ix[y])-x;if(s>0)z=Z(z,s-1);q2 K1<0)mid=Z(mid,-s);}block[t]=z;if(K1<0)f. mid[t]=Z(mid,flat);}G Zv=0,take=Jx+1,Qe=Jx+1,Q6=0;G We[N];m0 t=Jx;t>=1;--t){f. Qe[t]=Qe;if(f. ok[t])Qe=t;We[t]=take;if(in[t])take=t;}f. Qe[0]=Qe;m0 t=Jx-1;t>=1;--t m8 block[t+1]<t)Wy[Zv++]=t+1;Q5(Zv&&block[Wy[Zv-mH>=t)--Zv;G Qr=Z(t+Z(room[t],J5[t]),Zv?Wy[Zv-1]-1:Jx);Q6+=Qr-t;if(f. ok[t]m8 K1>0)m0 u=t+qt,Qm+t,Qm+u);Qn m0 u=t+qt-u,Qm-t,Qm)q4{if(K1>0)m0 u=We[t];u<=Qr;u=We[u])Z5(Qm,Qm+t,Qm+u);Qn m0 u=We[t];u<=Qr;u=We[u])Z5(Qm-u,Qm-t,Qm);}}X Q6 qC Qa filtered(Qc G*J5){G tau=G(-Q2*(arcMin+qd*(arcMax-arcMin)));G Q6=flank<1>(armF,J5,tau);Q6+=flank<-1>(armR,J5,tau);G Jm=n-Qm;m0 t=1;t<=Qm;++t){Jm=Z(Jm,armR. mid[t]);Q5(Jm&&armF. floor[Jm]<t)--Jm m2!Jm)Qf;G Qr=Z(J5[t],Jm);Q6+=Qr;if(armR. ok[t]){m0 u=qt-t,Qm,Qm+u)q4 m0 u=armF. Qe[0];u<=Qr;u=armF. Qe[u])Z5(Qm-t,Qm,Qm+u);}Xd=(Xd*15+Q6)/16 mL scan(){Jw=J8=-1e100;Qc G*J5=spanCap[Xl(1000)<full?10:Xl(10)];Qc mf=Qm;G*p=m4;if(Xl(100)<swapprob){m0 i=Qx(1,x);i<=Z(x+1,n)mt{G l=le(p[qs,r=ri(p[qs;m0 j=l;j<=r;++j m8 j<i-1 m8 ri(p[j])<i)Q0;doSwap(j,i);mi j>qF m8 le(p[j])>i)Q0;doSwap(i,j qD}mi arcMode==2||(arcMode&&Xd>=arcGate&&Xl(100)>=arcExact)){filtered(J5);X;}ll from=Xg;G Jm=n;Zl K0=0;m0 b=x+1;b<n;++b){K0|=1ull<<(p[b]&63);Jm=Z(Jm,sr[b])m2!Jm)Qf;G Qr=Z(b+Z(Jm,J5[b-x]),n)m2 le(p[b+1])>x+1)Q0;Z5(x,b,b+1);m0 d=b+2;d<=Qr;++d m8 sl[d]<b-x)qP(K0&fin[p[d]])m0 j:V[p[d]]qw)if(qE>x&&qE<=b){bad=Qb;Qf;mi bad)Qf;Z5(x,b,d);}}Jm=n;K0=0;m0 b=x-1;b>0;--b){K0|=1ull<<(p[b+1]&63);Jm=Z(Jm,sl[b+1])m2!Jm)Qf;G beg=Qx(b-Z(Jm,J5[x-b]),0)m2 ri(p[b])<x)Q0;
Z5(b-1,b,x);m0 a=b-2;a>=beg;--a m8 sr[qG]<x-b)qP(K0&fout[p[a+mH)m0 j:V[p[a+mH mZ)if(qE>b&&qE<=x){bad=Qb;Qf;mi bad)Qf;Z5(a,b,x);}}Jm=n;m0 a=x-1;a>=0;--a){Jm=Z(Jm,sr[qG]);m0 j:V[p[a+mH mZ)if(qE>x)Jm=Z(Jm,qE-x-1)m2!Jm)Qf;G Qr=Z(n,x+Z(Jm,J5[x-a]));m0 d=x+1;d<=Qr;++d m8 sl[d]<x-a)Qf;Z5(a,x,d);}}Xd=(15*Xd+G(Xg-from))/16;}};G Vj=36,probChord=9,topChord=6;G Kl=3,rescueProb=100;template<G D>Q9 Kc(Repair&f,Qc Wn*Xf=nullptr){Qc mf=D>0?f. Qm:n-f. Qm;G*p=m4;Qd Ql=[](m9){X D>0?i:qU-i;};Qd node=[&](m9){X p[Ql(i)];};Qd J6=[&](m9,mg){X D>0?W[p[mC[p[j+mH:W[p[n-qO[p[n-i+mH;};Qd rm=[](m9){X D>0?sr[i]:sl[qU-i];};Qd lm=[](m9){X D>0?sl[i]:sr[qU-i];};Qk Chord{qA,c,v,w;Y Xo;};Chord list[10];G Q6=0;Qd Zv=mD a,G c){m7 rm(qG))X;if(D>0?le(p[c+1])>qG:ri(p[n-c])<n-a)X;G v=J6(a,c),w=J6(c,a)m2 Xf){G Jz=Z(v,w)m2 Jz>=mM||qJ code(Jz)!=qJ Wi||!qJ K4[0])X;Jz==v?v+=qJ Wi*qJ S:w+=qJ Wi*qJ S;if(Z(v,w)<mM)X;list[Q6++]={a,c,v,w,0.};X;mi Z(v,w)<mM)X;Y Xo=v+w-J6(a,a)-J6(c,c)-f. beta*Z(0,Z(v,w))*.83+f. temp*jitter()m2 Q6==topChord&&Xo<=list[Q6-1]. Xo)X;G idx=Q6<topChord?Q6++:Q6-1;Q5(idx&&list[idx-1]. Xo<Xo){list[idx]=list[idx-1];--idx;}list[idx]={a,c,v,w,Xo};}m2 Xf){G h[]={Xf->a,Xf->a+Xf->d-Xf->b,Xf->d};m0 mn<3 mQ m0 k=j+1;k<3 qV{qA=D>0?h[j]:n-h[k],c=D>0?h[k]:n-h[j]m2(Kl==3||x==a||x==c)&&c>=a+2&&c<n)Zv(a,c);}}q2 x<n){m0 c=x+2;c<n;++c)Zv(x,c);m0 a=0;a<x-1;++a)Zv(a,x);}G ml[N],mr[N];Q9 won=Q1;m0 u=0;u<Q6;++u){Qd[a,c,v,w,ignore]=list[u];G len=c-a,umax=a,hi=c;m0 d=c+1;d<=Z(n,c+Vj);++d m8 lm(d)<len)qP(d>c+1)m0 y:(D>0?V[node(d)]qw:V[node(d)]mZ)){mK=Ql(ix[y])m2 t>a&&t<=c){bad=Qb;Qf;}mi bad)Qf;hi=d;mi hi==c)Q0;ml[c]=mr[c]=n;m0 i=c-1;i>a;--i){ml[i]=Z(ml[qF],lm(qF));mr[i]=Z(mr[qF],rm(qF));}G lim=n;G ox=D>0?po[c]-po[a]:po[n-a]-po[n-c];G px=D>0?pp[c]-pp[a]:pp[n-a]-pp[n-c];m0 b=qG;b<=Z(c-1,a+Vj);++b){lim=Z(lim,rm(b))m2!lim)Qf;m0 y:(D>0?V[node(b)]mZ:V[node(b)]qw)){mK=Ql(ix[y])m2 t<=c)umax=Qx(umax,t);mi umax>b)Q0;G Qr=Z({hi,b+lim,b+len+mr[b]});m0 d=Qx(c+1,b+len-ml[b]);d<=Qr;++d m8 b==qG&&d==c+1)Q0;G oy=D>0?po[d]-po[b]:po[n-b]-po[n-d];G py=D>0?pp[d]-pp[b]:pp[n-b]-pp[n-d];ll dc=D*(ll(px)*oy-ll(ox)*py)m2 mm c+dc>B)Q0;G m=J6(b,d),t=J6(d,b);G Jz=Z(Z(v,w),Z(m,t))m2 Jz<mM)Q0;Y z=v+w+m+t-J6(a,a)-J6(b,b)-J6(c,c)-J6(d,d)-f. coeff*dc-f. beta*Qx(-250000,Z(Jz,0))+f. temp*jitter()m2 Xf){z-=qJ toll[0]*Q2;mi f. Jn&&z>f. J8-f. Zw)z+=D>0?f. add(a,b,c,d,v,w,m,t):f. add(n-d,n-c,n-b,n-a,v,w,m,t)m2 z>f. J8){f. Zo=f. Xq;f. Xc=f. Qe;f. Jw=f. J8;f. J8=z;won=Qb;if(D>0){qz a=a;qz b=b;qz c=c;qz d=d q4{qz a=n-d;qz b=n-c;qz c=n-b;qz d=n-a;}G where=Jz==v?a:Jz==w?a+d-b:Jz==m?d:a+d-c;f. Qe=D>0?where:n-where;}}}}X won;}Q3 W0{Y Ks[N],in[N];Qk Note{mf,y,w;Y Qg;};Note notes[128];G Q6=0,every=2100,Jx=0;G prior[mv;Y rho=.039,Je=.1,debt=.25,ridge=.03;
Qa init(){jD X8(prior[i],W[i],Jg W[qs mL sample(mE,Y Qg){mf=m4[k],y=m4[k+1];notes[Q6++]={x,y,prior[ms,Qg}mL Kg(Q9 truncated){Y Zq=notes[Q6-1]. Qg;m0 i=Q6-1;i>=0;--i){Qd[x,y,w,Qg]=notes[i]m2 qF<Q6||!truncated){Y gap=(Zq-Qg)*J6;Y estimate=(-w+Ks[x]+in[y])m2 estimate>Je*Q2){Y e=X0(gap-estimate,-Q2,Q2);Ks[x]=X0((1.-rho*ridge)*Ks[x]+rho*e,-debt*Q2,debt*Q2);in[y]=X0((1.-rho*ridge)*in[y]+rho*e,-debt*Q2,debt*Q2);}}Zq=Qx(Zq,Qg);}Q6=0 mL sync(m8 Wz-Jx<every)X;Jx=Wz;mf[N],y[N];jD x[i]=G(Ks[qs,y[i]=G(in[qs;jD m0 mn<=n mQ W[md=prior[md-x[i]-y[j];G*p=m4;jD Kx[p[mC=W[p[mC[p[i+mH;}}Q3 Flux{Qp G CAP=4096,ITEM=CAP*4,HASH=8192;X4 U=Zl;Qk Zz{U a[8]{};Qa set(m9){a[i>>6]|=U(1)<<(i&63)mL V8(m9){a[i>>6]&=~(U(1)<<(i&63));}Q9 has(m9)Qc{X(a[i>>6]>>(i&63))&1;}Q9 Z8(Qc Zz&b)Qc{U v=0;m0 mn<8 mQ v|=ql&b. ql;X v!=0;}};Qk Xm{Zz J9,Xj;U Xe[16],Jr;G d,Zd,alt;Q9 anchor;};Qk Label{ll dc;Y X5;Wr X9;G Jo,group,k,Qe;};Xm GA[CAP],GB[CAP];Label Ky[ITEM],Jy[CAP];G links[N][CAP],Ql[HASH],Zx,Wf;Zz Zf[N],Ji[N],due[N],Ku[N];G succ[mv,cnt[N];U Kp[N],op[N],Kn[64][256];Y w[mv,arc[N],Wu,coef,gate=-1.25,impair=-.22,gamma=-.11,quad=-.016;Q9 rev;G Zs=7;Y Ze=0,freedom=89;Y late=.862;G Wc=640,Wk=120,J5=12,preserve=1;Q4 G rk(mf){X rev&&x?qU-x:x;}Y tangent;Za Xu;G atB[N],rankB[N],preB[N],sucB[N];Q9 weighted=Q1;Y W6=.285,Zk=0.,bval[N];Qa Xc(){Zk=0.;jE{mf=Xu. a[rk(t)],k=rk(ix[x]);atB[t]=k;rankB[k]=t;preB[k]=atB[t-1];sucB[atB[t-mH=k;}sucB[atB[n]]=0;jD{Y v=Qx(Wu,w[i][sucB[mC);bval[i]=v;Zk+=W6*(v-arc[qs;}}Q4 Y credit(mE,Qc Zz&r){mf=sucB[k];Y a=k==n||r qu(k+1)?arc[k]:Wu;Y b=!x||r qu(x)?bval[k]:Wu;X a+W6*(b-a)qC G diffB(Qc Xm&z,mK,mE){X z. alt+qY qu(atB[t])-(rankB[k]<=t)mL K7(mN*p=m4;Xm&Xv=GA[0];Xv={};Xv. anchor=Qb;Xv. Zd=0;Jy[0]={0,0.,0.f,0,0,0,-1};Wf=1;Y q=q7 Qx(mm g,1);coef=Qx(mm g,1)*Vb;Wu=0.;U x=1399123439;jD{Ji[i]={};due[i]={};Zf[i]={};Ku[i]={};cnt[i]=0;G u=p[rk(i)];op[i]=rev?(U(V[u]. o)<<32)+V[u]. p:(U(V[u]. p)<<32)+V[u]. o;x^=x<<13;x^=x>>7;x^=x<<17;Kp[i]=x;m0 mn<=n mQ{G v=p[rk(j)];G r=rev?E[v qh. e:E[u][v]. e;w[md=(rev?W[v qh:W[u][v])+lround(q7 J6*r)-q*r;if(w[md>=Q2*gate||j==qF)Ku[i]. set(j);}arc[i]=w[i][i==n?0:qF];Wu+=arc[i];}Wu=Wu/(qU)+impair*Q2;Xc();jA{G u=p[rk(i)];Qc W9&h=V[u];due[rev?qU-h. l:h. r]qn;Ji[Qx(rev?qU-h. r:h. l,i-Wk)]qn;Qc Qd&pred=rev?h mZ:h qw;if(pred. W3())Xv. Xj qn;m0 v:pred){mg=rk(ix[v])m2!mP=i;}}Xv. J9 qn;Xv. Jr^=Kp[i];}Jy[0]. X5=Zk-credit(0,Xv. J9);m0 t=2;t qB t)m0 q=0;q<8;++q)Ji[t]. a[q]|=Ji[t-1]. a[q];U Jp=0;jI{m7(j&31))Xv qw[j/32]=Jp;Jp+=op[j];}m0 mn<=n/8 mQ m0 k=1;k<256 qV{m9=j*8+mj k)qb:0);}
}Q4 U Qz(Qc Xm&g,mE){m9=k>>5,b=i*4;Jc r=Jc(g. J9. a[k>>6]>>(i%2*32))&((1u<<(k&31))-1);X g qw[i]+Kn[b][r&255]+Kn[b+1][(r>>8)&255]+Kn[b+2][(r>>16)&255]+Kn[b+3][r>>24];}Q3 Fare{Y W6=.41,Jm=1.25;Wr Zq[mv;Qa init(){jA{mf=m4[rk(i)],r=rev?qU-m1 l:m1 r;ll Qu=0;m0 t=n;t>=i;--t m8 t<r&&!Zf[t+1]qu(i)){Qu+=ll(G(op[qs)*G(op[t+1]>>32)-ll(G(op[i]>>32))*G(op[t+1]);Qu=Qx(Qu,0LL)q4 Qu=0;Zq[t][i]=Wr(W6*Z(Jm*Q2,coef*Qu)qD}Q4 Y subtotal(Qc Xm&g,mK,G Z2 m8 Z2>t)X 0.;Y q=0.;m0 i=Z2>>6;i<=(t>>6)mt{U Jj=g. J9 m5 m2 i==t>>6)Jj&=~U(0)>>(63-(t&63));Q5(Jj){q+=Zq[t][64*i+ma Jj)];Jj&=Jj-1;}}X q;}}Q4 Wr trim(m8 Zx<=Wc)X-1e30f;Zy(Ky,Ky+Wc,Ky+Zx,[](Qc Label&a,Qc Label&b){X a. X9>b. X9;});Zx=Wc;X Ky[Wc]. X9;}Q9 optimize(mG{K7();Fare::init();Xm*Jn=GA,*Qe=GB;jE{if(mb)m3 Zx=0;Wr worst=-1e30f;m0 g=0;g<Wf;++g){m7(g&255)&&mb)m3 Xm&z=Jn[g];G f=0,Qw=0;m0 me<8 mt{U Jj=qY m5 m2!f&&Jj)f=i*64+ma Jj);U d=Jj&due[t]m5 m2 d m8 Qw||(d&(d-1))){Qw=-1;Qf;}Qw=i*64+ma d);}mi Qw<0)Q0;if(t-f>Wk m8 Qw&&Qw!=f)Q0;Qw=f;}Y fare=Fare::subtotal(z,t,f);G d=z. d+qY qu(t);Qd add=mD k){G nd=d-(k<=t),bd=diffB(z,t,k)m2 Z(nd,bd)>J5)X;U a=Qz(z,k);ll Wp=ll(mY);Y X5=-1e100;G sel=-1;m0 h=z. Zd;h>=0;h=Jy[h]. Qe){Y r=Jy[h]. X5+w[Jy[h]. k qH m2 r>X5)X5=r,sel=h;}X5-=coef*Wp;if(qY qu(k-1))X5+=(1.-W6)*(Wu-arc[k-1]);G b=preB[k]m2 qY qu(b))X5+=W6*(Wu-bval[b])m2 t==n)X5+=w[k][0]-credit(k,qY);Y env=weighted?nd+W6*(bd-nd):Y(Z(nd,bd));Wr Zh=X5+fare-(k<=t?Fare::Zq[t qH:0.f)+Q2*env*(gamma+quad*env)m2 preserve&&((k==t&&z. anchor)||(k==atB[t]&&!z. alt)))Zh=1e30f;if(Zh<worst)X;Ky[Zx++]={Jy[sel]. dc+Wp,X5,Zh,sel,g,k,nd}m2 Zx==ITEM)worst=trim();}m2 Qw m8 z. Xj qu(Qw)&&Ji[t]qu(Qw))add(Qw)q4{m0 me<8 mt{U Jj=z. Xj m5&Ji[t]m5 m2!Jj)Q0;if(gate>-9.){U can=0;m0 h=z. Zd;h>=0;h=Jy[h]. Qe)can|=Ku[Jy[h]. k]m5 m2 i==f/64)can|=U(1)<<(f&63);Jj&=can;}Q5(Jj){mE=i*64+ma Jj);Jj&=Jj-1;add(k qD}}m7 Zx)m3 trim()m2 t==n)Qf;Xp(Ql,0,Jg Ql);Wf=0;m0 h=0;h<Zx;++h){Qd u=Ky[h];mE=u. k;links[t][h]=(u. Jo<<9)+k;Qc Xm&z=Jn[u. group];Zz r=qY;r. V8(k);U Jr=z. Jr^Kp[k];G idx=Jr&(HASH-1);Q5(Ql[idx]){Qd&old=Qe[Ql[idx]-1]m2 old. Jr==Jr&&!memcmp(&old. J9,&r,Jg r))Qf;idx=(idx+1)&(HASH-1);}m7 Ql[idx]){Xm&y=Qe[Wf];Ql[idx]=++Wf;y=z;y. Jr=Jr;y. J9=r;y. alt=diffB(z,t,k);y. d=u. Qe;y. Zd=-1;y. anchor=!y. d;y. Xj. V8(k);m0 me<cnt[k]mt{G v=succ[k][i]m2!r. Z8(Zf[v]))y. Xj. set(v);}m0 i=(k>>5)+1;i<=n/32 mt y qw[i]-=op[k];}Xm&y=Qe[Ql[idx]-1];u. Qe=y. Zd;y. Zd=h;u. X5-=credit(k,r);Jy[h]=u;}Xw(Jn,Qe);}tangent=-1e90;G at=-1;m0 me<Zx mt if(Ky[i]. X5>tangent&&mm c+Ky[i]. dc<=B)tangent=Ky[i]. X5,at=i;if(at<0)m3
Za X3=Qi;X3. a[rk(n)]=m4[rk(Ky[at]. k)];m0 i=n-1,h=Ky[at]. Jo;i;--i){G z=links[i][h];X3. a[rk(i)]=m4[rk(z&511)];h=z>>9;}X3 qx m2 X3. Qg()>Ja+1e-14){Qu=X3;Ja=X3. Qg();Stitch::save();}mo}Q9 Wx=Q1;Qa capture(Y Jb){m7 Wx&&Jb>=.25){Xu=Qu;Wx=Qb;}mS final(mG{Y begin=mc m2 begin+.004>=Qr)X;Qi=Qu;X1();Ze=0. m2!Wx)Xu=Qi;jA{mf=m4[i];Ze+=Z(i-le(x),120)+Z(ri(x)-i,120);}Ze*=.5/n;if(Ze>freedom)X;Y K2=begin+(Qr-begin)*(Ze>53?.55:.92);Y factor=sqrt(480./n)*X0(sqrt((K2-begin)/.49),.25,1.1);G Xn=X0(G(Wc*factor),64,1800),miss=0;Y pace=0.;m0 me<Zs mt{Y a=mc,J4=K2-a;if(J4<.004||miss>=3)Qf;rev=i&1;Qi=Qu;X1();weighted=i>=3;Wc=Xn;qk>=2){Wc=X0(G(Xn*(.72+qd*.93)),64,2048);Wk=43+Xl(137);gate=-.95-.55*qd;gamma=-.038-.14*qd;impair=-.095-.215*qd;quad=-.004-.018*qd;mi pace>0 m8 J4<pace*74)Qf;Wc=Z(Wc,G(Z(3000.,J4*.82/pace)));}Y Ve=Ja m2!optimize(K2))Qf;Y speed=(mc-a)/Wc;pace=pace?.4*pace+.6*speed:speed;if(Ja>Ve+1e-14)miss=0;Qn++miss;}(Qa)mc;}}Q3 Site{Y Qg[N],avg;Y bonus(mK){X X0(.83*Qg[t],-.65*Q2,.65*Q2)mL note(mK,Y Qe){Y y=Qx(0.,Qe)-Qx(0,-W[m4[t]][m4[t+mH);Y a=X0(y,-2.*Q2,2.*Q2);avg+=.0017*(a-avg);Qg[t]+=.116*(a-avg-Qg[t]qD Q3 Xb{G Ki=1,maxBack=5;Y margin=.09,faith=.35,trigger=.14,spread=.69;Qk Pending{Wn J2,other;G Kj,Xn,Q6;Y Xt,alt;Q9 V1;Qa reverse(qJ Book&book){book. undo(Xn);qA=J2. a,b=J2. b,c=J2. c,d=J2. d;Wn m{a,a+d-c,a+d-b,d,0,{}};m. eval();m. apply();m0 i:{a,b,c,d})Kx[m4[mC=W[m4[mC[m4[i+mH;--W0::Q6;}};}G ctrl=7;Y heat=.275,gumb=.067,wide=.94;Y Kw=.47,tmax=.59,targetEnd=.024,cut=.32;Y coolPow=1.,roll=.50,wPeak=1.012,branchTax=2.3,speed=.8;G dmin=9,dband=43,cperiod=40,tourMax=3;Q3 Cup{Qp G K=4;G Xs[N],Je[N],X2,nxt[N],Ko[mv,Kd[N];G q,Wm[K][N],Qy[K];Q9 Xy(m9){m0 qe<Kd[i]qV{mg=Ko[i qH m2 Je[j]==X2)Q0 m2!Xs[j]){Xs[j]=i;mo}}m0 qe<Kd[i]qV{mg=Ko[i qH m2 Je[j]==X2)Q0;Je[j]=X2;if(Xy(Xs[j])){Xs[j]=i;mo}}m3}Q9 cover(Q9){jA{Xs[i]=nxt[i]=Kd[i]=0;m0 j=qF;j<=n mQ{mf=m4[i],y=m4[j]m2 Xz[ms||m1 r<=mh l)Ko[i][Kd[i]++]=j;}}m0 i=n;i;--i){++X2;Xy(i);}q=0;jA if(Xs[i])nxt[Xs[mC=i;Qn++q;if(q>K||q<2)m3 q=0;jA m7 Xs[qs{Qy[q]=0;m0 j=i;j;j=nxt[j])Wm[q][++Qy[q]]=m4[j];++q;}mo}}Q3 Loom{X4 Byte=Jc char;Qp Y neg=-1e90;Qp G Jm=80000000;G d[4],x qv,ch[N],r[N],O qv,P qv,lo qv,hi qv;G dep[4]qv,J7 qv,Kg qv,beg[N],L[N],H[N];G bot[mv,Zv[mv,X2[mv,rank0[N],J4[4]qv,Jl[4]qv;Qk Arena{G r=0,m=0,c=0;Vg<Y[]>buf;Vg<G[]>addr;Vg<Byte[]>Xx;Qa reserve(qA,G b,mK m8 r<a)buf. X1(),buf. X1(new Y[r=a])m2 m<b)addr. X1(),addr. X1(new G[m=b])m2 c<t)Xx. X1(),Xx. X1(new Byte[c=t]qD arena;Y a[mv,b[mv,z[mv,w[mv,co;
G why,Jh,rows,Kq;Q4 Y fee(m9,mE,mI){X co*(ll(O[i][d[mC-O[i qH)*mh p-ll(P[i][d[mC-P[i qH)*mh o)mL setup(G rad){G id[]={0,1,2,3};m0 me<Cup::q mt m0 mn<i mQ if(Cup::Qy[id[mC>Cup::Qy[id[qO)Xw(mT,id[j]);m0 me<4 mt{d[i]=i<Cup::q?Cup::Qy[id[mC:0;m0 u=1;u<=d[i];++u){mI=x[i qh=Cup::Wm[id[mC[u];ch[y]=i;r[y]=u;O[i qh=O[i][u-1]+mh o;P[i qh=P[i][u-1]+mh p;}}m0 me<4 mt{m0 u=1;u<=d[i];++u){mI=x[i qh;lo[i qh=Qx(mh l,lo[i][u-1]+1);m0 mn<4 mQ dep[md[u]=dep[md[u-1];m0 p:mh Xe)dep[i][ch[p]qh=Qx(dep[i][ch[p]qh,r[p]);}hi[i][d[mC=n;m0 u=d[i];u;--u)hi[i][u-1]=Z(V[x[i qh]. r,hi[i qh)-1;}G m=0;jA{mI=m4[i];rank0[y]=i;if(ch[y])beg[++m]=i;}beg[m+1]=qU;m0 qr<4 mQ{mE=0;m0 u=0;u<=d[j];++u m8 u>rad)lo[j qh=Qx(lo[j qh,rank0[x[j][u-rad]])m2 u+rad<d[j])hi[j qh=Z(hi[j qh,rank0[x[j][u+rad+mH-1);Q5(k<d[0]&&dep[0]mF[k+1]<=u)++k;J7[j qh=dep[j][0 qh;Kg[j qh=k;}}m0 qf<4 mt m0 qr<4 mQ qk!=j){qA=0,b=0;m0 u=0;u<=d[i];++u){Q5(a<=d[j]&&(hi[j][a]<lo[i qh||a<dep[md[u]))++a;Q5(b<d[j]&&lo[j][b+1]<=hi[i qh&&dep[j][i][b+1]<=u)++b;J4[md[u]=a;Jl[md[u]=b;}}G l=0,h=0;m0 me<=m mt{Q5(h<d[0]&&lo[0][h+1]-h-1<=i)++h;Q5(l<d[0]&&hi[0][l]-l<i)++l;L[i]=Qx(l,beg[Qx(0,i-rad)]-i);H[i]=Z(h,beg[Z(m,i+rad)+1]-1-i);}Y g=Qx(1,mm g);co=g*Vb;Qd J0=mD u,G v){X E[u][v]. g-q7 g*E[u][v]. e;};m0 v=1;v qB v){Y Xn=J0(x[ch[v]][r[v]-1],v);m0 u=0;u qB u)w[u][v]=J0(u,v)-Xn;}m0 u=0;u qB u)m0 qe<=d[0]qV{a[u qH=w[x[0 qH qh;b[u qH=w[u][x[0 qH];z[u qH=fee(0,k,u);}}X4 D2[[gnu::vector_size(16)]]=Y;X4 I2[[gnu::vector_size(16)]]=long long;Q4 D2 Vd(Qc Y*p){D2 v;X8(&v,p,16);X v qC I2 readTag(Qc ll*p){I2 v;X8(&v,p,16);X v qC Qa store(Qa*p,Qc Qd&v){X8(p,&v,16)qC D2 mx(D2 x,D2 y){X x>y?x:y;}Y W7(G rad,Za&Ks,mG{Jh=rows=Kq=why=0 m2!Cup::cover(Q1)||Cup::q>4){why=2;X neg;}setup(rad);G K=d[0]+1,A=d[1]+1,B=d[2]+1,C=d[3]+1,sz=B*C*K;arena. reserve(4*sz,A*B*C,Z(Jm,A*sz));Y*buf=arena. buf. get();G*addr=arena. addr. get();Byte*Xx=arena. Xx. get();Xp(X2,-1,Jg X2);G v[4]={},Zu[]={0,0,C,1};m0&u=v[1];u<A;++u)m0 v2=J4[1][2 qh;v2<=Jl[1][2 qh;++v2){v[2]=v2;m0 v3=Qx(J4[1][3 qh,J4[2][3][v2]),e=Z(Jl[1][3 qh,Jl[2][3][v2]);v3<=e;++v3){m7(rows++&1023)&&mb){why=1;X neg;}v[3]=v3;G h=u+v2+v3;G l=L[h],p=H[h],id=v2*C+v3;m0 qf<4 mt{mg=v[i];l=Qx(l,Qx(J7[md,lo[md-h));p=Z(p,Z(Kg[md,hi[md-h));mi l>p)Q0;if(Jh+p-l+1>Jm){why=3;X neg;}addr[u*B*C+id]=Jh-l;Byte*path=Xx+Jh;Jh+=p-l+1;ll tag[N];Xp(tag+l,0,(p-l+1)*Jg(ll));Y*dst=buf+id*K;G Jx[]={0,x[1 qh,x[2][v2],x[3][v3]};m0 qf<4 mt{Y*Zj=dst+i*sz m2!v[i]q0 m2!h)Zj[0]=0;Q0;}mg=v2-(i==2),k=v3-(i==3)m2 X2[j qH!=u-(i==1)q0;Q0;}G ll=Qx(l,bot[j qH),rr=Z(p,Zv[j qH)m2 ll>rr q0;Q0;}Kv(Zj+l,Zj+ll,neg);Kv(Zj+rr+1,Zj+p+1,neg);mI=Jx[i];Y f=0;m0 c=1;c<i;++c)f+=fee(c,v[c],y);Y d1=i==1?0:w[Jx[mH[y],d2=i==2?0:w[Jx[2]][y],d3=i==3?0:w[Jx[3]][y];Y*src=dst-Zu[i]*K;G k0=ll;J(;k0<rr;k0+=2){mE=k0;D2 e0=Vd(src+k)+Vd(a[y]+k),e1=Vd(src+sz+k)+d1,e2=Vd(src+2*sz+k)+d2,e3=Vd(src+3*sz+k)+d3;
D2 p0=mx(e0,e1),p1=mx(e2,e3),e=mx(p0,p1);I2 s=p1>p0;I2 t=(s&2)|((s?(e3>e2):(e1>e0))&1);store(Zj+k,e+Vd(z[y]+k)+f);store(tag+k,readTag(tag+k)|(t<<(i*2)));}m0 k=k0;k<=rr qV{Y e0=src[k]+a[y qH,e1=src[sz+k]+d1,e2=src[2*sz+k]+d2,e3=src[3*sz+k]+d3;Y p0=Qx(e0,e1),p1=Qx(e2,e3);mK=((p1>mO);Zj[k]=Qx(p0,p1)+z[y qH+f;tag[k]|=t<<(i*2);}}dst[l]=h?neg:0.;path[0]=tag[l];m0 k=l+1;k<=p qV{Y e0=dst[k-1],e1=dst[sz+k-1]+b[Jx[mH[k],e2=dst[2*sz+k-1]+b[Jx[2]qH,e3=dst[3*sz+k-1]+b[Jx[3]qH;Y p0=Qx(e0,e1),p1=Qx(e2,e3);path[k-l]=tag[k]|((p1>mO);dst[k]=Qx(p0,p1);}++Kq;X2[v2][v3]=u;bot[v2][v3]=l;Zv[v2][v3]=p;}}Y Qu=neg;G h=-1;m0 me<4 mt if(buf[(qF)*sz-1]>Qu)Qu=buf[(qF)*sz-1],h=i;if(h<0){why=4;X neg;}m0 me<4 mt v[i]=d[i];Ks=Qi;m0 t=n;t;--t){G where=addr[(v[1]*B+v[2])*C+v[3]]+v[0];G Jo=(Xx[where]>>(2*h))&3;assert(v[h]>0);Ks. a[t]=x[h][v[h]--];h=Jo;}Ks qx;Y g=Qx(1,mm g),real=Ks. g-mm g-co*(Ks. c-mm c)-g*q7(Ks. e-mm e);X real;}}Q3 Loom{G Wk=8;Q9 small(mN Wy[4],c=0;jA{mf=Qu m5,j=0;J(;j<c mQ{G z=Wy[j]m2 Xz[z][x]||V[z]. r<=m1 l)Qf;mi j==c m8 c==4)m3 Wy[c++]=x;}}mo mS run(mG{Y J7=mc m2 J7+.01>=Qr||!small())X;Qi=Qu m2!Cup::cover(Q1))X;G Jh=1;m0 me<Cup::q mt Jh*=Cup::Qy[i]+1;G rad=Jh<(Qr-J7)*25.e6?n:Z(n,Wk);G miss=0;m0 me<20&&miss<2&&mc+.005<Qr mt{Za Ks;Y gain=W7(rad,Ks,Qr-.003)m2 why)Qf;if(gain>1.e-8&&Ks. c<=B&&Ks. Qg()>Ja+1.e-13){Qi=Ks qL miss=0 q4{if(rad==n)Qf;rad=Z(n,rad*2);++miss;}}(Qa)mc;}mS fluxCredit(mN d[2]mk;m0 z=0;z<2;z++){Zt short a[mv;mE mk,m mk,b=0;G h=ceil(-.65*Q2);jF m0 qZ<topK[i];t++){mg=nbr[i][t],x=z?j:i;if(W[md>=h)a[x][k[x]++]=z?i:j;}V4<N>dead,s;Qd dfs=[&](Qd&&f,m9)->Q9{if(s[i])m3 s[i]=1;m0 qZ<k[i];t++){mg=m6[t]m2!m[j]){m[j]=i;mo}}m0 qZ<k[i];t++){mg=m6[t]m2 f(f,m[j])){m[j]=i;mo}}m3};jF{s=dead m2!dfs(dfs,i)){dead=s;b++;}mi b*100<3*n)X;jF d[z][i]+=dead[i],d[!z][i]-=dead[m[mC;}G r=lround(.775*Q2);m0 me<=n;i++)m0 mn<=n qa W[md+=r*(d[0][i]+d[1]mF)mL chained(Y Qr m8 mb)X;Qi=Qu;X1();initW();fluxCredit();W0::init();m0 me<4096 mt{Ww[i]=-log(-log((i+.5)/4096.));Ww[i+4096]=-log(-log((4095.+(i+.5)/4096.)/4096.));}Y J7=mc,blockT=heat*Q2;jD Kx[m4[mC=W[m4[mC[m4[i+mH;G Wo=0,Wa=0;ll X2=0;Y Wi=J7;Q5(Qb m8(chains&15)==0||Xg-X2>=250000){Wi=mc;X2=Xg;mi Wi>=Qr)X;Y Jb=(Wi-J7)/(Qr-J7);Flux::capture(Jb)m2 Flux::Zs&&Jb>=Flux::late){Za current=Qi;Y old=Ja;Loom::run(Qr);Flux::final(Qr);Qi=Ja>old+1e-12?Qu:current;X1();jD Kx[m4[mC=W[m4[mC[m4[i+mH;Flux::Zs=0;Wi=mc m2 Wi>=Qr)X;Jb=(Wi-J7)/(Qr-J7);}Repair r{};r. Qm=Xl(qU);G tour=(ctrl&2)?Xl(tourMax):3;m0 mn<tour mQ{G d=Xl(qU);Qd w=[](mE){X W[m4[k]][m4[k+mH;}m2 w(d)<w(r. Qm))r. Qm=d;}++chains;G lo=n,hi=0;G Jk=(ctrl&2)?dmin+Xl(dband):4+Xl(14);Wn trail[64];
qJ Book book;V6(qJ quota,2,qJ K4);Qd Va=mD e){mf=m4[e],y=m4[e+1];G*p=&W[ms;book. Ve(*p,-qJ S*(1+qJ Wi));};Y T=(ctrl&1)?blockT:Q2*(heat*(1.-Jb)+.006*Jb);Za keep,origin=Qi;Y orig=mm Qg();Y kbest=-1e100;G J3=0;Xb::Pending Qs{};Kt::Hold V2{},saved{};m0 qe<Jk qV{r. beta=(k+1==Jk)?0.:wide+qd*(wPeak-wide);r. temp=Q2*gumb*(1.-roll*Jb)*qd;r. coeff=mm g*Vb;qJ Wi=k;r. K7(V2,k+2<Jk,k);r. scan()m2 k&&Kl&&trail[k-1]. b==trail[k-1]. c&&qJ K4[0]&&Xl(100)<rescueProb){Qd p=&trail[k-1]m2 Kl>1){Kc<1>(r,p);Kc<-1>(r,p);}q2 mJ&1)Kc<1>(r,p);Qn Kc<-1>(r,p);mi Xl(100)<probChord&&((mJ&1)?Kc<1>(r):Kc<-1>(r))){mi k)Site::note(r. Qm,r. J8)m2 Qs. V1){X4 Q3 Xb;Y continuation=Qs. Xt+Qx(0.,r. J8);Q9 Kb=continuation+margin*Q2<Qs. alt+Site::bonus(Qs. Kj)m2 Ki==2)Kb=Kb&&k<=2;if(Ki==3)Kb=Kb&&Jb>.42;if(Kb){Qs. reverse(book);V2=saved;--k;r. Xq=Qs. other;r. Qe=Qs. Kj;r. J8=Qs. alt;r. Jw=-1.e100;++Qs. Q6;}Qs. V1=Q1;mi r. J8<-1e10)Qf;Y Qz=mm Qg();G oldSize=book. Kq;qJ Wi=k;saved=V2;Wn q=r. Xq;trail[k]=q;q. eval();Va(q. a);Va(q. b);Va(q. d)m2 q. b!=q. c)Va(q. c);lo=Z(lo,q. a);hi=Qx(hi,q. d);q. apply();++Wz;Qd Vi=[&](m9){G&w=W[m4[mC[m4[i+mH;book. post(w);Kx[m4[mC=w;};Vi(q. a);Vi(q. d);Vi(qq c)m2 q. b!=q. c)Vi(qq b)qL r. Qm=r. Qe m2(Kt::Ki&1)&&k+1<Jk)V2. apply(q,r. Qm);Y X5=mm Qg();W0::sample(r. Qm,X5)m2 X5>kbest){keep=Qi;kbest=X5;J3=k+1;mi Xb::Ki&&Qs. Q6<Xb::maxBack&&r. J8-r. Jw<Xb::spread*Q2&&k+1<Jk){Y Xt=(X5-Qz)*J6;if(Xt<r. Jw-Xb::trigger*Q2){Qs. J2=q;Qs. other=r. Zo;Qs. Xn=oldSize;Qs. Xt=Xt;Qs. Kj=r. Xc;Qs. alt=r. Jw-Xb::faith*r. temp*3.;Qs. V1=Qb;}mi(Wz&63)==0||Xg-X2>=250000){Wi=mc;X2=Xg;if(Wi>=Qr)Qf;mi ctrl&4){Y residual=(X5-orig)*J6-Z(0,W[m4[r. Qm]][m4[r. Qm+mH)m2(Kt::Ki&4)&&k+1<Jk)residual+=V2. rebate()m2 residual<-(cut*Q2+branchTax*T)&&!Qs. V1)Qf;}}book. undo()m2 W0::Q6)W0::Kg(W0::Q6>=Jk);++Wa;if(J3&&kbest>orig+T/J6*logt[mJ&65535]){Qi=keep;if(kbest!=orig)++Wo q4{Qi=origin;mi(ctrl&1)&&Wa>=cperiod){Y Ko=Kw*pow(1.-Jb,coolPow)+targetEnd;blockT=X0(blockT*exp(speed*(Ko-Y(Wo)/Wa)),.004*Q2,tmax*Q2);Wo=Wa=0;mi(ctrl&8)&&mm Qg()<Ja-24.*T/J6){Qi=Qu;lo=0;hi=n;mi hi>lo m8(hi-lo)*12>n)X1();Qn K8(lo+1,hi);m0 i=lo;i<=hi mt Kx[m4[mC=W[m4[mC[m4[i+mH;}W0::sync(qD Q3 Fray{X4 Q3 Flux;G Wm[N],bound[N],slack[N],Z2[mv,ht[CAP*8];ll Wv[N],passes,Jh,arcs,trims;Zz by[N];Qk Pick{ll Qg;U Jr;G Xu,k;}Qt[CAP*2];G cutoff(mK,Qc Zz&J9){G d=t-1;J(;;mN b=Z2[t][d],Vh=0;m0 me<8 mt Vh+=__builtin_popcountll(J9 m5&by[b]m5);G Q6=t-1-(b-slack[b])+Vh;if(Q6==slack[b])X b;if(Q6<0||Q6>=d)X 0;d=Q6;}}Q9 W7(Y Qr,G Jm,Q9 Jt,ll Zb){++passes;Xm*Jn=GA,*Qe=GB;
Xm&Xv=Jn[0];Xv={};G X9[N],l[N],o[N],p[N],freq mk;jA{Wm[i]=i;o[i]=Jt?my p:my o;p[i]=Jt?my o:my p;}sort(Wm+1,Wm+qU,[&](mf,mI){G z=o[x]*p[y]-o[y]*p[x];X z?z<0:x<y;});jD{cnt[i]=0;Zf[i]={};Ji[i]={};by[i]={};}U Jp=0,W5=479811351;ll low=Cbase;op[0]=0;jA{mf=Wm[i];X9[x]=i;bound[i]=Jt?qU-m1 l:m1 r;mA=Jt?qU-m1 r:m1 l;++freq[bound[mC;Ji[mA]qn;by[bound[mC qn m2!(i&31))Xv qw[i/32]=Jp;op[i]=(U(p[x])<<32)+o[x];low+=ll(G(Jp))*p[x];Jp+=op[i];W5^=W5<<13;W5^=W5>>7;W5^=W5<<17;Kp[i]=W5;Xv. J9 qn;Xv. Jr^=Kp[i];}jA{mf=Wm[i];Wv[i]=0;m0 qr<i mQ{mI=Wm[j]m2 bound[i]<=qy||(Jt?anc[ms:Xz[ms))Wv[i]+=o[x]*p[y]-o[y]*p[x];}low+=Wv[i];Qc Qd&Jo=Jt?m1 suc:m1 Xe;if(Jo. W3())Xv. Xj qn;m0 y:Jo){mg=X9[y]m2!mP=i;}}freq[i]+=freq[i-1];slack[i]=i-freq[i];m0 mn<8 mQ{Ji[i]. ql|=Ji[i-1]. ql;by[i]. ql|=by[i-1]. ql;}mi low>Zb)m3 m0 t=n;t;--t)m0 d=0;d qB d)Z2[t][d]=slack[t]<=d?t:Z2[t+1][d];m0 mn<=n/8 mQ m0 k=1;k<256 qV{m9=j*8+mj k)qb:0);}G Q6=1,sz=8;Q5(sz<8*Jm)sz*=2;Jy[0]. dc=low;jE{if(mb)m3 G Xk=0;ll worst=Zb;Xp(ht,0,sz*Jg(G));Qd prune=[&](){++trims;Zy(Qt,Qt+Jm,Qt+Xk,[](Qc Pick&a,Qc Pick&b){X a. Qg==b. Qg?a. Jr<b. Jr:a. Qg<b. Qg;});worst=Qt[Jm]. Qg;Xk=Jm;Xp(ht,0,sz*Jg(G));m0 mn<Xk mQ{G u=Qt[j]. Jr&(sz-1);Q5(ht[u])u=(u+1)&(sz-1);ht[u]=j+1;}};m0 g=0;g<Q6;++g){m7(g&63)&&mb)m3 Qd&z=Jn[g];G b=cutoff(t,qY);++Jh;m0 me<8 mt{U K0=z. Xj m5&Ji[t]m5&by[b]m5;Q5(K0){mE=i*64+ma K0);K0&=K0-1;++arcs;U a=Qz(z,k);ll Zw=ll(mY)-Wv[k];ll v=Jy[g]. dc+Zw;if(v>worst)Q0;U Jr=z. Jr^Kp[k];G u=Jr&(sz-1);Q5(ht[u]){Qd&old=Qt[ht[u]-1]m2 old. Jr==Jr){Zz x=qY,y=Jn[old. Xu]. J9;x. V8(k);y. V8(old. k)m2!memcmp(&x,&y,Jg x))Qf;}u=(u+1)&(sz-1);}m7 ht[u]){ht[u]=++Xk;Qt[Xk-1]={v,Jr,g,k};}q2 v<Qt[ht[u]-1]. Qg)Qt[ht[u]-1]={v,Jr,g,k}m2 Xk==Jm*2)prune(qD}m7 Xk)m3 if(Xk>Jm)prune();Q6=Xk;m0 mn<Xk mQ{Qd u=Qt[j];mE=u. k;links[t]mF=(u. Xu<<9)|k;Jy[j]. dc=u. Qg;Qd&y=Qe[j];y=Jn[u. Xu];y. Jr=u. Jr;y. J9. V8(k);y. Xj. V8(k);m0 d=0;d<cnt[k];++d){G v=succ[k][d]m2!y. J9. Z8(Zf[v]))y. Xj. set(v);}m0 d=(k>>5)+1;d<=n/32;++d)y qw[d]-=op[k];}Xw(Jn,Qe);}Za q=Qi;m0 i=n,h=0;i;--i){G z=links[i][h];q. a[Jt?qU-i:i]=Wm[z&511];h=z>>9;}q qx m2 q. c!=Jy[0]. dc||q. c>Zb)m3 Q9 Je mk;jA{mf=q m5 m2!x||x>n||Je[x]||m1 l>i||m1 r<i)m3 jC m7 Je[y])m3 Je[x]=Qb;}Qi=q qL mo mS find(mG{m0 Jm:{128,1024,4096})m0 r=0;r<2;++r m8 Qo||mb)X;W7(Qr,Jm,r,Jm==128?mz:B qD}Q3 Peel{X4 Q3 Flux;Q9 pilot(Qc q9&p,G*Qz,G*Xi,Y Qr,Za&res){Qp G Q=11;
G n0=p mp,q=0,l[Q]={},a[Q][N],o[Q]mk,Wb mk,Ql mk,need0[N][Q]={};U Xh[Q],prod=1;{X4 Q3 Cup;m0 qf<=n0;i++){Xs[i]=nxt[i]=Kd[i]=0;m0 j=qF;j<=n0;j mW Xz[mB[p[i-mH][mB[p[j-mH])Ko[i][Kd[i]++]=j;}m0 i=n0;i;--i)++X2,Xy(i);m0 qf<=n0;i mW Xs[i])nxt[Xs[mC=i;m0 qf<=n0;i++)m7 Xs[i]m8 q==Q)m3 m0 j=i;j;j=nxt[j]){mI=mB[p[j-mH;o[q][l[q]+1]=o[q][l[q]]+mh o;a[q][l[q]++]=y;}q++;}}G Z2 mk,low[N],Zr[N];m0 qe<n0;k++m8 k)Wb[k]=Wb[k-1]+(p[k]!=p[k-1]+1)m2 k&&Wb[k]!=Wb[k-1])Z2[Wb[k]]=k;Ql[Wb[k]]=k;mf=mB[p[k]];low[x]=0;Zr[x]=n0-1;Q5(low[x]<n0&&!Ku[low[x]]qu(x))low[x]++;Q5(Zr[x]>=0&&!Ku[Zr[x]]qu(x))Zr[x]--;mi q<2)m3 G m=Wb[n0-1],D=0,off[Q][Q];jH{Xh[i]=prod;if(prod>(~U(0))/(mA+1))m3 prod*=mA+1;m0 mn<i qa off[md=D,D+=(mA+1)*(qy+1);m0 k:p)m0 y=0;y<mA;y mW anc[mB[k]][m6[y]])need0[mB[k]][i]=y+1;}Qc ll Zm=1LL<<60;if(ll(D)*(m+1)>1300000||m>12||ll(n0+1)*D>4500000)m3 G Xn[Q],Km=0;jH Xn[i]=Km,Km+=mA+1;Q7<ll>d((m+1)*D),f((m+1)*D),J0(m*Km*q),mu(J0 mp);ll tilt mk;Qd Jd=mD b,m9,G s,mg){X((b*Km+Xn[i]+s)*q+j);};Qd Zu=mD k,m9,G s,mg,mK){mI=m6[s];Qd&x=V[y];Q9 fail=need0[y]mF>t||Qx({s+t,low[y],Z2[Wb[k]]})>Z({s+t+n0-mA-qy,Zr[y],k});X 4000000000LL*fail+ll(o[i][s]+Qz[k]+(q-1)*o[j][t])*x. p+ll(Xi[k])*x. o;};m0 b=0;b<m;b++mN v=Ql[b];G gp=Xi[v]-Xi[v+1],go=Qz[v+1]-Qz[v];jH{ll x=0;m0 z=1;z<=mA;z++){Qd&u=V[m6[z-mH;x+=ll(gp)*u. o-ll(go)*u. p;jL qk!=j)J0[Jd(b,i,z,j)]=-x;}}}G Zs=m?20:0;m0 it=0;it<=Zs;it++){Kv(d mR,d. Qr(),Zm);Kv(f mR,f. Qr(),Zm);Kv(mu mR,mu. Qr(),Zm);m0 qf<q;i++)m0 mn<i;j++mN w=qy+1,h=off[md;d[h+D*m+mA*w+qy]=f[h]=0;m0 b=m;b>=0;b--)m0 s=mA;s>=0;s--)m0 t=qy;t>=0;t--mN r=h+D*b+s*w+t,k=Ql[b];ll&v=d[r]m2 b<m)v=d[r+D]+J0[q3]+J0[Jd(b,j,t,i)]m2 s<mA)v=Z(v,d[r+w]qS m2 t<qy)v=Z(v,d[r+1]qR;mi it<Zs)m0 b=0;b<m;b++)m0 s=0;s<=mA;s++)m0 qZ<=qy;t++mN r=h+D*b+s*w+t,k=Ql[b],u=q3,v=Jd(b,j,t,i)m2 s<mA)f[r+w]=Z(f[r+w],f[r]qS m2 t<qy)f[r+1]=Z(f[r+1],f[r]qR;ll z=f[r]+J0[u]+J0[v];f[r+D]=Z(f[r+D],z);z+=d[r+D]-d[h];mu[u]=Z(mu[u],z);mu[v]=Z(mu[v],z);mi mb)m3}m0 b=m-1;b>=0;b--mN lim=Ql[b]+1;Q7<ll>u(Km),Wj((q+1)*(lim+1),Zm),suf(Wj);jH m0 s=0;s<=mA;s++){jL if(j!=i)u[Xn[i]+s]-=J0[q3];}G W=lim+1;Wj[0]=suf[q*W]=0;m0 qe<q;k++)m0 y=0;y<=lim;y++mN a=k*W+y,z=(q-k)*W+y;if(Wj[a]!=Zm)m0 s=0;s<=Z(l[k],lim-y);s++)Wj[a+W+s]=Z(Wj[a+W+s],Wj[a]+u[Xn[k]+s])m2 suf[z]!=Zm)m0 s=0;s<=Z(l[q-1-k],lim-y);s++)suf[z-W+s]=Z(suf[z-W+s],suf[z]+u[Xn[q-1-k]+s]);}tilt[b]=tilt[b+1]+Wj[q*W+lim]m2 it==Zs)Q0;jH m0 s=0;s<=mA;s++){ll h=Zm;m0 v=0;v+s<=lim;v mW Wj[i*W+v]!=Zm&&suf[(qF)*W+lim-s-v]!=Zm)h=Z(h,Wj[i*W+v]+suf[(qF)*W+lim-s-v])m2 h==Zm)Q0;ll avg=h+u[Xn[i]+s]-Wj[q*W+lim];jL qk!=j)avg+=mu[q3];jL qk!=j){mE=q3;ll z=(avg/q-mu[k])/(m+1);J0[k]+=z;if(abs(J0[k])>(1LL<<45))m3}}}}
Q7<ll>(). Xw(f);Q7<ll>(). Xw(d);Q7<ll>cal((n0+1)*D);m0 qf<q;i++)m0 mn<i;j++mN w=qy+1,h=off[md;m0 k=n0-1;k>=0;k--mN b=Wb[k],hole=Ql[b]==k&&b<m;m0 s=mA;s>=0;s--)m0 t=qy;t>=0;t--mN r=h+D*k+s*w+t;Qd get=[&](mf,mI){X cal[D*(k+1)+h+x*w+y]+(hole?J0[Jd(b,i,x,j)]+J0[Jd(b,j,y,i)]:0LL);};ll z=get(s,t)m2 k==s+t+n0-mA-qy)z+=4000000000000LL;if(s<mA&&Ku[k]qu(m6[s])&&need0[m6[s]]mF<=t)z=Z(z,get(s+1,t)qS m2 t<qy&&Ku[k]qu(ql[t])&&need0[ql[t]][i]<=s)z=Z(z,get(s,t+1)qR;cal[r]=z;}mi mb)m3}Qk Item{ll Xt;U Xo;G Jx,Xu;};Q7<Item>Zj={{0,0,0,-1}};G ht=Z(n0+2,19);q9 Z3(1<<ht);Q7<pair<ll,G>>Ws={{0,0}};G Xk=0;Q5(!Ws. W3()){pop_heap(Ws mR,Ws. Qr());Qd[f,g]=Ws. Kb();Ws. Kk()m2 Zj[g]. Jx<0)Q0;Zj[g]. Jx=~Zj[g]. Jx m2!(++Xk&255)&&mb)m3 Item Qi=Zj[g];mf[Q],k=0,mass=0;jH x[i]=mm Xo/Xh[i]%(mA+1),k+=x[i],mass+=o[i][x[mC m2 k==n0){res=Q8;Q5(k)res. a[p[--k]]=~Zj[g]. Jx,g=Zj[g]. Xu;mo}jH if(x[i]<mA){mI=m6[x[mC m2!Ku[k]qu(y))Q0;Q9 ok=Qb;jL if(x[j]<need0[y]mF)ok=Q1 m2!ok)Q0;U Xo=mm Xo+Xh[i];G h=(Xo*0xd15503cb18acdeb7ULL)>>(64-ht);Q5(Z3[h]&&Zj[Z3[h]]. Xo!=Xo)h=(h+1)&((1<<ht)-1);ll fee=mm Xt+ll(mass+Qz[k])*mh p+ll(Xi[k])*mh o m2!Z3[h]m8 Zj mp>=200000){m3}Z3[h]=Zj mp;Zj qW{1LL<<60,Xo,0,0});}G id=Z3[h];Qd&u=Zj[id]m2 u. Jx<0||u. Xt<=fee)Q0;u={fee,Xo,y,g};G z0=k+1==n0?m:Wb[k+1],h0=D*(k+1);ll key0=fee*(q-1)+tilt[z0];++x[i];m0 z=1;z<q;z++)m0 mn<z qa key0+=cal[h0+off[z]mF+x[z]*(qy+1)+x[qO;--x[i]m2 Ws mp>=450000)m3 Ws. emplace_back(-key0,id);push_heap(Ws mR,Ws. Qr()qD m3}ll Jh,arcs;G parts,Ke;Q9 leaf(Qc q9&p,mG{G m=p mp m2 m<=1)mo G X9[N],Qz[N],Xi[N],lo[N],hi[N];Zz Zn;jA X9[Q8 m5]=i;m0 i:p)Zn. set(Q8 m5);U Jr=0,Z9=37499816439ULL;m0 mn<m mQ{mf=mB[p[qO,l=m1 l,r=m1 r;Zf[x]={};jC if(Zn qu(y))Zf[x]. set(y);Qn l=Qx(l,X9[y]+1);jJ m7 Zn qu(y))r=Z(r,X9[y]-1);lo[x]=l;hi[x]=r;m0 qZ<m;++t)if(l<=p[t]&&p[t]<=r)Ku[t]. set(x);Z9^=Z9<<13;Z9^=Z9>>7;Z9^=Z9<<17;Kp[x]=Z9;Jr^=Z9;}G o=0,w=0;jA m7 Zn qu(Q8 m5))w+=V[Q8 m5]. p;m0 i=1,t=0;i<=n mt{mf=Q8 m5 m2 Zn qu(x)){Qz[t]=o;Xi[t++]=w q4 o+=m1 o,w-=m1 p;}Za q;if(pilot(p,Qz,Xi,Qr,q))goto publish;{Zz dom mk;m0 z:p){mI=mB[z];m0 h:p){mf=mB[h]m2 y==x||hi[x]>hi[y]||anc[ms||anc[y][x])Q0;Q9 ok=Qb;m0 a:mh suc)if(Zn qu(a)&&!Xz[x][a]&&lo[a]<=hi[x]){ok=Q1;Qf;}m7 ok)Q0;qA=mh o-m1 o,b=m1 p-mh p;ll d=ll(mh o)*m1 p-ll(m1 o)*mh p;if(a<0||b<0 m8 d<=0||m>96)Q0;m0 t=1;t<=n&&d>=0;++t)if(t!=x&&t!=y){G bottom=Zn qu(t)?lo[t]:X9[t],Zv=Zn qu(t)?hi[t]:X9[t]m2 Zv>Qx(lo[x],lo[y])&&bottom<hi[x])d+=Z(0LL,ll(a)*V[t]. p+ll(b)*V[t]. o);}mi d>0||(d==0&&x<y))dom[y]. set(x);mi mb)m3}Qk Ju{Zz J9;U h;G Zd;ll X5;};Q7<Ju>a,b;Q7<Jc>Xx;Zt G tab[1<<17];G J7[N];a. assign(1,Ju{Zn,Jr,0,0});Xx qj;m0 qZ<m;++t){
J7[t]=Xx mp m2 J7[t]>12000000)m3 Xp(tab,0,Jg tab);b qj;m0 mn<(G)a mp mQ{m7(++Jh&63)&&mb)m3 Qd&u=ql;Zz Xj;m0 z=0;z<8;++z){U f=u. J9. a[z]&Ku[t]. a[z];Q5(f){mI=z*64+ma f);f&=f-1 m2!u. J9. Z8(Zf[y]))Xj. set(y);}}m0 z=0;z<8;++z){U f=Xj. a[z];Q5(f){mI=z*64+ma f);f&=f-qQ Xj. Z8(dom[y]))Q0;++arcs;ll Qg=u. X5+ll(u. Zd+Qz[t])*mh p+ll(Xi[t])*mh o;Zz J9=u. J9;J9. V8(y);U h=u. h^Kp[y];G id=h&131071;Q5(tab[id]){Qd&v=b[tab[id]-1]m2 h==v. h&&!memcmp(&v. J9,&J9,Jg J9))Qf;id=(id+1)&131071;}m7 tab[id]m8 b mp==65536)m3 b qW{J9,h,u. Zd+mh o,1LL<<61});tab[id]=b mp;Xx qW 0);}mE=tab[id]-qQ Qg<b[k]. X5)b[k]. X5=Qg,Xx[J7[t]+k]=(j<<9)|y;}}mi b. W3())m3 a. Xw(b);}q=Q8;m0 i=m-1,k=0;i>=0;--i){Jc h=Xx[J7[i]+k];q. a[p[mC=h&511;k=h>>9;}}publish:q qx;G Je mk;jA{mf=q m5 m2 x<1||x>n||Je[x]||m1 l>i||m1 r<i)m3 jC m7 Je[y])m3 Je[x]=1;mi q. c<mz){Qi=q qL}mo mS run(mG{Q7<Q7<G>>Zg(1);jA Zg[0]qW i);Q5(!Zg. W3()&&mc<Qr){Qd p=Xq(Zg. Kb());Zg. Kk();G m=p mp,a=0,b=0,Qu=0;m0 me<m mt{G lo=n,hi=0;m0 j=i;j<m mQ{Qd&v=V[mB[p[qO];lo=Z(lo,v. l);hi=Qx(hi,v. r)m2 i&&lo<=p[i-1])Qf;if(j+1<m&&hi>=p[j+1])Q0;G d=Z(j+1-i,m-j-1+i)m2 d>Qu)Qu=d,a=i,b=j+1;}mi Qu){Zg. emplace_back(p mR+a,p mR+b);p. erase(p mR+a,p mR+b);Zg qW Xq(p))q4{++parts;m0 mn<m mQ Ku[j]={};Ke+=leaf(p,Qr qD}}Q3 Trim{G dropped=0;Q9 Zw(mf,mI){X m1 r<mh l||(Xz[x]&anc[y]). any()mL run(){jG{dropped+=erase_if(m1 suc,mD y){X Zw(x,y);});erase_if(m1 Xe,mD y){X Zw(y,x);}qD}Q3 Sweep{X4 I=long long;Qc I BAD=1LL<<58,Zm=1LL<<61;G id[N],Zn[N],Xk,m,Ql[N],at[N],way[N],pa[N];I h[N],u[N],v[N],L[N],R[N],a[mv;V4<N>Xe[N];Q9 edge(mf,mI){X!Xe[ms&&!Xe[y][x];}I det(mf,mI){X I(m1 o)*mh p-I(mh o)*m1 p;}q9 cycle(mf,mI){q9 J4,Jl;J(;x;x=pa[x])J4 qW x);J(;y;y=pa[y])Jl qW y);mK=0;Q5(J4 mp&&Jl mp&&J4. Kb()==Jl. Kb()){t=J4. Kb();J4. Kk();Jl. Kk();}J4 qW t);Q5(Jl mp){J4 qW Jl. Kb());Jl. Kk();}Q5(J4 mp>4){Q9 Ke=Q1;m0 me<G(J4 mp)&&!Ke;i++)m0 j=i+2;j<G(J4 mp)qa{m7 i&&j+1==G(J4 mp))Q0;G r=J4[i],s=J4[j]m2!edge(r,s))Q0;if(h[r]-h[s]==det(r,s))J4. erase(J4 mR+qF,J4 mR+j);Qn J4=q9(J4 mR+i,J4 mR+j+1);Ke=Qb;Qf;}m7 Ke)Qf;}X J4;}Q9 field(G omit,q9&Ka){m=0;m0 qf<=Xk;i mW Zn[i]!=omit)h[id[++m]=Zn[mC=Zm;G q[N];jB if(h[id[mC==Zm){G b=0,t=0,Xv=mT;q[t++]=Xv;h[Xv]=pa[Xv]=0;Q5(b<t){mf=q[b++];jK{mI=id[j]m2!edge(x,y))Q0;I hj=h[x]-det(x,y)m2 h[y]==Zm)h[y]=hj,pa[y]=x,q[t++]=y;q2 h[y]!=hj){m7 omit)Ka=cycle(x,y);m3}}}}mo mS K7(){Xk=0;I o=0,p=0;jF{mf=Q8 m5 m2 m1 l==m1 r)p+=m1 p;}jF{
mf=Q8 m5;Xe[x]=anc[x];m0 j=i-1;j>=1;j--){mI=mB[j]m2 Xe[ms||mh r<=m1 l){Xe[ms=1;Xe[x]|=Xe[y];}mi m1 l==m1 r){o+=m1 o;p-=m1 p;Q0;}Zn[++Xk]=x;Ql[Xk]=i;L[Xk]=o;R[Xk]=p;}mS Wd(mg,mK,G z){Q9 Xi=j>=t;mE=j+G(Xi);I l=L[k]+(Xi?V[z]. o:0),r=R[k]+(Xi?0:V[z]. p);jB{mf=mT;m6 mF=(Ql[k]<m1 l||m1 r<Ql[k]||(Xi?Xe[z][x]:Xe[x][z]))?BAD:(m-j)*h[x]+l*m1 p+r*m1 o;}mS Xy(m9)qX mk;at[0]=i;mg=0;do{mf=q1,Qe=0;I Qq=Zm;Je[j]=Qb;m0 qp)m7 Je[y]){I X5=a[ms-u[x]-v[y]m2 X5<d[y])d[y]=X5,way[y]=j;if(d[y]<Qq||(d[y]==Qq&&!at[y]))Qq=d[y],Qe=y;}u[i]+=Qq;m0 qp m8 Je[y])u[at[y]]+=Qq,v[y]-=Qq;Qn d[y]-=Qq;}j=Qe;}Q5(q1);do{mf=way[j];q1=at[x];j=x;}Q5(j);}Q9 emit(G z,mK,mG{Za X3=Q8;G Jd mk,ix0 mk,Z3 mk m2 z)X3. a[Ql[t]]=z;jK{if(a[q1]mF==BAD)m3 mf=id[q1];X3. a[Ql[j+(j>=t)]]=x;ix0[x]=j;Z3[x]=q1;}jF Jd[X3 m5]=i;G cnt=0;J(;;){Q9 J3=Q1;jB{mf=mT;jJ if(qi>Jd[y]){mE=Z3[y],b=ix0[y],c=ix0[x]m2!k||m6[b]+a[k][c]!=m6[c]+a[k][b])m3 Xw(X3. a[qi],X3. a[Jd[y]]);Xw(qi,Jd[y]);Xw(at[b],at[c]);Xw(ix0[x],ix0[y]);J3=Qb;}}m7 J3)Qf m2!(++cnt&7)&&mb)m3}jF{mf=X3 m5 m2 qi!=i||i<m1 l||i>m1 r)m3 jC if(Jd[y]>=i)m3}X3 qx;Qi=X3 qL mo}Q3 RankCut{G Zj[N],nodes,dive,ways,leaves;I zero,Kw,Z2;Q9 Js;Y Qr;Q9 check(Qc Za&p){Q9 Je mk;m0 qr<=n qa{mf=p. ql m2 x<1||x>n||Je[x]||j<m1 l||j>m1 r)m3 jC m7 Je[y])m3 Je[x]=Qb;}mo}Qk Ju{G l[N],r[N],col[N],Jd[N];I U[N],V0[N];Q9 K3(m9)qX mk;mg=0;col[0]=i;do{mf=col[j],Qe=0;I Qq=Zm;Je[j]=Qb;m0 qp)m7 Je[y]m8 l[x]<=y&&y<=r[x]){I X5=a[ms-U[x]-V0[y]m2 X5<d[y])d[y]=X5,way[y]=j;mi d[y]<Qq||(d[y]==Qq&&!col[y]))Qq=d[y],Qe=y;mi Qq==Zm)m3 U[i]+=Qq;m0 qp m8 Je[y])U[col[y]]+=Qq,V0[y]-=Qq;q2 d[y]<Zm)d[y]-=Qq;}j=Qe;}Q5(col[j]);do{mE=way[j];col[j]=col[k];Jd[col[qO=j;j=k;}Q5(j);mo}Q9 refresh(mf,mI){G rem[2],s=0;m0 i:{x,y})if(mA>r[i])m3 q2 Jd[i]<mA||Jd[i]>r[qs{rem[s++]=i;col[Jd[mC=0;}m0 qe<s;k++)m7 K3(rem[k]))m3 mo mS penalties(mf,I*d)Qc{Kf(d,m+1,Zm);d[qi]=0;Q9 Ke mk;J(;;){mg=0;m0 k=1;k<=m;k++)m7 Ke[k]&&d[k]<d[j])j=k m2!j)Qf;Ke[j]=Qb;m0 k=1;k<=m;k++)m7 Ke[k]){m9=col[k]m2 mA<=j&&j<=r[i])d[k]=Z(d[k],d[j]+m6 mF-U[i]-V0[j]qD m0 k=1;k<=m;k mW k<l[x]||r[x]<k)d[k]=Zm;q2 d[k]<Zm)d[k]+=a[x qH-U[x]-V0[k]mL search(G Jk);};Q3 Price{Qp G style=2;G calls;I Qz;Qk Arc{mf,y;I X5=0;Q7<I>F;};Q7<Arc>edges;I J1,Wg,offset,peak,firstCheck;G sweeps,updates,V1;Qa Zp(Qc Ju&st){G p[N];V6(st. Jd,m+1,p);m0 r=0;r<=8;r++){Q9 J3=Q1;qm if(p[e. x]>p[e. y])Xw(p[e. x],p[e. y]),J3=Qb m2!J3){Za z=Q8;jB z. a[Ql[p[mC]=mT;
if(check(z)){z qx;Qi=z qL++V1;}X;}}}I Qg(Qc Ju&z){I c=zero+offset;jB c+=a[z. col[mC[i];X c mL moveTo(Ju&z,Arc&e,I lambda m8 Js||qg==lambda)X;++updates;I Qq=lambda-qg;offset+=Qq;qg=lambda;m0 i:{e. x,e. y}){z. col[qc[mC=0;qT=Zm;m0 j=z. mA;j<=z. r[i]qa{m6 mF+=Qq*j;qT=Z(qT,m6 mF-z. V0[j]);}Qq=-Qq;}m7 z. K3(e. x)||!z. K3(e. y)){Js=Qb;X;}J1=Qg(z);Zp(z)mL adjust(Ju&z,Arc&e){mf=e. x,y=e. y;Qd Z4=[&](){X qc[x]+1-qc[y];}m2(!qg&&Z4()<=0)||Z4()==0)X;Qc I Jm=4000000000LL;I Zv=qg,Zr=J1;Qd test=[&](I l){moveTo(z,e,l)m2 J1>Zr)Zr=J1,Zv=l;}m2 Z4()<0)test(0)m2 Z4()<=0)X;I l=qg,b=J1;G p=Z4();m0 qe<6&&Z4()>0&&qg<Jm;k++mN s=qc[x],t=qc[y];I Kc=a[x][t]+a[y][s]-a[x][s]-a[y][t];l=qg;b=J1;p=Z4();test(Z(Jm,l+Qx(1LL,(Kc+s-t)/(2*(s-t)))));}m0 qe<8&&Z4()<0&&qg>l+1;k++){I r=qg,b1=J1;G q=Z4();I t=X0((b1-q*r-b+p*l+(p-q)/2)/(p-q),l+1,r-1);test(t)m2 Z4()>0){l=t;b=J1;p=Z4();test(r);}}test(Zv)mL pass(Ju&z,Arc&e,Q9 K5){mf=e. x,y=e. y,k=K5?y:x;if(qc[x]+1==qc[y])X;if(qc[x]<qc[y]&&e. F[qc[y]-1]==e. F[qc[x]])X;I d[N],V8[N]m2 style==2)z. penalties(k,d);Qn m0 s=1;s<=m;s++)d[s]=(s<z. l[k]||s>z. r[k])?Zm:a[k][s]-z. U[k]-z. V0[s];I w=Zm;Q9 Z6=Q1;m0 me<=m;i++){mg=K5?m-i:i;I f=K5?e. F[j]:-e. F[j]m2 i)w=Z(w,f+d[j+G(K5)]);V8[j]=(K5?1:-1)*Z(4000000000LL,w-f);Z6|=V8[j]!=0;}m7 Z6)X;m0 mn<=m qa e. F[j]+=V8[j];m0 i:{x,y}){z. col[qc[mC=0;qT=Zm;m0 j=z. mA;j<=z. r[i]qa{m6 mF+=i==x?V8[j]:-V8[j-1];qT=Z(qT,m6 mF-z. V0[j]qD m7 z. K3(x)||!z. K3(y)){Js=Qb;X;}I previous=J1;J1=Qg(z)m2 J1<previous){Js=Qb;X;}Zp(z);++calls mL Wz(Ju&z){Qz=J1;qm{e. F. resize(m+1);m0 mn<=m qa e. F[j]=qg*j;}m7 style)X;m0 p=0;p<10;p++){I b=J1;J(Qd&e:edges m8 Js||calls>=240||mb||mz<=Kw||mz<=J1)X;pass(z,e,!(p&1));mi p%2&&J1==b&&p>=5)X;}mS run(Ju&z,G J5){jB m0 j:V[id[mC mZ)if(Zj[j])edges qW{i,Zj[j]});Wg=peak=J1=Qg(z);Zp(z);firstCheck=mz;m0 qe<J5;k++){I Qz=J1;++sweeps;J(Qd&e:edges m8 Js||updates>2048||mb||mz==J1||mz<=Kw)X;adjust(z,e);mi J1<=Qz)X;}}mS Ju::search(G Jk){X4 Q3 Price;if(Js||mz<=Kw)X;if(Jk>288||mb){Js=Qb;X;}dive=Qx(dive,Jk);++nodes;I lb=Qg(*this),bestCut=-qQ lb>=mz||lb>Kw)X;mf=0,y=0;Q9 bad=Q1;qm{m9=e. x,j=e. y;if(mA>=r[j])X;I Zf=Qx(0LL,e. F[qy-1]-e. F[r[mC);G Wp=Jd[i]+1-Jd[j];lb+=Zf;I Xo=Wp>0?(I(1)<<55)+(qg+1)*Wp:e. F[Jd[j]-1]-e. F[Jd[mC-Zf;if(Xo>bestCut&&Xo>0)bestCut=Xo,x=i,y=j,bad=Wp>0;mi lb>=mz||lb>Kw)X m2!bad||Jk<6)Zp(*this)m2 mz<=Kw||lb>=mz||!x)X;qA=qi,b=Jd[y],z=x,t=0;Q9 Kh=Qb;if(bad){t=(a+b)/2;if(t<l[x])t=l[x];Kh=(t-b>=a-t)q4{G f=Z(r[x],b-1)-a,g=b-Qx(l[y],qG)m2 f>=g){z=x;t=a+(f+1)/2;Kh=Q1 q4{z=y;t=b-g/2;Kh=Qb;}}m0 pass=0;pass<2;pass++){Qd w=make_unique<Ju>(*this)m2 Kh^pass)w->r[z]=Z(r[z],t-1);
Qn w->l[z]=Qx(l[z],t);w->l[y]=Qx(w->l[y],w->l[x]+1);w->r[x]=Z(w->r[x],w->r[y]-1);++ways;if(w->refresh(x,y))w->search(Jk+1)m2 Js||mz<=Kw)X;}mS run(Y K2,I cutoff){Qr=K2;Kw=cutoff;Qd z=make_unique<Ju>();jK{z->col[j]=q1;z->Jd[q1]=j;Zj[id[qO=j;}zero=mz;jB{z->U[i]=u[i];z->V0[i]=v[i];mf=mT;z->mA=G(lower_bound(Ql+1,Ql+m+1,m1 l)-Ql);z->r[i]=G(upper_bound(Ql+1,Ql+m+1,m1 r)-Ql)-1;zero-=a[Zj[mB[Ql[mC]][i];}Price::run(*z,6)m2!Js&&mz>Kw&&mc<Qr)Price::Wz(*z);Qn X;Z2=Price::J1;z->search(0);}}Q3 Lattice{Qp G CAP=32,K=8;Qp I F=1000000000000000LL,W1=4LL<<60;G z[K],r,full,Xr,ncut;G Qv;G J2[N],Z3[N],marker[N],Ki[N],old[N];I Jv,pr[N][CAP],nodes;Y K2;Q9 X7=Q1;Qk W9{G n,to[K],item[K];I J0[K];Qa add(G dest,m9,I c){to[n]=dest;item[n]=i;J0[n++]=c;}};Q7<W9>W4;Q7<I>Xh,w[CAP],Kz[CAP],Z6;Q4 I*plane(G q){X Xh. data()+size_t(mw Jc(q/Qv))*Qv+q%Qv)*Qv qC I*Wd(G q){Zt I tmp[N];I*a=plane(q),*b=Z6. data()+q/Qv*Qv;jB tmp[i]=Z(F,m6+b[qs;X tmp;}Q9 find(G Jk,G J5){q9 fail;if(field(0,fail)){r=Jk;mo mi Jk==J5||mc>=K2)m3 m0 x:fail){mE=1;Q5(Zn[k]!=x)k++;Xw(Zn[k],Zn[Xk]);--Xk;Q9 ok=find(Jk+1,J5);++Xk;Xw(Zn[k],Zn[Xk])m2 ok){z[Jk]=x;mo mi mc>=K2)m3}m3 mS setup(){full=(1<<r)-1;Qv=m+1;Xr=(full+1)*Qv;W4. resize(Xr);Xh. assign(size_t(r+1)*Qv*Qv,2*F);Z6. assign(Xr,2*F);jB Z3[id[mC=i;m0 qZ<r;t++)marker[z[t]]=1<<t;m0 s=0;s<=full;s++){I prefix=0,suffix=0;m0 d=0;d<r;d mW s>>d&1)prefix+=V[z[d]]. o;Qn suffix+=V[z[d]]. p;jB{mf=mT;Q9 ok=Qb;m0 d=0;d<r;d mW(s>>d&1)?Xe[z[d]][x]:Xe[x][z[d]])ok=Q1;if(ok)Z6[s*Qv+i]=prefix*m1 p+suffix*m1 o;}m0 qe<=m;k++mN q=s*Qv+k,j=mw Jc(s))+k+qQ j>Xk)Q0;m0 d=0;d<r;d++)m7(s>>d&1)){mf=z[d];Q9 ok=m1 l<=Ql[j]&&Ql[j]<=m1 r;m0 me<r&&ok;i++)m7(s>>i&1)&&Xe[x][z[mC)ok=Q1;if(ok)W4[q]. add(q+Qv*(1<<d),d,(L[j]+prefix)*m1 p+R[j]*m1 o);mi k==m)Q0 m2!(s&(s+1))){I*b=plane(q);jB{mf=mT m2 m1 l<=Ql[j]&&Ql[j]<=m1 r)b[i]=(m-k-1)*h[x]+L[j]*m1 p+R[j]*m1 o;}}}}Jv=mz;G q=0;m0 qr<=Xk qa{mf=Zn[j]m2!marker[x]){I c=Wd(q)[Z3[x]]m2 c==F)qo;}Jv-=c;J2[j]=-1;q++q4{G d=mj Jc(marker[x]));J2[j]=d;W9&t=W4[q];G u=0;Q5(u<t. n&&t. item[u]!=d)u++m2 u>=t. n)qo;}Jv-=t. J0[u];q=t. to[u];}mi q!=Xr-1)X7=Qb;Kf(old,m+1,-1)mL gauge(){I d=v[1];jK v[j]-=d,u[j]+=d;}I W7(mN q=0,k=0;I Jp=Jv;m0 qr<=Xk;j++mN d=J2[j]m2 d<0){Ki[++k]=q++;Q0;}Qd&g=W4[q];m9=0;Q5(i<g. n&&g. item[i]!=d)++i;qk>=g. n)qo 0;}Jp+=g. J0[i];q=g. to[i];mi q!=Xr-1||k!=m)qo 0;}G V8[N],J3=0;jK if(old[j]!=Ki[j]){old[j]=Ki[j];I*b=Wd(Ki[j]);v[j]=W1;V8[J3++]=q1?q1:j;q1=0;jB m6 mF=b[i],v[j]=Z(v[j],b[i]-u[qs;}m0 me<J3;i++)Xy(V8[qs;gauge();Za plan=Q8;k=0;
m0 qr<=Xk;j++m8 J2[j]>=0)plan. a[Ql[qO=z[J2[qO;Qn{k++;plan. a[Ql[qO=id[at[k]];Jp+=a[at[k]qH;}}Q9 Je mk,ok=Qb;m0 qr<=n qa{mf=plan. ql;ok&=!Je[x]&&m1 l<=j&&j<=m1 r;jC ok&=Je[y];Je[x]=Qb;mi ok){plan qx m2 plan. c!=Jp)qo Jp;mi plan. c<mz){Qi=plan;retain(qD q2 Jp<mz)X7=Qb;X Jp mL cut(mN d=ncut++;w[d]. resize(Xr);Kz[d]. assign(Xr,W1);Kz[d]. Kb()=0;pr[0][d]=Jv;jB pr[0][d]+=u[i];m0 q=Xr-2;q>=0;q--){I Qu=W1;if(q%Qv!=m){I*b=plane(q),*z=Z6. data()+q/Qv*Qv;I t=W1;jB t=Z(t,Z(F,b[i]+z[qs-u[qs;w[d][q]=t;if(Kz[d][q+1]<W1)Qu=t+Kz[d][q+1];}W9&g=W4[q];m0 mn<g. n qa Qu=Z(Qu,g. J0[j]+Kz[d][g. to[qO);Kz[d][q]=Qu;}}Q9 uncovered(G q,G Zu m8(++nodes&1023)==0&&(mc>=K2||nodes>5000000)){X7=Qb;m3 mi q==Xr-1)mo Qd&g=W4[q];Qk Child{I X5;mE,Qe;};Child opts[K+1];G k0=0;m0 i=(q%Qv<m?-1:0);i<g. n;i++mN to=i<0?q+1:g. to[i]m2 Kz[0][to]==W1)Q0;I mx=-W1;m0 d=ncut-1;d>=0;d--){I z=qN[qs+Kz[d][to];mx=Qx(mx,z)m2 mx>=mz)Qf;mi mx>=mz)Q0;G Jd=k0++;Q5(Jd&&mx<opts[Jd-1]. X5)opts[Jd]=opts[Jd-1],--Jd;opts[Jd]={mx,i,to};}m0 mn<k0 qa{m9=opts[j]. k;J2[Zu+1]=i<0?-1:g. item[i];m0 d=0;d<ncut;d++)pr[Zu+1][d]=qN[qs m2 uncovered(opts[j]. Qe,Zu+1))mo if(X7)m3}m3 mS run(mG{K2=Qr;Q9 ok=Q1;G saved[N],oldn=Xk,V7=0;V6(Zn,Xk+1,saved);q9 fail;Q5(V7<=K&&!field(0,fail)){V7++;m0 x:fail){m9=1;Q5(i<=Xk&&Zn[i]!=x)++i;qk<=Xk)Zn[i]=Zn[Xk--];}}Xk=oldn;V6(saved,Xk+1,Zn)m2 V7>K)X;m0 i=Qx(2,V7);i<=K&&!ok;i++)ok=find(0,i)m2!ok||!r||!m||mb)X;setup();Q5(mc<Qr&&!X7){W7()m2 Qo||X7||mb||ncut>=CAP)Qf;cut()m2!uncovered(0,0))Qf;}qK(Z6);qK(Xh);Q7<W9>(). Xw(W4);m0 me<ncut;i++)qK(w[qs,qK(Kz[qs;}mS run(mG{K7()m2!Xk)X;q9 Ka;G z=0 m2!field(0,Ka)){m0 x:Ka)if(field(x,Ka)){z=x;Qf;}m7 z){Lattice::run(Qr);X;}}G l=Xk+1,r=l;if(z){l=G(lower_bound(Ql+1,Ql+Xk+1,V[z]. l)-Ql);r=G(upper_bound(Ql+1,Ql+Xk+1,V[z]. r)-Ql)-1;}Kf(u,m+1,0);Kf(v,m+1,0);Kf(at,m+1,0);jK Wd(j,l,z);jB{Xy(i)m2 mc>Qr)X;}m0 t=l;t<=r;t++m8 mc>Qr)X;if(t!=l){I Zk=v[1];jB{u[i]+=Zk;v[i]-=Zk;}mg=t-1,free=q1;q1=0;Wd(j,t,z);v[j]=Zm;jB v[j]=Z(v[j],m6 mF-u[qs;Xy(free);}Q9 ok=emit(z,t,Qr)m2 ok&&Qo)X m2!z&&!ok&&mc<Qr)RankCut::run(Z1*.32,B qD}G main(){Z0();mz=1LL<<62;W2(0.)m2 n>1){m0 me<65536 mt logt[i]=log((i+.5)/65536.);m0 me<8&&(!Qo||i<2)mt W2(qd*.25)m2!Qo){Density::compute();W2(0.,Qb)m2!Qo)Sweep::run(Z1*.32)m2!Qo){Qi=Q8;tiled(Z1*.8);}m7 Qo)Frame::Xf(Z1*.81)m2!Qo)Peel::run(Z1*.26)m2!Qo)Fray::find(Z1*.68);}Qi=Q8;X1()m2!Qo)anneal(mc,Z1,Qb)m2 Qo&&mc+.002<Z1){Trim::run();Qi=Qu;X1();lists(Q+n*85000.);Y fr=.09;
initSpan();Y Wi=mc;anneal(Wi,Wi+(Z1-Wi)*fr,Q1);chained(Z1);}}Stitch::Kg();Qd&res=Qo?Qu:Q8;jA printf("%d%c",res m5," \n"[i==n]);}
