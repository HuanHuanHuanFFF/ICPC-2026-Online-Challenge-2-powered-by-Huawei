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
#define X false
#define Y continue
#define Z const
#define qa vector
#define qb push_back
#define qc namespace
#define qd auto
#define qe count
#define qf bool
#define qg inline
#define qh value
#define qi next
#define qj end
#define qk struct
#define ql break
#define qm begin
#define qn unsigned
#define qo while
#define qp true
#define qq cur
#define qr size
#define qs __builtin_ctzll
#define qt mask
#define qu start
#define qv void
#define qw else
#define qx constexpr
#define qy before
#define qz high
#define qA include
#define qB size_t
#define qC nth_element
#define qD rank
#define qE release
#define qF sizeof
#define qG span
#define qH reset
#define qI prev
#define qJ weak
#define qK hash
#define qL second
#define qM last
#define qN memcpy
#define qO move
#define qP retain
#define qQ using
#define qR assess
#define qS base
#define qT clamp
#define qU used
#define qV memset
#define za [i]
#define zb <=n;++
#define zc V[x].
#define zd [x]
#define ze ;for
#define zf ;++
#define zg I i=0;i
#define zh =0;
#define zi I i=
#define zj ;if
#define zk [j]
#define zl cpu()
#define zm [N]
#define zn F X;
#define zo I j=
#define zp .qr()
#define zq ();
#define zr [y]
#define zs =min
#define zt I x=
#define zu .qm(),
#define zv qq.a
#define zw =max
#define zx .qj()
#define zy [k]
#define zz .set(i);
#define zA [t]
#define zB I t=
#define zC F qp;
#define zD .empty()
#define zE [u]
#define zF .000002*
#define zG qa<
#define zH ab::
#define zI >=qj
#define zJ (zi 1;i zb i)
#define zK I j zh j
#define zL zf i
#define zM V zr.
#define zN zm,
#define zO (zt 1;x zb x)
#define zP (zB 1;t zb t)
#define zQ =0 ze
#define zR .a za
#define zS za zk
#define zT (zo 1;j zb j)
#define zU ._Find_first zq
#define zV zf j
#define zW zm={}
#define zX V za.
#define zY [zv za]
#define zZ zG I>
#define z1 zc r
#define z2 I y:zc a1
#define z3 (zg zb i)
#define z4 zd zr
#define z5 =0,
#line 16 "QuotientClosure-short.cpp"
qQ qc std;qQ ll=long long;qx I N=508;J bR=4.52;
qg J zl{F clock()*(1./CLOCKS_PER_SEC);}qc hq{char eM[1<<16];zt 0,y zh
qg I qi(){if(x>=y){x zh y=(I)fread(eM,1,qF eM,stdin)zj(!y)F 0;}F eM[x++];}
ll read(qf f=X){I c=qi zq qo(c<=32&&c)c=qi zq ll a zh qo(c>='0'&&c<='9'){a=a*10+c-'0';c=qi zq}
if(f){I k=1000;a*=k zj(c=='.'){c=qi zq qo(c>='0'&&c<='9'){k/=10;a+=k*(c-'0');c=qi zq}}}F a;}}
uint64_t dD=14536031621304249141ULL;qg uint32_t dY(){dD^=dD<<7;dD^=dD>>9;F(uint32_t)dD;}
qg I aS(I n){F I((uint64_t(dY())*n)>>32);}qg J ft(){F(dY()+.5)*0x1p-32;}
qk bU{I g,e;};qg bU operator+(bU a,bU b){F{a.g+b.g,a.e+b.e};}
qg bU operator-(bU a,bU b){F{a.g-b.g,a.e-b.e};}qk ez{I l,r,o,p;zZ a1,suc;};
I n,m;ll B,dF;J bX;ez V zm;I Q;bU E zm zm;I aP zN nt;bitset<N>b6 zN aI zm;I dl zm;
qk ak{I a zW;ll c zh I g z5 e zh qv qR(){c=dF;g=Q;e zh ll o zQ zJ{
zt a za;c+=o*zc p;o+=zc o;bU s=E[a[i-1]]zd;g+=s.g;e+=s.e;}}
J qh()Z{F(g==0&&n>1?-60.:log((J)max(g,1)))-c*bX-zF e;}}qq,aj,ad;
J af=-1e60;qf ah=X;qv read(){qQ hq::read;n=read zq ll L=read zq B=read zq bX=1./B;
for zJ{Q+=read(1);ez&h=V za;h.o=read zq h.p=read zq dF+=L*h.p+read()*h.o;}
for zJ for zT E zS.g=read(1);
for zJ for zT E zS.e=read(1);m=read zq
for(zi 1;i<=m zL){I u=read(),v=read zq V zE.suc.qb(v);V[v].a1.qb(u);}I cnt zm;
for zJ{zX l=read zq zX r=read()zj(!(cnt za=(I)zX a1 zp))aP[nt++]=i;}for(zg<n zL){
zt aP za;zc l zw(zc l,1+(I)b6 zd.qe());
for(I y:zc suc){zM l zw(zM l,zc l+1);b6 zr|=b6 zd;b6 zr zd=qp zj(!--cnt zr)aP[nt++]=y;}}
for(zi n-1;i>=0;--i){zt aP za;z1 zs(z1,n-(I)aI zd.qe());
for(z2){zM r zs(zM r,z1-1);aI zr|=aI zd;aI zr zd=qp;}++dl[z1];}}qv qP(){
if(qq.c<ad.c)ad=qq zj(qq.c<=B){J v=qq.qh()zj(v>af){ah=qp;aj=qq;af=v;}}}
qc dG{qk hj{I u,dX;ll eX;};qk Cut{zG hj>dI[N+2];I e7[N+2],dg[N+2],q[N+2];
static qx I S z5 T=N;qv di(I x,I y,ll az){
dI zd.qb({y,I(dI zr zp),az});dI zr.qb({x,I(dI zd zp)-1,0});}qf bfs(){
qV(e7,0,qF e7);e7[0]=1;q[0]zh I h z5 t=1;qo(h<t){zt q[h++];
for(qd&a:dI zd)if(a.eX>0&&!e7[a.u])e7[a.u]=e7 zd+1,q[t++]=a.u;}F e7[T];}ll push(I x,ll az){
if(x==T)F az ze(I&k=dg zd;k<(I)dI zd zp zf k){hj&a=dI zd zy zj(a.eX>0&&e7[a.u]==e7 zd+1){
ll z=push(a.u,min(az,a.eX))zj(z>0){a.eX-=z;dI[a.u][a.dX].eX+=z;F z;}}}e7 zd zh F 0;}qv fm(){
qo(bfs()){qV(dg,0,qF dg);qo(push(S,1LL<<60)>0){}}}};Cut gf;I c2 zN cT;J pr zm;
qv fo(Z zZ&s){ll O z5 P=0 zf cT;
for(I x:s)O+=zc o,P+=zc p,c2 zd=cT,gf.dI zd.clear()zj(s zp>1){
gf.dI[0].clear zq gf.dI zm.clear()ze(I x:s){ll z=zc p*O-zc o*P;
if(z>0)gf.di(0,x,z);qw if(z<0)gf.di(x,N,-z)ze(z2)if(c2 zr==cT)gf.di(x,y,1LL<<58);}
gf.fm zq zZ a,b ze(I x:s)(gf.e7 zd?a:b).qb(x);
if(!a zD&&!b zD){fo(a);fo(b);F;}}J f=5.*P/(O+5.*P)ze(I x:s)pr zd=f;}
qv fF(){zZ all(n);iota(all zu all zx,1);fo(all);}}qf i0(I l,I r,J qj){
I k=r-l+1 zj(k<2||k>20)zn I id zW,pr[21]={},ok[21]={};I a[21];
for(zg<k zL){zt zv[l+i];a za=x;id zd=1<<i;}for(zg<k zL){
zt a za ze(z2)pr za|=id zr ze(zK<k zV)if(l+j>=zc l&&l+j<=z1)ok zk|=1<<i;}
Z I L=1<<k;qx ll gd=1LL<<61;static ll f[1<<20];static I fQ[1<<20];static qn char cq[1<<20];
fill(f+1,f+L,gd);f[0]zh fQ[0]zQ(I s zh s<L-1 zf s)if(f[s]!=gd){if((s&8191)==0&&zl>qj)zn
I v=ok[__builtin_popcount(s)]&~s;qo(v){zo __builtin_ctz(v);v&=v-1 zj(pr zk&~s)Y;
zB s|(1<<j);ez&h=V[a zk];ll g=f[s]+ll(fQ[s])*h.p zj(g<f zA){f zA=g;fQ zA=fQ[s]+h.o;cq zA=j;}}}
if(f[L-1]==gd)zn I z=L-1 ze(zi r;i>=l;--i){zo cq[z];z^=1<<j;zv za=a zk;}zC}
qv gl(J qj){I gZ z5 l=1 ze(zi 1;i<=n&&zl<qj zL){gZ zw(gZ,V zY.r);
if(gZ==i){i0(l,i,qj);l=i+1;}}qq.qR zq qP zq}qc bO{qQ Bits=bitset<N>;qQ U=uint64_t;
qk Lot{U free[8]{},aJ zh I qi zN qI zN qz z5 a2 z5 qD zh qv open(){qi[0]=1 ze zP{
qi zA=t+1;qI zA=t-1;I q=t>>6;free[q]|=U(1)<<(t&63);aJ|=U(1)<<q;}qI[n+1]=n;}qv put(I x){
I q=x>>6;U ap=free[q]&(~U(0)<<(x&63))zj(!ap){U qt=aJ&(~U(0)<<(q+1))zj(!qt){qz=n+1;F;}
q=qs(qt);ap=free[q];}zo q*64+qs(ap);free[q]^=ap&-ap zj(!free[q])aJ^=U(1)<<q;
qz zw(qz,j)zj(j<=a2){--qD zj(j==a2)a2=qI zk;}qi[qI zk]=qi zk;qI[qi zk]=qI zk;}
I qu(I d){if(d<=0)F 1;qo(qD<d)++qD,a2=qi[a2];qo(qD>d)--qD,a2=qI[a2];
F a2+1;}};Bits bF(Z I*e6,I k){if(k<1||k>n)F{};I l=1,r=n+1-k;Bits hX,a1,dB;
for(zg<k zL){zt e6 za zj(hX zd||a1 zd)F{};l zw(l,zc l-i);r zs(r,z1-i)zj(l>r)F{};
hX.set(x);a1|=b6 zd;dB|=aI zd;}a1&=~hX;dB&=~hX zj((a1&dB).any())F{};I bp zm{},link zm{};
for zJ if(!hX za){if(a1 za)l zw(l,zX l+1)zj(dB za)r zs(r,zX r-k);I d=a1 za?1:zX r;
link za=bp[d];bp[d]=i;}if(l>r)F{};Lot p;p.open zq I m z5 delta zm{}ze(I b=1;b zb b){
for(zo bp[b];j;j=link zk){p.put(dB zk?n+1:V zk.l)zf m;}I h=b-k+1 zj(!m||p.qz<h)Y;
#line 77 "QuotientClosure-short.cpp"
int lo=p.start(h-m),hi=min(b+1,p.high);assert(lo>=1&&lo<=hi);++delta[lo];--delta[hi+1];}Bits ans;
for(zB 1,v zh t<=r zf t){v+=delta zA zj(!v&&t>=l)ans.set(t);}F ans;}}qc hn{qx I K=20;
qQ U=qn;I left zN right zN cP zm zN c5 zm[K],fe zm[K],ay zN cZ zm;
ll au,eH,iC;I width;qf f1(J qj){for zJ{if(!(i&31)&&zl>qj)zn
qd bF=bO::bF(&i,1)zj(bF.none())zn I a=1,b=n;qo(!bF[a])++a;
qo(!bF[b])--b;left za=a;right za=b;}fill(dl,dl+n+1,0)ze zJ{
zX l=left za;zX r=right za zf dl[right za];}zC}ll d8[K][2][1024];
qg ll at(I s,I c,I j){F cP[c5[s][c]][c5[s]zk];}qf bk(J qj){width zh
I id zW,qS zW,qU zh fill(ay,ay+n+1,0);fill(cZ,cZ+n+1,0)ze zP{
for zO if(zc l==t){I h=__builtin_ctz(~U(qU))zj(h==K){width=K+1;zn}
width zw(width,h+1);id zd=h;qU|=1<<h ze(zo t;j<=z1 zV)c5 zk[h]=x;cZ[z1]|=1<<h;}
ay zA=qU;qU^=cZ zA;}if(zl>qj||!width)zn ll lower=dF ze zJ for(zo 1;j<i zV){
I u=zX o*V zk.p,v=V zk.o*zX p;I aj=(aI zS||zX r<=V zk.l)?u:(aI zk za||V zk.r<=zX l)?v:min(u,v);
lower+=aj;cP zS zw(0,u-aj);cP zk za zw(0,v-aj);}if(lower>B)zn
Z I qr=1<<width,ap=width/2,lo=1<<ap,hi=qr>>ap;I cv[K+1]={},bl z5 fI zh
zZ key(qr)ze(zK<qr zV)key zk=cv[__builtin_popcount(j)]++ze zP{
fI+=__builtin_popcount(cZ zA);qS zA=bl;bl+=cv[t-fI];}if(zl>qj)zn
qx ll gd=1LL<<61;zG qn char>dO(bl);
zG ll>as[]={zG ll>(qr,gd),zG ll>(qr,gd)};zZ aJ[2];
as[0][0]=lower;aJ[0].qb(0)ze zP{if(zl>qj)zn
I a=(t-1)&1,b=1-a;aJ[b].clear zq ll constant[K]ze(I h zh h<width zf h)if(ay zA>>h&1){zt c5 zA[h],q zh
for(z2)if(zM r>=t)q|=1<<id zr;fe zA[h]=q;ll z zQ zT if(V zk.r>=t)z+=cP zd zk;
constant[h]=z ze(zo 1;j<lo zV)d8[h][0]zk=d8[h][0][j&(j-1)]+at(t,h,__builtin_ctz(j));
for(zo 1;j<hi zV)d8[h][1]zk=d8[h][1][j&(j-1)]+at(t,h,ap+__builtin_ctz(j));}for(I s:aJ[a]){
if(!(++au&8191)&&zl>qj)zn ll qh=as[a][s];as[a][s]=gd;
I ag=ay zA&~s,cN=ag&cZ zA zj(cN){if(cN&(cN-1))Y;ag=cN;}qo(ag){
I h=__builtin_ctz(ag);ag&=ag-1 zj(fe zA[h]&~s)Y;I qi=(s|(1<<h))&~cZ zA zf eH;
ll v=qh+constant[h]-d8[h][0][s&(lo-1)]-d8[h][1][s>>ap]zj(v>B){++iC;Y;}if(v>=as[b][qi])Y;
if(as[b][qi]==gd)aJ[b].qb(qi);as[b][qi]=v;dO[qS zA+key[qi]]=h;}}
if(aJ[b]zD)zn}ak q=qq;I s zQ(zi n;i;--i){I h=dO[qS za+key[s]];
q zR=c5 za[h];s=(s|cZ za)^(1<<h);}q.qR()zj(s||q.c!=as[n&1][0]||q.c>B)zn I qD zW;
for zJ{zt q zR zj(!x||x>n||qD zd||zc l>i||z1<i)zn
for(z2)if(!qD zr)zn qD zd=i;}qq=q;qP zq zC}qv aD(J qj){
if(!f1(qj))F;qq=ad;gl(qj)zj(!ah)bk(qj);}}J a9 zm;
qv construct(J cw,qf iso=X){I cnt zN rem zW;J iq zm;ll O zN P zm ze(zi n-1;i>=0;--i){
zt aP za;O zd=zc o;P zd=zc p;cnt zd=zc a1 zp;qd&s=zc suc;
if(s zp>1)sort(s zu s zx,[&](I i,I j){F O za*P zk<O zk*P za;});
for(I y:s)if(zM a1 zp==1&&O zd*P zr>O zr*P zd){O zd+=O zr;P zd+=P zr;}
a9 zd=iq zd=5.*P zd/(O zd+5.*P zd)+cw*(ft()-.5)zj(iso)iq zd=dG::pr zd+cw*(ft()-.5);rem zd=dl zd;}
for zP{I av=t,q zh qo(av<n&&(q+=rem[av])<av-t+1)++av;J key=-1.e80;I x zh
for zT if(!cnt zk&&V zk.l<=t&&V zk.r<=av&&iq zk>key){x=j;key=iq zk;}
#line 118 "QuotientClosure-short.cpp"
assert(x);cur.a[t]=x;cnt[x]=-1;--rem[V[x].r];for(int y:V[x].suc)--cnt[y];}cur.assess(); retain();}
I ix zN po zN pp zN bx zN ba zm;I sl zN sr zm;bU cK zm;I gm zm;qg I le(I x){
I v=bx zd zj(v)F v;v=zc l ze(z2)v zw(v,ix zr+1);F bx zd=v;}qg I ri(I x){
I v=ba zd zj(v)F v;v=z1 ze(I y:zc suc)v zs(v,ix zr-1);F ba zd=v;}
qg qv bB(I l,I r,qf qH=X){I*a=zv ze(zi l;i<=r zL){
zt a za;ez&h=V zd;ix zd=i;po za=po[i-1]+h.o;pp za=pp[i-1]+h.p;sl za=i-h.l;sr za=h.r-i;cK[i-1]=E[a[i-1]]zd;
if(!qH){for(I u:h.a1)ba zE zQ(I u:h.suc)bx zE zh}}cK[r]=E[a[r]][a[r+1]];}qv qH(){
qV(bx,0,qF bx);qV(ba,0,qF ba);bB(1,n,qp);}
qg qf shift(I b,I c,I d){if(!d)zC I*z=d>0?sr:sl;I h=abs(d);
for(zo b+1;j<=c zV)if(z zk<h)zn zC}qg qf jd(I a,I b,I d){
if(b==a+1)F ri(zv[b])>=d ze(zi b;i>a;--i){if(sr za<d-b)zn
for(I j:V zY.suc)if(ix zk>b&&ix zk<=d)zn}zC}qg qf dX(I a,I c,I d){
if(c+1==d)F le(zv[d])<=a+1 ze(zi c+1;i<=d zL){if(sl za<c-a)zn
for(I j:V zY.a1)if(ix zk>a&&ix zk<=c)zn}zC}qk cB{I a,b,c,d;ll dc;bU dx;
qg qf ok()Z{if(b==c){if(b-a<=d-c)F jd(a,b,d)&&shift(c,d,a-b);F dX(a,c,d)&&shift(a,b,d-c);}
F jd(a,b,d)&&dX(a,c,d)&&shift(b,c,d-c-(b-a));}qg qv gM(){I*p=zv zj(b==c){
dx=E[p[a]][p[b+1]]+E[p[b]][p[d+1]]+E[p[d]][p[a+1]]-cK[a]-cK[b]-cK[d];
dc=ll(po[d]-po[b])*(pp[b]-pp[a])-ll(po[b]-po[a])*(pp[d]-pp[b]);}qw{
dx=E[p[a]][p[c+1]]+E[p[d]][p[b+1]]+E[p[c]][p[a+1]]+E[p[b]][p[d+1]]-cK[a]-cK[b]-cK[c]-cK[d];
dc=ll(po[d]-po[b])*(pp[b]-pp[a])-ll(po[b]-po[a])*(pp[d]-pp[b])
+ll(po[d]-po[c])*(pp[c]-pp[b])-ll(po[c]-po[b])*(pp[d]-pp[c]);}}qg qv apply(){I*p=zv;zt b-a,y=c-b,z=d-c;
if(!y){if(x<=z){qN(gm,p+a+1,x*4);memmove(p+a+1,p+b+1,z*4);qN(p+a+z+1,gm,x*4);}
qw{qN(gm,p+b+1,z*4);memmove(p+a+z+1,p+a+1,x*4);qN(p+a+1,gm,z*4);}}qw if(x==z){
for(zi 1;i<=x zL)swap(p[a+i],p[c+i]);}qw{
qN(gm,p+a+1,x*4);qN(gm+x,p+c+1,z*4);memmove(p+a+z+1,p+b+1,y*4);
qN(p+a+1,gm+x,z*4);qN(p+c+z-x+1,gm,x*4);}qq.g+=dx.g;qq.e+=dx.e;qq.c+=dc zj(y&&x==z){
I u=po[b],v=pp[b];bB(a+1,b);u=po[b]-u;v=pp[b]-v ze(I k=b+1;k<=c zf k){po zy+=u;pp zy+=v;}bB(c+1,d);
}qw bB(a+1,d);}};J aa=1;I f2 zN he zm zm;qv hR(J ao){J s z5 s2 zh I qe zh
for zJ{qd h=[&](I j){F E zS.g-ao*zF E zS.e;};I t zh
for zT if(i!=j&&!b6 zS&&zX l+1<=V zk.r&&V zk.l<=zX r+1){
if(aI zS&&(aI za&b6 zk).any())Y;he za[t++]=j;s+=h(j);s2+=h(j)*h(j)zf qe;}
sort(he za,he za+t,[&](I x,I y){F h(x)>h(y);});f2 za=t;}
if(qe)aa zw(50.,sqrt(max(0.,s2/qe-(s/qe)*(s/qe))));}qg I cY(I h){zB dY()&7;
if(t<2)F h zj(t<5)F min(h,12)zj(t==5)F min(h,4);F 1+aS(h);}
qg I length(){F 1+__builtin_ctz((dY()&0x3fff)|0x4000);}qg qf fZ(cB&u,I fL){
zi 1+aS(n),x=zv za zj(fL<4){qf iD=dY()&1;I h=iD?ri(x)-i:i-le(x)zj(h<1)zn
zo 1+aS(cY(h))zj(iD){u.a=i-1;u.b=u.c=i;u.d=i+j;}qw{u.a=i-j-1;u.b=u.c=i-1;u.d=i;}if(fL>=2&&j>1){
if(iD)u.c=u.d-1;qw u.b=u.a+1;}}qw if(fL<8){if(i==n)zn zo i+1+aS(cY(n-i));u.a=i-1;u.d=j;
if(fL<6){if(dY()&1)u.c=u.b zs(i+length()-1,j-1);qw u.b=u.c zw(i,j-length());}qw{
I l=length(),r=(dY()&1)?l:length()zj(l+r>j-i+1)zn u.b=u.a+l;u.c=u.d-r;}}qw{
I k=f2 zd zj(!k)zn I v=he zd[aS(min(k,8+aS(48)))];zo ix[v]zj(i+1==j)zn
zB length()zj(i+1<j){if(dY()&1){u.a=i;u.b=u.c=j-1;u.d zs(n,j+t-1);}qw{u.a zw(0,i-t);u.b=u.c=i;u.d=j-1;}}qw{
u.a=j-1;u.d=i;u.b=u.c=(dY()&1)?min(i-1,j+t-1):max(j,i-t);}}zC}ll ii z5 hP z5 cC zh
J gR[65536];qv eB(J qu,J aU,qf as){if(!(aU>qu))F;
J dQ=as?2.5e8:aa*.65;J fs=as?4e4:aa*.038 ze(I hz zh zf hz){
J f=(zl-qu)/(aU-qu)zj(!(f<1.))ql;J T=dQ*pow(fs/dQ,f)ze(I k zh k<4096 zf k){
cB v zf ii zj(!fZ(v,aS(as?8:12))||!v.ok())Y zf hP;v.gM()zj(!as&&qq.c+v.dc>B)Y;
J cX=as?-J(v.dc):v.dx.g-max(qq.g,1000)*(zF v.dx.e+v.dc*bX);
if(cX<0&&cX<T*gR[dY()&65535])Y;v.apply()zf cC;qP()zj(as&&ah)F;}}}
alignas(64)I W zm zN oldW zm;J ao;qc hs{I lo zN hi zN k0 zN delta zm zm;ll y0 zm zm;qv load(){
for(zt 1;x<=n;x++){I a z5 b zh ll z zQ(zi 1;i<=n;i++)if(i!=x){I c=zX o*zc p,d=zc o*zX p;
if(b6 zd za||zX r<=zc l){++a;}qw if(!aI zd za&&z1>zX l){delta zd[b++]=c-d;z+=max(0,d-c);}}
k0 zd=a;lo zd zw(a,zc l-1);hi zd zs(a+b,z1-1);sort(delta zd,delta zd+b);y0 zd[a]=z;
for(I t zh t<b;t++)y0 zd[a+t+1]=y0 zd[a+t]+delta zd zA;}}ll iA(I x,I y){
I a zw(lo zd,lo zr-1),b zs(hi zd,hi zr-1)zj(a>b)F 1LL<<55;qo(a<b){zB(a+b)/2;
if(delta zd[t-k0 zd]+delta zr[t+1-k0 zr]<0)a=t+1;qw b=t;}
I d=aI z4||z1<=zM l?0:max(0,zc o*zM p-zM o*zc p);F max<ll>(d,y0 zd[a]+y0 zr[a+1]-d);}}
I wk zm zm;qv hM(){ao zw(qq.g,1);I u zW,v zW;static qf good zm zm;
for zO for(I t zh t<f2 zd zf t)good zd[he zd zA]=qp;
for(I x zh x zb x)for(I y zh y zb y)W z4=E z4.g-lround(zF ao*E z4.e);hs::load zq
for(zt 1;x<=n;x++)for(zK<f2 zd;j++){I y=he zd zk;
wk z4=lround(min(aa*.47,hs::iA(x,y)*(ao*bX*.22)));W z4-=wk z4;}for(I it zh it<3 zf it){
for zO{I a zN t zQ(I y=1;y zb y)if(good z4)a[t++]=W z4-v zr;
if(t){I h zs(3,(t-1)/5);qC(a,a+h,a+t,greater<I>());u zd=a[h];}}for(I y=1;y zb y){I a zN t zh
for zO if(good z4)a[t++]=W z4-u zd;
if(t){I h zs(3,(t-1)/5);qC(a,a+h,a+t,greater<I>());v zr=a[h];}}}u[0]=-accumulate(v+1,v+n+1,0)/n;
v[0]=-accumulate(u+1,u+n+1,0)/n ze(I x zh x zb x)for(I y zh y zb y)W z4-=u zd+v zr-wk z4;}
alignas(64)float cw[8192];qg J jitter(){uint32_t u=dY(),j=u&4095 zj(j==4095)j=4096+((u>>12)&4095);
F cw zk;}long long eN,d7,imps,aA;I d5[11]zN fN=760,fq=97,iI=1;
#define Ck(a) oldW[p[a]]
qv e5(){for(I h zh h<=10 zf h)for zO d5[h]zd=h==10?n:min(n,2+I(fN*(.22+h*.17)/x));}
I dJ=1,fB=645,aG z5 eD=5;J eE=.16,gz=.395;ll eC z5 eF z5 eG zh
qk Arm{I floor zN qi zN hd zN ok zm;}fC,gA;qc bW{I dz=7,qG=99,capacity=3;
J bN=.85,cM=.10,dw=0.,bc=.95;ll eQ,fi,iM,iB,fT;qk ho{
I qe z5 x[3],y[3];I dg(zo 0)Z{F j>=qe?-1:ix[x zk];}
I ds(zo 0)Z{F j>=qe?0:max(0,-W[x zk][y zk]);}J gX()Z{
qd v=[&](I i){F qT(ds(i)-cM*aa,0.,bc*aa);};F bN*v(0);}
qf apply(Z cB&q,I&p){I*a=zv;I r[7],m z5 qI=-1;qd key=[&](I j){F oldW[a zk];};
for(zg<qe zL){I z=ix[x za]zj(a[z+1]==y za){++iM;r[m++]=z zj(qI<0)qI=z;}qw++iB;}
qf be=qI>=0&&key(qI)+dw*aa<min(0,key(p))zj(be){++fi;p=qI;}
r[m++]=q.a;r[m++]=q.d;r[m++]=q.a+q.d-q.b zj(q.b!=q.c)r[m++]=q.a+q.d-q.c;qe zQ(zg<m zL){
I z=r za,v=key(z)zj(z==p||v>=-cM*aa)Y;zo qe zj(j==capacity&&oldW[x[j-1]]<=v)Y;
if(j==capacity)--j;qw++qe;qo(j&&oldW[x[j-1]]>v){x zk=x[j-1];y zk=y[j-1];--j;}x zk=a[z];y zk=a[z+1]zf eQ;
}F be;}};}qc ab{qx I S=1<<23;I aL,h1[2]={51,51},bt[2];
J g6[2]={.30,.08};qg I code(I x){F(S/2-x)>>23;}qg I i7(I i){F i!=aL;}
qg I hQ(I&a,I&b,I&c,I&d,I m){I r=code(m),ay=i7(r)zj(!bt[ay])F-1;
if(m==a)a+=r*S;qw if(m==b)b+=r*S;qw if(m==c)c+=r*S;qw d+=r*S;F ay;}qk bQ{I*where,qy;};
qk hk{bQ a[512];I qU zh qv c2(I&x,I d){a[qU++]={&x,x};x+=d;}qv il(I b=0){
qo(qU>b){qd[p,v]=a[--qU];*p=v;}}qv dB(I&x){if(x<-S/2){I r=code(x),k=i7(r);
c2(x,r*S);c2(bt zy,-1);}}};}qk eA{I f[3],g[3],gU;J bw=0.,bv=0.,df,az;qf ar;
qv bA(Z bW::ho&wait,qf i4,I k=0){
gU=wait.qe ze(zg<3 zL){f za=wait.dg(i);g za zs(250000,wait.ds(i));}
ar=(bW::dz&2)&&(bW::qG<0?gU||k<-1-bW::qG:k<bW::qG);bv=i4?bW::bN:0.;
df=bW::cM*aa;az=bW::bc*aa;
bw=beta*max(g[0]+bv*qT(g[1]-df,0.,az),bv*az)+.01;}
qg J di(I a,I b,I c,I d,I x,I y,I z,zB 0){I qI[2]={},s zQ(zg<gU&&s<2 zL){
I h=f za zj(h!=a&&h!=b&&h!=c&&h!=d)qI[s++]=g za;}zo min(x,y),k zs(z,t),l zw(j,k),m zs(max(x,y),max(z,t));
I jf=qT(-min(j,k),0,250000),i4=qT(-min(l,m),0,250000);I p zw({i4,min(qI[0],jf),qI[1]});
F beta*(max(0,qI[0]-jf)+bv*qT(p-df,0.,az));}I ac;J beta,eu,dN;
J an,qL;cB qO,bm;I qi,aF;qg qv gg(J h,I a,I b,I c,I d,I nx){
if(h>an){qL=an;bm=qO;aF=qi;an=h;qO.a=a;qO.b=b;qO.c=c;qO.d=d;qi=nx;}qw{
qL=h;bm.a=a;bm.b=b;bm.c=c;bm.d=d;aF=nx;}}
template<qf reverse>qg qv bb(I a,I b,I d){++aA;I*p=zv;
zt W[p[a]][p[b+1]],y=W[p[b]][p[d+1]],z=W[p[d]][p[a+1]];I qJ zs(x,min(y,z)),aM=-1 zj(qJ<-zH S/2){
I i5 zh aM=zH hQ(x,y,z,i5,qJ);qJ zs(x,min(y,z))zj(aM<0||qJ<-zH S/2)F;}
ll dc=ll(po[d]-po[b])*(pp[b]-pp[a])-ll(po[b]-po[a])*(pp[d]-pp[b])zj(qq.c+dc>B)F;
J h=x+y+z-Ck(a)-Ck(b)-Ck(d)-beta*max(-250000,min(0,qJ))-dN*dc+eu*jitter zq
if(aM>=0)h-=zH g6[aM]*aa zj(ar&&h>qL-bw)h+=di(a,b,b,d,x,y,z);
if(h>qL)gg(h,a,b,b,d,qJ==x?a:qJ==y?d:a+d-b);}template<qf reverse>qg qv eP(I i,I j){
++aA;I*p=zv;zt W[p[i-1]][p zk],y=W[p zk][p[i+1]];I z=W[p[j-1]][p za],t=W[p za][p[j+1]];
I qJ zs(min(x,y),min(z,t)),aM=-1 zj(qJ<-zH S/2){aM=zH hQ(x,y,z,t,qJ);
qJ zs(min(x,y),min(z,t))zj(aM<0||qJ<-zH S/2)F;}
ll dc=ll(po zk-po za)*(pp za-pp[i-1])-ll(po za-po[i-1])*(pp zk-pp za)
+ll(po zk-po[j-1])*(pp[j-1]-pp za)-ll(po[j-1]-po za)*(pp zk-pp[j-1])zj(qq.c+dc>B)F;
J h=x+y+z+t-Ck(i-1)-Ck(i)-Ck(j-1)-Ck(j)-beta*max(-250000,min(0,qJ))-dN*dc+eu*jitter zq
if(aM>=0)h-=zH g6[aM]*aa zj(ar&&h>qL-bw)h+=di(i-1,i,j-1,j,x,y,z,t);
if(h>qL)gg(h,i-1,i,j-1,j,qJ==x?i-1:qJ==y?i:qJ==z?j-1:j);}
template<I bM>qg I gc(Arm&f,Z I*av,I ie){
Z zt bM>0?ac:n-ac,qM=n-x;I*p=zv;I h3 zN eK zN cz zN in zm;I gn=n,gO=n,hd=n;
for(zB 1;t<=qM zf t){zi x+t,j=bM>0?i:n+1-i;I a=bM>0?i:n-i,b=ac;
I g4=bM>0?W[p[b]][p[a+1]]:W[p[a]][p[b+1]];I bp=bM>0?W[p[a]][p[b+1]]:W[p[b]][p[a+1]];
f.ok zA=g4-(oldW[p[a]]/2)>=ie;in zA=bp-(oldW[p[a]]/2)>=ie;I left=bM>0?sl zk:sr zk,right=bM>0?sr zk:sl zk;
h3 zA=gn zs(gn,right);f.floor zA=gO zs(gO,left);I z=left ze(I y:(bM>0?V[p zk].a1:V[p zk].suc)){
I s=(bM>0?ix zr:n+1-ix zr)-x zj(s>0)z zs(z,s-1);qw if(bM<0)hd zs(hd,-s);}eK zA=z;
if(bM<0)f.hd zA zs(hd,gO);}I aP z5 ic=qM+1,qi=qM+1,qe zh I cc zm ze(zB qM;t>=1;--t){
f.qi zA=qi zj(f.ok zA)qi=t;cc zA=ic zj(in zA)ic=t;}f.qi[0]=qi ze(zB qM-1;t>=1;--t){
if(eK[t+1]<t)cz[aP++]=t+1;qo(aP&&eK[cz[aP-1]]>=t)--aP;
I qj zs(t+min(h3 zA,av zA),aP?cz[aP-1]-1:qM);qe+=qj-t zj(f.ok zA){
if(bM>0)for(I u=t+1;u<=qj zf u)bb<X>(ac,ac+t,ac+u);
qw for(I u=t+1;u<=qj zf u)bb<qp>(ac-u,ac-t,ac);}qw{
if(bM>0)for(I u=cc zA;u<=qj;u=cc zE)bb<X>(ac,ac+t,ac+u);
qw for(I u=cc zA;u<=qj;u=cc zE)bb<qp>(ac-u,ac-t,ac);}}F qe;}
qg qv eV(Z I*av){I ie=I(-aa*(eE+ft()*(gz-eE)));
++eC;ll qy=aA;I qe=gc<1>(fC,av,ie);qe+=gc<-1>(gA,av,ie);I az=n-ac;
for(zB 1;t<=ac zf t){az zs(az,gA.hd zA);qo(az&&fC.floor[az]<t)--az zj(!az)ql;
I qj zs(av zA,az);qe+=qj zj(gA.ok zA){for(I u=1;u<=qj zf u)bb<X>(ac-t,ac,ac+u);}
qw for(I u=fC.qi[0];u<=qj;u=fC.qi zE)bb<X>(ac-t,ac,ac+u);}
aG=(aG*15+qe)/16;eF+=aA-qy;eG+=qe;}qv scan(){qL=an=-1e100;
Z I*av=d5[aS(1000)<iI?10:aS(10)];Z zt ac;I*p=zv zj(aS(100)<fq){
for(zi max(1,x);i<=min(x+1,n)zL){I l=le(p za),r=ri(p za)ze(zo l;j<=r zV){
if(j<i-1){if(ri(p zk)<i)Y;eP<qp>(j,i);}if(j>i+1){if(le(p zk)>i)Y;eP<X>(i,j);}}}}
if(dJ==2||(dJ&&aG>=fB&&aS(100)>=eD)){eV(av);F;}ll cq=aA;I az=n;
for(I b=x+1;b<n zf b){az zs(az,sr[b])zj(!az)ql;I qj zs(b+min(az,av[b-x]),n);
if(le(p[b+1])>x+1)Y;bb<X>(x,b,b+1)ze(I d=b+2;d<=qj zf d){if(sl[d]<b-x)ql;qf bad=X;
for(I j:V[p[d]].a1)if(ix zk>x&&ix zk<=b){bad=qp;ql;}if(bad)ql;bb<X>(x,b,d);}}az=n;
for(I b=x-1;b>0;--b){az zs(az,sl[b+1])zj(!az)ql;I beg zw(b-min(az,av[x-b]),0)zj(ri(p[b])<x)Y;
bb<qp>(b-1,b,x)ze(I a=b-2;a>=beg;--a){if(sr[a+1]<x-b)ql;qf bad=X;
for(I j:V[p[a+1]].suc)if(ix zk>b&&ix zk<=x){bad=qp;ql;}if(bad)ql;bb<qp>(a,b,x);}}az=n;
for(I a=x-1;a>=0;--a){az zs(az,sr[a+1])ze(I j:V[p[a+1]].suc)if(ix zk>x)az zs(az,ix zk-x-1)zj(!az)ql;
I qj zs(n,x+min(az,av[x-a]))ze(I d=x+1;d<=qj zf d){if(sl[d]<x-a)ql;bb<X>(a,x,d);}}
aG=(15*aG+I(aA-cq))/16;}};I cm=36,eo=9,da=6;
ll eh z5 eg z5 dq zh I br=3,dC=100;ll h4,h2,g0,rok;
template<I D>qf bu(eA&f,Z cB*aD=nullptr){Z zt D>0?f.ac:n-f.ac;I*p=zv;
qd ay=[](I i){F D>0?i:n+1-i;};qd node=[&](I i){F p[ay(i)];};
qd ao=[&](I i,I j){F D>0?W[p za][p[j+1]]:W[p[n-j]][p[n-i+1]];};
qd rm=[](I i){F D>0?sr za:sl[n+1-i];};qd lm=[](I i){F D>0?sl za:sr[n+1-i];};
qk hl{I a,c,v,w;J key;};hl dv[10];I qe zh qd aP=[&](I a,I c){if(!rm(a+1))F;
if(D>0?le(p[c+1])>a+1:ri(p[n-c])<n-a)F;I v=ao(a,c),w=ao(c,a)zj(aD){I qJ zs(v,w);
if(qJ>=-zH S/2||zH code(qJ)!=zH aL||!zH bt[0])F;
qJ==v?v+=zH aL*zH S:w+=zH aL*zH S zj(min(v,w)<-zH S/2)F;
dv[qe++]={a,c,v,w,0.};F;}if(min(v,w)<-zH S/2)F;
J key=v+w-ao(a,a)-ao(c,c)-f.beta*min(0,min(v,w))*.83+f.eu*jitter zq
if(qe==da&&key<=dv[qe-1].key)F;I dP=qe<da?qe++:qe-1;
qo(dP&&dv[dP-1].key<key){dv[dP]=dv[dP-1];--dP;}dv[dP]={a,c,v,w,key};}zj(aD){++h4;
I h[]={aD->a,aD->a+aD->d-aD->b,aD->d}ze(zK<3 zV)for(I k=j+1;k<3 zf k){
I a=D>0?h zk:n-h zy,c=D>0?h zy:n-h zk zj((br==3||x==a||x==c)&&c>=a+2&&c<n)aP(a,c);}}qw if(x<n){
for(I c=x+2;c<n zf c)aP(x,c)ze(I a zh a<x-1 zf a)aP(a,x);}I ml zN mr zm;qf ha=X ze(I u zh u<qe zf u){
++eg;qd[a,c,v,w,ignore]=dv zE;I iQ=c-a,g8=a,hi=c ze(I d=c+1;d<=min(n,c+cm)zf d){
if(lm(d)<iQ)ql;qf bad=X zj(d>c+1)for(I y:(D>0?V[node(d)].a1:V[node(d)].suc)){
zB ay(ix zr)zj(t>a&&t<=c){bad=qp;ql;}}if(bad)ql;hi=d;}if(hi==c)Y;ml[c]=mr[c]=n;
for(zi c-1;i>a;--i){ml za zs(ml[i+1],lm(i+1));mr za zs(mr[i+1],rm(i+1));}I du=n;
I ox=D>0?po[c]-po[a]:po[n-a]-po[n-c];I px=D>0?pp[c]-pp[a]:pp[n-a]-pp[n-c];
for(I b=a+1;b<=min(c-1,a+cm)zf b){du zs(du,rm(b))zj(!du)ql;
for(I y:(D>0?V[node(b)].suc:V[node(b)].a1)){zB ay(ix zr)zj(t<=c)g8 zw(g8,t);}if(g8>b)Y;
I qj zs({hi,b+du,b+iQ+mr[b]})ze(I d zw(c+1,b+iQ-ml[b]);d<=qj zf d){if(b==a+1&&d==c+1)Y;
++dq;g0+=aD!=nullptr;I oy=D>0?po[d]-po[b]:po[n-b]-po[n-d];I py=D>0?pp[d]-pp[b]:pp[n-b]-pp[n-d];
ll dc=D*(ll(px)*oy-ll(ox)*py)zj(qq.c+dc>B)Y;I m=ao(b,d),t=ao(d,b);
I qJ zs(min(v,w),min(m,t))zj(qJ<-zH S/2)Y;
J z=v+w+m+t-ao(a,a)-ao(b,b)-ao(c,c)-ao(d,d)-f.dN*dc-f.beta*max(-250000,min(qJ,0))+f.eu*jitter zq
if(aD){++rok;z-=zH g6[0]*aa;}
if(f.ar&&z>f.an-f.bw)z+=D>0?f.di(a,b,c,d,v,w,m,t):f.di(n-d,n-c,n-b,n-a,v,w,m,t)zj(z>f.an){
f.bm=f.qO;f.aF=f.qi;f.qL=f.an;f.an=z;ha=qp;
if(D>0){f.qO.a=a;f.qO.b=b;f.qO.c=c;f.qO.d=d;}qw{f.qO.a=n-d;f.qO.b=n-c;f.qO.c=n-b;f.qO.d=n-a;}
I where=qJ==v?a:qJ==w?a+d-b:qJ==m?d:a+d-c;f.qi=D>0?where:n-where;}}}}if(aD&&ha)++h2;F ha;}
qc b3{J out zN in zN err zh ll fW z5 er zh qk iv{I x,y,w;J qh;};
iv e9[128];I qe z5 hG=2100,qM zh I fh zm zN i9=1;J ir=.039,aB=.1,ds=.25,gj=.03;
qv init(){for z3 qN(fh za,W za,qF W za);}qv sample(I k,J qh){
zt zv zy,y=zv[k+1];e9[qe++]={x,y,fh z4,qh};}qv cH(qf ev){
J bn=e9[qe-1].qh ze(zi qe-1;i>=0;--i){qd[x,y,w,qh]=e9 za zj(i+1<qe||!ev){
J gap=(bn-qh)*ao;J c0=(-w+out zd+in zr)zj(c0>aB*aa){
J e=qT(gap-c0,-aa,aa)zf fW;err+=abs(e);
out zd=qT((1.-ir*gj)*out zd+ir*e,-ds*aa,ds*aa);
in zr=qT((1.-ir*gj)*in zr+ir*e,-ds*aa,ds*aa);}}bn zw(bn,qh);}qe zh}
qv sync(){if(d7-qM<hG)F zf er;qM=d7;
I x zN y zm ze z3 x za=I(out za),y za=I(in za);
for z3 for(zK zb j)W zS=fh zS-x za-y zk;
I*p=zv ze z3 oldW[p za]=W[p za][p[i+1]];}}qc dh{
qx I gt=4096,hp=gt*4,gv=8192;qQ U=uint64_t;qk bJ{U a[8]{};
qv set(I i){a[i>>6]|=U(1)<<(i&63);}qv gK(I i){a[i>>6]&=~(U(1)<<(i&63));}
qf cd(I i)Z{F(a[i>>6]>>(i&63))&1;}qf aQ(Z bJ&b)Z{
U v zQ(zK<8 zV)v|=a zk&b.a zk;F v!=0;}};qk aV{bJ am,aO;U a1[16],qK;I d,bp,gy;
qf dj;};qk ey{ll dc;J val;float qD;I qI,hK,k,qi;};aV GA[gt],GB[gt];
ey cf[hp],aJ[gt];I dT zm[gt],ay[gv],bj,a5;bJ bh zN qE zN iF zN b7 zm;
I fY zm zN cnt zm;U bT zN op zN table[64][256];
J w zm zN hy zN cL,gG,gP=-1.25,eZ=-.22,gamma=-.11,hZ=-.016;qf dX;
I bs=7,fn zh J a6 z5 fK=89;J qU=0.,iO=.862;
I cp=640,cg=120,av=12,fg=1;qg I rk(I x){F dX&&x?n+1-x:x;}
ll g7 z5 gQ z5 h6 z5 f0 z5 ei z5 g9 zh J cR,bo;ak aR;
I hb zN gi zN hY zN fX zm;qf dd=X;J ck=.285,shift=0.,gC zm;qv aF(){shift=0.;
for zP{zt aR.a[rk(t)],k=rk(ix zd);hb zA=k;gi zy=t;hY zy=hb[t-1];fX[hb[t-1]]=k;}
fX[hb[n]]zQ z3{J v zw(cL,w za[fX za]);gC za=v;shift+=ck*(v-hy za);}}
qg J dr(I k,Z bJ&r){zt fX zy;J a=k==n||r.cd(k+1)?hy zy:cL;
J b=!x||r.cd(x)?gC zy:cL;F a+ck*(b-a);}qg I f9(Z aV&z,I t,I k){
F z.gy+z.am.cd(hb zA)-(gi zy<=t);}qv bA(){I*p=zv;
aV&bC=GA[0];bC={};bC.dj=qp;bC.bp zh aJ[0]={0,0.,0.f,0,0,0,-1};a5=1;
J q=zF max(qq.g,1);gG zw(qq.g,1)*bX;cL=0.;U x=1399123439 ze z3{
qE za={};iF za={};bh za={};b7 za={};cnt za zh I u=p[rk(i)];
op za=dX?(U(V zE.o)<<32)+V zE.p:(U(V zE.p)<<32)+V zE.o;x^=x<<13;x^=x>>7;x^=x<<17;bT za=x ze(zK zb j){
I v=p[rk(j)];I r=dX?E[v]zE.e:E zE[v].e;w zS=(dX?W[v]zE:W zE[v])+lround(zF ao*r)-q*r;
if(w zS>=aa*gP||j==i+1)b7 za.set(j);}hy za=w za[i==n?0:i+1];cL+=hy za;}
cL=cL/(n+1)+eZ*aa;aF()ze zJ{I u=p[rk(i)];Z ez&h=V zE;
iF[dX?n+1-h.l:h.r]zz qE[max(dX?n+1-h.r:h.l,i-cg)]zz Z qd&fe=dX?h.suc:h.a1;
if(fe zD)bC.aO.set(i)ze(I v:fe){
zo rk(ix[v])zj(!bh za.cd(j)){bh za.set(j);fY zk[cnt zk++]=i;}}bC.am zz bC.qK^=bT za;}
aJ[0].val=shift-dr(0,bC.am)ze(zB 2;t zb t)for(I q zh q<8 zf q)qE zA.a[q]|=qE[t-1].a[q];
U bl zQ zT{if(!(j&31))bC.a1[j/32]=bl;bl+=op zk;}
for(zK<=n/8 zV)for(I k=1;k<256 zf k){zi j*8+__builtin_ctz(k);table zk zy=table zk[k&(k-1)]+(i<=n?op za:0);}
}qg U qy(Z aV&g,I k){zi k>>5,b=i*4;qn r=qn(g.am.a[k>>6]>>(i%2*32))&((1u<<(k&31))-1);
F g.a1 za+table[b][r&255]+table[b+1][(r>>8)&255]+table[b+2][(r>>16)&255]+table[b+3][r>>24];}qc gu{
J ck=.41,az=1.25;float bn zm zm;qv init(){for zJ{
zt zv[rk(i)],r=dX?n+1-zc l:z1;ll aj zQ(zB n;t>=i;--t){if(t<r&&!bh[t+1].cd(i)){
aj+=ll(I(op za))*I(op[t+1]>>32)-ll(I(op za>>32))*I(op[t+1]);aj zw(aj,0LL);}qw aj zh
bn zA za=float(ck*min(az*aa,gG*aj));}}}qg J fp(Z aV&g,I t,I first){
if(first>t)F 0.;J q=0. ze(zi first>>6;i<=(t>>6)zL){
U ap=g.am zR zj(i==t>>6)ap&=~U(0)>>(63-(t&63));
qo(ap){q+=bn zA[64*i+qs(ap)];ap&=ap-1;}}F q;}}qg float ij(){
if(bj<=cp)F-1e30f;
qC(cf,cf+cp,cf+bj,[](Z ey&a,Z ey&b){F a.qD>b.qD;});bj=cp;
F cf[cp].qD;}qf optimize(J qj){J aE=af;bA zq gu::init zq aV*ar=GA,*qi=GB;
for zP{if(zl zI)zn bj zh float de=-1e30f ze(I g zh g<a5 zf g){
if(!(g&255)&&zl zI)zn aV&z=ar[g]zf h6;I f z5 al zQ(zg<8 zL){
U ap=z.am zR zj(!f&&ap)f=i*64+qs(ap);U d=ap&iF zA zR zj(d){
if(al||(d&(d-1))){al=-1;ql;}al=i*64+qs(d);}}if(al<0)Y;
if(t-f>cg){if(al&&al!=f)Y;al=f;}J iG=gu::fp(z,t,f);
I d=z.d+z.am.cd(t);qd di=[&](I k){++g7;I nd=d-(k<=t),bd=f9(z,t,k)zj(min(nd,bd)>av)F;
U a=qy(z,k);ll cX=ll(I(op zy))*I(a>>32)-ll(I(a))*I(op zy>>32);J val=-1e100;I iY=-1;
for(I h=z.bp;h>=0;h=aJ[h].qi){++gQ;J r=aJ[h].val+w[aJ[h].k]zy zj(r>val)val=r,iY=h;}
val-=gG*cX zj(z.am.cd(k-1))val+=(1.-ck)*(cL-hy[k-1]);
I b=hY zy zj(z.am.cd(b))val+=ck*(cL-gC[b])zj(t==n)val+=w zy[0]-dr(k,z.am);
J jc=dd?nd+ck*(bd-nd):J(min(nd,bd));
float a9=val+iG-(k<=t?gu::bn zA zy:0.f)+aa*jc*(gamma+hZ*jc);
if(fg&&((k==t&&z.dj)||(k==hb zA&&!z.gy)))a9=1e30f zj(a9<de)F;
cf[bj++]={aJ[iY].dc+cX,val,a9,iY,g,k,nd}zj(bj==hp)de=ij zq}zj(al){
if(z.aO.cd(al)&&qE zA.cd(al))di(al);}qw{for(zg<8 zL){
U ap=z.aO zR&qE zA zR zj(!ap)Y zj(gP>-9.){U gD zh
for(I h=z.bp;h>=0;h=aJ[h].qi)gD|=b7[aJ[h].k]zR zj(i==f/64)gD|=U(1)<<(f&63);ap&=gD;}
qo(ap){I k=i*64+qs(ap);ap&=ap-1;di(k);}}}}if(!bj)zn ij zq f0+=bj;
if(t==n)ql;qV(ay,0,qF ay);a5 zQ(I h zh h<bj zf h){qd u=cf[h];I k=u.k;
dT zA[h]=(u.qI<<9)+k;Z aV&z=ar[u.hK];bJ r=z.am;r.gK(k);
U qK=z.qK^bT zy;I dP=qK&(gv-1);qo(ay[dP]){qd&aE=qi[ay[dP]-1];
if(aE.qK==qK&&!memcmp(&aE.am,&r,qF r))ql;dP=(dP+1)&(gv-1);}if(!ay[dP]){
aV&y=qi[a5];ay[dP]=++a5;y=z;y.qK=qK;y.am=r;y.gy=f9(z,t,k);
y.d=u.qi;y.bp=-1;y.dj=!y.d;y.aO.gK(k)ze(zg<cnt zy zL){
I v=fY zy za zj(!r.aQ(bh[v]))y.aO.set(v);}for(zi(k>>5)+1;i<=n/32 zL)y.a1 za-=op zy;}
aV&y=qi[ay[dP]-1];u.qi=y.bp;y.bp=h;u.val-=dr(k,r);aJ[h]=u;}swap(ar,qi);}
++ei;cR=-1e90;I at=-1;
for(zg<bj zL)if(cf za.val>cR&&qq.c+cf za.dc<=B)cR=cf za.val,at=i zj(at<0)zn
ak cA=qq;cA.a[rk(n)]=zv[rk(cf[at].k)];
for(zi n-1,h=cf[at].qI;i;--i){I z=dT za[h];cA.a[rk(i)]=zv[rk(z&511)];h=z>>9;}cA.qR zq
if(cA.qh()>af+1e-14){++g9;aj=cA;af=cA.qh zq
bo+=100.*(exp(af)-exp(aE))/(Q+100000*(n-1));}zC}qf ci=X;qv fD(J ai){
if(!ci&&ai>=.25){aR=aj;ci=qp;}}qv final(J qj){J qm=zl;
if(qm+.004 zI)F;qq=aj;qH zq a6=0. zj(!ci)aR=qq ze zJ{zt zv za;
a6+=min(i-le(x),120)+min(ri(x)-i,120);}a6*=.5/n zj(a6>fK)F;
J aU=qm+(qj-qm)*(a6>53?.55:.92);J gN=sqrt(480./n)*qT(sqrt((aU-qm)/.49),.25,1.1);
I qS=qT(I(cp*gN),64,1800),dy zh J en=0. ze(zg<bs zL){J a=zl,left=aU-a;
if(left<.004||dy>=3)ql;dX=(i+fn)&1;qq=aj;qH zq dd=i>=3;cp=qS zj(i>=2){
cp=qT(I(qS*(.72+ft()*.93)),64,2048);cg=43+aS(137);gP=-.95-.55*ft zq
gamma=-.038-.14*ft zq eZ=-.095-.215*ft zq hZ=-.004-.018*ft zq}if(en>0){if(left<en*74)ql;
cp zs(cp,I(min(3000.,left*.82/en)));}J c2=af zj(!optimize(aU))ql;J d6=(zl-a)/cp;
en=en?.4*en+.6*d6:d6 zj(af>c2+1e-14)dy zh qw++dy;}qU+=zl-qm;}}qc hv{
J qh zN hc;J hA(I t){F qT(.83*qh zA,-.65*aa,.65*aa);}
qv iS(I t,J qi){J y zw(0.,qi)-max(0,-W[zv zA][zv[t+1]]);
J a=qT(y,-2.*aa,2.*aa);hc+=.0017*(a-hc);qh zA+=.116*(a-hc-qh zA);}}qc aq{
I dz=1,fM=5;J dw=.09,hI=.35,f4=.14,g2=.69;ll cO,fV,ha,el;
qk fz{cB a7,other;I bq,qS,qe;J aM,gy;qf ea;
qv reverse(zH hk&dm){dm.il(qS);I a=a7.a,b=a7.b,c=a7.c,d=a7.d;
cB m{a,a+d-c,a+d-b,d,0,{}};m.gM zq m.apply()ze(I i:{a,b,c,d})oldW zY=W zY[zv[i+1]];
--b3::qe;}};}I ek=7;J hL=.275,iL=.067,io=.94;J iK=.47,i1=.59,et=.024,iB=.32;
J fG=1.,iV=.50,im=1.012,ef=2.3,d6=.8;I iE=9,hF=43,fH=40,f3=3;qc ew{
qx I K=4;I aY zN aB zN aK,hf zN target zm zN bL zm;I q,ct[K]zN qr[K];
qf cD(I i){for(I k zh k<bL za zf k){zo target za zy zj(aB zk==aK)Y;
if(!aY zk){aY zk=i;zC}}for(I k zh k<bL za zf k){zo target za zy zj(aB zk==aK)Y;
aB zk=aK zj(cD(aY zk)){aY zk=i;zC}}zn}qf f7(qf){for zJ{
aY za=hf za=bL za zQ(zo i+1;j zb j){
zt zv za,y=zv zk zj(aI z4||z1<=zM l)target za[bL za++]=j;}}
for(zi n;i;--i){++aK;cD(i);}q zQ zJ if(aY za)hf[aY za]=i;qw++q;
if(q>K||q<2)zn q zQ zJ if(!aY za){qr[q]zh
for(zo i;j;j=hf zk)ct[q][++qr[q]]=zv zk zf q;}zC}}
qc hr{qQ fx=qn char;qx J e8=-1e90;qx I az=80000000;
I d[4],x[4]zN ch zN r zN O[4]zN P[4]zN lo[4]zN hi[4]zm;
I f8[4][4]zN qu[4]zN cH[4]zN beg zN L zN H zm;
I ja zm zN aP zm zN aK zm zN fj zN left[4][4]zN right[4][4]zm;qk i6{I r z5 m z5 c zh
unique_ptr<J[]>eM;unique_ptr<I[]>ee;unique_ptr<fx[]>trace;qv reserve(I a,I b,I t){
if(r<a)eM.qH(),eM.qH(new J[r=a])zj(m<b)ee.qH(),ee.qH(new I[m=b]);
if(c<t)trace.qH(),trace.qH(new fx[c=t]);}}dK;J a zm zN b zm zN z zm zN w zm zN co;
I hh,au,h5,qU;qg J gb(I i,I k,I y){
F co*(ll(O za[d za]-O za zy)*zM p-ll(P za[d za]-P za zy)*zM o);}qv h7(I dV){I id[]={0,1,2,3};
for(zg<ew::q zL)for(zK<i zV)if(ew::qr[id za]>ew::qr[id zk])swap(id za,id zk);
for(zg<4 zL){d za=i<ew::q?ew::qr[id za]:0 ze(I u=1;u<=d za zf u){
I y=x za zE=ew::ct[id za]zE;ch zr=i;r zr=u;O za zE=O za[u-1]+zM o;P za zE=P za[u-1]+zM p;}}
for(zg<4 zL){for(I u=1;u<=d za zf u){I y=x za zE;lo za zE zw(zM l,lo za[u-1]+1);
for(zK<4 zV)f8 zS zE=f8 zS[u-1]ze(I p:zM a1)f8 za[ch[p]]zE zw(f8 za[ch[p]]zE,r[p]);}
hi za[d za]=n ze(I u=d za;u;--u)hi za[u-1]zs(V[x za zE].r,hi za zE)-1;}I m zQ zJ{
I y=zv za;fj zr=i zj(ch zr)beg[++m]=i;}beg[m+1]=n+1 ze(zo 1;j<4 zV){I k zQ(I u zh u<=d zk zf u){
if(u>dV)lo zk zE zw(lo zk zE,fj[x zk[u-dV]])zj(u+dV<d zk)hi zk zE zs(hi zk zE,fj[x zk[u+dV+1]]-1);
qo(k<d[0]&&f8[0]zk[k+1]<=u)++k;qu zk zE=f8 zk[0]zE;cH zk zE=k;}}
for(zi 1;i<4 zL)for(zo 1;j<4 zV)if(i!=j){I a z5 b zQ(I u zh u<=d za zf u){
qo(a<=d zk&&(hi zk[a]<lo za zE||a<f8 zS zE))++a;qo(b<d zk&&lo zk[b+1]<=hi za zE&&f8 zk za[b+1]<=u)++b;
left zS zE=a;right zS zE=b;}}I l z5 h zQ(zg<=m zL){qo(h<d[0]&&lo[0][h+1]-h-1<=i)++h;
qo(l<d[0]&&hi[0][l]-l<i)++l;L za zw(l,beg[max(0,i-dV)]-i);H za zs(h,beg[min(m,i+dV)+1]-1-i);}
J g zw(1,qq.g);co=g*bX;qd as=[&](I u,I v){F E zE[v].g-zF g*E zE[v].e;};
for(I v=1;v zb v){J qS=as(x[ch[v]][r[v]-1],v)ze(I u zh u zb u)w zE[v]=as(u,v)-qS;}
for(I u zh u zb u)for(I k zh k<=d[0]zf k){a zE zy=w[x[0]zy]zE;b zE zy=w zE[x[0]zy];z zE zy=gb(0,k,u);}}
qQ D2[[gnu::vector_size(16)]]=J;qQ I2[[gnu::vector_size(16)]]=long long;
qg D2 load(Z J*p){D2 v;qN(&v,p,16);F v;}
qg I2 fS(Z ll*p){I2 v;qN(&v,p,16);F v;}
qg qv store(qv*p,Z qd&v){qN(p,&v,16);}qg D2 mx(D2 x,D2 y){F x>y?x:y;}
J bk(I dV,ak&out,J qj){au=h5=qU=hh zh if(!ew::f7(X)||ew::q>4){hh=2;F e8;}
h7(dV);I K=d[0]+1,A=d[1]+1,B=d[2]+1,C=d[3]+1,sz=B*C*K;dK.reserve(4*sz,A*B*C,min(az,A*sz));
J*eM=dK.eM.get zq I*ee=dK.ee.get zq fx*trace=dK.trace.get zq qV(aK,-1,qF aK);
I v[4]={},c9[]={0,0,C,1}ze(I&u=v[1];u<A zf u)
for(I v2=left[1][2]zE;v2<=right[1][2]zE zf v2){v[2]=v2;
for(I v3 zw(left[1][3]zE,left[2][3][v2]),e zs(right[1][3]zE,right[2][3][v2]);v3<=e zf v3){
if(!(h5++&1023)&&zl zI){hh=1;F e8;}v[3]=v3;I h=u+v2+v3;I l=L[h],p=H[h],id=v2*C+v3;
for(zi 1;i<4 zL){zo v za;l zw(l,max(qu zS,lo zS-h));p zs(p,min(cH zS,hi zS-h));}
if(l>p)Y zj(au+p-l+1>az){hh=3;F e8;}ee[u*B*C+id]=au-l;fx*hV=trace+au;
au+=p-l+1;ll hg zm;qV(hg+l,0,(p-l+1)*qF(ll));J*ga=eM+id*K;
I qM[]={0,x[1]zE,x[2][v2],x[3][v3]}ze(zi 1;i<4 zL){J*bY=ga+i*sz zj(!v za){
fill(bY+l,bY+p+1,e8)zj(!h)bY[0]zh Y;}zo v2-(i==2),k=v3-(i==3);
if(aK zk zy!=u-(i==1)){fill(bY+l,bY+p+1,e8);Y;}I ll zw(l,ja zk zy),rr zs(p,aP zk zy);
if(ll>rr){fill(bY+l,bY+p+1,e8);Y;}fill(bY+l,bY+ll,e8);fill(bY+rr+1,bY+p+1,e8);I y=qM za;J f zh
for(I c=1;c<i zf c)f+=gb(c,v[c],y);J d1=i==1?0:w[qM[1]]zr,d2=i==2?0:w[qM[2]]zr,d3=i==3?0:w[qM[3]]zr;
J*gk=ga-c9 za*K;I k0=ll ze(;k0<rr;k0+=2){I k=k0;
D2 e0=load(gk+k)+load(a zr+k),e1=load(gk+sz+k)+d1,e2=load(gk+2*sz+k)+d2,e3=load(gk+3*sz+k)+d3;
D2 p0=mx(e0,e1),p1=mx(e2,e3),e=mx(p0,p1);I2 s=p1>p0;I2 t=(s&2)|((s?(e3>e2):(e1>e0))&1);store(bY+k,e+load(z zr+k)+f);
store(hg+k,fS(hg+k)|(t<<(i*2)));}for(I k=k0;k<=rr zf k){
J e0=gk zy+a zr zy,e1=gk[sz+k]+d1,e2=gk[2*sz+k]+d2,e3=gk[3*sz+k]+d3;J p0 zw(e0,e1),p1 zw(e2,e3);
zB((p1>p0)<<1)|((e3>e2)&(p1>p0))|((e1>e0)&(p1<=p0));bY zy zw(p0,p1)+z zr zy+f;hg zy|=t<<(i*2);}}
ga[l]=h?e8:0.;hV[0]=hg[l]ze(I k=l+1;k<=p zf k){
J e0=ga[k-1],e1=ga[sz+k-1]+b[qM[1]]zy,e2=ga[2*sz+k-1]+b[qM[2]]zy,e3=ga[3*sz+k-1]+b[qM[3]]zy;
J p0 zw(e0,e1),p1 zw(e2,e3);hV[k-l]=hg zy|((p1>p0)<<1)|((e3>e2)&(p1>p0))|((e1>e0)&(p1<=p0));
ga zy zw(p0,p1);}++qU;aK[v2][v3]=u;ja[v2][v3]=l;aP[v2][v3]=p;}}J aj=e8;I h=-1;
for(zg<4 zL)if(eM[(i+1)*sz-1]>aj)aj=eM[(i+1)*sz-1],h=i zj(h<0){hh=4;F e8;}
for(zg<4 zL)v za=d za;out=qq ze(zB n;t;--t){I where=ee[(v[1]*B+v[2])*C+v[3]]+v[0];
#line 473 "QuotientClosure-short.cpp"
int prev=(trace[where]>>(2*h))&3;assert(v[h]>0);out.a[t]=x[h][v[h]--];h=prev;}out.assess();
J g zw(1,qq.g),iU=out.g-qq.g-co*(out.c-qq.c)-g*zF(out.e-qq.e);F iU;}}qc hr{
I cg=8,dA,g9,all;J ia,dZ;qf h9(){I cz[4],c zQ zJ{
zt aj zR,j zQ(;j<c zV){I z=cz zk zj(aI[z]zd||V[z].r<=zc l)ql;}if(j==c){if(c==4)zn
cz[c++]=x;}}zC}qv fm(J qj){J qu=zl zj(qu+.01 zI||!h9())F;qq=aj;
if(!ew::f7(X))F;I au=1 ze(zg<ew::q zL)au*=ew::qr za+1;
I dV=au<(qj-qu)*25.e6?n:min(n,cg);I dy zQ(zg<20&&dy<2&&zl+.005<qj zL){ak out;
J bo=bk(dV,out,qj-.003)zj(hh)ql zf dA;all+=dV==n;
if(bo>1.e-8&&out.c<=B&&out.qh()>af+1.e-13){J aE=af;qq=out;qP()zf g9;dy zh
dZ+=100.*(exp(af)-exp(aE))/(Q+100000.*(n-1));}qw{if(dV==n)ql;dV zs(n,dV*2)zf dy;}}
ia=zl-qu;}}qc bP{
qQ Bits=bitset<N>;
J qh(ll c,I g,I r){F(g==0&&n>1?-60.:log((J)max(1,g)))-c*bX-zF r;}
qf fu(ak&p){
Bits qU;
for zJ{zt p zR zj(x<1||x>n||qU zd||zc l>i||z1<i||(b6 zd&~qU).any())zn qU.set(x);}
F p.c<=B;
}
}
qc b4{
qx I M=10,T=1<<M;
qk fy{I a,b,o,p,qu,l,r;};
qk bV{ll c;I g,r,cq;};
qk hw{I cq,v;};
qk hm{
I m z5 L[M],R[M],bh[M],db[M];fy q[M];bU bo[M][M];
ll a3,d9[M][M];I c7,c8,iH[M+1];
ll O[T],P[T],cb[T],hx;
I bZ[M],qt[M+1];
};
I g1,eW,fJ,ig,cG,ha,hC;J aM,fc;
qf h8(hm&d,Z ak&a,Z zZ&aT,I qG){
Z I m=d.m=aT zp zj(m<2||m>M)zn
I a8 zN qD zN ff zW,dU zW;fill(a8,a8+N,-1);
for(zg<m zL){
zB aT za zj(t<1||t+qG-1>n||(i&&aT[i-1]+qG>t))zn
zt a.a zA,y=a.a[t+qG-1];a8 zd=a8 zr=i;
d.q za={x,y,zc o+(qG>1?zM o:0),zc p+(qG>1?zM p:0),t,max(zc l,zM l-qG+1),min(z1,zM r-qG+1)};
d.db za=i&&aT[i-1]+qG==t;
}
for zT{I z=a.a zk;qD[z]=j;qf fixed=a8[z]<0;
ff zk=ff[j-1]+(fixed?V[z].o:0);dU zk=dU[j-1]+(fixed?V[z].p:0);
}
d.a3=a.c;d.c7=a.g;d.c8=a.e;d.hx zh
for(I x zh x<m zf x){
qd&u=d.q zd;I l=u.l,r=u.r,jg zh
for(I z=1;z zb z)if(a8[z]<0){
if(b6[u.a][z]||b6[u.b][z])l zw(l,qD[z]+1);
if(aI[u.a][z]||aI[u.b][z])r zs(r,qD[z]-qG);
}qw if(a8[z]!=x&&(b6[u.a][z]||b6[u.b][z]))jg|=1<<a8[z];
d.bh zd=jg;d.L zd=l;d.R zd=r;d.hx+=u.p;
for(I k zh k<m zf k){
Z zB aT zy;d.d9 zy zd=ll(ff[t-1])*u.p+ll(dU[n]-dU[t+qG-1])*u.o;
d.bo zy zd={0,0};
if(!d.db zy)d.bo zy zd=d.bo zy zd+E[a.a[t-1]][u.a];
if(k+1==m||!d.db[k+1])d.bo zy zd=d.bo zy zd+E[u.b][a.a[t+qG]];
if(l<=t&&t<=r)d.bZ zy|=1<<x;
}
d.a3-=d.d9 zd zd;d.c7-=d.bo zd zd.g;d.c8-=d.bo zd zd.e;
if(d.db zd){qd e=E[d.q[x-1].b][u.a];d.c7-=e.g;d.c8-=e.e;}
for(I y zh y<x zf y)d.a3-=ll(d.q zr.o)*u.p;
}
d.O[0]=d.P[0]=d.cb[0]zh Z I gr=(1<<m)-1;
for(I qt=1;qt<=gr zf qt){
zt __builtin_ctz((qn)qt),k=qt^(1<<x);qd&u=d.q zd;
d.O[qt]=d.O zy+u.o;d.P[qt]=d.P zy+u.p;d.cb[qt]=d.cb zy;
for(I v=k;v;v&=v-1){Z qd&y=d.q[__builtin_ctz((qn)v)];d.cb[qt]+=min(ll(u.o)*y.p,ll(y.o)*u.p);}
}
F d.a3>=0&&d.c7>=0&&d.c8>=0;
}
qf cu(Z bV&a,Z bV&b){F a.c<=b.c&&a.g>=b.g&&a.r<=b.r;}
qf di(zG bV>&v,bV a,I az){
for(Z qd&b:v)if(cu(b,a)){++cG;zn}
qB n zQ(Z qd&b:v)if(!cu(a,b))v[n++]=b;v.resize(n);
if(az>0&&n>=qB(az)){
qd key=[](Z bV&q)->J{F.000015*q.g-zF q.r-q.c*bX;};
qd it=min_element(v zu v zx,[&](qd x,qd y){F key(x)<key(y);});
if(key(*it)>=key(a)){++hC;zn}*it=v.back zq v.pop_back()zf hC;
}
zC
}
qf bk(ak&out,Z ak&a,Z zZ&aT,J qj,I az,I qG=2){
Z J qu=zl zj(qj-qu<.003)zn
hm d{}zj(!h8(d,a,aT,qG))F X zf g1;
Z I m=d.m,gr=(1<<m)-1;zG zG bV>>h((1<<m)*m);
zG hw>aZ{{0,-1}};aZ.reserve(4096);
J qS=a.qh(),aj=qS;I bK zh bV aH{};
qd push=[&](I qt,I x,bV q){
if(qt==gr){J cy=bP::qh(q.c,q.g,q.r)zj(cy<=aj+1.e-13)F;
aj=cy;bK=aZ zp;aZ.qb({q.cq,x});aH=q;
}qw{
qd&hD=h[qt*m+x]zj(!di(hD,q,az))F;
aZ.qb({q.cq,x});q.cq=I(aZ zp)-1;hD.qb(q);
}
};
ll c1[M][M+1]={};
for(zK<m zV){
c1 zk[m]=1LL<<55 ze(I k=m-1;k>=0;--k)c1 zk zy=(d.bZ zy&(1<<j))?min(d.d9 zy zk,c1 zk[k+1]):c1 zk[k+1];
}
qd eU=[&](I qt,I k,I y,I x,I rem,bV v){
qd e=d.bo zy zd zj(k&&d.db zy)e=e+E[d.q zr.b][d.q zd.a];
v.c+=d.d9 zy zd+d.O[qt]*d.q zd.p;v.g+=e.g;v.r+=e.e;
ll lower=d.cb[rem]+(d.O[qt]+d.q zd.o)*d.P[rem];
for(I d0=rem;d0;d0&=d0-1){lower+=c1[__builtin_ctz((qn)d0)][k+1]zj(v.c+lower>B)F;}
if(v.c+lower<=B){++ig;push(gr^rem,x,v);}
};
for(I x zh x<m zf x)if((d.bZ[0]&(1<<x))&&!d.bh zd)eU(0,0,0,x,gr^(1<<x),{d.a3,d.c7,d.c8,0});
qf fv=qp;
for(I qt=1;qt<gr zf qt){
if(zl zI||aZ zp>195000){fv=X;ql;}
I left=d.bZ[__builtin_popcount((qn)qt)]&~qt,k=__builtin_popcount((qn)qt)zj(!left)Y;
++fJ;
for(zi left;i;i&=i-1){
zt __builtin_ctz((qn)i)zj(d.bh zd&~qt)Y;
Z I rem=gr^(qt|(1<<x));
for(I b=qt;b;b&=b-1){
I y=__builtin_ctz((qn)b);
for(qd v:h[qt*m+y])eU(qt,k,y,x,rem,v);
}
}
}
eW+=fv;aM+=zl-qu;
if(!bK)zn
out=a;
for(zi m-1;i>=0;--i){if(!bK)zn Z qd z=aZ[bK];Z qd q=d.q[z.v];out.a[aT za]=q.a zj(qG>1)out.a[aT za+1]=q.b;bK=z.cq;}
out.qR()zj(bK||out.c!=aH.c||out.g!=aH.g||out.e!=aH.r||!bP::fu(out))zn
++ha;fc zw(fc,aj-qS);zC
}
}
qc ed{
qx I gw=11;
qk hj{I to;float aw;};
qk gs{I n;I a[9];J v;};
qk dH{zZ at;J aw;};
I hB,ep,eT,gJ,fO,ih,fA;J aM,fc;
J qh(J G,ll gb,Z bU&e){F e.g-G*(bX*gb+zF e.e);}
zG dH>gE(Z ak&a,I ca,J aU){
Z J G zw(1,a.g),iJ=ca==0?.88:ca==1?.23:1.41;
I P zW,O zW;
for(I k=1;k zb k){zt a.a zy;P zy=P[k-1]+zc p;O zy=O[k-1]+zc o;}
zG pair<float,I>>qz;
array<zG hj>,N>dI;
qd bu=[&](I i,I j){
Z zt a zR,y=a.a zk;ll o=O[j-1],p=P[n]-P zk;
if(i<j)o-=zc o;qw p-=zc p;
ll gx=ll(O[i-1])*zc p+ll(P[n]-P za)*zc o;
F o*zc p+p*zc o-gx;
};
for zJ{
if(!(i&7)&&zl>=aU)ql;
Z zt a zR;Z qd aE=E[a.a[i-1]]zd+E zd[a.a[i+1]];
zG hj>v;
for(zo zc l;j<=z1 zV)if(abs(i-j)>1){
Z I l=a.a[j-1],r=a.a[j+1],y=a.a zk;
Z qf a0=l&&aI zd[l],b0=r&&b6 zd[r];
if((a0&&V[l].l==V[l].r)||(b0&&V[r].l==V[r].r))Y;
Z qd e=E[l]zd+E zd[r]-aE;
J aw=qh(G,bu(i,j),e)+(1-iJ)*G*bX*bu(i,j)-14500.*(a0+b0);
aw+=ca==1?45.*min(70,abs(i-j)):20.*min(25,abs(i-j));
if(aw>-45000.)v.qb({j,float(aw)});
}
qd eJ=[](qd a,qd b){F a.aw>b.aw;};
if(v zp>gw){qC(v zu v.qm()+gw,v zx,eJ);v.resize(gw);}
if(!v zD){sort(v zu v zx,eJ);qz.emplace_back(-v[0].aw,i);dI za=qO(v);}
}
I eY zs(27,I(qz zp))zj(I(qz zp)>eY)qC(qz zu qz.qm()+eY,qz zx);qz.resize(eY);sort(qz zu qz zx);
zG dH>out,aE;
qd di=[&](Z gs&b,J cy){
zZ at(b.a,b.a+b.n);sort(at zu at zx);cy+=480.*b.n;
for(qd&u:aE)if(u.at==at){u.aw zw(u.aw,cy);F;}
aE.qb({qO(at),cy});
};
qd cmp=[](qd a,qd b){F a.v>b.v;};
for(qd[_,u]:qz)if(zl<aU){
zG gs>aL{{1,{u},0.}},qi;float iW=-95000.f;
for(I d=1;d<=7&&!aL zD&&zl<aU zf d){
qi.clear zq
for(Z qd&b:aL)for(qd[j,aw]:dI[b.a[d-1]]){
if(j==u&&d>=3){++gJ;di(b,b.v+aw);Y;}
if(d>=7||find(b.a,b.a+d,j)!=b.a+d||b.v+aw<iW)Y;
gs v=b;v.a[d]=j;v.n=d+1;v.v+=aw;qi.qb(v)zf eT;
}
if(qi zp>11){qC(qi zu qi.qm()+11,qi zx,cmp);qi.resize(11);}
aL.swap(qi);
}
}
qd qD=[](Z qd&a,Z qd&b){F a.aw>b.aw;};
sort(aE zu aE zx,qD);Z I aP zs<I>(17,aE zp);
fO+=aE zp;
for(zg<aP zL){
if(zl>=aU)ql;
if(i<8)out.qb(aE za);
for(zo i+1;j<aP zV){
zZ v;set_union(aE za.at zu aE za.at zx,aE zk.at zu aE zk.at zx,back_inserter(v));
if(v zp<5||v zp>b4::M||v==aE za.at||v==aE zk.at)Y;
qf dup=X ze(Z qd&z:out)if(z.at==v){dup=qp;ql;}
if(!dup)out.qb({qO(v),.56*(aE za.aw+aE zk.aw)+2500.});
if(out zp>=27)ql;
}
if(out zp>=27)ql;
}
sort(out zu out zx,qD);F out;
}
qf fm(ak&out,Z ak&a,I ca,J qj){
Z J qu=zl zj(n<31||qj-qu<.025)zn
++hB;qd a5=gE(a,ca,min(qj-.010,qu+.047))zj(a5 zD)F X zf ep;
ak aj=a;qf good=X;I k zh
for(qd&[v,r]:a5){
if(zl+.004 zI||k>=10)ql zf k zf ih;
ak p zj(b4::bk(p,a,v,min(qj,zl+.018),19,1)&&p.qh()>aj.qh()+1.e-13){
aj=p;good=qp zf fA;
}
}
aM+=zl-qu;
if(!good)zn
out=aj;fc zw(fc,aj.qh()-a.qh());zC
}
}
qc aW{
qx I M=251;qQ Bits=bitset<M>;
I cO,cW,eO,ej,cr,gV,cC,b2,hE,fU,eS;
I dt,bi,eR,c3;long long fb,cE;
J qU,bo;
qk cV{I l z5 r z5 k z5 m zh J key zh};
qk f5{
Z ak&a;cV b;
I es zN aE zN qi zm;
Bits a4[M],mutex[M],aC;
explicit f5(Z ak&x,cV g):a(x),b(g){}
qf bA(J qj){
fill(es,es+N,-1);
for zJ aE[a zR]=qi[a zR]=i;
for(zg<b.m zL){
a4 za zz
I l=b.l+i*b.k,r=b.r+i*b.k;
for(zK<b.k zV){
zt a.a[l+j],y=a.a[r+j];
es zd=es zr=i;qi zd=r+j;qi zr=l+j;
if(zc l>r+j||z1<r+j||zM l>l+j||zM r<l+j)aC zz
}
}
for zO{
if(!(x&15)&&zl+.0005 zI)zn
for(I y:zc suc){
zi es zd,j=es zr;
if(i==j){if(i>=0&&qi zd>=qi zr)aC zz Y;}
if(i<0){if(aE zd>=qi zr)aC.set(j);Y;}
if(j<0){if(qi zd>=aE zr)aC zz Y;}
if(qi zd>=aE zr)a4 za.set(j);
if(aE zd>=qi zr)a4 zk zz
if(qi zd>=qi zr)mutex za.set(j),mutex zk zz
}
}
for(I k zh k<b.m zf k){
if(!(k&15)&&zl+.0006 zI)zn
for(zg<b.m zL)if(a4 za.test(k))a4 za|=a4 zy;
}
zC
}
qf cx(Z Bits&f)Z{
if((f&aC).any())zn
for(qB s=f zU s<(qB)b.m;s=f._Find_next(s))
if((mutex[s]&f).any())zn
zC
}
ak bD(Z Bits&f)Z{
ak q=a;
for(qB s=f zU s<(qB)b.m;s=f._Find_next(s))
for(I t zh t<b.k zf t)swap(q.a[b.l+s*b.k+t],q.a[b.r+s*b.k+t]);
q.qR zq F q;
}
qk fy{Bits f;ll c;I g,r;J key;};
qv dR(Z Bits&f,qf eI,zG fy>&aE,ak&out,J&qz,qf&em){
if(!cx(f)){++fU;F;}
++eS;
ak q=bD(f);J z=q.qh zq
if(!eI){++eO;aE.qb({f,q.c,q.g,q.e,z});}
qw++gV;
if(q.c>B||z<=qz+1.e-13)F;
bitset<N>v;
for(I p=1;p zb p){
zt q.a[p]zj(zc l>p||z1<p||(b6 zd&~v).any())F;
v.set(x);
}
em=qp;qz=z;out=q;b2 zw(b2,(I)f.qe());
if(eI)++cr;qw++ej;
}
qk bI{Bits aN,fk;qn dW z5 i8 zh};
qk bQ{ll c;I g,e;};
static bQ cX(Z ak&p,Z ak&q){F{p.c-q.c,p.g-q.g,p.e-q.e};}
pair<qf,qf>hH(ak&out,J qj){
zG bI>b;
for(zg<this->b.m zL){
if(!(i&15)&&zl+.0008 zI)F{};
if(!cx(a4 za))Y;
qd it=find_if(b zu b zx,[&](Z bI&x){F x.fk==a4 za;});
if(it==b zx){
if(b zp==18)F{};
bI q;q.aN zz q.fk=a4 za;b.qb(q);
}qw it->aN zz
}
I k=b zp zj(!k){++bi;F{qp,X};}
++dt;c3 zw(c3,k);
for(zg<k zL)for(zK<k zV){
if(i==j)Y;
if((b za.fk&b zk.aN).any())b za.dW|=1u<<j;
for(qB u=b za.aN zU u<(qB)this->b.m;u=b za.aN._Find_next(u))
if((mutex zE&b zk.aN).any()){b za.i8|=1u<<j;ql;}
}
bQ cQ[18],gL[18][18]{};
for(zg<k zL){
if(zl+.001 zI)F{};
ak q=bD(b za.aN);
cQ za=cX(q,a);
for(zK<i zV){
ak p=bD(b za.aN|b zk.aN);bQ x=cX(p,a);
Z bQ u=cQ za,v=cQ zk;
gL zS=gL zk za={x.c-u.c-v.c,x.g-u.g-v.g,x.e-u.e-v.e};
}
}
bQ aL{a.c,a.g,a.e},bE=aL;qn qt z5 dE zh
J qz=a.qh zq qf all=qp;
for(qn i=1;i<(1u<<k)zL){
if(!(i&255)&&zl+.0005 zI){all=X;ql;}
I p=__builtin_ctz(i);qn dp=1u<<p,g4=qt&~dp;bQ z=cQ[p];
for(qn s=g4;s;s&=s-1){
zo __builtin_ctz(s);Z qd v=gL[p]zk;z.c+=v.c;z.g+=v.g;z.e+=v.e;
}
I sign=(qt&dp)?-1:1;
aL.c+=sign*z.c;aL.g+=sign*z.g;aL.e+=sign*z.e;qt^=dp;
++fb;
if(aL.c>B||aL.g<=0)Y;
qf fa=qp;
for(qn s=qt;s;s&=s-1){
zo __builtin_ctz(s)zj((b zk.dW&~qt)||(b zk.i8&qt)){fa=X;ql;}
}
if(!fa)Y;
++cE;
J sc=log(J(aL.g))-aL.c*bX-zF aL.e;
if(sc>qz+1.e-13){qz=sc;dE=qt;bE=aL;}
}
if(all)++bi;
if(!dE)F{all,X};
Bits ap;
for(qn s=dE;s;s&=s-1)ap|=b[__builtin_ctz(s)].aN;
ak p=bD(ap)zj(p.c!=bE.c||p.g!=bE.g||p.e!=bE.e||p.c>B)F{X,X};
bitset<N>aB;
for zP{
zt p.a zA zj(t<zc l||t>z1||(b6 zd&~aB).any())F{X,X};
aB.set(x);
}
out=p;
b2 zw(b2,(I)ap.qe())zf eR;
F{all,qp};
}
qf search(ak&out,J qj){
if(!bA(qj))zn
ak bf;
qd[gF,bH]=hH(bf,min(qj,zl+.015));
if(gF){++cW zj(bH)out=bf;F bH;}

zG fy>aE;aE.reserve(b.m);
zG Bits>aB;aB.reserve(512);
J qz=bH?bf.qh():a.qh zq qf em=bH zj(bH)out=bf;
for(zg<b.m zL){
if(!(i&7)&&zl+.0005 zI)F em;
Z qd&f=a4 za;
if(find(aB zu aB zx,f)!=aB zx)Y;
aB.qb(f);
if(f.qe()>1)for(qB j=f zU j<(qB)b.m;j=f._Find_next(j))
if((qB)i!=j&&a4 zk.test(i)){++hE;ql;}
dR(f,X,aE,out,qz,em);
}
++cW;
zZ aP(aE zp),ad(aE zp);
iota(aP zu aP zx,0);ad=aP;
qd aj=[&](I i,I j){F aE za.key>aE zk.key;};
qd df=[&](I i,I j){F aE za.c<aE zk.c;};
sort(aP zu aP zx,aj);sort(ad zu ad zx,df);
if(aP zp>12)aP.resize(12)zj(ad zp>6)ad.resize(6);
for(I u:ad)if(find(aP zu aP zx,u)==aP zx)aP.qb(u);
for(qB i zh i<aP zp zL){
if(zl+.0009 zI)F em;
for(qB j=i+1;j<aP zp zV){
Bits p=aE[aP za].f|aE[aP zk].f;
if(find(aB zu aB zx,p)!=aB zx)Y;
aB.qb(p);dR(p,qp,aE,out,qz,em);
}
}
F em;
}
};
zG cV>dn(Z ak&a,J aU){
zG cV>g;
Z I hJ zw(1,n/18);
for(I k:{1,2,3,4,7})for(I m:{n/(2*k),min(85,n/(2*k)),min(28,n/(2*k)),min(11,n/(2*k))}){
if(m<3||zl>=aU)Y;
I qG=k*m;cV aH;
for(I l=1;l+2*qG-1<=n;l+=hJ){
if(zl>=aU)ql;
for(I r=l+qG;r+qG-1<=n;r+=hJ){
ll gD z5 ge zh
for(zg<m zL){
qf fa=qp;zt l+i*k,y=r+i*k;
for(I q zh q<k zf q){
I u=a.a[x+q],v=a.a[y+q];
fa&=y+q>=V zE.l&&y+q<=V zE.r&&x+q>=V[v].l&&x+q<=V[v].r;
}
if(fa){
++gD;
ge+=!V[a.a zd].suc zD||!V[a.a zr].a1.empty zq
}
}
if(gD<3)Y;
J val=gD*1.+ge*.3+.002*(r-l);
if(val>aH.key)aH={l,r,k,m,val};
}
}
if(aH.l&&none_of(g zu g zx,[&](cV x){F x.l==aH.l&&x.r==aH.r&&x.k==k&&x.m==m;}))
g.qb(aH);
}
sort(g zu g zx,[](cV x,cV y){F x.key>y.key;});
F g;
}
qf fm(ak&out,Z ak&a,J aU){
J t=zl zj(t+.016>=aU||n<40)zn
qd g=dn(a,min(t+.030,aU-.006));
qf em=X;J qz=a.qh zq
for(qd x:g){
if(zl+.0015>=aU)ql;
++cO;f5 hT(a,x);ak q;
if(hT.search(q,min(aU,zl+.018))&&q.qh()>qz+1.e-13){
out=q;qz=q.qh zq em=qp;
}
}
if(em)bo zw(bo,qz-a.qh());
qU+=zl-t;F em;
}
}

