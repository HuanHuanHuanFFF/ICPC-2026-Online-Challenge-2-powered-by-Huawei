#include <map>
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
#define F return
#define I int
#define J double
#define X continue
#define Y false
#define Z const
#define qa vector
#define qb push_back
#define qc auto
#define qd namespace
#define qe count
#define qf bool
#define qg inline
#define qh value
#define qi break
#define qj struct
#define qk true
#define ql while
#define qm cur
#define qn end
#define qo size
#define qp next
#define qq __builtin_ctzll
#define qr begin
#define qs unsigned
#define qt mask
#define qu start
#define qv void
#define qw constexpr
#define qx else
#define qy before
#define qz include
#define qA last
#define qB nth_element
#define qC rank
#define qD release
#define qE sizeof
#define qF span
#define qG reset
#define qH second
#define qI prev
#define qJ weak
#define qK base
#define qL hash
#define qM memcpy
#define qN move
#define qO retain
#define qP using
#define qQ high
#define qR other
#define qS assess
#define qT clamp
#define qU memset
#define za [i]
#define zb <=n;++
#define zc V[x].
#define zd [x]
#define ze ;for
#define zf ;++
#define zg =0;
#define zh I i=
#define zi [j]
#define zj ;if
#define zk cpu()
#define zl [N]
#define zm F Y;
#define zn I j=
#define zo I i
#define zp .qo()
#define zq ();
#define zr [y]
#define zs =min
#define zt I x=
#define zu qm.a
#define zv =max
#define zw [k]
#define zx .qr(),
#define zy [t]
#define zz I t=
#define zA .qn()
#define zB F qk;
#define zC [u]
#define zD .000002*
#define zE .empty()
#define zF qa<I>
#define zG [0]
#define zH =qk;
#define zI ab::
#define zJ =0,
#define zK (zh 1;i zb i)
#define zL zo zg i
#define zM I j zg j
#define zN (zz 1;t zb t)
#define zO zf i
#define zP V zr.
#define zQ zl,
#define zR (zt 1;x zb x)
#define zS =0 ze
#define zT .a za
#define zU za zi
#define zV zf j
#define zW (zn 1;j zb j)
#define zX zl={}
#define zY V za.
#define zZ zk>=qn
#define z1 [zu za]
#define z2 za=
#define z3 zd zr
#define z4 I y:zc aY
#define z5 zc r
#define z6 [i-1]
#line 17 "AxisPivot-short.cpp"
qP qd std;qP ll=long long;qw I N=508;J bO=4.52;
qg J zk{F clock()*(1./CLOCKS_PER_SEC);}qd hg{char eI[1<<16];zt 0,y zg
qg I qp(){if(x>=y){x zg y=(I)fread(eI,1,qE eI,stdin)zj(!y)F 0;}F eI[x++];}
ll read(qf f=Y){I c=qp zq ql(c<=32&&c)c=qp zq ll a zg ql(c>='0'&&c<='9'){a=a*10+c-'0';c=qp zq}
if(f){I k=1000;a*=k zj(c=='.'){c=qp zq ql(c>='0'&&c<='9'){k/=10;a+=k*(c-'0');c=qp zq}}}F a;}}
uint64_t dz=14536031621304249141ULL;qg uint32_t dY(){dz^=dz<<7;dz^=dz>>9;F(uint32_t)dz;}
qg I aN(I n){F I((uint64_t(dY())*n)>>32);}qg J fn(){F(dY()+.5)*0x1p-32;}
qj be{I g,e;};qg be operator+(be a,be b){F{a.g+b.g,a.e+b.e};}
qg be operator-(be a,be b){F{a.g-b.g,a.e-b.e};}qj ex{I l,r,o,p;zF aY,suc;};
I n,m;ll B,dB;J bU;ex V zl;I Q;be E zl zl;I bq zQ nt;bitset<N>ck zQ aK zl;I dl zl;
qj ap{I a zX;ll c zg I g zJ e zg qv qS(){c=dB;g=Q;e zg ll o zS zK{
zt a za;c+=o*zc p;o+=zc o;be s=E[a z6]zd;g+=s.g;e+=s.e;}}
J qh()Z{F(g==0&&n>1?-60.:log((J)max(g,1)))-c*bU-zD e;}}qm,ae,ak;
J ag=-1e60;qf ai=Y;qv read(){qP hg::read;n=read zq ll L=read zq B=read zq bU=1./B;
for zK{Q+=read(1);ex&h=V za;h.o=read zq h.p=read zq dB+=L*h.p+read()*h.o;}
for zK for zW E zU.g=read(1);
for zK for zW E zU.e=read(1);m=read zq
for(zh 1;i<=m zO){I u=read(),v=read zq V zC.suc.qb(v);V[v].aY.qb(u);}I cnt zl;
for zK{zY l=read zq zY r=read()zj(!(cnt z2(I)zY aY zp))bq[nt++]=i;}for(zL<n zO){
zt bq za;zc l zv(zc l,1+(I)ck zd.qe());
for(I y:zc suc){zP l zv(zP l,zc l+1);ck zr|=ck zd;ck zr zd=qk zj(!--cnt zr)bq[nt++]=y;}}
for(zh n-1;i>=0;--i){zt bq za;z5 zs(z5,n-(I)aK zd.qe());
for(z4){zP r zs(zP r,z5-1);aK zr|=aK zd;aK zr zd zH}++dl[z5];}}qv qO(){
if(qm.c<ak.c)ak=qm zj(qm.c<=B){J v=qm.qh()zj(v>ag){ai zH ae=qm;ag=v;}}}
qd dC{qj g7{I u,dX;ll eS;};qj Cut{qa<g7>dE[N+2];I eY[N+2],cl[N+2],q[N+2];
static qw I S zJ T=N;qv df(I x,I y,ll aA){
dE zd.qb({y,I(dE zr zp),aA});dE zr.qb({x,I(dE zd zp)-1,0});}qf bfs(){
qU(eY,0,qE eY);eY zG=1;q zG zg I h zJ t=1;ql(h<t){zt q[h++];
for(qc&a:dE zd)if(a.eS>0&&!eY[a.u])eY[a.u]=eY zd+1,q[t++]=a.u;}F eY[T];}ll push(I x,ll aA){
if(x==T)F aA ze(I&k=cl zd;k<(I)dE zd zp zf k){g7&a=dE zd zw zj(a.eS>0&&eY[a.u]==eY zd+1){
ll z=push(a.u,min(aA,a.eS))zj(z>0){a.eS-=z;dE[a.u][a.dX].eS+=z;F z;}}}eY zd zg F 0;}qv fg(){
ql(bfs()){qU(cl,0,qE cl);ql(push(S,1LL<<60)>0){}}}};Cut ga;I c0 zQ cS;J pr zl;
qv fi(Z zF&s){ll O zJ P=0 zf cS;
for(I x:s)O+=zc o,P+=zc p,c0 zd=cS,ga.dE zd.clear()zj(s zp>1){
ga.dE zG.clear zq ga.dE zl.clear()ze(I x:s){ll z=zc p*O-zc o*P;
if(z>0)ga.df(0,x,z);qx if(z<0)ga.df(x,N,-z)ze(z4)if(c0 zr==cS)ga.df(x,y,1LL<<58);}
ga.fg zq zF a,b ze(I x:s)(ga.eY zd?a:b).qb(x);
if(!a zE&&!b zE){fi(a);fi(b);F;}}J f=5.*P/(O+5.*P)ze(I x:s)pr zd=f;}
qv fA(){zF all(n);iota(all zx all zA,1);fi(all);}}qf iY(I l,I r,J qn){
I k=r-l+1 zj(k<2||k>20)zm I id zX,pr[21]={},ok[21]={};I a[21];
for(zL<k zO){zt zu[l+i];a z2 x;id zd=1<<i;}for(zL<k zO){
zt a za ze(z4)pr za|=id zr ze(zM<k zV)if(l+j>=zc l&&l+j<=z5)ok zi|=1<<i;}
Z I L=1<<k;qw ll f8=1LL<<61;static ll f[1<<20];static I fM[1<<20];static qs char cp[1<<20];
fill(f+1,f+L,f8);f zG zg fM zG zS(I s zg s<L-1 zf s)if(f[s]!=f8){if((s&8191)==0&&zk>qn)zm
I v=ok[__builtin_popcount(s)]&~s;ql(v){zn __builtin_ctz(v);v&=v-1 zj(pr zi&~s)X;
zz s|(1<<j);ex&h=V[a zi];ll g=f[s]+ll(fM[s])*h.p zj(g<f zy){f zy=g;fM zy=fM[s]+h.o;cp zy=j;}}}
if(f[L-1]==f8)zm I z=L-1 ze(zh r;i>=l;--i){zn cp[z];z^=1<<j;zu z2 a zi;}zB}
qv gg(J qn){I gQ zJ l=1 ze(zh 1;i<=n&&zk<qn zO){gQ zv(gQ,V z1.r);
if(gQ==i){iY(l,i,qn);l=i+1;}}qm.qS zq qO zq}qd bM{qP Bits=bitset<N>;qP U=uint64_t;
qj Lot{U free[8]{},aL zg I qp zQ qI zQ qQ zJ aZ zJ qC zg qv open(){qp zG=1 ze zN{
qp zy=t+1;qI zy=t-1;I q=t>>6;free[q]|=U(1)<<(t&63);aL|=U(1)<<q;}qI[n+1]=n;}qv put(I x){
I q=x>>6;U ax=free[q]&(~U(0)<<(x&63))zj(!ax){U qt=aL&(~U(0)<<(q+1))zj(!qt){qQ=n+1;F;}
q=qq(qt);ax=free[q];}zn q*64+qq(ax);free[q]^=ax&-ax zj(!free[q])aL^=U(1)<<q;
qQ zv(qQ,j)zj(j<=aZ){--qC zj(j==aZ)aZ=qI zi;}qp[qI zi]=qp zi;qI[qp zi]=qI zi;}
I qu(I d){if(d<=0)F 1;ql(qC<d)++qC,aZ=qp[aZ];ql(qC>d)--qC,aZ=qI[aZ];
F aZ+1;}};Bits bC(Z I*eX,I k){if(k<1||k>n)F{};I l=1,r=n+1-k;Bits hP,aY,dv;
for(zL<k zO){zt eX za zj(hP zd||aY zd)F{};l zv(l,zc l-i);r zs(r,z5-i)zj(l>r)F{};
hP.set(x);aY|=ck zd;dv|=aK zd;}aY&=~hP;dv&=~hP zj((aY&dv).any())F{};I bm zl{},link zl{};
for zK if(!hP za){if(aY za)l zv(l,zY l+1)zj(dv za)r zs(r,zY r-k);I d=aY za?1:zY r;
link z2 bm[d];bm[d]=i;}if(l>r)F{};Lot p;p.open zq I m zJ delta zl{}ze(I b=1;b zb b){
for(zn bm[b];j;j=link zi){p.put(dv zi?n+1:V zi.l)zf m;}I h=b-k+1 zj(!m||p.qQ<h)X;
#line 78 "AxisPivot-short.cpp"
int lo=p.start(h-m),hi=min(b+1,p.high);assert(lo>=1&&lo<=hi);++delta[lo];--delta[hi+1];}Bits ans;
for(zz 1,v zg t<=r zf t){v+=delta zy zj(!v&&t>=l)ans.set(t);}F ans;}}qd hc{qw I K=20;
qP U=qs;I left zQ right zQ cP zl zQ c3 zl[K],e8 zl[K],ay zQ cX zl;
ll aq,eF,iy;I width;qf fW(J qn){for zK{if(!(i&31)&&zk>qn)zm
qc bC=bM::bC(&i,1)zj(bC.none())zm I a=1,b=n;ql(!bC[a])++a;
ql(!bC[b])--b;left z2 a;right z2 b;}fill(dl,dl+n+1,0)ze zK{
zY l=left za;zY r=right za zf dl[right za];}zB}ll d8[K][2][1024];
qg ll at(I s,I c,I j){F cP[c3[s][c]][c3[s]zi];}qf aV(J qn){width zg
I id zX,qK zX,used zg fill(ay,ay+n+1,0);fill(cX,cX+n+1,0)ze zN{
for zR if(zc l==t){I h=__builtin_ctz(~U(used))zj(h==K){width=K+1;zm}
width zv(width,h+1);id zd=h;used|=1<<h ze(zn t;j<=z5 zV)c3 zi[h]=x;cX[z5]|=1<<h;}
ay zy=used;used^=cX zy;}if(zk>qn||!width)zm ll lower=dB ze zK for(zn 1;j<i zV){
I u=zY o*V zi.p,v=V zi.o*zY p;I ae=(aK zU||zY r<=V zi.l)?u:(aK zi za||V zi.r<=zY l)?v:min(u,v);
lower+=ae;cP zU zv(0,u-ae);cP zi za zv(0,v-ae);}if(lower>B)zm
Z I qo=1<<width,ax=width/2,lo=1<<ax,hi=qo>>ax;I cw[K+1]={},bi zJ fD zg
zF key(qo)ze(zM<qo zV)key zi=cw[__builtin_popcount(j)]++ze zN{
fD+=__builtin_popcount(cX zy);qK zy=bi;bi+=cw[t-fD];}if(zk>qn)zm
qw ll f8=1LL<<61;qa<qs char>dM(bi);
qa<ll>am[]={qa<ll>(qo,f8),qa<ll>(qo,f8)};zF aL[2];
am zG zG=lower;aL zG.qb(0)ze zN{if(zk>qn)zm
I a=(t-1)&1,b=1-a;aL[b].clear zq ll constant[K]ze(I h zg h<width zf h)if(ay zy>>h&1){zt c3 zy[h],q zg
for(z4)if(zP r>=t)q|=1<<id zr;e8 zy[h]=q;ll z zS zW if(V zi.r>=t)z+=cP zd zi;
constant[h]=z ze(zn 1;j<lo zV)d8[h]zG zi=d8[h]zG[j&(j-1)]+at(t,h,__builtin_ctz(j));
for(zn 1;j<hi zV)d8[h][1]zi=d8[h][1][j&(j-1)]+at(t,h,ax+__builtin_ctz(j));}for(I s:aL[a]){
if(!(++aq&8191)&&zk>qn)zm ll qh=am[a][s];am[a][s]=f8;
I ah=ay zy&~s,cN=ah&cX zy zj(cN){if(cN&(cN-1))X;ah=cN;}ql(ah){
I h=__builtin_ctz(ah);ah&=ah-1 zj(e8 zy[h]&~s)X;I qp=(s|(1<<h))&~cX zy zf eF;
ll v=qh+constant[h]-d8[h]zG[s&(lo-1)]-d8[h][1][s>>ax]zj(v>B){++iy;X;}if(v>=am[b][qp])X;
if(am[b][qp]==f8)aL[b].qb(qp);am[b][qp]=v;dM[qK zy+key[qp]]=h;}}
if(aL[b]zE)zm}ap q=qm;I s zS(zh n;i;--i){I h=dM[qK za+key[s]];
q zT=c3 za[h];s=(s|cX za)^(1<<h);}q.qS()zj(s||q.c!=am[n&1]zG||q.c>B)zm I qC zX;
for zK{zt q zT zj(!x||x>n||qC zd||zc l>i||z5<i)zm
for(z4)if(!qC zr)zm qC zd=i;}qm=q;qO zq zB}qv aF(J qn){
if(!fW(qn))F;qm=ak;gg(qn)zj(!ai)aV(qn);}}J a6 zl;
qv construct(J cx,qf iso=Y){I cnt zQ rem zX;J ii zl;ll O zQ P zl ze(zh n-1;i>=0;--i){
zt bq za;O zd=zc o;P zd=zc p;cnt zd=zc aY zp;qc&s=zc suc;
if(s zp>1)sort(s zx s zA,[&](zo,I j){F O za*P zi<O zi*P za;});
for(I y:s)if(zP aY zp==1&&O zd*P zr>O zr*P zd){O zd+=O zr;P zd+=P zr;}
a6 zd=ii zd=5.*P zd/(O zd+5.*P zd)+cx*(fn()-.5)zj(iso)ii zd=dC::pr zd+cx*(fn()-.5);rem zd=dl zd;}
for zN{I au=t,q zg ql(au<n&&(q+=rem[au])<au-t+1)++au;J key=-1.e80;I x zg
for zW if(!cnt zi&&V zi.l<=t&&V zi.r<=au&&ii zi>key){x=j;key=ii zi;}
#line 119 "AxisPivot-short.cpp"
assert(x);cur.a[t]=x;cnt[x]=-1;--rem[V[x].r];for(int y:V[x].suc)--cnt[y];}cur.assess(); retain();}
I ix zQ po zQ pp zQ bv zQ a7 zl;I sl zQ sr zl;be cJ zl;I gh zl;qg I le(I x){
I v=bv zd zj(v)F v;v=zc l ze(z4)v zv(v,ix zr+1);F bv zd=v;}qg I ri(I x){
I v=a7 zd zj(v)F v;v=z5 ze(I y:zc suc)v zs(v,ix zr-1);F a7 zd=v;}
qg qv bA(I l,I r,qf qG=Y){I*a=zu ze(zh l;i<=r zO){
zt a za;ex&h=V zd;ix zd=i;po z2 po z6+h.o;pp z2 pp z6+h.p;sl z2 i-h.l;sr z2 h.r-i;cJ z6=E[a z6]zd;
if(!qG){for(I u:h.aY)a7 zC zS(I u:h.suc)bv zC zg}}cJ[r]=E[a[r]][a[r+1]];}qv qG(){
qU(bv,0,qE bv);qU(a7,0,qE a7);bA(1,n,qk);}
qg qf shift(I b,I c,I d){if(!d)zB I*z=d>0?sr:sl;I h=abs(d);
for(zn b+1;j<=c zV)if(z zi<h)zm zB}qg qf jb(I a,I b,I d){
if(b==a+1)F ri(zu[b])>=d ze(zh b;i>a;--i){if(sr za<d-b)zm
for(I j:V z1.suc)if(ix zi>b&&ix zi<=d)zm}zB}qg qf dX(I a,I c,I d){
if(c+1==d)F le(zu[d])<=a+1 ze(zh c+1;i<=d zO){if(sl za<c-a)zm
for(I j:V z1.aY)if(ix zi>a&&ix zi<=c)zm}zB}qj cB{I a,b,c,d;ll dc;be dx;
qg qf ok()Z{if(b==c){if(b-a<=d-c)F jb(a,b,d)&&shift(c,d,a-b);F dX(a,c,d)&&shift(a,b,d-c);}
F jb(a,b,d)&&dX(a,c,d)&&shift(b,c,d-c-(b-a));}qg qv gE(){I*p=zu zj(b==c){
dx=E[p[a]][p[b+1]]+E[p[b]][p[d+1]]+E[p[d]][p[a+1]]-cJ[a]-cJ[b]-cJ[d];
dc=ll(po[d]-po[b])*(pp[b]-pp[a])-ll(po[b]-po[a])*(pp[d]-pp[b]);}qx{
dx=E[p[a]][p[c+1]]+E[p[d]][p[b+1]]+E[p[c]][p[a+1]]+E[p[b]][p[d+1]]-cJ[a]-cJ[b]-cJ[c]-cJ[d];
dc=ll(po[d]-po[b])*(pp[b]-pp[a])-ll(po[b]-po[a])*(pp[d]-pp[b])
+ll(po[d]-po[c])*(pp[c]-pp[b])-ll(po[c]-po[b])*(pp[d]-pp[c]);}}qg qv apply(){I*p=zu;zt b-a,y=c-b,z=d-c;
if(!y){if(x<=z){qM(gh,p+a+1,x*4);memmove(p+a+1,p+b+1,z*4);qM(p+a+z+1,gh,x*4);}
qx{qM(gh,p+b+1,z*4);memmove(p+a+z+1,p+a+1,x*4);qM(p+a+1,gh,z*4);}}qx if(x==z){
for(zh 1;i<=x zO)swap(p[a+i],p[c+i]);}qx{
qM(gh,p+a+1,x*4);qM(gh+x,p+c+1,z*4);memmove(p+a+z+1,p+b+1,y*4);
qM(p+a+1,gh+x,z*4);qM(p+c+z-x+1,gh,x*4);}qm.g+=dx.g;qm.e+=dx.e;qm.c+=dc zj(y&&x==z){
I u=po[b],v=pp[b];bA(a+1,b);u=po[b]-u;v=pp[b]-v ze(I k=b+1;k<=c zf k){po zw+=u;pp zw+=v;}bA(c+1,d);
}qx bA(a+1,d);}};J aa=1;I fX zQ g4 zl zl;qv hK(J ao){J s zJ s2 zg I qe zg
for zK{qc h=[&](I j){F E zU.g-ao*zD E zU.e;};I t zg
for zW if(i!=j&&!ck zU&&zY l+1<=V zi.r&&V zi.l<=zY r+1){
if(aK zU&&(aK za&ck zi).any())X;g4 za[t++]=j;s+=h(j);s2+=h(j)*h(j)zf qe;}
sort(g4 za,g4 za+t,[&](I x,I y){F h(x)>h(y);});fX z2 t;}
if(qe)aa zv(50.,sqrt(max(0.,s2/qe-(s/qe)*(s/qe))));}qg I cW(I h){zz dY()&7;
if(t<2)F h zj(t<5)F min(h,12)zj(t==5)F min(h,4);F 1+aN(h);}
qg I length(){F 1+__builtin_ctz((dY()&0x3fff)|0x4000);}qg qf fU(cB&u,I fH){
zh 1+aN(n),x=zu za zj(fH<4){qf hy=dY()&1;I h=hy?ri(x)-i:i-le(x)zj(h<1)zm
zn 1+aN(cW(h))zj(hy){u.a=i-1;u.b=u.c=i;u.d=i+j;}qx{u.a=i-j-1;u.b=u.c=i-1;u.d=i;}if(fH>=2&&j>1){
if(hy)u.c=u.d-1;qx u.b=u.a+1;}}qx if(fH<8){if(i==n)zm zn i+1+aN(cW(n-i));u.a=i-1;u.d=j;
if(fH<6){if(dY()&1)u.c=u.b zs(i+length()-1,j-1);qx u.b=u.c zv(i,j-length());}qx{
I l=length(),r=(dY()&1)?l:length()zj(l+r>j-i+1)zm u.b=u.a+l;u.c=u.d-r;}}qx{
I k=fX zd zj(!k)zm I v=g4 zd[aN(min(k,8+aN(48)))];zn ix[v]zj(i+1==j)zm
zz length()zj(i+1<j){if(dY()&1){u.a=i;u.b=u.c=j-1;u.d zs(n,j+t-1);}qx{u.a zv(0,i-t);u.b=u.c=i;u.d=j-1;}}qx{
u.a=j-1;u.d=i;u.b=u.c=(dY()&1)?min(i-1,j+t-1):max(j,i-t);}}zB}ll h9 zJ dQ zJ fv zg
J gJ[65536];qv ez(J qu,J az,qf am){if(!(az>qu))F;
J dO=am?2.5e8:aa*.65;J fm=am?4e4:aa*.038 ze(I hq zg zf hq){
J f=(zk-qu)/(az-qu)zj(!(f<1.))qi;J T=dO*pow(fm/dO,f)ze(I k zg k<4096 zf k){
cB v zf h9 zj(!fU(v,aN(am?8:12))||!v.ok())X zf dQ;v.gE()zj(!am&&qm.c+v.dc>B)X;
J eL=am?-J(v.dc):v.dx.g-max(qm.g,1000)*(zD v.dx.e+v.dc*bU);
if(eL<0&&eL<T*gJ[dY()&65535])X;v.apply()zf fv;qO()zj(am&&ai)F;}}}
alignas(64)I W zl zQ oldW zl;J ao;qd hj{I lo zQ hi zQ k0 zQ delta zl zl;ll y0 zl zl;qv load(){
for(zt 1;x<=n;x++){I a zJ b zg ll z zS(zh 1;i<=n;i++)if(i!=x){I c=zY o*zc p,d=zc o*zY p;
if(ck zd za||zY r<=zc l){++a;}qx if(!aK zd za&&z5>zY l){delta zd[b++]=c-d;z+=max(0,d-c);}}
k0 zd=a;lo zd zv(a,zc l-1);hi zd zs(a+b,z5-1);sort(delta zd,delta zd+b);y0 zd[a]=z;
for(I t zg t<b;t++)y0 zd[a+t+1]=y0 zd[a+t]+delta zd zy;}}ll iv(I x,I y){
I a zv(lo zd,lo zr-1),b zs(hi zd,hi zr-1)zj(a>b)F 1LL<<55;ql(a<b){zz(a+b)/2;
if(delta zd[t-k0 zd]+delta zr[t+1-k0 zr]<0)a=t+1;qx b=t;}
I d=aK z3||z5<=zP l?0:max(0,zc o*zP p-zP o*zc p);F max<ll>(d,y0 zd[a]+y0 zr[a+1]-d);}}
I wk zl zl;qv hG(){ao zv(qm.g,1);I u zX,v zX;static qf good zl zl;
for zR for(I t zg t<fX zd zf t)good zd[g4 zd zy]zH
for(I x zg x zb x)for(I y zg y zb y)W z3=E z3.g-lround(zD ao*E z3.e);hj::load zq
for(zt 1;x<=n;x++)for(zM<fX zd;j++){I y=g4 zd zi;
wk z3=lround(min(aa*.47,hj::iv(x,y)*(ao*bU*.22)));W z3-=wk z3;}for(I it zg it<3 zf it){
for zR{I a zQ t zS(I y=1;y zb y)if(good z3)a[t++]=W z3-v zr;
if(t){I h zs(3,(t-1)/5);qB(a,a+h,a+t,greater<I>());u zd=a[h];}}for(I y=1;y zb y){I a zQ t zg
for zR if(good z3)a[t++]=W z3-u zd;
if(t){I h zs(3,(t-1)/5);qB(a,a+h,a+t,greater<I>());v zr=a[h];}}}u zG=-accumulate(v+1,v+n+1,0)/n;
v zG=-accumulate(u+1,u+n+1,0)/n ze(I x zg x zb x)for(I y zg y zb y)W z3-=u zd+v zr-wk z3;}
alignas(64)float cx[8192];qg J jitter(){uint32_t u=dY(),j=u&4095 zj(j==4095)j=4096+((u>>12)&4095);
F cx zi;}long long eJ,d7,imps,aB;I d5[11]zQ fJ=760,fl=97,iE=1;
#define Ck(a) oldW[p[a]]
qv eW(){for(I h zg h<=10 zf h)for zR d5[h]zd=h==10?n:min(n,2+I(fJ*(.22+h*.17)/x));}
I dF=1,fw=645,aJ zJ eB=5;J eC=.16,gu=.395;ll eA zJ eD zJ eE zg
qj Arm{I floor zQ qp zQ g3 zQ ok zl;}fx,gv;qd bT{I cM=7,qF=99,capacity=3;
J bL=.85,cL=.10,dr=0.,a9=.95;ll eN,fc,iI,iw,fP;qj he{
I qe zJ x[3],y[3];I cl(zn 0)Z{F j>=qe?-1:ix[x zi];}
I dn(zn 0)Z{F j>=qe?0:max(0,-W[x zi][y zi]);}J gO()Z{
qc v=[&](zo){F qT(dn(i)-cL*aa,0.,a9*aa);};F bL*v(0);}
qf apply(Z cB&q,I&p){I*a=zu;I r[7],m zJ qI=-1;qc key=[&](I j){F oldW[a zi];};
for(zL<qe zO){I z=ix[x za]zj(a[z+1]==y za){++iI;r[m++]=z zj(qI<0)qI=z;}qx++iw;}
qf aG=qI>=0&&key(qI)+dr*aa<min(0,key(p))zj(aG){++fc;p=qI;}
r[m++]=q.a;r[m++]=q.d;r[m++]=q.a+q.d-q.b zj(q.b!=q.c)r[m++]=q.a+q.d-q.c;qe zS(zL<m zO){
I z=r za,v=key(z)zj(z==p||v>=-cL*aa)X;zn qe zj(j==capacity&&oldW[x[j-1]]<=v)X;
if(j==capacity)--j;qx++qe;ql(j&&oldW[x[j-1]]>v){x zi=x[j-1];y zi=y[j-1];--j;}x zi=a[z];y zi=a[z+1]zf eN;
}F aG;}};}qd ab{qw I S=1<<23;I bb,hT[2]={51,51},br[2];
J gW[2]={.30,.08};qg I code(I x){F(S/2-x)>>23;}qg I i5(zo){F i!=bb;}
qg I hJ(I&a,I&b,I&c,I&d,I m){I r=code(m),ay=i5(r)zj(!br[ay])F-1;
if(m==a)a+=r*S;qx if(m==b)b+=r*S;qx if(m==c)c+=r*S;qx d+=r*S;F ay;}qj hb{I*where,qy;};
qj g8{hb a[512];I used zg qv c0(I&x,I d){a[used++]={&x,x};x+=d;}qv ic(I b=0){
ql(used>b){qc[p,v]=a[--used];*p=v;}}qv dv(I&x){if(x<-S/2){I r=code(x),k=i5(r);
c0(x,r*S);c0(br zw,-1);}}};}qj ey{I f[3],g[3],gM;J bu=0.,bt=0.,dS,aA;qf as;
qv bz(Z bT::he&wait,qf i2,I k=0){
gM=wait.qe ze(zL<3 zO){f z2 wait.cl(i);g za zs(250000,wait.dn(i));}
as=(bT::cM&2)&&(bT::qF<0?gM||k<-1-bT::qF:k<bT::qF);bt=i2?bT::bL:0.;
dS=bT::cL*aa;aA=bT::a9*aa;
bu=beta*max(g zG+bt*qT(g[1]-dS,0.,aA),bt*aA)+.01;}
qg J df(I a,I b,I c,I d,I x,I y,I z,zz 0){I qI[2]={},s zS(zL<gM&&s<2 zO){
I h=f za zj(h!=a&&h!=b&&h!=c&&h!=d)qI[s++]=g za;}zn min(x,y),k zs(z,t),l zv(j,k),m zs(max(x,y),max(z,t));
I ew=qT(-min(j,k),0,250000),i2=qT(-min(l,m),0,250000);I p zv({i2,min(qI zG,ew),qI[1]});
F beta*(max(0,qI zG-ew)+bt*qT(p-dS,0.,aA));}I ac;J beta,es,dL;
J an,qH;cB qN,bj;I qp,aI;qg qv gb(J h,I a,I b,I c,I d,I nx){
if(h>an){qH=an;bj=qN;aI=qp;an=h;qN.a=a;qN.b=b;qN.c=c;qN.d=d;qp=nx;}qx{
qH=h;bj.a=a;bj.b=b;bj.c=c;bj.d=d;aI=nx;}}
template<qf reverse>qg qv a8(I a,I b,I d){++aB;I*p=zu;
zt W[p[a]][p[b+1]],y=W[p[b]][p[d+1]],z=W[p[d]][p[a+1]];I qJ zs(x,min(y,z)),aH=-1 zj(qJ<-zI S/2){
I i3 zg aH=zI hJ(x,y,z,i3,qJ);qJ zs(x,min(y,z))zj(aH<0||qJ<-zI S/2)F;}
ll dc=ll(po[d]-po[b])*(pp[b]-pp[a])-ll(po[b]-po[a])*(pp[d]-pp[b])zj(qm.c+dc>B)F;
J h=x+y+z-Ck(a)-Ck(b)-Ck(d)-beta*max(-250000,min(0,qJ))-dL*dc+es*jitter zq
if(aH>=0)h-=zI gW[aH]*aa zj(as&&h>qH-bu)h+=df(a,b,b,d,x,y,z);
if(h>qH)gb(h,a,b,b,d,qJ==x?a:qJ==y?d:a+d-b);}template<qf reverse>qg qv eM(zo,I j){
++aB;I*p=zu;zt W[p z6][p zi],y=W[p zi][p[i+1]];I z=W[p[j-1]][p za],t=W[p za][p[j+1]];
I qJ zs(min(x,y),min(z,t)),aH=-1 zj(qJ<-zI S/2){aH=zI hJ(x,y,z,t,qJ);
qJ zs(min(x,y),min(z,t))zj(aH<0||qJ<-zI S/2)F;}
ll dc=ll(po zi-po za)*(pp za-pp z6)-ll(po za-po z6)*(pp zi-pp za)
+ll(po zi-po[j-1])*(pp[j-1]-pp za)-ll(po[j-1]-po za)*(pp zi-pp[j-1])zj(qm.c+dc>B)F;
J h=x+y+z+t-Ck(i-1)-Ck(i)-Ck(j-1)-Ck(j)-beta*max(-250000,min(0,qJ))-dL*dc+es*jitter zq
if(aH>=0)h-=zI gW[aH]*aa zj(as&&h>qH-bu)h+=df(i-1,i,j-1,j,x,y,z,t);
if(h>qH)gb(h,i-1,i,j-1,j,qJ==x?i-1:qJ==y?i:qJ==z?j-1:j);}
template<I bK>qg I f7(Arm&f,Z I*au,I h6){
Z zt bK>0?ac:n-ac,qA=n-x;I*p=zu;I hV zQ eG zQ cz zQ in zl;I gi=n,gG=n,g3=n;
for(zz 1;t<=qA zf t){zh x+t,j=bK>0?i:n+1-i;I a=bK>0?i:n-i,b=ac;
I iX=bK>0?W[p[b]][p[a+1]]:W[p[a]][p[b+1]];I bm=bK>0?W[p[a]][p[b+1]]:W[p[b]][p[a+1]];
f.ok zy=iX-(oldW[p[a]]/2)>=h6;in zy=bm-(oldW[p[a]]/2)>=h6;I left=bK>0?sl zi:sr zi,right=bK>0?sr zi:sl zi;
hV zy=gi zs(gi,right);f.floor zy=gG zs(gG,left);I z=left ze(I y:(bK>0?V[p zi].aY:V[p zi].suc)){
I s=(bK>0?ix zr:n+1-ix zr)-x zj(s>0)z zs(z,s-1);qx if(bK<0)g3 zs(g3,-s);}eG zy=z;
if(bK<0)f.g3 zy zs(g3,gG);}I bq zJ h5=qA+1,qp=qA+1,qe zg I b8 zl ze(zz qA;t>=1;--t){
f.qp zy=qp zj(f.ok zy)qp=t;b8 zy=h5 zj(in zy)h5=t;}f.qp zG=qp ze(zz qA-1;t>=1;--t){
if(eG[t+1]<t)cz[bq++]=t+1;ql(bq&&eG[cz[bq-1]]>=t)--bq;
I qn zs(t+min(hV zy,au zy),bq?cz[bq-1]-1:qA);qe+=qn-t zj(f.ok zy){
if(bK>0)for(I u=t+1;u<=qn zf u)a8<Y>(ac,ac+t,ac+u);
qx for(I u=t+1;u<=qn zf u)a8<qk>(ac-u,ac-t,ac);}qx{
if(bK>0)for(I u=b8 zy;u<=qn;u=b8 zC)a8<Y>(ac,ac+t,ac+u);
qx for(I u=b8 zy;u<=qn;u=b8 zC)a8<qk>(ac-u,ac-t,ac);}}F qe;}
qg qv eQ(Z I*au){I h6=I(-aa*(eC+fn()*(gu-eC)));
++eA;ll qy=aB;I qe=f7<1>(fx,au,h6);qe+=f7<-1>(gv,au,h6);I aA=n-ac;
for(zz 1;t<=ac zf t){aA zs(aA,gv.g3 zy);ql(aA&&fx.floor[aA]<t)--aA zj(!aA)qi;
I qn zs(au zy,aA);qe+=qn zj(gv.ok zy){for(I u=1;u<=qn zf u)a8<Y>(ac-t,ac,ac+u);}
qx for(I u=fx.qp zG;u<=qn;u=fx.qp zC)a8<Y>(ac-t,ac,ac+u);}
aJ=(aJ*15+qe)/16;eD+=aB-qy;eE+=qe;}qv scan(){qH=an=-1e100;
Z I*au=d5[aN(1000)<iE?10:aN(10)];Z zt ac;I*p=zu zj(aN(100)<fl){
for(zh max(1,x);i<=min(x+1,n)zO){I l=le(p za),r=ri(p za)ze(zn l;j<=r zV){
if(j<i-1){if(ri(p zi)<i)X;eM<qk>(j,i);}if(j>i+1){if(le(p zi)>i)X;eM<Y>(i,j);}}}}
if(dF==2||(dF&&aJ>=fw&&aN(100)>=eB)){eQ(au);F;}ll cp=aB;I aA=n;
for(I b=x+1;b<n zf b){aA zs(aA,sr[b])zj(!aA)qi;I qn zs(b+min(aA,au[b-x]),n);
if(le(p[b+1])>x+1)X;a8<Y>(x,b,b+1)ze(I d=b+2;d<=qn zf d){if(sl[d]<b-x)qi;qf bad=Y;
for(I j:V[p[d]].aY)if(ix zi>x&&ix zi<=b){bad zH qi;}if(bad)qi;a8<Y>(x,b,d);}}aA=n;
for(I b=x-1;b>0;--b){aA zs(aA,sl[b+1])zj(!aA)qi;I beg zv(b-min(aA,au[x-b]),0)zj(ri(p[b])<x)X;
a8<qk>(b-1,b,x)ze(I a=b-2;a>=beg;--a){if(sr[a+1]<x-b)qi;qf bad=Y;
for(I j:V[p[a+1]].suc)if(ix zi>b&&ix zi<=x){bad zH qi;}if(bad)qi;a8<qk>(a,b,x);}}aA=n;
for(I a=x-1;a>=0;--a){aA zs(aA,sr[a+1])ze(I j:V[p[a+1]].suc)if(ix zi>x)aA zs(aA,ix zi-x-1)zj(!aA)qi;
I qn zs(n,x+min(aA,au[x-a]))ze(I d=x+1;d<=qn zf d){if(sl[d]<x-a)qi;a8<Y>(a,x,d);}}
aJ=(15*aJ+I(aB-cp))/16;}};I cj=36,em=9,c9=6;
ll ef zJ ee zJ dk zg I bo=3,dw=100;ll hW,hU,gR,rok;
template<I D>qf bs(ey&f,Z cB*aF=nullptr){Z zt D>0?f.ac:n-f.ac;I*p=zu;
qc ay=[](zo){F D>0?i:n+1-i;};qc node=[&](zo){F p[ay(i)];};
qc ao=[&](zo,I j){F D>0?W[p za][p[j+1]]:W[p[n-j]][p[n-i+1]];};
qc rm=[](zo){F D>0?sr za:sl[n+1-i];};qc lm=[](zo){F D>0?sl za:sr[n+1-i];};
qj g9{I a,c,v,w;J key;};g9 bw[10];I qe zg qc bq=[&](I a,I c){if(!rm(a+1))F;
if(D>0?le(p[c+1])>a+1:ri(p[n-c])<n-a)F;I v=ao(a,c),w=ao(c,a)zj(aF){I qJ zs(v,w);
if(qJ>=-zI S/2||zI code(qJ)!=zI bb||!zI br zG)F;
qJ==v?v+=zI bb*zI S:w+=zI bb*zI S zj(min(v,w)<-zI S/2)F;
bw[qe++]={a,c,v,w,0.};F;}if(min(v,w)<-zI S/2)F;
J key=v+w-ao(a,a)-ao(c,c)-f.beta*min(0,min(v,w))*.83+f.es*jitter zq
if(qe==c9&&key<=bw[qe-1].key)F;I dN=qe<c9?qe++:qe-1;
ql(dN&&bw[dN-1].key<key){bw[dN]=bw[dN-1];--dN;}bw[dN]={a,c,v,w,key};}zj(aF){++hW;
I h[]={aF->a,aF->a+aF->d-aF->b,aF->d}ze(zM<3 zV)for(I k=j+1;k<3 zf k){
I a=D>0?h zi:n-h zw,c=D>0?h zw:n-h zi zj((bo==3||x==a||x==c)&&c>=a+2&&c<n)bq(a,c);}}qx if(x<n){
for(I c=x+2;c<n zf c)bq(x,c)ze(I a zg a<x-1 zf a)bq(a,x);}I ml zQ mr zl;qf g0=Y ze(I u zg u<qe zf u){
++ee;qc[a,c,v,w,ignore]=bw zC;I iM=c-a,gY=a,hi=c ze(I d=c+1;d<=min(n,c+cj)zf d){
if(lm(d)<iM)qi;qf bad=Y zj(d>c+1)for(I y:(D>0?V[node(d)].aY:V[node(d)].suc)){
zz ay(ix zr)zj(t>a&&t<=c){bad zH qi;}}if(bad)qi;hi=d;}if(hi==c)X;ml[c]=mr[c]=n;
for(zh c-1;i>a;--i){ml za zs(ml[i+1],lm(i+1));mr za zs(mr[i+1],rm(i+1));}I dq=n;
I ox=D>0?po[c]-po[a]:po[n-a]-po[n-c];I px=D>0?pp[c]-pp[a]:pp[n-a]-pp[n-c];
for(I b=a+1;b<=min(c-1,a+cj)zf b){dq zs(dq,rm(b))zj(!dq)qi;
for(I y:(D>0?V[node(b)].suc:V[node(b)].aY)){zz ay(ix zr)zj(t<=c)gY zv(gY,t);}if(gY>b)X;
I qn zs({hi,b+dq,b+iM+mr[b]})ze(I d zv(c+1,b+iM-ml[b]);d<=qn zf d){if(b==a+1&&d==c+1)X;
++dk;gR+=aF!=nullptr;I oy=D>0?po[d]-po[b]:po[n-b]-po[n-d];I py=D>0?pp[d]-pp[b]:pp[n-b]-pp[n-d];
ll dc=D*(ll(px)*oy-ll(ox)*py)zj(qm.c+dc>B)X;I m=ao(b,d),t=ao(d,b);
I qJ zs(min(v,w),min(m,t))zj(qJ<-zI S/2)X;
J z=v+w+m+t-ao(a,a)-ao(b,b)-ao(c,c)-ao(d,d)-f.dL*dc-f.beta*max(-250000,min(qJ,0))+f.es*jitter zq
if(aF){++rok;z-=zI gW zG*aa;}
if(f.as&&z>f.an-f.bu)z+=D>0?f.df(a,b,c,d,v,w,m,t):f.df(n-d,n-c,n-b,n-a,v,w,m,t)zj(z>f.an){
f.bj=f.qN;f.aI=f.qp;f.qH=f.an;f.an=z;g0 zH
if(D>0){f.qN.a=a;f.qN.b=b;f.qN.c=c;f.qN.d=d;}qx{f.qN.a=n-d;f.qN.b=n-c;f.qN.c=n-b;f.qN.d=n-a;}
I where=qJ==v?a:qJ==w?a+d-b:qJ==m?d:a+d-c;f.qp=D>0?where:n-where;}}}}if(aF&&g0)++hU;F g0;}
qd bY{J out zQ in zQ err zg ll fR zJ eo zg qj im{I x,y,w;J qh;};
im e6[128];I qe zJ hz=2100,qA zg I fb zl zQ i6=1;J ij=.039,bJ=.1,dn=.25,ge=.03;
qv init(){for(zL zb i)qM(fb za,W za,qE W za);}qv sample(I k,J qh){
zt zu zw,y=zu[k+1];e6[qe++]={x,y,fb z3,qh};}qv cG(qf et){
J bk=e6[qe-1].qh ze(zh qe-1;i>=0;--i){qc[x,y,w,qh]=e6 za zj(i+1<qe||!et){
J gap=(bk-qh)*ao;J cY=(-w+out zd+in zr)zj(cY>bJ*aa){
J e=qT(gap-cY,-aa,aa)zf fR;err+=abs(e);
out zd=qT((1.-ij*ge)*out zd+ij*e,-dn*aa,dn*aa);
in zr=qT((1.-ij*ge)*in zr+ij*e,-dn*aa,dn*aa);}}bk zv(bk,qh);}qe zg}
qv sync(){if(d7-qA<hz)F zf eo;qA=d7;
I x zQ y zl ze(zL zb i)x z2 I(out za),y z2 I(in za);
for(zL zb i)for(zM zb j)W zU=fb zU-x za-y zi;
I*p=zu ze(zL zb i)oldW[p za]=W[p za][p[i+1]];}}qd de{
qw I gm=4096,hf=gm*4,gq=8192;qP U=uint64_t;qj bG{U a[8]{};
qv set(zo){a[i>>6]|=U(1)<<(i&63);}qv gD(zo){a[i>>6]&=~(U(1)<<(i&63));}
qf b9(zo)Z{F(a[i>>6]>>(i&63))&1;}qf aP(Z bG&b)Z{
U v zS(zM<8 zV)v|=a zi&b.a zi;F v!=0;}};qj aT{bG al,aO;U aY[16],qL;I d,bm,gt;
qf dg;};qj bP{ll dc;J val;float qC;I qI,hE,k,qp;};aT GA[gm],GB[gm];
bP cc[hf],aL[gm];I dR zl[gm],ay[gq],bg,a2;bG bf zQ qD zQ iA zQ b3 zl;
I fT zl zQ cnt zl;U bR zQ op zQ table[64][256];
J w zl zQ ho zQ cK,gz,gH=-1.25,eU=-.22,gamma=-.11,hS=-.016;qf dX;
I bp=7,fh zg J a3 zJ fF=89;J used=0.,iK=.862;
I cn=640,cd=120,au=12,fa=1;qg I rk(I x){F dX&&x?n+1-x:x;}
ll gX zJ gI zJ hY zJ fV zJ eg zJ gZ zg J cQ,bl;ap aR;
I g1 zQ gd zQ hR zQ fS zl;qf db=Y;J cg=.285,shift=0.,gx zl;qv aI(){shift=0.;
for zN{zt aR.a[rk(t)],k=rk(ix zd);g1 zy=k;gd zw=t;hR zw=g1[t-1];fS[g1[t-1]]=k;}
fS[g1[n]]zS(zL zb i){J v zv(cK,w za[fS za]);gx z2 v;shift+=cg*(v-ho za);}}
qg J dm(I k,Z bG&r){zt fS zw;J a=k==n||r.b9(k+1)?ho zw:cK;
J b=!x||r.b9(x)?gx zw:cK;F a+cg*(b-a);}qg I f4(Z aT&z,I t,I k){
F z.gt+z.al.b9(g1 zy)-(gd zw<=t);}qv bz(){I*p=zu;
aT&bB=GA zG;bB={};bB.dg zH bB.bm zg aL zG={0,0.,0.f,0,0,0,-1};a2=1;
J q=zD max(qm.g,1);gz zv(qm.g,1)*bU;cK=0.;U x=1399123439 ze(zL zb i){
qD z2{};iA z2{};bf z2{};b3 z2{};cnt za zg I u=p[rk(i)];
op z2 dX?(U(V zC.o)<<32)+V zC.p:(U(V zC.p)<<32)+V zC.o;x^=x<<13;x^=x>>7;x^=x<<17;bR z2 x ze(zM zb j){
I v=p[rk(j)];I r=dX?E[v]zC.e:E zC[v].e;w zU=(dX?W[v]zC:W zC[v])+lround(zD ao*r)-q*r;
if(w zU>=aa*gH||j==i+1)b3 za.set(j);}ho z2 w za[i==n?0:i+1];cK+=ho za;}
cK=cK/(n+1)+eU*aa;aI()ze zK{I u=p[rk(i)];Z ex&h=V zC;
iA[dX?n+1-h.l:h.r].set(i);qD[max(dX?n+1-h.r:h.l,i-cd)].set(i);Z qc&e8=dX?h.suc:h.aY;
if(e8 zE)bB.aO.set(i)ze(I v:e8){
zn rk(ix[v])zj(!bf za.b9(j)){bf za.set(j);fT zi[cnt zi++]=i;}}bB.al.set(i);bB.qL^=bR za;}
aL zG.val=shift-dm(0,bB.al)ze(zz 2;t zb t)for(I q zg q<8 zf q)qD zy.a[q]|=qD[t-1].a[q];
U bi zS zW{if(!(j&31))bB.aY[j/32]=bi;bi+=op zi;}
for(zM<=n/8 zV)for(I k=1;k<256 zf k){zh j*8+__builtin_ctz(k);table zi zw=table zi[k&(k-1)]+(i<=n?op za:0);}
}qg U qy(Z aT&g,I k){zh k>>5,b=i*4;qs r=qs(g.al.a[k>>6]>>(i%2*32))&((1u<<(k&31))-1);
F g.aY za+table[b][r&255]+table[b+1][(r>>8)&255]+table[b+2][(r>>16)&255]+table[b+3][r>>24];}qd gn{
J cg=.41,aA=1.25;float bk zl zl;qv init(){for zK{
zt zu[rk(i)],r=dX?n+1-zc l:z5;ll ae zS(zz n;t>=i;--t){if(t<r&&!bf[t+1].b9(i)){
ae+=ll(I(op za))*I(op[t+1]>>32)-ll(I(op za>>32))*I(op[t+1]);ae zv(ae,0LL);}qx ae zg
bk zy z2 float(cg*min(aA*aa,gz*ae));}}}qg J fj(Z aT&g,I t,I first){
if(first>t)F 0.;J q=0. ze(zh first>>6;i<=(t>>6)zO){
U ax=g.al zT zj(i==t>>6)ax&=~U(0)>>(63-(t&63));
ql(ax){q+=bk zy[64*i+qq(ax)];ax&=ax-1;}}F q;}}qg float ia(){
if(bg<=cn)F-1e30f;
qB(cc,cc+cn,cc+bg,[](Z bP&a,Z bP&b){F a.qC>b.qC;});bg=cn;
F cc[cn].qC;}qf optimize(J qn){J bh=ag;bz zq gn::init zq aT*as=GA,*qp=GB;
for zN{if(zZ)zm bg zg float dd=-1e30f ze(I g zg g<a2 zf g){
if(!(g&255)&&zZ)zm aT&z=as[g]zf hY;I f zJ aj zS(zL<8 zO){
U ax=z.al zT zj(!f&&ax)f=i*64+qq(ax);U d=ax&iA zy zT zj(d){
if(aj||(d&(d-1))){aj=-1;qi;}aj=i*64+qq(d);}}if(aj<0)X;
if(t-f>cd){if(aj&&aj!=f)X;aj=f;}J iC=gn::fj(z,t,f);
I d=z.d+z.al.b9(t);qc df=[&](I k){++gX;I nd=d-(k<=t),bd=f4(z,t,k)zj(min(nd,bd)>au)F;
U a=qy(z,k);ll eL=ll(I(op zw))*I(a>>32)-ll(I(a))*I(op zw>>32);J val=-1e100;I iV=-1;
for(I h=z.bm;h>=0;h=aL[h].qp){++gI;J r=aL[h].val+w[aL[h].k]zw zj(r>val)val=r,iV=h;}
val-=gz*eL zj(z.al.b9(k-1))val+=(1.-cg)*(cK-ho[k-1]);
I b=hR zw zj(z.al.b9(b))val+=cg*(cK-gx[b])zj(t==n)val+=w zw zG-dm(k,z.al);
J ja=db?nd+cg*(bd-nd):J(min(nd,bd));
float a6=val+iC-(k<=t?gn::bk zy zw:0.f)+aa*ja*(gamma+hS*ja);
if(fa&&((k==t&&z.dg)||(k==g1 zy&&!z.gt)))a6=1e30f zj(a6<dd)F;
cc[bg++]={aL[iV].dc+eL,val,a6,iV,g,k,nd}zj(bg==hf)dd=ia zq}zj(aj){
if(z.aO.b9(aj)&&qD zy.b9(aj))df(aj);}qx{for(zL<8 zO){
U ax=z.aO zT&qD zy zT zj(!ax)X zj(gH>-9.){U iu zg
for(I h=z.bm;h>=0;h=aL[h].qp)iu|=b3[aL[h].k]zT zj(i==f/64)iu|=U(1)<<(f&63);ax&=iu;}
ql(ax){I k=i*64+qq(ax);ax&=ax-1;df(k);}}}}if(!bg)zm ia zq fV+=bg;
if(t==n)qi;qU(ay,0,qE ay);a2 zS(I h zg h<bg zf h){qc u=cc[h];I k=u.k;
dR zy[h]=(u.qI<<9)+k;Z aT&z=as[u.hE];bG r=z.al;r.gD(k);
U qL=z.qL^bR zw;I dN=qL&(gq-1);ql(ay[dN]){qc&bh=qp[ay[dN]-1];
if(bh.qL==qL&&!memcmp(&bh.al,&r,qE r))qi;dN=(dN+1)&(gq-1);}if(!ay[dN]){
aT&y=qp[a2];ay[dN]=++a2;y=z;y.qL=qL;y.al=r;y.gt=f4(z,t,k);
y.d=u.qp;y.bm=-1;y.dg=!y.d;y.aO.gD(k)ze(zL<cnt zw zO){
I v=fT zw za zj(!r.aP(bf[v]))y.aO.set(v);}for(zh(k>>5)+1;i<=n/32 zO)y.aY za-=op zw;}
aT&y=qp[ay[dN]-1];u.qp=y.bm;y.bm=h;u.val-=dm(k,r);aL[h]=u;}swap(as,qp);}
++eg;cQ=-1e90;I at=-1;
for(zL<bg zO)if(cc za.val>cQ&&qm.c+cc za.dc<=B)cQ=cc za.val,at=i zj(at<0)zm
ap cA=qm;cA.a[rk(n)]=zu[rk(cc[at].k)];
for(zh n-1,h=cc[at].qI;i;--i){I z=dR za[h];cA.a[rk(i)]=zu[rk(z&511)];h=z>>9;}cA.qS zq
if(cA.qh()>ag+1e-14){++gZ;ae=cA;ag=cA.qh zq
bl+=100.*(exp(ag)-exp(bh))/(Q+100000*(n-1));}zB}qf ce=Y;qv fy(J ad){
if(!ce&&ad>=.25){aR=ae;ce zH}}qv final(J qn){J qr=zk;
if(qr+.004>=qn)F;qm=ae;qG zq a3=0. zj(!ce)aR=qm ze zK{zt zu za;
a3+=min(i-le(x),120)+min(ri(x)-i,120);}a3*=.5/n zj(a3>fF)F;
J az=qr+(qn-qr)*(a3>53?.55:.92);J gF=sqrt(480./n)*qT(sqrt((az-qr)/.49),.25,1.1);
I qK=qT(I(cn*gF),64,1800),ds zg J el=0. ze(zL<bp zO){J a=zk,left=az-a;
if(left<.004||ds>=3)qi;dX=(i+fh)&1;qm=ae;qG zq db=i>=3;cn=qK zj(i>=2){
cn=qT(I(qK*(.72+fn()*.93)),64,2048);cd=43+aN(137);gH=-.95-.55*fn zq
gamma=-.038-.14*fn zq eU=-.095-.215*fn zq hS=-.004-.018*fn zq}if(el>0){if(left<el*74)qi;
cn zs(cn,I(min(3000.,left*.82/el)));}J c0=ag zj(!optimize(az))qi;J d6=(zk-a)/cn;
el=el?.4*el+.6*d6:d6 zj(ag>c0+1e-14)ds zg qx++ds;}used+=zk-qr;}}qd hl{
J qh zQ g2;J hr(I t){F qT(.83*qh zy,-.65*aa,.65*aa);}
qv iO(I t,J qp){J y zv(0.,qp)-max(0,-W[zu zy][zu[t+1]]);
J a=qT(y,-2.*aa,2.*aa);g2+=.0017*(a-g2);qh zy+=.116*(a-g2-qh zy);}}qd ar{
I cM=1,fI=5;J dr=.09,hA=.35,fZ=.14,gT=.69;ll cO,fQ,g0,ej;
qj ft{cB a4,qR;I bn,qK,qe;J aH,gt;qf bE;
qv reverse(zI g8&di){di.ic(qK);I a=a4.a,b=a4.b,c=a4.c,d=a4.d;
cB m{a,a+d-c,a+d-b,d,0,{}};m.gE zq m.apply()ze(zo:{a,b,c,d})oldW z1=W z1[zu[i+1]];
--bY::qe;}};}I eh=7;J hF=.275,iH=.067,ig=.94;J iG=.47,iZ=.59,er=.024,iw=.32;
J fB=1.,iS=.50,ie=1.012,ed=2.3,d6=.8;I iz=9,hw=43,fC=40,fY=3;qd eu{
qw I K=4;I aU zQ bJ zQ aM,dt zQ target zl zQ bI zl;I q,ct[K]zQ qo[K];
qf cC(zo){for(I k zg k<bI za zf k){zn target za zw zj(bJ zi==aM)X;
if(!aU zi){aU zi=i;zB}}for(I k zg k<bI za zf k){zn target za zw zj(bJ zi==aM)X;
bJ zi=aM zj(cC(aU zi)){aU zi=i;zB}}zm}qf f2(qf){for zK{
aU z2 dt z2 bI za zS(zn i+1;j zb j){
zt zu za,y=zu zi zj(aK z3||z5<=zP l)target za[bI za++]=j;}}
for(zh n;i;--i){++aM;cC(i);}q zS zK if(aU za)dt[aU za]=i;qx++q;
if(q>K||q<2)zm q zS zK if(!aU za){qo[q]zg
for(zn i;j;j=dt zi)ct[q][++qo[q]]=zu zi zf q;}zB}}
qd hh{qP fs=qs char;qw J e5=-1e90;qw I aA=80000000;
I d[4],x[4]zQ ch zQ r zQ O[4]zQ P[4]zQ lo[4]zQ hi[4]zl;
I f3[4][4]zQ qu[4]zQ cG[4]zQ beg zQ L zQ H zl;
I i7 zl zQ bq zl zQ aM zl zQ fe zQ left[4][4]zQ right[4][4]zl;qj i4{I r zJ m zJ c zg
unique_ptr<J[]>eI;unique_ptr<I[]>eb;unique_ptr<fs[]>trace;qv reserve(I a,I b,I t){
if(r<a)eI.qG(),eI.qG(new J[r=a])zj(m<b)eb.qG(),eb.qG(new I[m=b]);
if(c<t)trace.qG(),trace.qG(new fs[c=t]);}}dG;J a zl zQ b zl zQ z zl zQ w zl zQ co;
I g6,aq,hX,used;qg J f6(zo,I k,I y){
F co*(ll(O za[d za]-O za zw)*zP p-ll(P za[d za]-P za zw)*zP o);}qv hZ(I dW){I id[]={0,1,2,3};
for(zL<eu::q zO)for(zM<i zV)if(eu::qo[id za]>eu::qo[id zi])swap(id za,id zi);
for(zL<4 zO){d z2 i<eu::q?eu::qo[id za]:0 ze(I u=1;u<=d za zf u){
I y=x za zC=eu::ct[id za]zC;ch zr=i;r zr=u;O za zC=O za[u-1]+zP o;P za zC=P za[u-1]+zP p;}}
for(zL<4 zO){for(I u=1;u<=d za zf u){I y=x za zC;lo za zC zv(zP l,lo za[u-1]+1);
for(zM<4 zV)f3 zU zC=f3 zU[u-1]ze(I p:zP aY)f3 za[ch[p]]zC zv(f3 za[ch[p]]zC,r[p]);}
hi za[d za]=n ze(I u=d za;u;--u)hi za[u-1]zs(V[x za zC].r,hi za zC)-1;}I m zS zK{
I y=zu za;fe zr=i zj(ch zr)beg[++m]=i;}beg[m+1]=n+1 ze(zn 1;j<4 zV){I k zS(I u zg u<=d zi zf u){
if(u>dW)lo zi zC zv(lo zi zC,fe[x zi[u-dW]])zj(u+dW<d zi)hi zi zC zs(hi zi zC,fe[x zi[u+dW+1]]-1);
ql(k<d zG&&f3 zG zi[k+1]<=u)++k;qu zi zC=f3 zi zG zC;cG zi zC=k;}}
for(zh 1;i<4 zO)for(zn 1;j<4 zV)if(i!=j){I a zJ b zS(I u zg u<=d za zf u){
ql(a<=d zi&&(hi zi[a]<lo za zC||a<f3 zU zC))++a;ql(b<d zi&&lo zi[b+1]<=hi za zC&&f3 zi za[b+1]<=u)++b;
left zU zC=a;right zU zC=b;}}I l zJ h zS(zL<=m zO){ql(h<d zG&&lo zG[h+1]-h-1<=i)++h;
ql(l<d zG&&hi zG[l]-l<i)++l;L za zv(l,beg[max(0,i-dW)]-i);H za zs(h,beg[min(m,i+dW)+1]-1-i);}
J g zv(1,qm.g);co=g*bU;qc am=[&](I u,I v){F E zC[v].g-zD g*E zC[v].e;};
for(I v=1;v zb v){J qK=am(x[ch[v]][r[v]-1],v)ze(I u zg u zb u)w zC[v]=am(u,v)-qK;}
for(I u zg u zb u)for(I k zg k<=d zG zf k){a zC zw=w[x zG zw]zC;b zC zw=w zC[x zG zw];z zC zw=f6(0,k,u);}}
qP D2[[gnu::vector_size(16)]]=J;qP I2[[gnu::vector_size(16)]]=long long;
qg D2 load(Z J*p){D2 v;qM(&v,p,16);F v;}
qg I2 fO(Z ll*p){I2 v;qM(&v,p,16);F v;}
qg qv store(qv*p,Z qc&v){qM(p,&v,16);}qg D2 mx(D2 x,D2 y){F x>y?x:y;}
J aV(I dW,ap&out,J qn){aq=hX=used=g6 zg if(!eu::f2(Y)||eu::q>4){g6=2;F e5;}
hZ(dW);I K=d zG+1,A=d[1]+1,B=d[2]+1,C=d[3]+1,sz=B*C*K;dG.reserve(4*sz,A*B*C,min(aA,A*sz));
J*eI=dG.eI.get zq I*eb=dG.eb.get zq fs*trace=dG.trace.get zq qU(aM,-1,qE aM);
I v[4]={},c8[]={0,0,C,1}ze(I&u=v[1];u<A zf u)
for(I v2=left[1][2]zC;v2<=right[1][2]zC zf v2){v[2]=v2;
for(I v3 zv(left[1][3]zC,left[2][3][v2]),e zs(right[1][3]zC,right[2][3][v2]);v3<=e zf v3){
if(!(hX++&1023)&&zZ){g6=1;F e5;}v[3]=v3;I h=u+v2+v3;I l=L[h],p=H[h],id=v2*C+v3;
for(zh 1;i<4 zO){zn v za;l zv(l,max(qu zU,lo zU-h));p zs(p,min(cG zU,hi zU-h));}
if(l>p)X zj(aq+p-l+1>aA){g6=3;F e5;}eb[u*B*C+id]=aq-l;fs*cr=trace+aq;
aq+=p-l+1;ll g5 zl;qU(g5+l,0,(p-l+1)*qE(ll));J*f5=eI+id*K;
I qA[]={0,x[1]zC,x[2][v2],x[3][v3]}ze(zh 1;i<4 zO){J*bV=f5+i*sz zj(!v za){
fill(bV+l,bV+p+1,e5)zj(!h)bV zG zg X;}zn v2-(i==2),k=v3-(i==3);
if(aM zi zw!=u-(i==1)){fill(bV+l,bV+p+1,e5);X;}I ll zv(l,i7 zi zw),rr zs(p,bq zi zw);
if(ll>rr){fill(bV+l,bV+p+1,e5);X;}fill(bV+l,bV+ll,e5);fill(bV+rr+1,bV+p+1,e5);I y=qA za;J f zg
for(I c=1;c<i zf c)f+=f6(c,v[c],y);J d1=i==1?0:w[qA[1]]zr,d2=i==2?0:w[qA[2]]zr,d3=i==3?0:w[qA[3]]zr;
J*gf=f5-c8 za*K;I k0=ll ze(;k0<rr;k0+=2){I k=k0;
D2 e0=load(gf+k)+load(a zr+k),e1=load(gf+sz+k)+d1,e2=load(gf+2*sz+k)+d2,e3=load(gf+3*sz+k)+d3;
D2 p0=mx(e0,e1),p1=mx(e2,e3),e=mx(p0,p1);I2 s=p1>p0;I2 t=(s&2)|((s?(e3>e2):(e1>e0))&1);store(bV+k,e+load(z zr+k)+f);
store(g5+k,fO(g5+k)|(t<<(i*2)));}for(I k=k0;k<=rr zf k){
J e0=gf zw+a zr zw,e1=gf[sz+k]+d1,e2=gf[2*sz+k]+d2,e3=gf[3*sz+k]+d3;J p0 zv(e0,e1),p1 zv(e2,e3);
zz((p1>p0)<<1)|((e3>e2)&(p1>p0))|((e1>e0)&(p1<=p0));bV zw zv(p0,p1)+z zr zw+f;g5 zw|=t<<(i*2);}}
f5[l]=h?e5:0.;cr zG=g5[l]ze(I k=l+1;k<=p zf k){
J e0=f5[k-1],e1=f5[sz+k-1]+b[qA[1]]zw,e2=f5[2*sz+k-1]+b[qA[2]]zw,e3=f5[3*sz+k-1]+b[qA[3]]zw;
J p0 zv(e0,e1),p1 zv(e2,e3);cr[k-l]=g5 zw|((p1>p0)<<1)|((e3>e2)&(p1>p0))|((e1>e0)&(p1<=p0));
f5 zw zv(p0,p1);}++used;aM[v2][v3]=u;i7[v2][v3]=l;bq[v2][v3]=p;}}J ae=e5;I h=-1;
for(zL<4 zO)if(eI[(i+1)*sz-1]>ae)ae=eI[(i+1)*sz-1],h=i zj(h<0){g6=4;F e5;}
for(zL<4 zO)v z2 d za;out=qm ze(zz n;t;--t){I where=eb[(v[1]*B+v[2])*C+v[3]]+v zG;
#line 474 "AxisPivot-short.cpp"
int prev=(trace[where]>>(2*h))&3;assert(v[h]>0);out.a[t]=x[h][v[h]--];h=prev;}out.assess();
J g zv(1,qm.g),iR=out.g-qm.g-co*(out.c-qm.c)-g*zD(out.e-qm.e);F iR;}}qd hh{
I cd=8,du,gZ,all;J h3,dZ;qf h2(){I cz[4],c zS zK{
zt ae zT,j zS(;j<c zV){I z=cz zi zj(aK[z]zd||V[z].r<=zc l)qi;}if(j==c){if(c==4)zm
cz[c++]=x;}}zB}qv fg(J qn){J qu=zk zj(qu+.01>=qn||!h2())F;qm=ae;
if(!eu::f2(Y))F;I aq=1 ze(zL<eu::q zO)aq*=eu::qo za+1;
I dW=aq<(qn-qu)*25.e6?n:min(n,cd);I ds zS(zL<20&&ds<2&&zk+.005<qn zO){ap out;
J bl=aV(dW,out,qn-.003)zj(g6)qi zf du;all+=dW==n;
if(bl>1.e-8&&out.c<=B&&out.qh()>ag+1.e-13){J bh=ag;qm=out;qO()zf gZ;ds zg
dZ+=100.*(exp(ag)-exp(bh))/(Q+100000.*(n-1));}qx{if(dW==n)qi;dW zs(n,dW*2)zf ds;}}
h3=zk-qu;}}qd bN{
qP Bits=bitset<N>;
J qh(ll c,I g,I r){F(g==0&&n>1?-60.:log((J)max(1,g)))-c*bU-zD r;}
qf fo(ap&p){
Bits used;
for zK{zt p zT zj(x<1||x>n||used zd||zc l>i||z5<i||(ck zd&~used).any())zm used.set(x);}
F p.c<=B;
}
}
qd bZ{
qw I M=10,T=1<<M;
qj io{I a,b,o,p,qu,l,r;};
qj bS{ll c;I g,r,cp;};
qj hm{I cp,v;};
qj ha{
I m zJ L[M],R[M],bf[M],da[M];io q[M];be bl[M][M];
ll a1,aX[M][M];I c5,c6,iD[M+1];
ll O[T],P[T],b7[T],hn;
I bW[M],qt[M+1];
};
I gS,eR,fE,h7,cF,g0,hu;J aH,e7;
qf h1(ha&d,Z ap&a,Z zF&aS,I qF){
Z I m=d.m=aS zp zj(m<2||m>M)zm
I a5 zQ qC zQ e9 zX,dU zX;fill(a5,a5+N,-1);
for(zL<m zO){
zz aS za zj(t<1||t+qF-1>n||(i&&aS z6+qF>t))zm
zt a.a zy,y=a.a[t+qF-1];a5 zd=a5 zr=i;
d.q z2{x,y,zc o+(qF>1?zP o:0),zc p+(qF>1?zP p:0),t,max(zc l,zP l-qF+1),min(z5,zP r-qF+1)};
d.da z2 i&&aS z6+qF==t;
}
for zW{I z=a.a zi;qC[z]=j;qf fixed=a5[z]<0;
e9 zi=e9[j-1]+(fixed?V[z].o:0);dU zi=dU[j-1]+(fixed?V[z].p:0);
}
d.a1=a.c;d.c5=a.g;d.c6=a.e;d.hn zg
for(I x zg x<m zf x){
qc&u=d.q zd;I l=u.l,r=u.r,jd zg
for(I z=1;z zb z)if(a5[z]<0){
if(ck[u.a][z]||ck[u.b][z])l zv(l,qC[z]+1);
if(aK[u.a][z]||aK[u.b][z])r zs(r,qC[z]-qF);
}qx if(a5[z]!=x&&(ck[u.a][z]||ck[u.b][z]))jd|=1<<a5[z];
d.bf zd=jd;d.L zd=l;d.R zd=r;d.hn+=u.p;
for(I k zg k<m zf k){
Z zz aS zw;d.aX zw zd=ll(e9[t-1])*u.p+ll(dU[n]-dU[t+qF-1])*u.o;
d.bl zw zd={0,0};
if(!d.da zw)d.bl zw zd=d.bl zw zd+E[a.a[t-1]][u.a];
if(k+1==m||!d.da[k+1])d.bl zw zd=d.bl zw zd+E[u.b][a.a[t+qF]];
if(l<=t&&t<=r)d.bW zw|=1<<x;
}
d.a1-=d.aX zd zd;d.c5-=d.bl zd zd.g;d.c6-=d.bl zd zd.e;
if(d.da zd){qc e=E[d.q[x-1].b][u.a];d.c5-=e.g;d.c6-=e.e;}
for(I y zg y<x zf y)d.a1-=ll(d.q zr.o)*u.p;
}
d.O zG=d.P zG=d.b7 zG zg Z I gk=(1<<m)-1;
for(I qt=1;qt<=gk zf qt){
zt __builtin_ctz((qs)qt),k=qt^(1<<x);qc&u=d.q zd;
d.O[qt]=d.O zw+u.o;d.P[qt]=d.P zw+u.p;d.b7[qt]=d.b7 zw;
for(I v=k;v;v&=v-1){Z qc&y=d.q[__builtin_ctz((qs)v)];d.b7[qt]+=min(ll(u.o)*y.p,ll(y.o)*u.p);}
}
F d.a1>=0&&d.c5>=0&&d.c6>=0;
}
qf cv(Z bS&a,Z bS&b){F a.c<=b.c&&a.g>=b.g&&a.r<=b.r;}
qf df(qa<bS>&v,bS a,I aA){
for(Z qc&b:v)if(cv(b,a)){++cF;zm}
size_t n zS(Z qc&b:v)if(!cv(a,b))v[n++]=b;v.resize(n);
if(aA>0&&n>=size_t(aA)){
qc key=[](Z bS&q)->J{F.000015*q.g-zD q.r-q.c*bU;};
qc it=min_element(v zx v zA,[&](qc x,qc y){F key(x)<key(y);});
if(key(*it)>=key(a)){++hu;zm}*it=v.back zq v.pop_back()zf hu;
}
zB
}
qf aV(ap&out,Z ap&a,Z zF&aS,J qn,I aA,I qF=2){
Z J qu=zk zj(qn-qu<.003)zm
ha d{}zj(!h1(d,a,aS,qF))F Y zf gS;
Z I m=d.m,gk=(1<<m)-1;qa<qa<bS>>h((1<<m)*m);
qa<hm>aW{{0,-1}};aW.reserve(4096);
J qK=a.qh(),ae=qK;I bH zg bS cD{};
qc push=[&](I qt,I x,bS q){
if(qt==gk){J cy=bN::qh(q.c,q.g,q.r)zj(cy<=ae+1.e-13)F;
ae=cy;bH=aW zp;aW.qb({q.cp,x});cD=q;
}qx{
qc&hv=h[qt*m+x]zj(!df(hv,q,aA))F;
aW.qb({q.cp,x});q.cp=I(aW zp)-1;hv.qb(q);
}
};
ll cZ[M][M+1]={};
for(zM<m zV){
cZ zi[m]=1LL<<55 ze(I k=m-1;k>=0;--k)cZ zi zw=(d.bW zw&(1<<j))?min(d.aX zw zi,cZ zi[k+1]):cZ zi[k+1];
}
qc eP=[&](I qt,I k,I y,I x,I rem,bS v){
qc e=d.bl zw zd zj(k&&d.da zw)e=e+E[d.q zr.b][d.q zd.a];
v.c+=d.aX zw zd+d.O[qt]*d.q zd.p;v.g+=e.g;v.r+=e.e;
ll lower=d.b7[rem]+(d.O[qt]+d.q zd.o)*d.P[rem];
for(I d0=rem;d0;d0&=d0-1){lower+=cZ[__builtin_ctz((qs)d0)][k+1]zj(v.c+lower>B)F;}
if(v.c+lower<=B){++h7;push(gk^rem,x,v);}
};
for(I x zg x<m zf x)if((d.bW zG&(1<<x))&&!d.bf zd)eP(0,0,0,x,gk^(1<<x),{d.a1,d.c5,d.c6,0});
qf fp zH
for(I qt=1;qt<gk zf qt){
if(zZ||aW zp>195000){fp=Y;qi;}
I left=d.bW[__builtin_popcount((qs)qt)]&~qt,k=__builtin_popcount((qs)qt)zj(!left)X;
++fE;
for(zh left;i;i&=i-1){
zt __builtin_ctz((qs)i)zj(d.bf zd&~qt)X;
Z I rem=gk^(qt|(1<<x));
for(I b=qt;b;b&=b-1){
I y=__builtin_ctz((qs)b);
for(qc v:h[qt*m+y])eP(qt,k,y,x,rem,v);
}
}
}
eR+=fp;aH+=zk-qu;
if(!bH)zm
out=a;
for(zh m-1;i>=0;--i){if(!bH)zm Z qc z=aW[bH];Z qc q=d.q[z.v];out.a[aS za]=q.a zj(qF>1)out.a[aS za+1]=q.b;bH=z.cp;}
out.qS()zj(bH||out.c!=cD.c||out.g!=cD.g||out.e!=cD.r||!bN::fo(out))zm
++g0;e7 zv(e7,ae-qK);zB
}
}
qd ea{
qw I gr=11;
qj g7{I to;float av;};
qj gl{I n;I a[9];J v;};
qj dD{zF at;J av;};
I hs,en,eO,gC,fK,h8,fu;J aH,e7;
J qh(J G,ll f6,Z be&e){F e.g-G*(bU*f6+zD e.e);}
qa<dD>dj(Z ap&a,I b6,J az){
Z J G zv(1,a.g),iF=b6==0?.88:b6==1?.23:1.41;
I P zX,O zX;
for(I k=1;k zb k){zt a.a zw;P zw=P[k-1]+zc p;O zw=O[k-1]+zc o;}
qa<pair<float,I>>qQ;
array<qa<g7>,N>dE;
qc bs=[&](zo,I j){
Z zt a zT,y=a.a zi;ll o=O[j-1],p=P[n]-P zi;
if(i<j)o-=zc o;qx p-=zc p;
ll gs=ll(O z6)*zc p+ll(P[n]-P za)*zc o;
F o*zc p+p*zc o-gs;
};
for zK{
if(!(i&7)&&zk>=az)qi;
Z zt a zT;Z qc bh=E[a.a z6]zd+E zd[a.a[i+1]];
qa<g7>v;
for(zn zc l;j<=z5 zV)if(abs(i-j)>1){
Z I l=a.a[j-1],r=a.a[j+1],y=a.a zi;
Z qf a0=l&&aK zd[l],b0=r&&ck zd[r];
if((a0&&V[l].l==V[l].r)||(b0&&V[r].l==V[r].r))X;
Z qc e=E[l]zd+E zd[r]-bh;
J av=qh(G,bs(i,j),e)+(1-iF)*G*bU*bs(i,j)-14500.*(a0+b0);
av+=b6==1?45.*min(70,abs(i-j)):20.*min(25,abs(i-j));
if(av>-45000.)v.qb({j,float(av)});
}
qc b2=[](qc a,qc b){F a.av>b.av;};
if(v zp>gr){qB(v zx v.qr()+gr,v zA,b2);v.resize(gr);}
if(!v zE){sort(v zx v zA,b2);qQ.emplace_back(-v zG.av,i);dE z2 qN(v);}
}
I eT zs(27,I(qQ zp))zj(I(qQ zp)>eT)qB(qQ zx qQ.qr()+eT,qQ zA);qQ.resize(eT);sort(qQ zx qQ zA);
qa<dD>out,bh;
qc df=[&](Z gl&b,J cy){
zF at(b.a,b.a+b.n);sort(at zx at zA);cy+=480.*b.n;
for(qc&u:bh)if(u.at==at){u.av zv(u.av,cy);F;}
bh.qb({qN(at),cy});
};
qc cmp=[](qc a,qc b){F a.v>b.v;};
for(qc[_,u]:qQ)if(zk<az){
qa<gl>bb{{1,{u},0.}},qp;float iT=-95000.f;
for(I d=1;d<=7&&!bb zE&&zk<az zf d){
qp.clear zq
for(Z qc&b:bb)for(qc[j,av]:dE[b.a[d-1]]){
if(j==u&&d>=3){++gC;df(b,b.v+av);X;}
if(d>=7||find(b.a,b.a+d,j)!=b.a+d||b.v+av<iT)X;
gl v=b;v.a[d]=j;v.n=d+1;v.v+=av;qp.qb(v)zf eO;
}
if(qp zp>11){qB(qp zx qp.qr()+11,qp zA,cmp);qp.resize(11);}
bb.swap(qp);
}
}
qc qC=[](Z qc&a,Z qc&b){F a.av>b.av;};
sort(bh zx bh zA,qC);Z I bq zs<I>(17,bh zp);
fK+=bh zp;
for(zL<bq zO){
if(zk>=az)qi;
if(i<8)out.qb(bh za);
for(zn i+1;j<bq zV){
zF v;set_union(bh za.at zx bh za.at zA,bh zi.at zx bh zi.at zA,back_inserter(v));
if(v zp<5||v zp>bZ::M||v==bh za.at||v==bh zi.at)X;
qf dup=Y ze(Z qc&z:out)if(z.at==v){dup zH qi;}
if(!dup)out.qb({qN(v),.56*(bh za.av+bh zi.av)+2500.});
if(out zp>=27)qi;
}
if(out zp>=27)qi;
}
sort(out zx out zA,qC);F out;
}
qf fg(ap&out,Z ap&a,I b6,J qn){
Z J qu=zk zj(n<31||qn-qu<.025)zm
++hs;qc a2=dj(a,b6,min(qn-.010,qu+.047))zj(a2 zE)F Y zf en;
ap ae=a;qf good=Y;I k zg
for(qc&[v,r]:a2){
if(zk+.004>=qn||k>=10)qi zf k zf h8;
ap p zj(bZ::aV(p,a,v,min(qn,zk+.018),19,1)&&p.qh()>ae.qh()+1.e-13){
ae=p;good=qk zf fu;
}
}
aH+=zk-qu;
if(!good)zm
out=ae;e7 zv(e7,ae.qh()-a.qh());zB
}
}
qd cu{
qw I K=253;qP Bits=bitset<N>;
qj cT{I l zJ r zJ k zJ m zg J key=-1e90;};
I cO,eK,aG,i8,hB,gy,dp,bF;
long long aq;
I ep,aE,cV,c1,ek;
pair<ll,ll>iQ(ll x,ll y){
if(!x&&!y)F{0,0};
ll d=std::gcd(abs(x),abs(y))zj(x<0||(!x&&y<0))d=-d;
F{x/d,y/d};
}
qj Far{zo,j,qt;};
J bl,aH;
qj hd{
Z ap&a;cT b;
I c7 zQ cl zQ qR zQ aX[K]{},ei[K][4]{};
ll O zl{},P zl{},am[K]{},dK[K]{},qK[K]{},DX[K]{},DY[K]{},floor;
qa<Far>iB;
be ew[K][2]{},link[K][4]{},qn[4]{};
hd(Z ap&q,cT c):a(q),b(c),floor(q.c){}
qf bz(J az){
fill(c7,c7+N,-1);
for zN{zt a.a zy;cl zd=qR zd=t;
O zy=O[t-1]+zc o;P zy=P[t-1]+zc p;}
for(zL<b.m zO){
if(!(i&15)&&zk>=az)zm
I l=b.l+i*b.k,r=b.r+i*b.k;
for(zM<b.k zV){zt a.a[l+j],y=a.a[r+j];qR zd=r+j;qR zr=l+j;c7 zd=c7 zr=i;
aX za|=zc l>r+j||z5<r+j||zP l>l+j||zP r<l+j;}
ll a=O[l+b.k-1]-O[l-1],f=O[r+b.k-1]-O[r-1],c=P[l+b.k-1]-P[l-1],d=P[r+b.k-1]-P[r-1];
ll dx=f-a,dy=d-c;
DX z2 dx;DY z2 dy;
qK z2 dx*(P[r-1]-P[l+b.k-1])-dy*(O[r-1]-O[l+b.k-1])+f*c-a*d;
}
qc get=[&](zo,I j)->pair<I*,qf>{
if(i+1==j)F{ei za,Y};
if(j+1==i)F{ei zi,qk};
if(i==b.m-1&&j==0)F{ei[b.m-1],Y};
if(j==b.m-1&&i==0)F{ei[b.m-1],qk};
F{nullptr,Y};
};
for zR{
if(!(x&15)&&zk>=az)zm
for(I y:zc suc){
zh c7 zd,j=c7 zr;
if(i<0&&j<0)X;
if(i==j){aX za|=qR zd>=qR zr;X;}
if(i<0){aX zi|=cl zd>=qR zr;X;}
if(j<0){aX za|=qR zd>=cl zr;X;}
qc[p,fk]=get(i,j);
I qt zg
for(I f zg f<2 zf f)for(I g zg g<2 zf g){
if((f?qR zd:cl zd)<(g?qR zr:cl zr))X;
if(p)p[fk?g+2*f:f+2*g]=1;
qx qt|=1<<(f+2*g);
}
if(qt)iB.qb({i,j,qt});
}
}
for(zz 1;t<n zf t){
zt a.a zy,y=a.a[t+1],i=c7 zd,j=c7 zr;
if(i<0&&j<0)X;
I x1=a.a[qR zd],y1=a.a[qR zr];
be z=E z3;
if(i==j){ew za[1]=ew za[1]+E[x1][y1]-z;X;}
if(i<0){ew zi[1]=ew zi[1]+E zd[y1]-z;X;}
if(j<0){ew za[1]=ew za[1]+E[x1]zr-z;X;}
be*w=i+1==j?link za:(i==b.m-1&&j==0?qn:nullptr);
if(!w)zm
w[1]=w[1]+E[x1]zr-z;w[2]=w[2]+E zd[y1]-z;w[3]=w[3]+E[x1][y1]-z;
}
zB
}
qj bP{ll c;I g,r,h;};
qj ik{I bh;qs char cM;};
static qf b2(Z bP&a,Z bP&b){F a.c<=b.c&&a.g>=b.g&&a.r<=b.r;}
ll dV(zo,I j)Z{
if(j<i)swap(i,j);
F DX za*DY zi-DX zi*DY za;
}
qf dA(ap&out,J az,Z array<I,K>&aD){
if(floor>B){++aE;zm}
array<I,K>aN{};
J bq=a.qh()+1.e-13;
qf hx=Y,dT zH
for(I f zg f<2 zf f){
if(!(aD zG&(1<<f)))X;
qa<ik>cr;cr.reserve(b.m*4);cr.qb({-1,(qs char)f});
qa<bP>qm[2],dt[2];ll f9=B-floor;
ll c=(f?am zG:0)-dK zG;
if(c>f9)X;
qm[f].qb({c,a.g+ew zG[f].g,a.e+ew zG[f].e,0});
qs hL zg qf cq zH
for(zh 1;i<b.m&&cq zO){
if(zk+.0008>=az){cq=Y;qi;}
dt zG.clear zq dt[1].clear zq
for(I t zg t<2&&cq zf t){
if(!(aD za&(1<<t)))X;
ll dc=(t?am za:0)-dK za;
for(I qA zg qA<2&&cq zf qA){
if(ei z6[qA+2*t])X;
be e=ew za zy+link z6[qA+2*t];
for(qc u:qm[qA]){
if(u.c+dc>f9)X;
bP v{u.c+dc,u.g+e.g,u.r+e.e,u.h};
++aq;
qf eZ zH
for(qc q:dt zy){
if(!(++hL&2047)&&zk+.0006>=az){cq=Y;qi;}
if(b2(q,v)){eZ=Y;qi;}
}
if(!cq)qi;
if(!eZ)X;
qc&q=dt zy;
for(size_t j zg j<q zp;)if(b2(v,q zi)){q zi=q.back zq q.pop_back zq}qx++j;
q.qb(v);
if(q zp>7500){cq=Y;qi;}
}
}
}
if(!cq)qi;
if(cr zp+dt zG zp+dt[1]zp>285000){cq=Y;qi;}
for(I t zg t<2 zf t){
for(qc&q:dt zy){
cr.qb({q.h,(qs char)t});q.h=cr zp-1;
}
swap(qm zy,dt zy);
}
}
if(!cq){dT=Y;X;}
for(I qA zg qA<2 zf qA){
I k=qA+2*f zj(ei[b.m-1]zw)X;
qc d=qn zw;
for(qc v:qm[qA]){
if(v.g+d.g<=0)X;
Z J z=log(J(v.g+d.g))-(floor+v.c)*bU-zD(v.r+d.e);
if(z<=bq)X;
bq=z;hx zH I h=v.h;
for(zh b.m-1;i>=0;--i){aN z2 cr[h].cM;h=cr[h].bh;}
}
}
}
aE+=dT;
if(!hx)zm
I qe zg ap q=a;
for(zL<b.m zO)if(aN za){
++qe ze(zM<b.k zV)swap(q.a[b.l+i*b.k+j],q.a[b.r+i*b.k+j]);
}
q.qS zq
if(q.c>B||abs(q.qh()-bq)>1.e-12)zm
Bits je ze zN{
zt q.a zy zj(t<zc l||t>z5||(ck zd&~je).any())zm je.set(x);
}
aG zv(aG,qe);gy+=qe==b.m zf hB;out=q;zB
}
qf aV(ap&out,J az){
if(!bz(az))zm
map<pair<ll,ll>,I>fG;
I good zJ aQ zg
for(zL<b.m zO)if(!aX za){
++good;qc key=iQ(DX za,DY za)zj(key.first||key.qH)++aQ,++fG[key];
}
pair<ll,ll>hp{};I ca zg
for(qc[hy,qe]:fG)if(qe>ca)hp=hy,ca=qe;
if(good<3||aQ-ca>4)zm
zF aC;
for(zL<b.m zO)if(!aX za&&(DX za||DY za)&&iQ(DX za,DY za)!=hp)aC.qb(i);
c1 zv(c1,(I)aC zp);
I qy=aE;Z I f1=1<<aC zp;
qf hx=Y;J bq=a.qh zq
for(I z zg z<f1 zf z){
if(zk+.001>az)qi;
++ep;
array<I,K>aD;
for(zL<b.m zO)aD z2 aX za?1:3;
zF ba;
for(zM<(I)aC zp zV){
qf on=z>>j&1;aD[aC zi]=1<<on;
if(on)ba.qb(aC zi);
}
qf ad=qk,bE zH
ql(ad&&bE){
if(zk+.001>az){bE=Y;qi;}
ad=Y;
for(qc[i,j,qt]:iB){
I a zJ b zg
for(I f zg f<2 zf f)for(I g zg g<2 zf g)
if((aD za&(1<<f))&&(aD zi&(1<<g))&&!(qt&(1<<(f+2*g))))a|=1<<f,b|=1<<g;
if(!a||!b){bE=Y zf aE;qi;}
if(a!=aD za||b!=aD zi)++ek,ad zH
aD z2 a;aD zi=b;
}
}
if(!bE)X;
qf dJ zH
for(qc[i,j,qt]:iB)for(I f zg f<2 zf f)for(I g zg g<2 zf g)
if((aD za&(1<<f))&&(aD zi&(1<<g))&&(qt&(1<<(f+2*g))))dJ=Y;
if(!dJ){++dp;X;}
floor=a.c;
for(zM<(I)ba zp zV){
floor+=qK[ba zi];
for(zL<j zO)floor+=dV(ba za,ba zi);
}
for(zL<b.m zO){
qf ac=find(aC zx aC zA,i)!=aC.qn zq
am z2 ac||!(aD za&2)?0:qK za;
if(!ac&&(aD za&2))for(I j:ba)am za+=dV(i,j);
dK z2(aD za&1)?min(0LL,am za):am za;floor+=dK za;
}
ap q;
if(dA(q,az,aD)&&q.qh()>bq+1.e-13){
out=q;bq=q.qh zq hx zH
}
}
qf all=aE-qy==f1;eK+=all;
if(all&&!aC zE)++cV;
F hx;
}
};
qa<cT>dj(Z ap&a,J qn){
ll O zl{},P zl{};
for zN{zt a.a zy;O zy=O[t-1]+zc o;P zy=P[t-1]+zc p;}
qa<cT>bw;
for(I k:{1,2,3,5,8})for(I m:{n/(2*k),min(112,n/(2*k)),min(36,n/(2*k))}){
if(m<19||zZ)X;
I qF=k*m;cT ae;
Z I hD zv(1,n/15);
for(I l=1;l+2*qF-1<=n;l+=hD){
if(zZ)qi;
for(I r=l+qF;r+qF-1<=n;r+=hD){
I good zJ aQ zJ e4 zg
map<pair<ll,ll>,I>fG;
for(zL<m zO){qf dQ zH
for(zM<k zV){
zt l+i*k+j,y=r+i*k+j,u=a.a zd,v=a.a zr;
dQ&=y>=V zC.l&&y<=V zC.r&&x>=V[v].l&&x<=V[v].r;
}
if(!dQ)X;
++good;
zt l+i*k,y=r+i*k;
ll dx=O[y+k-1]-O[y-1]-O[x+k-1]+O[x-1],dy=P[y+k-1]-P[y-1]-P[x+k-1]+P[x-1];
if(dx||dy)e4 zv(e4,++fG[iQ(dx,dy)]),++aQ;
if(aQ-e4>4)qi;
}
if(good<9||aQ-e4>4)X;
J z=good*1.4+(r-l)*.005+.016*(aQ-e4);
if(z>ae.key)ae={l,r,k,m,z};
}
}
if(ae.l&&none_of(bw zx bw zA,[&](cT v){F v.l==ae.l&&v.r==ae.r&&v.k==ae.k&&v.m==ae.m;}))bw.qb(ae);
}
sort(bw zx bw zA,[](cT a,cT b){F a.key>b.key;});
F bw;
}
qf fg(ap&out,Z ap&a,J az){
if(n<48||zk+.015>=az)zm
Z J t=zk;qc hQ=dj(a,min(az-.009,t+.031));
qf hC=Y;J ae=a.qh zq
for(qc&b:hQ){
if(zk+.002>=az)qi;
++cO;hd g(a,b);ap q;
if(g.aV(q,min(az,zk+.041))&&q.qh()>ae+1.e-13){
ae=q.qh zq out=q;hC zH
}
}
if(hC)bl zv(bl,ae-a.qh());
aH+=zk-t;F hC;
}
}