qv fE(J qj){if(zl zI)F;qq=aj;qH zq hM zq b3::init zq
for(zg<4096 zL){cw za=-log(-log((i+.5)/4096.));cw[i+4096]=-log(-log((4095.+(i+.5)/4096.)/4096.));}
J qu=zl,dk=hL*aa ze z3 oldW zY=W zY[zv[i+1]];
I b5 z5 b1 zh ll e4 z5 i3 z5 ib z5 iX z5 aK zh J aL=qu;qo(qp){
if((eN&15)==0||aA-aK>=250000){aL=zl;aK=aA;}if(aL zI)F;
J ai=(aL-qu)/(qj-qu);static qf gq=X;
if(!gq&&ai>.38&&n>=39&&qj-aL>.27){
gq=qp;ak q;
if(ed::fm(q,aj,0,min(qj-.084,aL+.164))&&q.qh()>af+1.e-13){
qq=q;qP zq qH()ze(zK zb j)oldW[zv zk]=W[zv zk][zv[j+1]];
}
aL=zl zj(aL zI)F;ai=(aL-qu)/(qj-qu);
}
static qf aX=X;
if(!aX&&ai>.53&&n>=40&&m>0&&qj-aL>.29){
aX=qp;ak q;qf em=aW::fm(q,aj,min(qj-.18,aL+.072));
#ifndef QUOTIENT_KEEP
if(em&&q.qh()>af+1.e-13){
qq=q;qP()zf aW::cC;qH zq
for(zK zb j)oldW[zv zk]=W[zv zk][zv[j+1]];
}
#endif
aL=zl zj(aL zI)F;ai=(aL-qu)/(qj-qu);
}
dh::fD(ai)zj(dh::bs&&ai>=dh::iO){
ak current=qq;J aE=af;hr::fm(qj);dh::final(qj);qq=af>aE+1e-12?aj:current;qH zq
for z3 oldW zY=W zY[zv[i+1]];dh::bs zh aL=zl zj(aL zI)F;
ai=(aL-qu)/(qj-qu);}eA r{};r.ac=aS(n+1);I i2=(ek&2)?aS(f3):3;
for(zK<i2 zV){I d=aS(n+1);qd w=[](I k){F W[zv zy][zv[k+1]];}zj(w(d)<w(r.ac))r.ac=d;
}++eN;I lo=n,hi zh I b9=(ek&2)?iE+aS(hF):4+aS(14);cB aZ[64];
zH hk dm;copy_n(zH h1,2,zH bt);qd cI=[&](I e){
zt zv[e],y=zv[e+1];I*p=&W z4;dm.c2(*p,-zH S*(1+zH aL));};
J T=(ek&1)?dk:aa*(hL*(1.-ai)+.006*ai);ak hN,gT=qq;
J gS=qq.qh(),gY=af;J dS=-1e100;I be zh aq::fz ae{};
bW::ho wait{},dZ{};qf bG=X,dL=X,je=X,eb=X,contains=X;
qf cU=X,bz=X ze(I k zh k<b9 zf k){r.beta=(k+1==b9)?0.:io+ft()*(im-io);
r.eu=aa*iL*(1.-iV*ai)*ft zq r.dN=qq.g*bX;zH aL=k;r.bA(wait,k+2<b9,k);r.scan zq
if(k&&br&&aZ[k-1].b==aZ[k-1].c&&zH bt[0]&&aS(100)<dC){qd p=&aZ[k-1];
if(br>1){bu<1>(r,p);bu<-1>(r,p);}qw if(dY()&1)bu<1>(r,p);qw bu<-1>(r,p);}
if(aS(100)<eo&&((dY()&1)?bu<1>(r):bu<-1>(r)))++eh zj(k)hv::iS(r.ac,r.an);
if(ae.ea){qQ qc aq zf cO;J cF=ae.aM+max(0.,r.an);
qf back=cF+dw*aa<ae.gy+hv::hA(ae.bq)zj(dz==2)back=back&&k<=2;
if(dz==3)back=back&&ai>.42 zj(back){
++fV;ae.reverse(dm);wait=dZ;bG=je;dL=eb;--k;cU=qp;
r.qO=ae.other;r.qi=ae.bq;r.an=ae.gy;r.qL=-1.e100 zf ae.qe;}
ae.ea=X;}if(r.an<-1e10)ql;J qy=qq.qh zq I fP=dm.qU;zH aL=k;
dZ=wait;je=bG;eb=dL;bG|=dL;cB q=r.qO;aZ zy=q;q.gM zq
cI(q.a);cI(q.b);cI(q.d)zj(q.b!=q.c)cI(q.c);lo zs(lo,q.a);hi zw(hi,q.d);q.apply()zf d7;
qd cS=[&](I i){I&w=W zY[zv[i+1]];dm.dB(w);oldW zY=w;};
cS(q.a);cS(q.d);cS(q.a+q.d-q.c)zj(q.b!=q.c)cS(q.a+q.d-q.b);qP zq r.ac=r.qi;
if((bW::dz&1)&&k+1<b9)dL=wait.apply(q,r.ac);J val=qq.qh zq b3::sample(r.ac,val);
if(val>dS){hN=qq;dS=val;be=k+1;bz=cU;contains=bG zj(cU)++aq::ha;}
if(aq::dz&&ae.qe<aq::fM&&r.an-r.qL<aq::g2*aa&&k+1<b9){
J aM=(val-qy)*ao zj(aM<r.qL-aq::f4*aa){
ae.a7=q;ae.other=r.bm;ae.qS=fP;ae.aM=aM;ae.bq=r.aF;
ae.gy=r.qL-aq::hI*r.eu*3.;ae.ea=qp;}}
if((d7&63)==0||aA-aK>=250000){aL=zl;aK=aA zj(aL zI)ql;}if(ek&4){
J c6=(val-gS)*ao-min(0,W[zv[r.ac]][zv[r.ac+1]]);
if((bW::dz&4)&&k+1<b9)c6+=wait.gX()zj(c6<-(iB*aa+ef*T)&&!ae.ea)ql;}}
dm.il()zj(b3::qe)b3::cH(b3::qe>=b9)zf b1;
if(be&&dS>gS+T/ao*gR[dY()&65535]){qq=hN zj(dS!=gS){++b5;i3+=be;}qw++iX;
if(af>gY){++e4 zj(contains)++bW::fT zj(bz)++aq::el;}}qw{++ib;
qq=gT;}if((ek&1)&&b1>=fH){J target=iK*pow(1.-ai,fG)+et;
dk=qT(dk*exp(d6*(target-J(b5)/b1)),.004*aa,i1*aa);b5=b1 zh}
if((ek&8)&&qq.qh()<af-24.*T/ao){qq=aj;lo zh hi=n;}if(hi>lo){if((hi-lo)*12>n)qH zq
qw bB(lo+1,hi)ze(zi lo;i<=hi zL)oldW zY=W zY[zv[i+1]];}b3::sync zq}}qc iu{
qQ qc dh;I ct zN dM zN d4 zN first zm zN ht[gt*8];ll cN zN dA,au,eH,ik;
bJ by zm;qk hu{ll qh;U qK;I aR,k;}ag[gt*2];I gI(I t,Z bJ&am){I d=t-1;
for(;;){I b=first zA[d],cl zQ(zg<8 zL)cl+=__builtin_popcountll(am zR&by[b]zR);
I qe=t-1-(b-d4[b])+cl zj(qe==d4[b])F b zj(qe<0||qe>=d)F 0;d=qe;}}
qf bk(J qj,I az,qf ax,ll bc){++dA;aV*ar=GA,*qi=GB;
aV&bC=ar[0];bC={};I qD zN l zN o zN p zN freq zW ze zJ{ct za=i;
o za=ax?zX p:zX o;p za=ax?zX o:zX p;}sort(ct+1,ct+n+1,[&](I x,I y){
I z=o zd*p zr-o zr*p zd;F z?z<0:x<y;})ze z3{cnt za zh bh za={};qE za={};by za={};}
U bl z5 cj=479811351;ll df=dF;op[0]zQ zJ{zt ct za;qD zd=i;
dM za=ax?n+1-zc l:z1;l za=ax?n+1-z1:zc l;
++freq[dM za];qE[l za]zz by[dM za].set(i)zj(!(i&31))bC.a1[i/32]=bl;
op za=(U(p zd)<<32)+o zd;df+=ll(I(bl))*p zd;bl+=op za;cj^=cj<<13;cj^=cj>>7;cj^=cj<<17;
bT za=cj;bC.am zz bC.qK^=bT za;}for zJ{zt ct za;cN za zh
for(zo 1;j<i zV){I y=ct zk zj(dM za<=l zk||(ax?b6 z4:aI z4))
cN za+=o zd*p zr-o zr*p zd;}df+=cN za;Z qd&qI=ax?zc suc:zc a1;
if(qI zD)bC.aO.set(i)ze(I y:qI){
zo qD zr zj(!bh za.cd(j)){bh za.set(j);fY zk[cnt zk++]=i;}}freq za+=freq[i-1];d4 za=i-freq za;
for(zK<8 zV){qE za.a zk|=qE[i-1].a zk;by za.a zk|=by[i-1].a zk;}}if(df>bc)zn
for(zB n;t;--t)for(I d zh d zb d)first zA[d]=d4 zA<=d?t:first[t+1][d];
for(zK<=n/8 zV)for(I k=1;k<256 zf k){zi j*8+__builtin_ctz(k);table zk zy=table zk[k&(k-1)]+(i<=n?op za:0);}
I qe=1,sz=8;qo(sz<8*az)sz*=2;aJ[0].dc=df ze zP{if(zl zI)zn
I ex zh ll de=bc;qV(ht,0,sz*qF(I));qd gh=[&](){++ik;
qC(ag,ag+az,ag+ex,[](Z hu&a,Z hu&b){
F a.qh==b.qh?a.qK<b.qK:a.qh<b.qh;});de=ag[az].qh;ex=az;qV(ht,0,sz*qF(I));
for(zK<ex zV){I u=ag zk.qK&(sz-1);qo(ht zE)u=(u+1)&(sz-1);ht zE=j+1;}}ze(I g zh g<qe zf g){
if(!(g&63)&&zl zI)zn qd&z=ar[g];I b=gI(t,z.am)zf au ze(zg<8 zL){
U qt=z.aO zR&qE zA zR&by[b]zR;qo(qt){I k=i*64+qs(qt);qt&=qt-1 zf eH;
U a=qy(z,k);ll bw=ll(I(op zy))*I(a>>32)-ll(I(a))*I(op zy>>32)-cN zy;
ll v=aJ[g].dc+bw zj(v>de)Y;U qK=z.qK^bT zy;I u=qK&(sz-1);qo(ht zE){
qd&aE=ag[ht zE-1]zj(aE.qK==qK){bJ x=z.am,y=ar[aE.aR].am;x.gK(k);y.gK(aE.k);
if(!memcmp(&x,&y,qF x))ql;}u=(u+1)&(sz-1);}if(!ht zE){ht zE=++ex;ag[ex-1]={v,qK,g,k};}
qw if(v<ag[ht zE-1].qh)ag[ht zE-1]={v,qK,g,k}zj(ex==az*2)gh zq}}}if(!ex)zn
if(ex>az)gh zq qe=ex ze(zK<ex zV){qd u=ag zk;I k=u.k;
dT zA zk=(u.aR<<9)|k;aJ zk.dc=u.qh;
qd&y=qi zk;y=ar[u.aR];y.qK=u.qK;y.am.gK(k);y.aO.gK(k)ze(I d zh d<cnt zy zf d){
I v=fY zy[d]zj(!y.am.aQ(bh[v]))y.aO.set(v);}for(I d=(k>>5)+1;d<=n/32 zf d)y.a1[d]-=op zy;}
swap(ar,qi);}ak q=qq ze(zi n,h zh i;--i){I z=dT za[h];q.a[ax?n+1-i:i]=ct[z&511];h=z>>9;}
q.qR()zj(q.c!=aJ[0].dc||q.c>bc)zn qf aB zW ze zJ{
zt q zR zj(!x||x>n||aB zd||zc l>i||z1<i)F X ze(z2)if(!aB zr)zn
aB zd=qp;}qq=q;qP zq zC}qv find(J qj){for(I az:{128,1024,4096})for(I r zh r<2 zf r){
if(ah||zl zI)F;bk(qj,az,r,az==128?ad.c:B);}}}qc iw{qQ qc dh;
qf hW(Z zZ&p,I*qy,I*bS,J qj,ak&res){qx I Q=11;
I n0=p zp,q z5 l[Q]={},a[Q]zN o[Q]zW,cn zW,ay zW,c4 zm[Q]={};U bN[Q],gW=1;{
qQ qc ew ze(zi 1;i<=n0;i++){aY za=hf za=bL za zh
for(zo i+1;j<=n0;j++)if(aI[ad.a[p[i-1]]][ad.a[p[j-1]]])target za[bL za++]=j;}
for(zi n0;i;--i)++aK,cD(i)ze(zi 1;i<=n0;i++)if(aY za)hf[aY za]=i;
for(zi 1;i<=n0;i++)if(!aY za){if(q==Q)F X ze(zo i;j;j=hf zk){I y=ad.a[p[j-1]];
o[q][l[q]+1]=o[q][l[q]]+zM o;a[q][l[q]++]=y;}q++;}}I first zW,df zN qz zm ze(I k zh k<n0;k++){
if(k)cn zy=cn[k-1]+(p zy!=p[k-1]+1)zj(k&&cn zy!=cn[k-1])first[cn zy]=k;ay[cn zy]=k;
zt ad.a[p zy];df zd zh qz zd=n0-1;qo(df zd<n0&&!b7[df zd].cd(x))df zd++;
qo(qz zd>=0&&!b7[qz zd].cd(x))qz zd--;}if(q<2)zn I m=cn[n0-1],D z5 ip[Q][Q];
for(zg<q;i++){bN za=gW zj(gW>(~U(0))/(l za+1))zn gW*=l za+1;
for(zK<i;j++)ip zS=D,D+=(l za+1)*(l zk+1);
for(I k:p)for(I y zh y<l za;y++)if(b6[ad.a zy][a za zr])c4[ad.a zy]za=y+1;}Z ll fw=1LL<<60;
if(ll(D)*(m+1)>1300000||m>12||ll(n0+1)*D>4500000)zn I qS[Q],qG zh
for(zg<q;i++)qS za=qG,qG+=l za+1;zG ll>d((m+1)*D),f((m+1)*D),as(m*qG*q),mu(as zp);
ll g5 zW;qd dg=[&](I b,I i,I s,I j){F((b*qG+qS za+s)*q+j);};
qd c9=[&](I k,I i,I s,I j,I t){I y=a za[s];qd&x=V zr;
qf fail=c4 zr zk>t||max({s+t,df zr,first[cn zy]})>min({s+t+n0-l za-l zk,qz zr,k});
F 4000000000LL*fail+ll(o za[s]+qy zy+(q-1)*o zk zA)*x.p+ll(bS zy)*x.o;}ze(I b zh b<m;b++){
I v=ay[b];I gp=bS[v]-bS[v+1],go=qy[v+1]-qy[v]ze(zg<q;i++){ll x zQ(I z=1;z<=l za;z++){
qd&u=V[a za[z-1]];x+=ll(gp)*u.o-ll(go)*u.p ze(zK<q;j++)if(i!=j)as[dg(b,i,z,j)]=-x;}}}I bs=m?20:0;
for(I it zh it<=bs;it++){fill(d zu d zx,fw);fill(f zu f zx,fw);fill(mu zu mu zx,fw);
for(zi 1;i<q;i++)for(zK<i;j++){I w=l zk+1,h=ip zS;d[h+D*m+l za*w+l zk]=f[h]zh
for(I b=m;b>=0;b--)for(I s=l za;s>=0;s--)for(zB l zk;t>=0;t--){I r=h+D*b+s*w+t,k=ay[b];ll&v=d[r];
if(b<m)v=d[r+D]+as[dg(b,i,s,j)]+as[dg(b,j,t,i)]zj(s<l za)v zs(v,d[r+w]+c9(k,i,s,j,t));
if(t<l zk)v zs(v,d[r+1]+c9(k,j,t,i,s));}
if(it<bs)for(I b zh b<m;b++)for(I s zh s<=l za;s++)for(I t zh t<=l zk;t++){
I r=h+D*b+s*w+t,k=ay[b],u=dg(b,i,s,j),v=dg(b,j,t,i)zj(s<l za)f[r+w]zs(f[r+w],f[r]+c9(k,i,s,j,t));
if(t<l zk)f[r+1]zs(f[r+1],f[r]+c9(k,j,t,i,s));ll z=f[r]+as zE+as[v];f[r+D]zs(f[r+D],z);z+=d[r+D]-d[h];
mu zE zs(mu zE,z);mu[v]zs(mu[v],z);}if(zl zI)zn}for(I b=m-1;b>=0;b--){I du=ay[b]+1;
zG ll>u(qG),cs((q+1)*(du+1),fw),g3(cs)ze(zg<q;i++)for(I s zh s<=l za;s++){
for(zK<q;j++)if(j!=i)u[qS za+s]-=as[dg(b,i,s,j)];}I W=du+1;cs[0]=g3[q*W]zh
for(I k zh k<q;k++)for(I y zh y<=du;y++){I a=k*W+y,z=(q-k)*W+y zj(cs[a]!=fw)for(I s zh s<=min(l zy,du-y);s++)
cs[a+W+s]zs(cs[a+W+s],cs[a]+u[qS zy+s])zj(g3[z]!=fw)for(I s zh s<=min(l[q-1-k],du-y);s++)
g3[z-W+s]zs(g3[z-W+s],g3[z]+u[qS[q-1-k]+s]);}g5[b]=g5[b+1]+cs[q*W+du]zj(it==bs)Y;
for(zg<q;i++)for(I s zh s<=l za;s++){ll h=fw;
for(I v zh v+s<=du;v++)if(cs[i*W+v]!=fw&&g3[(i+1)*W+du-s-v]!=fw)
h zs(h,cs[i*W+v]+g3[(i+1)*W+du-s-v])zj(h==fw)Y;ll hc=h+u[qS za+s]-cs[q*W+du];
for(zK<q;j++)if(i!=j)hc+=mu[dg(b,i,s,j)]ze(zK<q;j++)if(i!=j){
I k=dg(b,i,s,j);ll z=(hc/q-mu zy)/(m+1);as zy+=z zj(abs(as zy)>(1LL<<45))zn}}}}
zG ll>().swap(f);zG ll>().swap(d);zG ll>iz((n0+1)*D)ze(zi 1;i<q;i++)for(zK<i;j++){
I w=l zk+1,h=ip zS ze(I k=n0-1;k>=0;k--){I b=cn zy,iN=ay[b]==k&&b<m;
for(I s=l za;s>=0;s--)for(zB l zk;t>=0;t--){I r=h+D*k+s*w+t;qd get=[&](I x,I y){
F iz[D*(k+1)+h+x*w+y]+(iN?as[dg(b,i,x,j)]+as[dg(b,j,y,i)]:0LL);};ll z=get(s,t);
if(k==s+t+n0-l za-l zk)z+=4000000000000LL;
if(s<l za&&b7 zy.cd(a za[s])&&c4[a za[s]]zk<=t)z zs(z,get(s+1,t)+c9(k,i,s,j,t));
if(t<l zk&&b7 zy.cd(a zk zA)&&c4[a zk zA]za<=s)z zs(z,get(s,t+1)+c9(k,j,t,i,s));iz[r]=z;}}
if(zl zI)zn}qk bV{ll aM;U key;I qM,aR;};zG bV>bY={{0,0,0,-1}};
I ht zs(n0+2,19);zZ index(1<<ht);zG pair<ll,I>>cJ={{0,0}};I ex zh qo(!cJ zD){
pop_heap(cJ zu cJ zx);qd[f,g]=cJ.back zq cJ.pop_back()zj(bY[g].qM<0)Y;
bY[g].qM=~bY[g].qM zj(!(++ex&255)&&zl zI)zn bV qq=bY[g];I x[Q],k z5 hS zh
for(zg<q;i++)x za=qq.key/bN za%(l za+1),k+=x za,hS+=o za[x za]zj(k==n0){res=ad;
qo(k)res.a[p[--k]]=~bY[g].qM,g=bY[g].aR;zC}for(zg<q;i++)if(x za<l za){
I y=a za[x za]zj(!b7 zy.cd(y))Y;qf ok=qp ze(zK<q;j++)if(x zk<c4 zr zk)ok=X;
if(!ok)Y;U key=qq.key+bN za;I h=(key*0xd15503cb18acdeb7ULL)>>(64-ht);
qo(index[h]&&bY[index[h]].key!=key)h=(h+1)&((1<<ht)-1);
ll gb=qq.aM+ll(hS+qy zy)*zM p+ll(bS zy)*zM o zj(!index[h]){if(bY zp>=200000){zn}
index[h]=bY zp;bY.qb({1LL<<60,key,0,0});}I id=index[h];qd&u=bY[id]zj(u.qM<0||u.aM<=gb)Y;
u={gb,key,y,g};I z0=k+1==n0?m:cn[k+1],h0=D*(k+1);ll hO=gb*(q-1)+g5[z0]zf x za;
for(I z=1;z<q;z++)for(zK<z;j++)hO+=iz[h0+ip[z]zk+x[z]*(l zk+1)+x zk];--x za;
if(cJ zp>=450000)zn cJ.emplace_back(-hO,id);push_heap(cJ zu cJ zx);}}zn}
ll au,eH;I hU,fI;qf iP(Z zZ&p,J qj){I m=p zp zj(m<=1)zC
I qD zN qy zN bS zN lo zN hi zm;bJ all ze zJ qD[ad zR]=i;
for(I i:p)all.set(ad zR);U qK z5 random=37499816439ULL ze(zK<m zV){
zt ad.a[p zk],l=zc l,r=z1;bh zd={};
for(z2)if(all.cd(y))bh zd.set(y);qw l zw(l,qD zr+1);
for(I y:zc suc)if(!all.cd(y))r zs(r,qD zr-1);
lo zd=l;hi zd=r ze(I t zh t<m zf t)if(l<=p zA&&p zA<=r)b7 zA.set(x);
random^=random<<13;random^=random>>7;random^=random<<17;bT zd=random;qK^=random;}I o z5 w zh
for zJ if(!all.cd(ad zR))w+=V[ad zR].p ze(zi 1,t zh i zb i){zt ad zR;
if(all.cd(x)){qy zA=o;bS[t++]=w;}qw o+=zc o,w-=zc p;}ak q zj(hW(p,qy,bS,qj,q))goto fR;{
bJ jb zW ze(I z:p){I y=ad.a[z]ze(I h:p){zt ad.a[h];
if(y==x||hi zd>hi zr||b6 z4||b6 zr zd)Y;qf ok=qp;
for(I a:zM suc)if(all.cd(a)&&!aI zd[a]&&lo[a]<=hi zd){ok=X;ql;}if(!ok)Y;
I a=zM o-zc o,b=zc p-zM p;ll d=ll(zM o)*zc p-ll(zc o)*zM p zj(a<0||b<0){if(d<=0||m>96)Y;
for(zB 1;t<=n&&d>=0 zf t)if(t!=x&&t!=y){I gB=all.cd(t)?lo zA:qD zA,aP=all.cd(t)?hi zA:qD zA;
if(aP>max(lo zd,lo zr)&&gB<hi zd)
d+=min(0LL,ll(a)*V zA.p+ll(b)*V zA.o);}}if(d>0||(d==0&&x<y))jb zr.set(x);}if(zl zI)zn}
qk f6{bJ am;U h;I bp;ll val;};zG f6>a,b;zG qn>trace;
static I d8[1<<17];I qu zm;a.assign(1,f6{all,qK,0,0});trace.clear()ze(I t zh t<m zf t){
qu zA=trace zp zj(qu zA>12000000)zn qV(d8,0,qF d8);b.clear zq
for(zK<(I)a zp zV){if(!(++au&63)&&zl zI)zn qd&u=a zk;bJ aO;
for(I z zh z<8 zf z){U f=u.am.a[z]&b7 zA.a[z];qo(f){I y=z*64+qs(f);f&=f-1;
if(!u.am.aQ(bh zr))aO.set(y);}}for(I z zh z<8 zf z){U f=aO.a[z];qo(f){
I y=z*64+qs(f);f&=f-1 zj(aO.aQ(jb zr))Y zf eH;
ll qh=u.val+ll(u.bp+qy zA)*zM p+ll(bS zA)*zM o;bJ am=u.am;am.gK(y);U h=u.h^bT zr;
I id=h&131071;qo(d8[id]){qd&v=b[d8[id]-1]zj(h==v.h&&!memcmp(&v.am,&am,qF am))ql;
id=(id+1)&131071;}if(!d8[id]){if(b zp==65536)zn b.qb({am,h,u.bp+zM o,1LL<<61});
d8[id]=b zp;trace.qb(0);}I k=d8[id]-1 zj(qh<b zy.val)b zy.val=qh,trace[qu zA+k]=(j<<9)|y;}}}
if(b zD)zn a.swap(b);}q=ad;
for(zi m-1,k zh i>=0;--i){qn h=trace[qu za+k];q.a[p za]=h&511;k=h>>9;}}fR:
q.qR zq I aB zW ze zJ{zt q zR zj(x<1||x>n||aB zd||zc l>i||z1<i)zn
for(z2)if(!aB zr)zn aB zd=1;}if(q.c<ad.c){qq=q;qP zq}zC}
qv fm(J qj){zG zG I>>bg(1)ze zJ bg[0].qb(i);
qo(!bg zD&&zl<qj){qd p=qO(bg.back());bg.pop_back zq I m=p zp,a z5 b z5 aj zh
for(zg<m zL){I lo=n,hi zQ(zo i;j<m zV){qd&v=V[ad.a[p zk]];lo zs(lo,v.l);hi zw(hi,v.r);
if(i&&lo<=p[i-1])ql zj(j+1<m&&hi>=p[j+1])Y;I d zs(j+1-i,m-j-1+i)zj(d>aj)aj=d,a=i,b=j+1;}}if(aj){
bg.emplace_back(p.qm()+a,p.qm()+b);p.erase(p.qm()+a,p.qm()+b);bg.qb(qO(p));}qw{
++hU ze(zK<m zV)b7 zk={};fI+=iP(p,qj);}}}}qc iy{I cG zh qf bw(I x,I y){
F z1<zM l||(aI zd&b6 zr).any zq}qv fm(){for zO{
cG+=erase_if(zc suc,[&](I y){F bw(x,y);});erase_if(zc a1,[&](I y){F bw(y,x);});}}}
qc SP{
qk bO{I O,P;zZ v;};
I iT,iZ,fl;
qf qy(Z bO&a,Z bO&b){F ll(a.P)*b.O>ll(b.P)*a.O;}
zG zG I>>b8(bitset<N>am,qf gH){
zG zG I>>z;
qo(am.any()){
qB x=am zU am.qH(x);z.emplace_back(1,x);qd&v=z.back zq
for(qB i zh i<v zp zL){
I u=v za;qd qt=b6 zE|aI zE;qt=(gH?qt:~qt)&am;am^=qt;
for(qB y=qt zU y<N;y=qt._Find_next(y))v.qb(y);
}
}
F z;
}
qf bk(Z zZ&e6,zG bO>&out,J qj){
if(zl zI)zn
++fl zj(e6 zp==1){zt e6[0];out.qb({zc o,zc p,{x}});zC}
bitset<N>qt ze(I x:e6)qt.set(x);
qd z=b8(qt,qp);qf ce=z zp>1;
if(!ce){
z=b8(qt,X)zj(z zp==1)zn
sort(z zu z zx,[](Z zZ&a,Z zZ&b){F aI[a.front()][b.front()];})zf iZ;
}qw++iT;
for(Z qd&v:z){
zG bO>p zj(!bk(v,p,qj))zn
for(qd&j:p){
out.qb(qO(j));
qo(!ce&&out zp>=2&&qy(out.back(),out[out zp-2])){
bO b=qO(out.back());out.pop_back zq qd&a=out.back zq
a.O+=b.O;a.P+=b.P;a.v.insert(a.v zx,b.v zu b.v zx);
}
}
}
if(ce)stable_sort(out zu out zx,qy);
zC
}
qf iR(ak&q,J qj){
for zO if(zc l>1+(I)b6 zd.qe()||z1<n-(I)aI zd.qe())zn
zZ z(n);iota(z zu z zx,1);zG bO>eL;
if(!bk(z,eL,qj))zn
I p z5 at zW ze(Z qd&b:eL)for(I x:b.v){at zd=++p;q.a[p]=x;}
if(p!=n)zn
for zO{if(at zd<zc l||at zd>z1)F X ze(I y:zc suc)if(at zd>=at zr)zn}
q.qR zq zC
}
qv dD(){if(n<20)F;ak z zj(iR(z,zl+.014)&&z.c<=B){qq=z;qP zq}}
}

I main(){read zq ad.c=1LL<<62;construct(0.)zj(n>1){for(zg<65536 zL)gR za=log((i+.5)/65536.);
for(zg<8&&(!ah||i<2)zL)construct(ft()*.25)zj(!ah)SP::dD()zj(!ah){dG::fF zq construct(0.,qp);
if(!ah){qq=ad;gl(bR*.8);}if(!ah)hn::aD(bR*.81)zj(!ah)iw::fm(bR*.26);
if(!ah)iu::find(bR*.68);}qq=ad;qH()zj(!ah)eB(zl,bR,qp);
if(ah&&zl+.002<bR){iy::fm zq qq=aj;qH zq hR(Q+n*85000.);J fr=.09;
e5 zq J aL=zl;eB(aL,aL+(bR-aL)*fr,X);fE(bR);}}qd&res=ah?aj:ad;

for zJ printf("%d%c",res zR," \n"[i==n]);}