qv fz(J qn){if(zZ)F;qm=ae;qG zq hG zq bY::init zq
for(zL<4096 zO){cx z2-log(-log((i+.5)/4096.));cx[i+4096]=-log(-log((4095.+(i+.5)/4096.)/4096.));}
J qu=zk,dh=hF*aa ze(zL zb i)oldW z1=W z1[zu[i+1]];
I b1 zJ bX zg ll eV zJ i1 zJ h4 zJ iU zJ aM zg J bb=qu;ql(qk){
if((eJ&15)==0||aB-aM>=250000){bb=zk;aM=aB;}if(bb>=qn)F;
J ad=(bb-qu)/(qn-qu);static qf gj=Y;
if(!gj&&ad>.38&&n>=39&&qn-bb>.27){
gj zH ap q;
if(ea::fg(q,ae,0,min(qn-.084,bb+.164))&&q.qh()>ag+1.e-13){
qm=q;qO zq qG()ze(zM zb j)oldW[zu zi]=W[zu zi][zu[j+1]];
}
bb=zk zj(bb>=qn)F;ad=(bb-qu)/(qn-qu);
}
static qf cU=Y;
if(!cU&&ad>.55&&n>=50&&qn-bb>.31){
cU zH ap q;qf hC=cu::fg(q,ae,min(qn-.20,bb+.121));
#ifndef AXIS_KEEP
if(hC&&q.qh()>ag+1.e-13){
qm=q;qO()zf cu::bF;qG zq
for(zM zb j)oldW[zu zi]=W[zu zi][zu[j+1]];
}
#endif
bb=zk zj(bb>=qn)F;ad=(bb-qu)/(qn-qu);
}
de::fy(ad)zj(de::bp&&ad>=de::iK){
ap current=qm;J bh=ag;hh::fg(qn);de::final(qn);qm=ag>bh+1e-12?ae:current;qG zq
for(zL zb i)oldW z1=W z1[zu[i+1]];de::bp zg bb=zk zj(bb>=qn)F;
ad=(bb-qu)/(qn-qu);}ey r{};r.ac=aN(n+1);I i0=(eh&2)?aN(fY):3;
for(zM<i0 zV){I d=aN(n+1);qc w=[](I k){F W[zu zw][zu[k+1]];}zj(w(d)<w(r.ac))r.ac=d;
}++eJ;I lo=n,hi zg I b5=(eh&2)?iz+aN(hw):4+aN(14);cB aW[64];
zI g8 di;copy_n(zI hT,2,zI br);qc cH=[&](I e){
zt zu[e],y=zu[e+1];I*p=&W z3;di.c0(*p,-zI S*(1+zI bb));};
J T=(eh&1)?dh:aa*(hF*(1.-ad)+.006*ad);ap hH,gL=qm;
J gK=qm.qh(),gP=ag;J dP=-1e100;I aG zg ar::ft af{};
bT::he wait{},dZ{};qf bD=Y,dH=Y,jc=Y,d9=Y,contains=Y;
qf bF=Y,bx=Y ze(I k zg k<b5 zf k){r.beta=(k+1==b5)?0.:ig+fn()*(ie-ig);
r.es=aa*iH*(1.-iS*ad)*fn zq r.dL=qm.g*bU;zI bb=k;r.bz(wait,k+2<b5,k);r.scan zq
if(k&&bo&&aW[k-1].b==aW[k-1].c&&zI br zG&&aN(100)<dw){qc p=&aW[k-1];
if(bo>1){bs<1>(r,p);bs<-1>(r,p);}qx if(dY()&1)bs<1>(r,p);qx bs<-1>(r,p);}
if(aN(100)<em&&((dY()&1)?bs<1>(r):bs<-1>(r)))++ef zj(k)hl::iO(r.ac,r.an);
if(af.bE){qP qd ar zf cO;J cE=af.aH+max(0.,r.an);
qf back=cE+dr*aa<af.gt+hl::hr(af.bn)zj(cM==2)back=back&&k<=2;
if(cM==3)back=back&&ad>.42 zj(back){
++fQ;af.reverse(di);wait=dZ;bD=jc;dH=d9;--k;bF zH
r.qN=af.qR;r.qp=af.bn;r.an=af.gt;r.qH=-1.e100 zf af.qe;}
af.bE=Y;}if(r.an<-1e10)qi;J qy=qm.qh zq I fL=di.used;zI bb=k;
dZ=wait;jc=bD;d9=dH;bD|=dH;cB q=r.qN;aW zw=q;q.gE zq
cH(q.a);cH(q.b);cH(q.d)zj(q.b!=q.c)cH(q.c);lo zs(lo,q.a);hi zv(hi,q.d);q.apply()zf d7;
qc cR=[&](zo){I&w=W z1[zu[i+1]];di.dv(w);oldW z1=w;};
cR(q.a);cR(q.d);cR(q.a+q.d-q.c)zj(q.b!=q.c)cR(q.a+q.d-q.b);qO zq r.ac=r.qp;
if((bT::cM&1)&&k+1<b5)dH=wait.apply(q,r.ac);J val=qm.qh zq bY::sample(r.ac,val);
if(val>dP){hH=qm;dP=val;aG=k+1;bx=bF;contains=bD zj(bF)++ar::g0;}
if(ar::cM&&af.qe<ar::fI&&r.an-r.qH<ar::gT*aa&&k+1<b5){
J aH=(val-qy)*ao zj(aH<r.qH-ar::fZ*aa){
af.a4=q;af.qR=r.bj;af.qK=fL;af.aH=aH;af.bn=r.aI;
af.gt=r.qH-ar::hA*r.es*3.;af.bE zH}}
if((d7&63)==0||aB-aM>=250000){bb=zk;aM=aB zj(bb>=qn)qi;}if(eh&4){
J c4=(val-gK)*ao-min(0,W[zu[r.ac]][zu[r.ac+1]]);
if((bT::cM&4)&&k+1<b5)c4+=wait.gO()zj(c4<-(iw*aa+ed*T)&&!af.bE)qi;}}
di.ic()zj(bY::qe)bY::cG(bY::qe>=b5)zf bX;
if(aG&&dP>gK+T/ao*gJ[dY()&65535]){qm=hH zj(dP!=gK){++b1;i1+=aG;}qx++iU;
if(ag>gP){++eV zj(contains)++bT::fP zj(bx)++ar::ej;}}qx{++h4;
qm=gL;}if((eh&1)&&bX>=fC){J target=iG*pow(1.-ad,fB)+er;
dh=qT(dh*exp(d6*(target-J(b1)/bX)),.004*aa,iZ*aa);b1=bX zg}
if((eh&8)&&qm.qh()<ag-24.*T/ao){qm=ae;lo zg hi=n;}if(hi>lo){if((hi-lo)*12>n)qG zq
qx bA(lo+1,hi)ze(zh lo;i<=hi zO)oldW z1=W z1[zu[i+1]];}bY::sync zq}}qd il{
qP qd de;I ct zQ dI zQ d4 zQ first zl zQ ht[gm*8];ll cN zQ du,aq,eF,ib;
bG by zl;qj hk{ll qh;U qL;I aR,k;}ah[gm*2];I gB(I t,Z bG&al){I d=t-1;
for(;;){I b=first zy[d],ci zS(zL<8 zO)ci+=__builtin_popcountll(al zT&by[b]zT);
I qe=t-1-(b-d4[b])+ci zj(qe==d4[b])F b zj(qe<0||qe>=d)F 0;d=qe;}}
qf aV(J qn,I aA,qf aw,ll a9){++du;aT*as=GA,*qp=GB;
aT&bB=as zG;bB={};I qC zQ l zQ o zQ p zQ freq zX ze zK{ct z2 i;
o z2 aw?zY p:zY o;p z2 aw?zY o:zY p;}sort(ct+1,ct+n+1,[&](I x,I y){
I z=o zd*p zr-o zr*p zd;F z?z<0:x<y;})ze(zL zb i){cnt za zg bf z2{};qD z2{};by z2{};}
U bi zJ cf=479811351;ll dS=dB;op zG zS zK{zt ct za;qC zd=i;
dI z2 aw?n+1-zc l:z5;l z2 aw?n+1-z5:zc l;
++freq[dI za];qD[l za].set(i);by[dI za].set(i)zj(!(i&31))bB.aY[i/32]=bi;
op z2(U(p zd)<<32)+o zd;dS+=ll(I(bi))*p zd;bi+=op za;cf^=cf<<13;cf^=cf>>7;cf^=cf<<17;
bR z2 cf;bB.al.set(i);bB.qL^=bR za;}for zK{zt ct za;cN za zg
for(zn 1;j<i zV){I y=ct zi zj(dI za<=l zi||(aw?ck z3:aK z3))
cN za+=o zd*p zr-o zr*p zd;}dS+=cN za;Z qc&qI=aw?zc suc:zc aY;
if(qI zE)bB.aO.set(i)ze(I y:qI){
zn qC zr zj(!bf za.b9(j)){bf za.set(j);fT zi[cnt zi++]=i;}}freq za+=freq z6;d4 z2 i-freq za;
for(zM<8 zV){qD za.a zi|=qD z6.a zi;by za.a zi|=by z6.a zi;}}if(dS>a9)zm
for(zz n;t;--t)for(I d zg d zb d)first zy[d]=d4 zy<=d?t:first[t+1][d];
for(zM<=n/8 zV)for(I k=1;k<256 zf k){zh j*8+__builtin_ctz(k);table zi zw=table zi[k&(k-1)]+(i<=n?op za:0);}
I qe=1,sz=8;ql(sz<8*aA)sz*=2;aL zG.dc=dS ze zN{if(zZ)zm
I ev zg ll dd=a9;qU(ht,0,sz*qE(I));qc gc=[&](){++ib;
qB(ah,ah+aA,ah+ev,[](Z hk&a,Z hk&b){
F a.qh==b.qh?a.qL<b.qL:a.qh<b.qh;});dd=ah[aA].qh;ev=aA;qU(ht,0,sz*qE(I));
for(zM<ev zV){I u=ah zi.qL&(sz-1);ql(ht zC)u=(u+1)&(sz-1);ht zC=j+1;}}ze(I g zg g<qe zf g){
if(!(g&63)&&zZ)zm qc&z=as[g];I b=gB(t,z.al)zf aq ze(zL<8 zO){
U qt=z.aO zT&qD zy zT&by[b]zT;ql(qt){I k=i*64+qq(qt);qt&=qt-1 zf eF;
U a=qy(z,k);ll bu=ll(I(op zw))*I(a>>32)-ll(I(a))*I(op zw>>32)-cN zw;
ll v=aL[g].dc+bu zj(v>dd)X;U qL=z.qL^bR zw;I u=qL&(sz-1);ql(ht zC){
qc&bh=ah[ht zC-1]zj(bh.qL==qL){bG x=z.al,y=as[bh.aR].al;x.gD(k);y.gD(bh.k);
if(!memcmp(&x,&y,qE x))qi;}u=(u+1)&(sz-1);}if(!ht zC){ht zC=++ev;ah[ev-1]={v,qL,g,k};}
qx if(v<ah[ht zC-1].qh)ah[ht zC-1]={v,qL,g,k}zj(ev==aA*2)gc zq}}}if(!ev)zm
if(ev>aA)gc zq qe=ev ze(zM<ev zV){qc u=ah zi;I k=u.k;
dR zy zi=(u.aR<<9)|k;aL zi.dc=u.qh;
qc&y=qp zi;y=as[u.aR];y.qL=u.qL;y.al.gD(k);y.aO.gD(k)ze(I d zg d<cnt zw zf d){
I v=fT zw[d]zj(!y.al.aP(bf[v]))y.aO.set(v);}for(I d=(k>>5)+1;d<=n/32 zf d)y.aY[d]-=op zw;}
swap(as,qp);}ap q=qm ze(zh n,h zg i;--i){I z=dR za[h];q.a[aw?n+1-i:i]=ct[z&511];h=z>>9;}
q.qS()zj(q.c!=aL zG.dc||q.c>a9)zm qf bJ zX ze zK{
zt q zT zj(!x||x>n||bJ zd||zc l>i||z5<i)F Y ze(z4)if(!bJ zr)zm
bJ zd zH}qm=q;qO zq zB}qv find(J qn){for(I aA:{128,1024,4096})for(I r zg r<2 zf r){
if(ai||zZ)F;aV(qn,aA,r,aA==128?ak.c:B);}}}qd ip{qP qd de;
qf hO(Z zF&p,I*qy,I*bQ,J qn,ap&res){qw I Q=11;
I n0=p zp,q zJ l[Q]={},a[Q]zQ o[Q]zX,cm zX,ay zX,c2 zl[Q]={};U bL[Q],gN=1;{
qP qd eu ze(zh 1;i<=n0;i++){aU z2 dt z2 bI za zg
for(zn i+1;j<=n0;j++)if(aK[ak.a[p z6]][ak.a[p[j-1]]])target za[bI za++]=j;}
for(zh n0;i;--i)++aM,cC(i)ze(zh 1;i<=n0;i++)if(aU za)dt[aU za]=i;
for(zh 1;i<=n0;i++)if(!aU za){if(q==Q)F Y ze(zn i;j;j=dt zi){I y=ak.a[p[j-1]];
o[q][l[q]+1]=o[q][l[q]]+zP o;a[q][l[q]++]=y;}q++;}}I first zX,dS zQ qQ zl ze(I k zg k<n0;k++){
if(k)cm zw=cm[k-1]+(p zw!=p[k-1]+1)zj(k&&cm zw!=cm[k-1])first[cm zw]=k;ay[cm zw]=k;
zt ak.a[p zw];dS zd zg qQ zd=n0-1;ql(dS zd<n0&&!b3[dS zd].b9(x))dS zd++;
ql(qQ zd>=0&&!b3[qQ zd].b9(x))qQ zd--;}if(q<2)zm I m=cm[n0-1],D zJ ih[Q][Q];
for(zL<q;i++){bL z2 gN zj(gN>(~U(0))/(l za+1))zm gN*=l za+1;
for(zM<i;j++)ih zU=D,D+=(l za+1)*(l zi+1);
for(I k:p)for(I y zg y<l za;y++)if(ck[ak.a zw][a za zr])c2[ak.a zw]z2 y+1;}Z ll fq=1LL<<60;
if(ll(D)*(m+1)>1300000||m>12||ll(n0+1)*D>4500000)zm I qK[Q],qF zg
for(zL<q;i++)qK z2 qF,qF+=l za+1;qa<ll>d((m+1)*D),f((m+1)*D),am(m*qF*q),mu(am zp);
ll gV zX;qc cl=[&](I b,zo,I s,I j){F((b*qF+qK za+s)*q+j);};
qc c8=[&](I k,zo,I s,I j,I t){I y=a za[s];qc&x=V zr;
qf fail=c2 zr zi>t||max({s+t,dS zr,first[cm zw]})>min({s+t+n0-l za-l zi,qQ zr,k});
F 4000000000LL*fail+ll(o za[s]+qy zw+(q-1)*o zi zy)*x.p+ll(bQ zw)*x.o;}ze(I b zg b<m;b++){
I v=ay[b];I gp=bQ[v]-bQ[v+1],go=qy[v+1]-qy[v]ze(zL<q;i++){ll x zS(I z=1;z<=l za;z++){
qc&u=V[a za[z-1]];x+=ll(gp)*u.o-ll(go)*u.p ze(zM<q;j++)if(i!=j)am[cl(b,i,z,j)]=-x;}}}I bp=m?20:0;
for(I it zg it<=bp;it++){fill(d zx d zA,fq);fill(f zx f zA,fq);fill(mu zx mu zA,fq);
for(zh 1;i<q;i++)for(zM<i;j++){I w=l zi+1,h=ih zU;d[h+D*m+l za*w+l zi]=f[h]zg
for(I b=m;b>=0;b--)for(I s=l za;s>=0;s--)for(zz l zi;t>=0;t--){I r=h+D*b+s*w+t,k=ay[b];ll&v=d[r];
if(b<m)v=d[r+D]+am[cl(b,i,s,j)]+am[cl(b,j,t,i)]zj(s<l za)v zs(v,d[r+w]+c8(k,i,s,j,t));
if(t<l zi)v zs(v,d[r+1]+c8(k,j,t,i,s));}
if(it<bp)for(I b zg b<m;b++)for(I s zg s<=l za;s++)for(I t zg t<=l zi;t++){
I r=h+D*b+s*w+t,k=ay[b],u=cl(b,i,s,j),v=cl(b,j,t,i)zj(s<l za)f[r+w]zs(f[r+w],f[r]+c8(k,i,s,j,t));
if(t<l zi)f[r+1]zs(f[r+1],f[r]+c8(k,j,t,i,s));ll z=f[r]+am zC+am[v];f[r+D]zs(f[r+D],z);z+=d[r+D]-d[h];
mu zC zs(mu zC,z);mu[v]zs(mu[v],z);}if(zZ)zm}for(I b=m-1;b>=0;b--){I dq=ay[b]+1;
qa<ll>u(qF),cs((q+1)*(dq+1),fq),gU(cs)ze(zL<q;i++)for(I s zg s<=l za;s++){
for(zM<q;j++)if(j!=i)u[qK za+s]-=am[cl(b,i,s,j)];}I W=dq+1;cs zG=gU[q*W]zg
for(I k zg k<q;k++)for(I y zg y<=dq;y++){I a=k*W+y,z=(q-k)*W+y zj(cs[a]!=fq)for(I s zg s<=min(l zw,dq-y);s++)
cs[a+W+s]zs(cs[a+W+s],cs[a]+u[qK zw+s])zj(gU[z]!=fq)for(I s zg s<=min(l[q-1-k],dq-y);s++)
gU[z-W+s]zs(gU[z-W+s],gU[z]+u[qK[q-1-k]+s]);}gV[b]=gV[b+1]+cs[q*W+dq]zj(it==bp)X;
for(zL<q;i++)for(I s zg s<=l za;s++){ll h=fq;
for(I v zg v+s<=dq;v++)if(cs[i*W+v]!=fq&&gU[(i+1)*W+dq-s-v]!=fq)
h zs(h,cs[i*W+v]+gU[(i+1)*W+dq-s-v])zj(h==fq)X;ll g2=h+u[qK za+s]-cs[q*W+dq];
for(zM<q;j++)if(i!=j)g2+=mu[cl(b,i,s,j)]ze(zM<q;j++)if(i!=j){
I k=cl(b,i,s,j);ll z=(g2/q-mu zw)/(m+1);am zw+=z zj(abs(am zw)>(1LL<<45))zm}}}}
qa<ll>().swap(f);qa<ll>().swap(d);qa<ll>ir((n0+1)*D)ze(zh 1;i<q;i++)for(zM<i;j++){
I w=l zi+1,h=ih zU ze(I k=n0-1;k>=0;k--){I b=cm zw,iJ=ay[b]==k&&b<m;
for(I s=l za;s>=0;s--)for(zz l zi;t>=0;t--){I r=h+D*k+s*w+t;qc get=[&](I x,I y){
F ir[D*(k+1)+h+x*w+y]+(iJ?am[cl(b,i,x,j)]+am[cl(b,j,y,i)]:0LL);};ll z=get(s,t);
if(k==s+t+n0-l za-l zi)z+=4000000000000LL;
if(s<l za&&b3 zw.b9(a za[s])&&c2[a za[s]]zi<=t)z zs(z,get(s+1,t)+c8(k,i,s,j,t));
if(t<l zi&&b3 zw.b9(a zi zy)&&c2[a zi zy]za<=s)z zs(z,get(s,t+1)+c8(k,j,t,i,s));ir[r]=z;}}
if(zZ)zm}qj bS{ll aH;U key;I qA,aR;};qa<bS>bV={{0,0,0,-1}};
I ht zs(n0+2,19);zF index(1<<ht);qa<pair<ll,I>>cI={{0,0}};I ev zg ql(!cI zE){
pop_heap(cI zx cI zA);qc[f,g]=cI.back zq cI.pop_back()zj(bV[g].qA<0)X;
bV[g].qA=~bV[g].qA zj(!(++ev&255)&&zZ)zm bS qm=bV[g];I x[Q],k zJ hM zg
for(zL<q;i++)x z2 qm.key/bL za%(l za+1),k+=x za,hM+=o za[x za]zj(k==n0){res=ak;
ql(k)res.a[p[--k]]=~bV[g].qA,g=bV[g].aR;zB}for(zL<q;i++)if(x za<l za){
I y=a za[x za]zj(!b3 zw.b9(y))X;qf ok=qk ze(zM<q;j++)if(x zi<c2 zr zi)ok=Y;
if(!ok)X;U key=qm.key+bL za;I h=(key*0xd15503cb18acdeb7ULL)>>(64-ht);
ql(index[h]&&bV[index[h]].key!=key)h=(h+1)&((1<<ht)-1);
ll f6=qm.aH+ll(hM+qy zw)*zP p+ll(bQ zw)*zP o zj(!index[h]){if(bV zp>=200000){zm}
index[h]=bV zp;bV.qb({1LL<<60,key,0,0});}I id=index[h];qc&u=bV[id]zj(u.qA<0||u.aH<=f6)X;
u={f6,key,y,g};I z0=k+1==n0?m:cm[k+1],h0=D*(k+1);ll hI=f6*(q-1)+gV[z0]zf x za;
for(I z=1;z<q;z++)for(zM<z;j++)hI+=ir[h0+ih[z]zi+x[z]*(l zi+1)+x zi];--x za;
if(cI zp>=450000)zm cI.emplace_back(-hI,id);push_heap(cI zx cI zA);}}zm}
ll aq,eF;I hN,fD;qf iL(Z zF&p,J qn){I m=p zp zj(m<=1)zB
I qC zQ qy zQ bQ zQ lo zQ hi zl;bG all ze zK qC[ak zT]=i;
for(zo:p)all.set(ak zT);U qL zJ random=37499816439ULL ze(zM<m zV){
zt ak.a[p zi],l=zc l,r=z5;bf zd={};
for(z4)if(all.b9(y))bf zd.set(y);qx l zv(l,qC zr+1);
for(I y:zc suc)if(!all.b9(y))r zs(r,qC zr-1);
lo zd=l;hi zd=r ze(I t zg t<m zf t)if(l<=p zy&&p zy<=r)b3 zy.set(x);
random^=random<<13;random^=random>>7;random^=random<<17;bR zd=random;qL^=random;}I o zJ w zg
for zK if(!all.b9(ak zT))w+=V[ak zT].p ze(zh 1,t zg i zb i){zt ak zT;
if(all.b9(x)){qy zy=o;bQ[t++]=w;}qx o+=zc o,w-=zc p;}ap q zj(hO(p,qy,bQ,qn,q))goto fN;{
bG i9 zX ze(I z:p){I y=ak.a[z]ze(I h:p){zt ak.a[h];
if(y==x||hi zd>hi zr||ck z3||ck zr zd)X;qf ok zH
for(I a:zP suc)if(all.b9(a)&&!aK zd[a]&&lo[a]<=hi zd){ok=Y;qi;}if(!ok)X;
I a=zP o-zc o,b=zc p-zP p;ll d=ll(zP o)*zc p-ll(zc o)*zP p zj(a<0||b<0){if(d<=0||m>96)X;
for(zz 1;t<=n&&d>=0 zf t)if(t!=x&&t!=y){I gw=all.b9(t)?lo zy:qC zy,bq=all.b9(t)?hi zy:qC zy;
if(bq>max(lo zd,lo zr)&&gw<hi zd)
d+=min(0LL,ll(a)*V zy.p+ll(b)*V zy.o);}}if(d>0||(d==0&&x<y))i9 zr.set(x);}if(zZ)zm}
qj f0{bG al;U h;I bm;ll val;};qa<f0>a,b;qa<qs>trace;
static I d8[1<<17];I qu zl;a.assign(1,f0{all,qL,0,0});trace.clear()ze(I t zg t<m zf t){
qu zy=trace zp zj(qu zy>12000000)zm qU(d8,0,qE d8);b.clear zq
for(zM<(I)a zp zV){if(!(++aq&63)&&zZ)zm qc&u=a zi;bG aO;
for(I z zg z<8 zf z){U f=u.al.a[z]&b3 zy.a[z];ql(f){I y=z*64+qq(f);f&=f-1;
if(!u.al.aP(bf zr))aO.set(y);}}for(I z zg z<8 zf z){U f=aO.a[z];ql(f){
I y=z*64+qq(f);f&=f-1 zj(aO.aP(i9 zr))X zf eF;
ll qh=u.val+ll(u.bm+qy zy)*zP p+ll(bQ zy)*zP o;bG al=u.al;al.gD(y);U h=u.h^bR zr;
I id=h&131071;ql(d8[id]){qc&v=b[d8[id]-1]zj(h==v.h&&!memcmp(&v.al,&al,qE al))qi;
id=(id+1)&131071;}if(!d8[id]){if(b zp==65536)zm b.qb({al,h,u.bm+zP o,1LL<<61});
d8[id]=b zp;trace.qb(0);}I k=d8[id]-1 zj(qh<b zw.val)b zw.val=qh,trace[qu zy+k]=(j<<9)|y;}}}
if(b zE)zm a.swap(b);}q=ak;
for(zh m-1,k zg i>=0;--i){qs h=trace[qu za+k];q.a[p za]=h&511;k=h>>9;}}fN:
q.qS zq I bJ zX ze zK{zt q zT zj(x<1||x>n||bJ zd||zc l>i||z5<i)zm
for(z4)if(!bJ zr)zm bJ zd=1;}if(q.c<ak.c){qm=q;qO zq}zB}
qv fg(J qn){qa<qa<I>>bc(1)ze zK bc zG.qb(i);
ql(!bc zE&&zk<qn){qc p=qN(bc.back());bc.pop_back zq I m=p zp,a zJ b zJ ae zg
for(zL<m zO){I lo=n,hi zS(zn i;j<m zV){qc&v=V[ak.a[p zi]];lo zs(lo,v.l);hi zv(hi,v.r);
if(i&&lo<=p z6)qi zj(j+1<m&&hi>=p[j+1])X;I d zs(j+1-i,m-j-1+i)zj(d>ae)ae=d,a=i,b=j+1;}}if(ae){
bc.emplace_back(p.qr()+a,p.qr()+b);p.erase(p.qr()+a,p.qr()+b);bc.qb(qN(p));}qx{
++hN ze(zM<m zV)b3 zi={};fD+=iL(p,qn);}}}}qd iq{I cF zg qf bu(I x,I y){
F z5<zP l||(aK zd&ck zr).any zq}qv fg(){for zR{
cF+=erase_if(zc suc,[&](I y){F bu(x,y);});erase_if(zc aY,[&](I y){F bu(y,x);});}}}
qd SP{
qj bM{I O,P;zF v;};
I iP,iW,ff;
qf qy(Z bM&a,Z bM&b){F ll(a.P)*b.O>ll(b.P)*a.O;}
qa<qa<I>>b4(bitset<N>al,qf gA){
qa<qa<I>>z;
ql(al.any()){
size_t x=al._Find_first zq al.qG(x);z.emplace_back(1,x);qc&v=z.back zq
for(size_t i zg i<v zp zO){
I u=v za;qc qt=ck zC|aK zC;qt=(gA?qt:~qt)&al;al^=qt;
for(size_t y=qt._Find_first zq y<N;y=qt._Find_next(y))v.qb(y);
}
}
F z;
}
qf aV(Z zF&eX,qa<bM>&out,J qn){
if(zZ)zm
++ff zj(eX zp==1){zt eX zG;out.qb({zc o,zc p,{x}});zB}
bitset<N>qt ze(I x:eX)qt.set(x);
qc z=b4(qt,qk);qf cb=z zp>1;
if(!cb){
z=b4(qt,Y)zj(z zp==1)zm
sort(z zx z zA,[](Z zF&a,Z zF&b){F aK[a.front()][b.front()];})zf iW;
}qx++iP;
for(Z qc&v:z){
qa<bM>p zj(!aV(v,p,qn))zm
for(qc&j:p){
out.qb(qN(j));
ql(!cb&&out zp>=2&&qy(out.back(),out[out zp-2])){
bM b=qN(out.back());out.pop_back zq qc&a=out.back zq
a.O+=b.O;a.P+=b.P;a.v.insert(a.v zA,b.v zx b.v zA);
}
}
}
if(cb)stable_sort(out zx out zA,qy);
zB
}
qf iN(ap&q,J qn){
for zR if(zc l>1+(I)ck zd.qe()||z5<n-(I)aK zd.qe())zm
zF z(n);iota(z zx z zA,1);qa<bM>eH;
if(!aV(z,eH,qn))zm
I p zJ at zX ze(Z qc&b:eH)for(I x:b.v){at zd=++p;q.a[p]=x;}
if(p!=n)zm
for zR{if(at zd<zc l||at zd>z5)F Y ze(I y:zc suc)if(at zd>=at zr)zm}
q.qS zq zB
}
qv dz(){if(n<20)F;ap z zj(iN(z,zk+.014)&&z.c<=B){qm=z;qO zq}}
}

I main(){read zq ak.c=1LL<<62;construct(0.)zj(n>1){for(zL<65536 zO)gJ z2 log((i+.5)/65536.);
for(zL<8&&(!ai||i<2)zO)construct(fn()*.25)zj(!ai)SP::dz()zj(!ai){dC::fA zq construct(0.,qk);
if(!ai){qm=ak;gg(bO*.8);}if(!ai)hc::aF(bO*.81)zj(!ai)ip::fg(bO*.26);
if(!ai)il::find(bO*.68);}qm=ak;qG()zj(!ai)ez(zk,bO,qk);
if(ai&&zk+.002<bO){iq::fg zq qm=ae;qG zq hK(Q+n*85000.);J fr=.09;
eW zq J bb=zk;ez(bb,bb+(bO-bb)*fr,Y);fz(bO);}}qc&res=ai?ae:ak;

for zK printf("%d%c",res zT," \n"[i==n]);}
