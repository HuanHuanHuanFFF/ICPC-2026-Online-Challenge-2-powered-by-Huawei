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
#define qb auto
#define qc namespace
#define qd push_back
#define qe inline
#define qf count
#define qg bool
#define qh value
#define qi size
#define qj begin
#define qk break
#define ql struct
#define qm while
#define qn end
#define qo cur
#define qp next
#define qq __builtin_ctzll
#define qr true
#define qs start
#define qt void
#define qu mask
#define qv unsigned
#define qw else
#define qx constexpr
#define qy before
#define qz nth_element
#define qA include
#define qB rank
#define qC release
#define qD sizeof
#define qE reset
#define qF base
#define qG high
#define qH prev
#define qI weak
#define qJ hash
#define qK second
#define qL move
#define qM span
#define qN last
#define qO memcpy
#define qP retain
#define qQ using
#define qR assess
#define qS clamp
#define qT other
#define qU memset
#define qV size_t
#define qW static
#define za [i]
#define zb I i=1;i<=n;++
#define zc <=n;++
#define zd V[x].
#define ze ;for
#define zf [x]
#define zg ;++
#define zh =0;
#define zi I i=
#define zj ;if
#define zk [j]
#define zl F X;
#define zm cpu()
#define zn [N]
#define zo .qi()
#define zp I j=
#define zq I i
#define zr =min
#define zs ();
#define zt [y]
#define zu .qj(),
#define zv qo.a
#define zw I x=
#define zx [k]
#define zy =max
#define zz .qn(),
#define zA [t]
#define zB [u]
#define zC F qr;
#define zD I t=
#define zE .000002*
#define zF .empty()
#define zG qa<
#define zH ab::
#define zI [i-1]
#define zJ [0]
#define zK zq zh i
#define zL I j zh j
#define zM (zb i)
#define zN V zt.
#define zO zg i
#define zP zn,
#define zQ =0 ze
#define zR .a za
#define zS (zw 1;x zc x)
#define zT (zD 1;t zc t)
#define zU za zk
#define zV (zp 1;j zc j)
#define zW zn={}
#define zX V za.
#define zY zg j
#define zZ [zv za]
#define z1 zG I>
#define z2 I y:zd aX
#define z3 zf zt
#line 16 "LaminarPack-short.cpp"
qQ qc std;qQ ll=long long;qx I N=508;J bN=4.52;
qe J zm{F clock()*(1./CLOCKS_PER_SEC);}qc g3{char ey[1<<16];zw 0,y zh
qe I qp(){if(x>=y){x zh y=(I)fread(ey,1,qD ey,stdin)zj(!y)F 0;}F ey[x++];}
ll read(qg f=X){I c=qp zs qm(c<=32&&c)c=qp zs ll a zh qm(c>='0'&&c<='9'){a=a*10+c-'0';c=qp zs}
if(f){I k=1000;a*=k zj(c=='.'){c=qp zs qm(c>='0'&&c<='9'){k/=10;a+=k*(c-'0');c=qp zs}}}F a;}}
uint64_t dq=14536031621304249141ULL;qe uint32_t dL(){dq^=dq<<7;dq^=dq>>9;F(uint32_t)dq;}
qe I aA(I n){F I((uint64_t(dL())*n)>>32);}qe J e8(){F(dL()+.5)*0x1p-32;}
ql bs{I g,e;};qe bs operator+(bs a,bs b){F{a.g+b.g,a.e+b.e};}
qe bs operator-(bs a,bs b){F{a.g-b.g,a.e-b.e};}ql el{I l,r,o,p;z1 aX,suc;};
I n,m;ll B,dr;J bf;el V zn;I Q;bs E zn zn;I bY zP nt;bitset<N>bW zP aK zn;I dl zn;
ql ar{I a zW;ll c zh I g=0,e zh qt qR(){c=dr;g=Q;e zh ll o zQ zM{
zw a za;c+=o*zd p;o+=zd o;bs s=E[a zI]zf;g+=s.g;e+=s.e;}}
J qh()Z{F(g==0&&n>1?-60.:log((J)max(g,1)))-c*bf-zE e;}}qo,af,al;
J ag=-1e60;qg ai=X;qt read(){qQ g3::read;n=read zs ll L=read zs B=read zs bf=1./B;
for zM{Q+=read(1);el&h=V za;h.o=read zs h.p=read zs dr+=L*h.p+read()*h.o;}
for zM for zV E zU.g=read(1);
for zM for zV E zU.e=read(1);m=read zs
for(zi 1;i<=m zO){I u=read(),v=read zs V zB.suc.qd(v);V[v].aX.qd(u);}I cnt zn;
for zM{zX l=read zs zX r=read()zj(!(cnt za=(I)zX aX zo))bY[nt++]=i;}for(zK<n zO){
zw bY za;zd l zy(zd l,1+(I)bW zf.qf());
for(I y:zd suc){zN l zy(zN l,zd l+1);bW zt|=bW zf;bW zt zf=qr zj(!--cnt zt)bY[nt++]=y;}}
for(zi n-1;i>=0;--i){zw bY za;zd r zr(zd r,n-(I)aK zf.qf());
for(z2){zN r zr(zN r,zd r-1);aK zt|=aK zf;aK zt zf=qr;}++dl[zd r];}}qt qP(){
if(qo.c<al.c)al=qo zj(qo.c<=B){J v=qo.qh()zj(v>ag){ai=qr;af=qo;ag=v;}}}
qc ds{ql gV{I u,dK;ll eH;};ql Cut{zG gV>du[N+2];I eN[N+2],cm[N+2],q[N+2];
qW qx I S=0,T=N;qt b3(I x,I y,ll aC){
du zf.qd({y,I(du zt zo),aC});du zt.qd({x,I(du zf zo)-1,0});}qg bfs(){
qU(eN,0,qD eN);eN zJ=1;q zJ zh I h=0,t=1;qm(h<t){zw q[h++];
for(qb&a:du zf)if(a.eH>0&&!eN[a.u])eN[a.u]=eN zf+1,q[t++]=a.u;}F eN[T];}ll push(I x,ll aC){
if(x==T)F aC ze(I&k=cm zf;k<(I)du zf zo zg k){gV&a=du zf zx zj(a.eH>0&&eN[a.u]==eN zf+1){
ll z=push(a.u,min(aC,a.eH))zj(z>0){a.eH-=z;du[a.u][a.dK].eH+=z;F z;}}}eN zf zh F 0;}qt eY(){
qm(bfs()){qU(cm,0,qD cm);qm(push(S,1LL<<60)>0){}}}};Cut fU;I cV zP cP;J pr zn;
qt e4(Z z1&s){ll O=0,P=0 zg cP;
for(I x:s)O+=zd o,P+=zd p,cV zf=cP,fU.du zf.clear()zj(s zo>1){
fU.du zJ.clear zs fU.du zn.clear()ze(I x:s){ll z=zd p*O-zd o*P;
if(z>0)fU.b3(0,x,z);qw if(z<0)fU.b3(x,N,-z)ze(z2)if(cV zt==cP)fU.b3(x,y,1LL<<58);}
fU.eY zs z1 a,b ze(I x:s)(fU.eN zf?a:b).qd(x);
if(!a zF&&!b zF){e4(a);e4(b);F;}}J f=5.*P/(O+5.*P)ze(I x:s)pr zf=f;}
qt fk(){z1 all(n);iota(all zu all zz 1);e4(all);}}qg iF(I l,I r,J qn){
I k=r-l+1 zj(k<2||k>20)zl I id zW,pr[21]={},ok[21]={};I a[21];
for(zK<k zO){zw zv[l+i];a za=x;id zf=1<<i;}for(zK<k zO){
zw a za ze(z2)pr za|=id zt ze(zL<k zY)if(l+j>=zd l&&l+j<=zd r)ok zk|=1<<i;}
Z I L=1<<k;qx ll fT=1LL<<61;qW ll f[1<<20];qW I fx[1<<20];qW qv char cq[1<<20];
fill(f+1,f+L,fT);f zJ zh fx zJ zQ(I s zh s<L-1 zg s)if(f[s]!=fT){if((s&8191)==0&&zm>qn)zl
I v=ok[__builtin_popcount(s)]&~s;qm(v){zp __builtin_ctz(v);v&=v-1 zj(pr zk&~s)Y;
zD s|(1<<j);el&h=V[a zk];ll g=f[s]+ll(fx[s])*h.p zj(g<f zA){f zA=g;fx zA=fx[s]+h.o;cq zA=j;}}}
if(f[L-1]==fT)zl I z=L-1 ze(zi r;i>=l;--i){zp cq[z];z^=1<<j;zv za=a zk;}zC}
qt f0(J qn){I gD=0,l=1 ze(zi 1;i<=n&&zm<qn zO){gD zy(gD,V zZ.r);
if(gD==i){iF(l,i,qn);l=i+1;}}qo.qR zs qP zs}qc bL{qQ Bits=bitset<N>;qQ U=uint64_t;
ql Lot{U free[8]{},aL zh I qp zP qH zP qG=0,a1=0,qB zh qt open(){qp zJ=1 ze zT{
qp zA=t+1;qH zA=t-1;I q=t>>6;free[q]|=U(1)<<(t&63);aL|=U(1)<<q;}qH[n+1]=n;}qt put(I x){
I q=x>>6;U az=free[q]&(~U(0)<<(x&63))zj(!az){U qu=aL&(~U(0)<<(q+1))zj(!qu){qG=n+1;F;}
q=qq(qu);az=free[q];}zp q*64+qq(az);free[q]^=az&-az zj(!free[q])aL^=U(1)<<q;
qG zy(qG,j)zj(j<=a1){--qB zj(j==a1)a1=qH zk;}qp[qH zk]=qp zk;qH[qp zk]=qH zk;}
I qs(I d){if(d<=0)F 1;qm(qB<d)++qB,a1=qp[a1];qm(qB>d)--qB,a1=qH[a1];
F a1+1;}};Bits bE(Z I*eM,I k){if(k<1||k>n)F{};I l=1,r=n+1-k;Bits hz,aX,dn;
for(zK<k zO){zw eM za zj(hz zf||aX zf)F{};l zy(l,zd l-i);r zr(r,zd r-i)zj(l>r)F{};
hz.set(x);aX|=bW zf;dn|=aK zf;}aX&=~hz;dn&=~hz zj((aX&dn).any())F{};I bn zn{},link zn{};
for zM if(!hz za){if(aX za)l zy(l,zX l+1)zj(dn za)r zr(r,zX r-k);I d=aX za?1:zX r;
link za=bn[d];bn[d]=i;}if(l>r)F{};Lot p;p.open zs I m=0,delta zn{}ze(I b=1;b zc b){
for(zp bn[b];j;j=link zk){p.put(dn zk?n+1:V zk.l)zg m;}I h=b-k+1 zj(!m||p.qG<h)Y;
#line 77 "LaminarPack-short.cpp"
int lo=p.start(h-m),hi=min(b+1,p.high);assert(lo>=1&&lo<=hi);++delta[lo];--delta[hi+1];}Bits ans;
for(zD 1,v zh t<=r zg t){v+=delta zA zj(!v&&t>=l)ans.set(t);}F ans;}}qc g0{qx I K=20;
qQ U=qv;I left zP right zP cM zn zP bA zn[K],eS zn[K],aB zP cS zn;
ll aq,eu,ia;I width;qg fI(J qn){for zM{if(!(i&31)&&zm>qn)zl
qb bE=bL::bE(&i,1)zj(bE.none())zl I a=1,b=n;qm(!bE[a])++a;
qm(!bE[b])--b;left za=a;right za=b;}fill(dl,dl+n+1,0)ze zM{
zX l=left za;zX r=right za zg dl[right za];}zC}ll dR[K][2][1024];
qe ll at(I s,I c,I j){F cM[bA[s][c]][bA[s]zk];}qg aY(J qn){width zh
I id zW,qF zW,used zh fill(aB,aB+n+1,0);fill(cS,cS+n+1,0)ze zT{
for zS if(zd l==t){I h=__builtin_ctz(~U(used))zj(h==K){width=K+1;zl}
width zy(width,h+1);id zf=h;used|=1<<h ze(zp t;j<=zd r zY)bA zk[h]=x;cS[zd r]|=1<<h;}
aB zA=used;used^=cS zA;}if(zm>qn||!width)zl ll lower=dr ze zM for(zp 1;j<i zY){
I u=zX o*V zk.p,v=V zk.o*zX p;I af=(aK zU||zX r<=V zk.l)?u:(aK zk za||V zk.r<=zX l)?v:min(u,v);
lower+=af;cM zU zy(0,u-af);cM zk za zy(0,v-af);}if(lower>B)zl
Z I qi=1<<width,az=width/2,lo=1<<az,hi=qi>>az;I ct[K+1]={},bj=0,fn zh
z1 key(qi)ze(zL<qi zY)key zk=ct[__builtin_popcount(j)]++ze zT{
fn+=__builtin_popcount(cS zA);qF zA=bj;bj+=ct[t-fn];}if(zm>qn)zl
qx ll fT=1LL<<61;zG qv char>dC(bj);
zG ll>av[]={zG ll>(qi,fT),zG ll>(qi,fT)};z1 aL[2];
av zJ zJ=lower;aL zJ.qd(0)ze zT{if(zm>qn)zl
I a=(t-1)&1,b=1-a;aL[b].clear zs ll constant[K]ze(I h zh h<width zg h)if(aB zA>>h&1){zw bA zA[h],q zh
for(z2)if(zN r>=t)q|=1<<id zt;eS zA[h]=q;ll z zQ zV if(V zk.r>=t)z+=cM zf zk;
constant[h]=z ze(zp 1;j<lo zY)dR[h]zJ zk=dR[h]zJ[j&(j-1)]+at(t,h,__builtin_ctz(j));
for(zp 1;j<hi zY)dR[h][1]zk=dR[h][1][j&(j-1)]+at(t,h,az+__builtin_ctz(j));}for(I s:aL[a]){
if(!(++aq&8191)&&zm>qn)zl ll qh=av[a][s];av[a][s]=fT;
I ah=aB zA&~s,cK=ah&cS zA zj(cK){if(cK&(cK-1))Y;ah=cK;}qm(ah){
I h=__builtin_ctz(ah);ah&=ah-1 zj(eS zA[h]&~s)Y;I qp=(s|(1<<h))&~cS zA zg eu;
ll v=qh+constant[h]-dR[h]zJ[s&(lo-1)]-dR[h][1][s>>az]zj(v>B){++ia;Y;}if(v>=av[b][qp])Y;
if(av[b][qp]==fT)aL[b].qd(qp);av[b][qp]=v;dC[qF zA+key[qp]]=h;}}
if(aL[b]zF)zl}ar q=qo;I s zQ(zi n;i;--i){I h=dC[qF za+key[s]];
q zR=bA za[h];s=(s|cS za)^(1<<h);}q.qR()zj(s||q.c!=av[n&1]zJ||q.c>B)zl I qB zW;
for zM{zw q zR zj(!x||x>n||qB zf||zd l>i||zd r<i)zl
for(z2)if(!qB zt)zl qB zf=i;}qo=q;qP zs zC}qt aG(J qn){
if(!fI(qn))F;qo=al;f0(qn)zj(!ai)aY(qn);}}J a7 zn;
qt construct(J cu,qg iso=X){I cnt zP rem zW;J hY zn;ll O zP P zn ze(zi n-1;i>=0;--i){
zw bY za;O zf=zd o;P zf=zd p;cnt zf=zd aX zo;qb&s=zd suc;
if(s zo>1)sort(s zu s zz[&](zq,I j){F O za*P zk<O zk*P za;});
for(I y:s)if(zN aX zo==1&&O zf*P zt>O zt*P zf){O zf+=O zt;P zf+=P zt;}
a7 zf=hY zf=5.*P zf/(O zf+5.*P zf)+cu*(e8()-.5)zj(iso)hY zf=ds::pr zf+cu*(e8()-.5);rem zf=dl zf;}
for zT{I aw=t,q zh qm(aw<n&&(q+=rem[aw])<aw-t+1)++aw;J key=-1.e80;I x zh
for zV if(!cnt zk&&V zk.l<=t&&V zk.r<=aw&&hY zk>key){x=j;key=hY zk;}
#line 118 "LaminarPack-short.cpp"
assert(x);cur.a[t]=x;cnt[x]=-1;--rem[V[x].r];for(int y:V[x].suc)--cnt[y];}cur.assess(); retain();}
I ix zP po zP pp zP bz zP a8 zn;I sl zP sr zn;bs cG zn;I f1 zn;qe I le(I x){
I v=bz zf zj(v)F v;v=zd l ze(z2)v zy(v,ix zt+1);F bz zf=v;}qe I ri(I x){
I v=a8 zf zj(v)F v;v=zd r ze(I y:zd suc)v zr(v,ix zt-1);F a8 zf=v;}
qe qt bC(I l,I r,qg qE=X){I*a=zv ze(zi l;i<=r zO){
zw a za;el&h=V zf;ix zf=i;po za=po zI+h.o;pp za=pp zI+h.p;sl za=i-h.l;sr za=h.r-i;cG zI=E[a zI]zf;
if(!qE){for(I u:h.aX)a8 zB zQ(I u:h.suc)bz zB zh}}cG[r]=E[a[r]][a[r+1]];}qt qE(){
qU(bz,0,qD bz);qU(a8,0,qD a8);bC(1,n,qr);}
qe qg shift(I b,I c,I d){if(!d)zC I*z=d>0?sr:sl;I h=abs(d);
for(zp b+1;j<=c zY)if(z zk<h)zl zC}qe qg iS(I a,I b,I d){
if(b==a+1)F ri(zv[b])>=d ze(zi b;i>a;--i){if(sr za<d-b)zl
for(I j:V zZ.suc)if(ix zk>b&&ix zk<=d)zl}zC}qe qg dK(I a,I c,I d){
if(c+1==d)F le(zv[d])<=a+1 ze(zi c+1;i<=d zO){if(sl za<c-a)zl
for(I j:V zZ.aX)if(ix zk>a&&ix zk<=c)zl}zC}ql ax{I a,b,c,d;ll dc;bs dx;
qe qg ok()Z{if(b==c){if(b-a<=d-c)F iS(a,b,d)&&shift(c,d,a-b);F dK(a,c,d)&&shift(a,b,d-c);}
F iS(a,b,d)&&dK(a,c,d)&&shift(b,c,d-c-(b-a));}qe qt gn(){I*p=zv zj(b==c){
dx=E[p[a]][p[b+1]]+E[p[b]][p[d+1]]+E[p[d]][p[a+1]]-cG[a]-cG[b]-cG[d];
dc=ll(po[d]-po[b])*(pp[b]-pp[a])-ll(po[b]-po[a])*(pp[d]-pp[b]);}qw{
dx=E[p[a]][p[c+1]]+E[p[d]][p[b+1]]+E[p[c]][p[a+1]]+E[p[b]][p[d+1]]-cG[a]-cG[b]-cG[c]-cG[d];
dc=ll(po[d]-po[b])*(pp[b]-pp[a])-ll(po[b]-po[a])*(pp[d]-pp[b])
+ll(po[d]-po[c])*(pp[c]-pp[b])-ll(po[c]-po[b])*(pp[d]-pp[c]);}}qe qt apply(){I*p=zv;zw b-a,y=c-b,z=d-c;
if(!y){if(x<=z){qO(f1,p+a+1,x*4);memmove(p+a+1,p+b+1,z*4);qO(p+a+z+1,f1,x*4);}
qw{qO(f1,p+b+1,z*4);memmove(p+a+z+1,p+a+1,x*4);qO(p+a+1,f1,z*4);}}qw if(x==z){
for(zi 1;i<=x zO)swap(p[a+i],p[c+i]);}qw{
qO(f1,p+a+1,x*4);qO(f1+x,p+c+1,z*4);memmove(p+a+z+1,p+b+1,y*4);
qO(p+a+1,f1+x,z*4);qO(p+c+z-x+1,f1,x*4);}qo.g+=dx.g;qo.e+=dx.e;qo.c+=dc zj(y&&x==z){
I u=po[b],v=pp[b];bC(a+1,b);u=po[b]-u;v=pp[b]-v ze(I k=b+1;k<=c zg k){po zx+=u;pp zx+=v;}bC(c+1,d);
}qw bC(a+1,d);}};J aa=1;I fJ zP gR zn zn;qt hr(J ao){J s=0,s2 zh I qf zh
for zM{qb h=[&](I j){F E zU.g-ao*zE E zU.e;};I t zh
for zV if(i!=j&&!bW zU&&zX l+1<=V zk.r&&V zk.l<=zX r+1){
if(aK zU&&(aK za&bW zk).any())Y;gR za[t++]=j;s+=h(j);s2+=h(j)*h(j)zg qf;}
sort(gR za,gR za+t,[&](I x,I y){F h(x)>h(y);});fJ za=t;}
if(qf)aa zy(50.,sqrt(max(0.,s2/qf-(s/qf)*(s/qf))));}qe I cR(I h){zD dL()&7;
if(t<2)F h zj(t<5)F min(h,12)zj(t==5)F min(h,4);F 1+aA(h);}
qe I length(){F 1+__builtin_ctz((dL()&0x3fff)|0x4000);}qe qg fG(ax&u,I fq){
zi 1+aA(n),x=zv za zj(fq<4){qg ib=dL()&1;I h=ib?ri(x)-i:i-le(x)zj(h<1)zl
zp 1+aA(cR(h))zj(ib){u.a=i-1;u.b=u.c=i;u.d=i+j;}qw{u.a=i-j-1;u.b=u.c=i-1;u.d=i;}if(fq>=2&&j>1){
if(ib)u.c=u.d-1;qw u.b=u.a+1;}}qw if(fq<8){if(i==n)zl zp i+1+aA(cR(n-i));u.a=i-1;u.d=j;
if(fq<6){if(dL()&1)u.c=u.b zr(i+length()-1,j-1);qw u.b=u.c zy(i,j-length());}qw{
I l=length(),r=(dL()&1)?l:length()zj(l+r>j-i+1)zl u.b=u.a+l;u.c=u.d-r;}}qw{
I k=fJ zf zj(!k)zl I v=gR zf[aA(min(k,8+aA(48)))];zp ix[v]zj(i+1==j)zl
zD length()zj(i+1<j){if(dL()&1){u.a=i;u.b=u.c=j-1;u.d zr(n,j+t-1);}qw{u.a zy(0,i-t);u.b=u.c=i;u.d=j-1;}}qw{
u.a=j-1;u.d=i;u.b=u.c=(dL()&1)?min(i-1,j+t-1):max(j,i-t);}}zC}ll hR=0,hp=0,ff zh
J gv[65536];qt en(J qs,J aN,qg av){if(!(aN>qs))F;
J dE=av?2.5e8:aa*.65;J e7=av?4e4:aa*.038 ze(I hb zh zg hb){
J f=(zm-qs)/(aN-qs)zj(!(f<1.))qk;J T=dE*pow(e7/dE,f)ze(I k zh k<4096 zg k){
ax v zg hR zj(!fG(v,aA(av?8:12))||!v.ok())Y zg hp;v.gn()zj(!av&&qo.c+v.dc>B)Y;
J eA=av?-J(v.dc):v.dx.g-max(qo.g,1000)*(zE v.dx.e+v.dc*bf);
if(eA<0&&eA<T*gv[dL()&65535])Y;v.apply()zg ff;qP()zj(av&&ai)F;}}}
alignas(64)I W zn zP oldW zn;J ao;qc g5{I lo zP hi zP k0 zP delta zn zn;ll y0 zn zn;qt load(){
for(zw 1;x<=n;x++){I a=0,b zh ll z zQ(zi 1;i<=n;i++)if(i!=x){I c=zX o*zd p,d=zd o*zX p;
if(bW zf za||zX r<=zd l){++a;}qw if(!aK zf za&&zd r>zX l){delta zf[b++]=c-d;z+=max(0,d-c);}}
k0 zf=a;lo zf zy(a,zd l-1);hi zf zr(a+b,zd r-1);sort(delta zf,delta zf+b);y0 zf[a]=z;
for(I t zh t<b;t++)y0 zf[a+t+1]=y0 zf[a+t]+delta zf zA;}}ll h8(I x,I y){
I a zy(lo zf,lo zt-1),b zr(hi zf,hi zt-1)zj(a>b)F 1LL<<55;qm(a<b){zD(a+b)/2;
if(delta zf[t-k0 zf]+delta zt[t+1-k0 zt]<0)a=t+1;qw b=t;}
I d=aK z3||zd r<=zN l?0:max(0,zd o*zN p-zN o*zd p);F max<ll>(d,y0 zf[a]+y0 zt[a+1]-d);}}
I wk zn zn;qt hn(){ao zy(qo.g,1);I u zW,v zW;qW qg good zn zn;
for zS for(I t zh t<fJ zf zg t)good zf[gR zf zA]=qr;
for(I x zh x zc x)for(I y zh y zc y)W z3=E z3.g-lround(zE ao*E z3.e);g5::load zs
for(zw 1;x<=n;x++)for(zL<fJ zf;j++){I y=gR zf zk;
wk z3=lround(min(aa*.47,g5::h8(x,y)*(ao*bf*.22)));W z3-=wk z3;}for(I it zh it<3 zg it){
for zS{I a zP t zQ(I y=1;y zc y)if(good z3)a[t++]=W z3-v zt;
if(t){I h zr(3,(t-1)/5);qz(a,a+h,a+t,greater<I>());u zf=a[h];}}for(I y=1;y zc y){I a zP t zh
for zS if(good z3)a[t++]=W z3-u zf;
if(t){I h zr(3,(t-1)/5);qz(a,a+h,a+t,greater<I>());v zt=a[h];}}}u zJ=-accumulate(v+1,v+n+1,0)/n;
v zJ=-accumulate(u+1,u+n+1,0)/n ze(I x zh x zc x)for(I y zh y zc y)W z3-=u zf+v zt-wk z3;}
alignas(64)float cu[8192];qe J jitter(){uint32_t u=dL(),j=u&4095 zj(j==4095)j=4096+((u>>12)&4095);
F cu zk;}long long ez,dQ,imps,aD;I dO[11]zP ft=760,e6=97,ii=1;
#define Ck(a) oldW[p[a]]
qt eL(){for(I h zh h<=10 zg h)for zS dO[h]zf=h==10?n:min(n,2+I(ft*(.22+h*.17)/x));}
I dv=1,fg=645,aI=0,ep=5;J er=.16,gc=.395;ll eo=0,es=0,et zh
ql Arm{I floor zP qp zP gQ zP ok zn;}fh,gd;qc bT{I aE=7,qM=99,capacity=3;
J bK=.85,cJ=.10,dj=0.,ba=.95;ll eC,eW,im,h9,fB;ql g1{
I qf=0,x[3],y[3];I cm(zp 0)Z{F j>=qf?-1:ix[x zk];}
I dg(zp 0)Z{F j>=qf?0:max(0,-W[x zk][y zk]);}J gB()Z{
qb v=[&](zq){F qS(dg(i)-cJ*aa,0.,ba*aa);};F bK*v(0);}
qg apply(Z ax&q,I&p){I*a=zv;I r[7],m=0,qH=-1;qb key=[&](I j){F oldW[a zk];};
for(zK<qf zO){I z=ix[x za]zj(a[z+1]==y za){++im;r[m++]=z zj(qH<0)qH=z;}qw++h9;}
qg bb=qH>=0&&key(qH)+dj*aa<min(0,key(p))zj(bb){++eW;p=qH;}
r[m++]=q.a;r[m++]=q.d;r[m++]=q.a+q.d-q.b zj(q.b!=q.c)r[m++]=q.a+q.d-q.c;qf zQ(zK<m zO){
I z=r za,v=key(z)zj(z==p||v>=-cJ*aa)Y;zp qf zj(j==capacity&&oldW[x[j-1]]<=v)Y;
if(j==capacity)--j;qw++qf;qm(j&&oldW[x[j-1]]>v){x zk=x[j-1];y zk=y[j-1];--j;}x zk=a[z];y zk=a[z+1]zg eC;
}F bb;}};}qc ab{qx I S=1<<23;I bc,hC[2]={51,51},bu[2];
J gJ[2]={.30,.08};qe I code(I x){F(S/2-x)>>23;}qe I iM(zq){F i!=bc;}
qe I hq(I&a,I&b,I&c,I&d,I m){I r=code(m),aB=iM(r)zj(!bu[aB])F-1;
if(m==a)a+=r*S;qw if(m==b)b+=r*S;qw if(m==c)c+=r*S;qw d+=r*S;F aB;}ql gZ{I*where,qy;};
ql gW{gZ a[512];I used zh qt cV(I&x,I d){a[used++]={&x,x};x+=d;}qt hU(I b=0){
qm(used>b){qb[p,v]=a[--used];*p=v;}}qt dn(I&x){if(x<-S/2){I r=code(x),k=iM(r);
cV(x,r*S);cV(bu zx,-1);}}};}ql em{I f[3],g[3],gy;J bx=0.,bw=0.,dH,aC;qg au;
qt cL(Z bT::g1&wait,qg iJ,I k=0){
gy=wait.qf ze(zK<3 zO){f za=wait.cm(i);g za zr(250000,wait.dg(i));}
au=(bT::aE&2)&&(bT::qM<0?gy||k<-1-bT::qM:k<bT::qM);bw=iJ?bT::bK:0.;
dH=bT::cJ*aa;aC=bT::ba*aa;
bx=beta*max(g zJ+bw*qS(g[1]-dH,0.,aC),bw*aC)+.01;}
qe J b3(I a,I b,I c,I d,I x,I y,I z,zD 0){I qH[2]={},s zQ(zK<gy&&s<2 zO){
I h=f za zj(h!=a&&h!=b&&h!=c&&h!=d)qH[s++]=g za;}zp min(x,y),k zr(z,t),l zy(j,k),m zr(max(x,y),max(z,t));
I iV=qS(-min(j,k),0,250000),iJ=qS(-min(l,m),0,250000);I p zy({iJ,min(qH zJ,iV),qH[1]});
F beta*(max(0,qH zJ-iV)+bw*qS(p-dH,0.,aC));}I ac;J beta,eg,dB;
J an,qK;ax qL,bk;I qp,aH;qe qt fV(J h,I a,I b,I c,I d,I nx){
if(h>an){qK=an;bk=qL;aH=qp;an=h;qL.a=a;qL.b=b;qL.c=c;qL.d=d;qp=nx;}qw{
qK=h;bk.a=a;bk.b=b;bk.c=c;bk.d=d;aH=nx;}}
template<qg reverse>qe qt a9(I a,I b,I d){++aD;I*p=zv;
zw W[p[a]][p[b+1]],y=W[p[b]][p[d+1]],z=W[p[d]][p[a+1]];I qI zr(x,min(y,z)),aF=-1 zj(qI<-zH S/2){
I iK zh aF=zH hq(x,y,z,iK,qI);qI zr(x,min(y,z))zj(aF<0||qI<-zH S/2)F;}
ll dc=ll(po[d]-po[b])*(pp[b]-pp[a])-ll(po[b]-po[a])*(pp[d]-pp[b])zj(qo.c+dc>B)F;
J h=x+y+z-Ck(a)-Ck(b)-Ck(d)-beta*max(-250000,min(0,qI))-dB*dc+eg*jitter zs
if(aF>=0)h-=zH gJ[aF]*aa zj(au&&h>qK-bx)h+=b3(a,b,b,d,x,y,z);
if(h>qK)fV(h,a,b,b,d,qI==x?a:qI==y?d:a+d-b);}template<qg reverse>qe qt eB(zq,I j){
++aD;I*p=zv;zw W[p zI][p zk],y=W[p zk][p[i+1]];I z=W[p[j-1]][p za],t=W[p za][p[j+1]];
I qI zr(min(x,y),min(z,t)),aF=-1 zj(qI<-zH S/2){aF=zH hq(x,y,z,t,qI);
qI zr(min(x,y),min(z,t))zj(aF<0||qI<-zH S/2)F;}
ll dc=ll(po zk-po za)*(pp za-pp zI)-ll(po za-po zI)*(pp zk-pp za)
+ll(po zk-po[j-1])*(pp[j-1]-pp za)-ll(po[j-1]-po za)*(pp zk-pp[j-1])zj(qo.c+dc>B)F;
J h=x+y+z+t-Ck(i-1)-Ck(i)-Ck(j-1)-Ck(j)-beta*max(-250000,min(0,qI))-dB*dc+eg*jitter zs
if(aF>=0)h-=zH gJ[aF]*aa zj(au&&h>qK-bx)h+=b3(i-1,i,j-1,j,x,y,z,t);
if(h>qK)fV(h,i-1,i,j-1,j,qI==x?i-1:qI==y?i:qI==z?j-1:j);}
template<I bJ>qe I fS(Arm&f,Z I*aw,I hO){
Z zw bJ>0?ac:n-ac,qN=n-x;I*p=zv;I hE zP ew zP cw zP in zn;I f2=n,gr=n,gQ=n;
for(zD 1;t<=qN zg t){zi x+t,j=bJ>0?i:n+1-i;I a=bJ>0?i:n-i,b=ac;
I iE=bJ>0?W[p[b]][p[a+1]]:W[p[a]][p[b+1]];I bn=bJ>0?W[p[a]][p[b+1]]:W[p[b]][p[a+1]];
f.ok zA=iE-(oldW[p[a]]/2)>=hO;in zA=bn-(oldW[p[a]]/2)>=hO;I left=bJ>0?sl zk:sr zk,right=bJ>0?sr zk:sl zk;
hE zA=f2 zr(f2,right);f.floor zA=gr zr(gr,left);I z=left ze(I y:(bJ>0?V[p zk].aX:V[p zk].suc)){
I s=(bJ>0?ix zt:n+1-ix zt)-x zj(s>0)z zr(z,s-1);qw if(bJ<0)gQ zr(gQ,-s);}ew zA=z;
if(bJ<0)f.gQ zA zr(gQ,gr);}I bY=0,hN=qN+1,qp=qN+1,qf zh I ca zn ze(zD qN;t>=1;--t){
f.qp zA=qp zj(f.ok zA)qp=t;ca zA=hN zj(in zA)hN=t;}f.qp zJ=qp ze(zD qN-1;t>=1;--t){
if(ew[t+1]<t)cw[bY++]=t+1;qm(bY&&ew[cw[bY-1]]>=t)--bY;
I qn zr(t+min(hE zA,aw zA),bY?cw[bY-1]-1:qN);qf+=qn-t zj(f.ok zA){
if(bJ>0)for(I u=t+1;u<=qn zg u)a9<X>(ac,ac+t,ac+u);
qw for(I u=t+1;u<=qn zg u)a9<qr>(ac-u,ac-t,ac);}qw{
if(bJ>0)for(I u=ca zA;u<=qn;u=ca zB)a9<X>(ac,ac+t,ac+u);
qw for(I u=ca zA;u<=qn;u=ca zB)a9<qr>(ac-u,ac-t,ac);}}F qf;}
qe qt eF(Z I*aw){I hO=I(-aa*(er+e8()*(gc-er)));
++eo;ll qy=aD;I qf=fS<1>(fh,aw,hO);qf+=fS<-1>(gd,aw,hO);I aC=n-ac;
for(zD 1;t<=ac zg t){aC zr(aC,gd.gQ zA);qm(aC&&fh.floor[aC]<t)--aC zj(!aC)qk;
I qn zr(aw zA,aC);qf+=qn zj(gd.ok zA){for(I u=1;u<=qn zg u)a9<X>(ac-t,ac,ac+u);}
qw for(I u=fh.qp zJ;u<=qn;u=fh.qp zB)a9<X>(ac-t,ac,ac+u);}
aI=(aI*15+qf)/16;es+=aD-qy;et+=qf;}qt scan(){qK=an=-1e100;
Z I*aw=dO[aA(1000)<ii?10:aA(10)];Z zw ac;I*p=zv zj(aA(100)<e6){
for(zi max(1,x);i<=min(x+1,n)zO){I l=le(p za),r=ri(p za)ze(zp l;j<=r zY){
if(j<i-1){if(ri(p zk)<i)Y;eB<qr>(j,i);}if(j>i+1){if(le(p zk)>i)Y;eB<X>(i,j);}}}}
if(dv==2||(dv&&aI>=fg&&aA(100)>=ep)){eF(aw);F;}ll cq=aD;I aC=n;
for(I b=x+1;b<n zg b){aC zr(aC,sr[b])zj(!aC)qk;I qn zr(b+min(aC,aw[b-x]),n);
if(le(p[b+1])>x+1)Y;a9<X>(x,b,b+1)ze(I d=b+2;d<=qn zg d){if(sl[d]<b-x)qk;qg bad=X;
for(I j:V[p[d]].aX)if(ix zk>x&&ix zk<=b){bad=qr;qk;}if(bad)qk;a9<X>(x,b,d);}}aC=n;
for(I b=x-1;b>0;--b){aC zr(aC,sl[b+1])zj(!aC)qk;I beg zy(b-min(aC,aw[x-b]),0)zj(ri(p[b])<x)Y;
a9<qr>(b-1,b,x)ze(I a=b-2;a>=beg;--a){if(sr[a+1]<x-b)qk;qg bad=X;
for(I j:V[p[a+1]].suc)if(ix zk>b&&ix zk<=x){bad=qr;qk;}if(bad)qk;a9<qr>(a,b,x);}}aC=n;
for(I a=x-1;a>=0;--a){aC zr(aC,sr[a+1])ze(I j:V[p[a+1]].suc)if(ix zk>x)aC zr(aC,ix zk-x-1)zj(!aC)qk;
I qn zr(n,x+min(aC,aw[x-a]))ze(I d=x+1;d<=qn zg d){if(sl[d]<x-a)qk;a9<X>(a,x,d);}}
aI=(15*aI+I(aD-cq))/16;}};I cl=36,eb=9,c2=6;
ll d4=0,dZ=0,de zh I bp=3,dp=100;ll hF,hD,gE,rok;
template<I D>qg bv(em&f,Z ax*aG=nullptr){Z zw D>0?f.ac:n-f.ac;I*p=zv;
qb aB=[](zq){F D>0?i:n+1-i;};qb node=[&](zq){F p[aB(i)];};
qb ao=[&](zq,I j){F D>0?W[p za][p[j+1]]:W[p[n-j]][p[n-i+1]];};
qb rm=[](zq){F D>0?sr za:sl[n+1-i];};qb lm=[](zq){F D>0?sl za:sr[n+1-i];};
ql gX{I a,c,v,w;J key;};gX di[10];I qf zh qb bY=[&](I a,I c){if(!rm(a+1))F;
if(D>0?le(p[c+1])>a+1:ri(p[n-c])<n-a)F;I v=ao(a,c),w=ao(c,a)zj(aG){I qI zr(v,w);
if(qI>=-zH S/2||zH code(qI)!=zH bc||!zH bu zJ)F;
qI==v?v+=zH bc*zH S:w+=zH bc*zH S zj(min(v,w)<-zH S/2)F;
di[qf++]={a,c,v,w,0.};F;}if(min(v,w)<-zH S/2)F;
J key=v+w-ao(a,a)-ao(c,c)-f.beta*min(0,min(v,w))*.83+f.eg*jitter zs
if(qf==c2&&key<=di[qf-1].key)F;I dD=qf<c2?qf++:qf-1;
qm(dD&&di[dD-1].key<key){di[dD]=di[dD-1];--dD;}di[dD]={a,c,v,w,key};}zj(aG){++hF;
I h[]={aG->a,aG->a+aG->d-aG->b,aG->d}ze(zL<3 zY)for(I k=j+1;k<3 zg k){
I a=D>0?h zk:n-h zx,c=D>0?h zx:n-h zk zj((bp==3||x==a||x==c)&&c>=a+2&&c<n)bY(a,c);}}qw if(x<n){
for(I c=x+2;c<n zg c)bY(x,c)ze(I a zh a<x-1 zg a)bY(a,x);}I ml zP mr zn;qg gN=X ze(I u zh u<qf zg u){
++dZ;qb[a,c,v,w,ignore]=di zB;I ir=c-a,gL=a,hi=c ze(I d=c+1;d<=min(n,c+cl)zg d){
if(lm(d)<ir)qk;qg bad=X zj(d>c+1)for(I y:(D>0?V[node(d)].aX:V[node(d)].suc)){
zD aB(ix zt)zj(t>a&&t<=c){bad=qr;qk;}}if(bad)qk;hi=d;}if(hi==c)Y;ml[c]=mr[c]=n;
for(zi c-1;i>a;--i){ml za zr(ml[i+1],lm(i+1));mr za zr(mr[i+1],rm(i+1));}I dh=n;
I ox=D>0?po[c]-po[a]:po[n-a]-po[n-c];I px=D>0?pp[c]-pp[a]:pp[n-a]-pp[n-c];
for(I b=a+1;b<=min(c-1,a+cl)zg b){dh zr(dh,rm(b))zj(!dh)qk;
for(I y:(D>0?V[node(b)].suc:V[node(b)].aX)){zD aB(ix zt)zj(t<=c)gL zy(gL,t);}if(gL>b)Y;
I qn zr({hi,b+dh,b+ir+mr[b]})ze(I d zy(c+1,b+ir-ml[b]);d<=qn zg d){if(b==a+1&&d==c+1)Y;
++de;gE+=aG!=nullptr;I oy=D>0?po[d]-po[b]:po[n-b]-po[n-d];I py=D>0?pp[d]-pp[b]:pp[n-b]-pp[n-d];
ll dc=D*(ll(px)*oy-ll(ox)*py)zj(qo.c+dc>B)Y;I m=ao(b,d),t=ao(d,b);
I qI zr(min(v,w),min(m,t))zj(qI<-zH S/2)Y;
J z=v+w+m+t-ao(a,a)-ao(b,b)-ao(c,c)-ao(d,d)-f.dB*dc-f.beta*max(-250000,min(qI,0))+f.eg*jitter zs
if(aG){++rok;z-=zH gJ zJ*aa;}
if(f.au&&z>f.an-f.bx)z+=D>0?f.b3(a,b,c,d,v,w,m,t):f.b3(n-d,n-c,n-b,n-a,v,w,m,t)zj(z>f.an){
f.bk=f.qL;f.aH=f.qp;f.qK=f.an;f.an=z;gN=qr;
if(D>0){f.qL.a=a;f.qL.b=b;f.qL.c=c;f.qL.d=d;}qw{f.qL.a=n-d;f.qL.b=n-c;f.qL.c=n-b;f.qL.d=n-a;}
I where=qI==v?a:qI==w?a+d-b:qI==m?d:a+d-c;f.qp=D>0?where:n-where;}}}}if(aG&&gN)++hD;F gN;}
qc bZ{J out zP in zP err zh ll fD=0,ee zh ql h2{I x,y,w;J qh;};
h2 eP[128];I qf=0,hj=2100,qN zh I eV zn zP iN=1;J hZ=.039,bh=.1,dg=.25,fY=.03;
qt init(){for(zK zc i)qO(eV za,W za,qD W za);}qt sample(I k,J qh){
zw zv zx,y=zv[k+1];eP[qf++]={x,y,eV z3,qh};}qt cD(qg eh){
J bl=eP[qf-1].qh ze(zi qf-1;i>=0;--i){qb[x,y,w,qh]=eP za zj(i+1<qf||!eh){
J gap=(bl-qh)*ao;J cT=(-w+out zf+in zt)zj(cT>bh*aa){
J e=qS(gap-cT,-aa,aa)zg fD;err+=abs(e);
out zf=qS((1.-hZ*fY)*out zf+hZ*e,-dg*aa,dg*aa);
in zt=qS((1.-hZ*fY)*in zt+hZ*e,-dg*aa,dg*aa);}}bl zy(bl,qh);}qf zh}
qt sync(){if(dQ-qN<hj)F zg ee;qN=dQ;
I x zP y zn ze(zK zc i)x za=I(out za),y za=I(in za);
for(zK zc i)for(zL zc j)W zU=eV zU-x za-y zk;
I*p=zv ze(zK zc i)oldW[p za]=W[p za][p[i+1]];}}qc c7{
qx I f6=4096,g2=f6*4,f8=8192;qQ U=uint64_t;ql bG{U a[8]{};
qt set(zq){a[i>>6]|=U(1)<<(i&63);}qt gm(zq){a[i>>6]&=~(U(1)<<(i&63));}
qg cb(zq)Z{F(a[i>>6]>>(i&63))&1;}qg aS(Z bG&b)Z{
U v zQ(zL<8 zY)v|=a zk&b.a zk;F v!=0;}};ql aV{bG am,aR;U aX[16],qJ;I d,bn,gb;
qg c9;};ql bt{ll dc;J val;float qB;I qH,hl,k,qp;};aV GA[f6],GB[f6];
bt ap[g2],aL[f6];I dG zn[f6],aB[f8],bi,a3;bG bg zP qC zP ie zP b4 zn;
I fF zn zP cnt zn;U bR zP op zP table[64][256];
J w zn zP ha zP cI,gh,gs=-1.25,eJ=-.22,gamma=-.11,hB=-.016;qg dK;
I bq=7,eZ zh J a4=0,fp=89;J used=0.,ip=.862;
I cp=640,cd=120,aw=12,eU=1;qe I rk(I x){F dK&&x?n+1-x:x;}
ll gK=0,gu=0,hH=0,fH=0,d5=0,gM zh J cN,bm;ar aT;
I gO zP fX zP hA zP fE zn;qg c4=X;J cj=.285,shift=0.,gf zn;qt aH(){shift=0.;
for zT{zw aT.a[rk(t)],k=rk(ix zf);gO zA=k;fX zx=t;hA zx=gO[t-1];fE[gO[t-1]]=k;}
fE[gO[n]]zQ(zK zc i){J v zy(cI,w za[fE za]);gf za=v;shift+=cj*(v-ha za);}}
qe J df(I k,Z bG&r){zw fE zx;J a=k==n||r.cb(k+1)?ha zx:cI;
J b=!x||r.cb(x)?gf zx:cI;F a+cj*(b-a);}qe I fQ(Z aV&z,I t,I k){
F z.gb+z.am.cb(gO zA)-(fX zx<=t);}qt cL(){I*p=zv;
aV&bD=GA zJ;bD={};bD.c9=qr;bD.bn zh aL zJ={0,0.,0.f,0,0,0,-1};a3=1;
J q=zE max(qo.g,1);gh zy(qo.g,1)*bf;cI=0.;U x=1399123439 ze(zK zc i){
qC za={};ie za={};bg za={};b4 za={};cnt za zh I u=p[rk(i)];
op za=dK?(U(V zB.o)<<32)+V zB.p:(U(V zB.p)<<32)+V zB.o;x^=x<<13;x^=x>>7;x^=x<<17;bR za=x ze(zL zc j){
I v=p[rk(j)];I r=dK?E[v]zB.e:E zB[v].e;w zU=(dK?W[v]zB:W zB[v])+lround(zE ao*r)-q*r;
if(w zU>=aa*gs||j==i+1)b4 za.set(j);}ha za=w za[i==n?0:i+1];cI+=ha za;}
cI=cI/(n+1)+eJ*aa;aH()ze zM{I u=p[rk(i)];Z el&h=V zB;
ie[dK?n+1-h.l:h.r].set(i);qC[max(dK?n+1-h.r:h.l,i-cd)].set(i);Z qb&eS=dK?h.suc:h.aX;
if(eS zF)bD.aR.set(i)ze(I v:eS){
zp rk(ix[v])zj(!bg za.cb(j)){bg za.set(j);fF zk[cnt zk++]=i;}}bD.am.set(i);bD.qJ^=bR za;}
aL zJ.val=shift-df(0,bD.am)ze(zD 2;t zc t)for(I q zh q<8 zg q)qC zA.a[q]|=qC[t-1].a[q];
U bj zQ zV{if(!(j&31))bD.aX[j/32]=bj;bj+=op zk;}
for(zL<=n/8 zY)for(I k=1;k<256 zg k){zi j*8+__builtin_ctz(k);table zk zx=table zk[k&(k-1)]+(i<=n?op za:0);}
}qe U qy(Z aV&g,I k){zi k>>5,b=i*4;qv r=qv(g.am.a[k>>6]>>(i%2*32))&((1u<<(k&31))-1);
F g.aX za+table[b][r&255]+table[b+1][(r>>8)&255]+table[b+2][(r>>16)&255]+table[b+3][r>>24];}qc f7{
J cj=.41,aC=1.25;float bl zn zn;qt init(){for zM{
zw zv[rk(i)],r=dK?n+1-zd l:zd r;ll af zQ(zD n;t>=i;--t){if(t<r&&!bg[t+1].cb(i)){
af+=ll(I(op za))*I(op[t+1]>>32)-ll(I(op za>>32))*I(op[t+1]);af zy(af,0LL);}qw af zh
bl zA za=float(cj*min(aC*aa,gh*af));}}}qe J e5(Z aV&g,I t,I first){
if(first>t)F 0.;J q=0. ze(zi first>>6;i<=(t>>6)zO){
U az=g.am zR zj(i==t>>6)az&=~U(0)>>(63-(t&63));
qm(az){q+=bl zA[64*i+qq(az)];az&=az-1;}}F q;}}qe float hS(){
if(bi<=cp)F-1e30f;
qz(ap,ap+cp,ap+bi,[](Z bt&a,Z bt&b){F a.qB>b.qB;});bi=cp;
F ap[cp].qB;}qg optimize(J qn){J br=ag;cL zs f7::init zs aV*au=GA,*qp=GB;
for zT{if(zm>=qn)zl bi zh float c5=-1e30f ze(I g zh g<a3 zg g){
if(!(g&255)&&zm>=qn)zl aV&z=au[g]zg hH;I f=0,ak zQ(zK<8 zO){
U az=z.am zR zj(!f&&az)f=i*64+qq(az);U d=az&ie zA zR zj(d){
if(ak||(d&(d-1))){ak=-1;qk;}ak=i*64+qq(d);}}if(ak<0)Y;
if(t-f>cd){if(ak&&ak!=f)Y;ak=f;}J ig=f7::e5(z,t,f);
I d=z.d+z.am.cb(t);qb b3=[&](I k){++gK;I nd=d-(k<=t),bd=fQ(z,t,k)zj(min(nd,bd)>aw)F;
U a=qy(z,k);ll eA=ll(I(op zx))*I(a>>32)-ll(I(a))*I(op zx>>32);J val=-1e100;I iC=-1;
for(I h=z.bn;h>=0;h=aL[h].qp){++gu;J r=aL[h].val+w[aL[h].k]zx zj(r>val)val=r,iC=h;}
val-=gh*eA zj(z.am.cb(k-1))val+=(1.-cj)*(cI-ha[k-1]);
I b=hA zx zj(z.am.cb(b))val+=cj*(cI-gf[b])zj(t==n)val+=w zx zJ-df(k,z.am);
J iR=c4?nd+cj*(bd-nd):J(min(nd,bd));
float a7=val+ig-(k<=t?f7::bl zA zx:0.f)+aa*iR*(gamma+hB*iR);
if(eU&&((k==t&&z.c9)||(k==gO zA&&!z.gb)))a7=1e30f zj(a7<c5)F;
ap[bi++]={aL[iC].dc+eA,val,a7,iC,g,k,nd}zj(bi==g2)c5=hS zs}zj(ak){
if(z.aR.cb(ak)&&qC zA.cb(ak))b3(ak);}qw{for(zK<8 zO){
U az=z.aR zR&qC zA zR zj(!az)Y zj(gs>-9.){U h7 zh
for(I h=z.bn;h>=0;h=aL[h].qp)h7|=b4[aL[h].k]zR zj(i==f/64)h7|=U(1)<<(f&63);az&=h7;}
qm(az){I k=i*64+qq(az);az&=az-1;b3(k);}}}}if(!bi)zl hS zs fH+=bi;
if(t==n)qk;qU(aB,0,qD aB);a3 zQ(I h zh h<bi zg h){qb u=ap[h];I k=u.k;
dG zA[h]=(u.qH<<9)+k;Z aV&z=au[u.hl];bG r=z.am;r.gm(k);
U qJ=z.qJ^bR zx;I dD=qJ&(f8-1);qm(aB[dD]){qb&br=qp[aB[dD]-1];
if(br.qJ==qJ&&!memcmp(&br.am,&r,qD r))qk;dD=(dD+1)&(f8-1);}if(!aB[dD]){
aV&y=qp[a3];aB[dD]=++a3;y=z;y.qJ=qJ;y.am=r;y.gb=fQ(z,t,k);
y.d=u.qp;y.bn=-1;y.c9=!y.d;y.aR.gm(k)ze(zK<cnt zx zO){
I v=fF zx za zj(!r.aS(bg[v]))y.aR.set(v);}for(zi(k>>5)+1;i<=n/32 zO)y.aX za-=op zx;}
aV&y=qp[aB[dD]-1];u.qp=y.bn;y.bn=h;u.val-=df(k,r);aL[h]=u;}swap(au,qp);}
++d5;cN=-1e90;I at=-1;
for(zK<bi zO)if(ap za.val>cN&&qo.c+ap za.dc<=B)cN=ap za.val,at=i zj(at<0)zl
ar cx=qo;cx.a[rk(n)]=zv[rk(ap[at].k)];
for(zi n-1,h=ap[at].qH;i;--i){I z=dG za[h];cx.a[rk(i)]=zv[rk(z&511)];h=z>>9;}cx.qR zs
if(cx.qh()>ag+1e-14){++gM;af=cx;ag=cx.qh zs
bm+=100.*(exp(ag)-exp(br))/(Q+100000*(n-1));}zC}qg cg=X;qt fi(J aj){
if(!cg&&aj>=.25){aT=af;cg=qr;}}qt final(J qn){J qj=zm;
if(qj+.004>=qn)F;qo=af;qE zs a4=0. zj(!cg)aT=qo ze zM{zw zv za;
a4+=min(i-le(x),120)+min(ri(x)-i,120);}a4*=.5/n zj(a4>fp)F;
J aN=qj+(qn-qj)*(a4>53?.55:.92);J gq=sqrt(480./n)*qS(sqrt((aN-qj)/.49),.25,1.1);
I qF=qS(I(cp*gq),64,1800),dk zh J d9=0. ze(zK<bq zO){J a=zm,left=aN-a;
if(left<.004||dk>=3)qk;dK=(i+eZ)&1;qo=af;qE zs c4=i>=3;cp=qF zj(i>=2){
cp=qS(I(qF*(.72+e8()*.93)),64,2048);cd=43+aA(137);gs=-.95-.55*e8 zs
gamma=-.038-.14*e8 zs eJ=-.095-.215*e8 zs hB=-.004-.018*e8 zs}if(d9>0){if(left<d9*74)qk;
cp zr(cp,I(min(3000.,left*.82/d9)));}J cV=ag zj(!optimize(aN))qk;J dP=(zm-a)/cp;
d9=d9?.4*d9+.6*dP:dP zj(ag>cV+1e-14)dk zh qw++dk;}used+=zm-qj;}}qc g7{
J qh zP gP;J hd(I t){F qS(.83*qh zA,-.65*aa,.65*aa);}
qt iv(I t,J qp){J y zy(0.,qp)-max(0,-W[zv zA][zv[t+1]]);
J a=qS(y,-2.*aa,2.*aa);gP+=.0017*(a-gP);qh zA+=.116*(a-gP-qh zA);}}qc as{
I aE=1,fs=5;J dj=.09,hk=.35,fL=.14,gG=.69;ll fv,fC,gN,d7;
ql fe{ax a5,qT;I bo,qF,qf;J aF,gb;qg dT;
qt reverse(zH gW&db){db.hU(qF);I a=a5.a,b=a5.b,c=a5.c,d=a5.d;
ax m{a,a+d-c,a+d-b,d,0,{}};m.gn zs m.apply()ze(zq:{a,b,c,d})oldW zZ=W zZ[zv[i+1]];
--bZ::qf;}};}I d6=7;J hm=.275,il=.067,hW=.94;J ik=.47,iG=.59,ef=.024,h9=.32;
J fl=1.,iz=.50,hV=1.012,dY=2.3,dP=.8;I ic=9,hh=43,fm=40,fK=3;qc ej{
qx I K=4;I aW zP bh zP aM,gS zP target zn zP bI zn;I q,cs[K]zP qi[K];
qg cz(zq){for(I k zh k<bI za zg k){zp target za zx zj(bh zk==aM)Y;
if(!aW zk){aW zk=i;zC}}for(I k zh k<bI za zg k){zp target za zx zj(bh zk==aM)Y;
bh zk=aM zj(cz(aW zk)){aW zk=i;zC}}zl}qg fO(qg){for zM{
aW za=gS za=bI za zQ(zp i+1;j zc j){
zw zv za,y=zv zk zj(aK z3||zd r<=zN l)target za[bI za++]=j;}}
for(zi n;i;--i){++aM;cz(i);}q zQ zM if(aW za)gS[aW za]=i;qw++q;
if(q>K||q<2)zl q zQ zM if(!aW za){qi[q]zh
for(zp i;j;j=gS zk)cs[q][++qi[q]]=zv zk zg q;}zC}}
qc g4{qQ fc=qv char;qx J eO=-1e90;qx I aC=80000000;
I d[4],x[4]zP ch zP r zP O[4]zP P[4]zP lo[4]zP hi[4]zn;
I fP[4][4]zP qs[4]zP cD[4]zP beg zP L zP H zn;
I iO zn zP bY zn zP aM zn zP aQ zP left[4][4]zP right[4][4]zn;ql iL{I r=0,m=0,c zh
unique_ptr<J[]>ey;unique_ptr<I[]>dX;unique_ptr<fc[]>trace;qt reserve(I a,I b,I t){
if(r<a)ey.qE(),ey.qE(new J[r=a])zj(m<b)dX.qE(),dX.qE(new I[m=b]);
if(c<t)trace.qE(),trace.qE(new fc[c=t]);}}dw;J a zn zP b zn zP z zn zP w zn zP co;
I gU,aq,hG,used;qe J d8(zq,I k,I y){
F co*(ll(O za[d za]-O za zx)*zN p-ll(P za[d za]-P za zx)*zN o);}qt hI(I dJ){I id[]={0,1,2,3};
for(zK<ej::q zO)for(zL<i zY)if(ej::qi[id za]>ej::qi[id zk])swap(id za,id zk);
for(zK<4 zO){d za=i<ej::q?ej::qi[id za]:0 ze(I u=1;u<=d za zg u){
I y=x za zB=ej::cs[id za]zB;ch zt=i;r zt=u;O za zB=O za[u-1]+zN o;P za zB=P za[u-1]+zN p;}}
for(zK<4 zO){for(I u=1;u<=d za zg u){I y=x za zB;lo za zB zy(zN l,lo za[u-1]+1);
for(zL<4 zY)fP zU zB=fP zU[u-1]ze(I p:zN aX)fP za[ch[p]]zB zy(fP za[ch[p]]zB,r[p]);}
hi za[d za]=n ze(I u=d za;u;--u)hi za[u-1]zr(V[x za zB].r,hi za zB)-1;}I m zQ zM{
I y=zv za;aQ zt=i zj(ch zt)beg[++m]=i;}beg[m+1]=n+1 ze(zp 1;j<4 zY){I k zQ(I u zh u<=d zk zg u){
if(u>dJ)lo zk zB zy(lo zk zB,aQ[x zk[u-dJ]])zj(u+dJ<d zk)hi zk zB zr(hi zk zB,aQ[x zk[u+dJ+1]]-1);
qm(k<d zJ&&fP zJ zk[k+1]<=u)++k;qs zk zB=fP zk zJ zB;cD zk zB=k;}}
for(zi 1;i<4 zO)for(zp 1;j<4 zY)if(i!=j){I a=0,b zQ(I u zh u<=d za zg u){
qm(a<=d zk&&(hi zk[a]<lo za zB||a<fP zU zB))++a;qm(b<d zk&&lo zk[b+1]<=hi za zB&&fP zk za[b+1]<=u)++b;
left zU zB=a;right zU zB=b;}}I l=0,h zQ(zK<=m zO){qm(h<d zJ&&lo zJ[h+1]-h-1<=i)++h;
qm(l<d zJ&&hi zJ[l]-l<i)++l;L za zy(l,beg[max(0,i-dJ)]-i);H za zr(h,beg[min(m,i+dJ)+1]-1-i);}
J g zy(1,qo.g);co=g*bf;qb av=[&](I u,I v){F E zB[v].g-zE g*E zB[v].e;};
for(I v=1;v zc v){J qF=av(x[ch[v]][r[v]-1],v)ze(I u zh u zc u)w zB[v]=av(u,v)-qF;}
for(I u zh u zc u)for(I k zh k<=d zJ zg k){a zB zx=w[x zJ zx]zB;b zB zx=w zB[x zJ zx];z zB zx=d8(0,k,u);}}
qQ D2[[gnu::vector_size(16)]]=J;qQ I2[[gnu::vector_size(16)]]=long long;
qe D2 load(Z J*p){D2 v;qO(&v,p,16);F v;}
qe I2 fA(Z ll*p){I2 v;qO(&v,p,16);F v;}
qe qt store(qt*p,Z qb&v){qO(p,&v,16);}qe D2 mx(D2 x,D2 y){F x>y?x:y;}
J aY(I dJ,ar&out,J qn){aq=hG=used=gU zh if(!ej::fO(X)||ej::q>4){gU=2;F eO;}
hI(dJ);I K=d zJ+1,A=d[1]+1,B=d[2]+1,C=d[3]+1,sz=B*C*K;dw.reserve(4*sz,A*B*C,min(aC,A*sz));
J*ey=dw.ey.get zs I*dX=dw.dX.get zs fc*trace=dw.trace.get zs qU(aM,-1,qD aM);
I v[4]={},c1[]={0,0,C,1}ze(I&u=v[1];u<A zg u)
for(I v2=left[1][2]zB;v2<=right[1][2]zB zg v2){v[2]=v2;
for(I v3 zy(left[1][3]zB,left[2][3][v2]),e zr(right[1][3]zB,right[2][3][v2]);v3<=e zg v3){
if(!(hG++&1023)&&zm>=qn){gU=1;F eO;}v[3]=v3;I h=u+v2+v3;I l=L[h],p=H[h],id=v2*C+v3;
for(zi 1;i<4 zO){zp v za;l zy(l,max(qs zU,lo zU-h));p zr(p,min(cD zU,hi zU-h));}
if(l>p)Y zj(aq+p-l+1>aC){gU=3;F eO;}dX[u*B*C+id]=aq-l;fc*hx=trace+aq;
aq+=p-l+1;ll gT zn;qU(gT+l,0,(p-l+1)*qD(ll));J*fR=ey+id*K;
I qN[]={0,x[1]zB,x[2][v2],x[3][v3]}ze(zi 1;i<4 zO){J*bU=fR+i*sz zj(!v za){
fill(bU+l,bU+p+1,eO)zj(!h)bU zJ zh Y;}zp v2-(i==2),k=v3-(i==3);
if(aM zk zx!=u-(i==1)){fill(bU+l,bU+p+1,eO);Y;}I ll zy(l,iO zk zx),rr zr(p,bY zk zx);
if(ll>rr){fill(bU+l,bU+p+1,eO);Y;}fill(bU+l,bU+ll,eO);fill(bU+rr+1,bU+p+1,eO);I y=qN za;J f zh
for(I c=1;c<i zg c)f+=d8(c,v[c],y);J d1=i==1?0:w[qN[1]]zt,d2=i==2?0:w[qN[2]]zt,d3=i==3?0:w[qN[3]]zt;
J*fZ=fR-c1 za*K;I k0=ll ze(;k0<rr;k0+=2){I k=k0;
D2 e0=load(fZ+k)+load(a zt+k),e1=load(fZ+sz+k)+d1,e2=load(fZ+2*sz+k)+d2,e3=load(fZ+3*sz+k)+d3;
D2 p0=mx(e0,e1),p1=mx(e2,e3),e=mx(p0,p1);I2 s=p1>p0;I2 t=(s&2)|((s?(e3>e2):(e1>e0))&1);store(bU+k,e+load(z zt+k)+f);
store(gT+k,fA(gT+k)|(t<<(i*2)));}for(I k=k0;k<=rr zg k){
J e0=fZ zx+a zt zx,e1=fZ[sz+k]+d1,e2=fZ[2*sz+k]+d2,e3=fZ[3*sz+k]+d3;J p0 zy(e0,e1),p1 zy(e2,e3);
zD((p1>p0)<<1)|((e3>e2)&(p1>p0))|((e1>e0)&(p1<=p0));bU zx zy(p0,p1)+z zt zx+f;gT zx|=t<<(i*2);}}
fR[l]=h?eO:0.;hx zJ=gT[l]ze(I k=l+1;k<=p zg k){
J e0=fR[k-1],e1=fR[sz+k-1]+b[qN[1]]zx,e2=fR[2*sz+k-1]+b[qN[2]]zx,e3=fR[3*sz+k-1]+b[qN[3]]zx;
J p0 zy(e0,e1),p1 zy(e2,e3);hx[k-l]=gT zx|((p1>p0)<<1)|((e3>e2)&(p1>p0))|((e1>e0)&(p1<=p0));
fR zx zy(p0,p1);}++used;aM[v2][v3]=u;iO[v2][v3]=l;bY[v2][v3]=p;}}J af=eO;I h=-1;
for(zK<4 zO)if(ey[(i+1)*sz-1]>af)af=ey[(i+1)*sz-1],h=i zj(h<0){gU=4;F eO;}
for(zK<4 zO)v za=d za;out=qo ze(zD n;t;--t){I where=dX[(v[1]*B+v[2])*C+v[3]]+v zJ;
#line 473 "LaminarPack-short.cpp"
int prev=(trace[where]>>(2*h))&3;assert(v[h]>0);out.a[t]=x[h][v[h]--];h=prev;}out.assess();
J g zy(1,qo.g),iy=out.g-qo.g-co*(out.c-qo.c)-g*zE(out.e-qo.e);F iy;}}qc g4{
I cd=8,dm,gM,all;J hL,dM;qg hK(){I cw[4],c zQ zM{
zw af zR,j zQ(;j<c zY){I z=cw zk zj(aK[z]zf||V[z].r<=zd l)qk;}if(j==c){if(c==4)zl
cw[c++]=x;}}zC}qt eY(J qn){J qs=zm zj(qs+.01>=qn||!hK())F;qo=af;
if(!ej::fO(X))F;I aq=1 ze(zK<ej::q zO)aq*=ej::qi za+1;
I dJ=aq<(qn-qs)*25.e6?n:min(n,cd);I dk zQ(zK<20&&dk<2&&zm+.005<qn zO){ar out;
J bm=aY(dJ,out,qn-.003)zj(gU)qk zg dm;all+=dJ==n;
if(bm>1.e-8&&out.c<=B&&out.qh()>ag+1.e-13){J br=ag;qo=out;qP()zg gM;dk zh
dM+=100.*(exp(ag)-exp(br))/(Q+100000.*(n-1));}qw{if(dJ==n)qk;dJ zr(n,dJ*2)zg dk;}}
hL=zm-qs;}}qc bM{
qQ Bits=bitset<N>;
J qh(ll c,I g,I r){F(g==0&&n>1?-60.:log((J)max(1,g)))-c*bf-zE r;}
qg e9(ar&p){
Bits used;
for zM{zw p zR zj(x<1||x>n||used zf||zd l>i||zd r<i||(bW zf&~used).any())zl used.set(x);}
F p.c<=B;
}
}
qc b1{
qx I M=10,T=1<<M;
ql h3{I a,b,o,p,qs,l,r;};
ql bS{ll c;I g,r,cq;};
ql g8{I cq,v;};
ql gY{
I m=0,L[M],R[M],bg[M],c3[M];h3 q[M];bs bm[M][M];
ll a2,dS[M][M];I cZ,c0,ih[M+1];
ll O[T],P[T],b9[T],g9;
I bV[M],qu[M+1];
};
I gF,eG,fo,hP,cC,gN,hf;J aF,eR;
qg hJ(gY&d,Z ar&a,Z z1&aU,I qM){
Z I m=d.m=aU zo zj(m<2||m>M)zl
I a6 zP qB zP eT zW,dI zW;fill(a6,a6+N,-1);
for(zK<m zO){
zD aU za zj(t<1||t+qM-1>n||(i&&aU zI+qM>t))zl
zw a.a zA,y=a.a[t+qM-1];a6 zf=a6 zt=i;
d.q za={x,y,zd o+(qM>1?zN o:0),zd p+(qM>1?zN p:0),t,max(zd l,zN l-qM+1),min(zd r,zN r-qM+1)};
d.c3 za=i&&aU zI+qM==t;
}
for zV{I z=a.a zk;qB[z]=j;qg fixed=a6[z]<0;
eT zk=eT[j-1]+(fixed?V[z].o:0);dI zk=dI[j-1]+(fixed?V[z].p:0);
}
d.a2=a.c;d.cZ=a.g;d.c0=a.e;d.g9 zh
for(I x zh x<m zg x){
qb&u=d.q zf;I l=u.l,r=u.r,iW zh
for(I z=1;z zc z)if(a6[z]<0){
if(bW[u.a][z]||bW[u.b][z])l zy(l,qB[z]+1);
if(aK[u.a][z]||aK[u.b][z])r zr(r,qB[z]-qM);
}qw if(a6[z]!=x&&(bW[u.a][z]||bW[u.b][z]))iW|=1<<a6[z];
d.bg zf=iW;d.L zf=l;d.R zf=r;d.g9+=u.p;
for(I k zh k<m zg k){
Z zD aU zx;d.dS zx zf=ll(eT[t-1])*u.p+ll(dI[n]-dI[t+qM-1])*u.o;
d.bm zx zf={0,0};
if(!d.c3 zx)d.bm zx zf=d.bm zx zf+E[a.a[t-1]][u.a];
if(k+1==m||!d.c3[k+1])d.bm zx zf=d.bm zx zf+E[u.b][a.a[t+qM]];
if(l<=t&&t<=r)d.bV zx|=1<<x;
}
d.a2-=d.dS zf zf;d.cZ-=d.bm zf zf.g;d.c0-=d.bm zf zf.e;
if(d.c3 zf){qb e=E[d.q[x-1].b][u.a];d.cZ-=e.g;d.c0-=e.e;}
for(I y zh y<x zg y)d.a2-=ll(d.q zt.o)*u.p;
}
d.O zJ=d.P zJ=d.b9 zJ zh Z I f4=(1<<m)-1;
for(I qu=1;qu<=f4 zg qu){
zw __builtin_ctz((qv)qu),k=qu^(1<<x);qb&u=d.q zf;
d.O[qu]=d.O zx+u.o;d.P[qu]=d.P zx+u.p;d.b9[qu]=d.b9 zx;
for(I v=k;v;v&=v-1){Z qb&y=d.q[__builtin_ctz((qv)v)];d.b9[qu]+=min(ll(u.o)*y.p,ll(y.o)*u.p);}
}
F d.a2>=0&&d.cZ>=0&&d.c0>=0;
}
qg aO(Z bS&a,Z bS&b){F a.c<=b.c&&a.g>=b.g&&a.r<=b.r;}
qg b3(zG bS>&v,bS a,I aC){
for(Z qb&b:v)if(aO(b,a)){++cC;zl}
qV n zQ(Z qb&b:v)if(!aO(a,b))v[n++]=b;v.resize(n);
if(aC>0&&n>=qV(aC)){
qb key=[](Z bS&q)->J{F.000015*q.g-zE q.r-q.c*bf;};
qb it=min_element(v zu v zz[&](qb x,qb y){F key(x)<key(y);});
if(key(*it)>=key(a)){++hf;zl}*it=v.back zs v.pop_back()zg hf;
}
zC
}
qg aY(ar&out,Z ar&a,Z z1&aU,J qn,I aC,I qM=2){
Z J qs=zm zj(qn-qs<.003)zl
gY d{}zj(!hJ(d,a,aU,qM))F X zg gF;
Z I m=d.m,f4=(1<<m)-1;zG zG bS>>h((1<<m)*m);
zG g8>aZ{{0,-1}};aZ.reserve(4096);
J qF=a.qh(),af=qF;I bH zh bS aJ{};
qb push=[&](I qu,I x,bS q){
if(qu==f4){J cv=bM::qh(q.c,q.g,q.r)zj(cv<=af+1.e-13)F;
af=cv;bH=aZ zo;aZ.qd({q.cq,x});aJ=q;
}qw{
qb&hg=h[qu*m+x]zj(!b3(hg,q,aC))F;
aZ.qd({q.cq,x});q.cq=I(aZ zo)-1;hg.qd(q);
}
};
ll cU[M][M+1]={};
for(zL<m zY){
cU zk[m]=1LL<<55 ze(I k=m-1;k>=0;--k)cU zk zx=(d.bV zx&(1<<j))?min(d.dS zx zk,cU zk[k+1]):cU zk[k+1];
}
qb eE=[&](I qu,I k,I y,I x,I rem,bS v){
qb e=d.bm zx zf zj(k&&d.c3 zx)e=e+E[d.q zt.b][d.q zf.a];
v.c+=d.dS zx zf+d.O[qu]*d.q zf.p;v.g+=e.g;v.r+=e.e;
ll lower=d.b9[rem]+(d.O[qu]+d.q zf.o)*d.P[rem];
for(I d0=rem;d0;d0&=d0-1){lower+=cU[__builtin_ctz((qv)d0)][k+1]zj(v.c+lower>B)F;}
if(v.c+lower<=B){++hP;push(f4^rem,x,v);}
};
for(I x zh x<m zg x)if((d.bV zJ&(1<<x))&&!d.bg zf)eE(0,0,0,x,f4^(1<<x),{d.a2,d.cZ,d.c0,0});
qg fa=qr;
for(I qu=1;qu<f4 zg qu){
if(zm>=qn||aZ zo>195000){fa=X;qk;}
I left=d.bV[__builtin_popcount((qv)qu)]&~qu,k=__builtin_popcount((qv)qu)zj(!left)Y;
++fo;
for(zi left;i;i&=i-1){
zw __builtin_ctz((qv)i)zj(d.bg zf&~qu)Y;
Z I rem=f4^(qu|(1<<x));
for(I b=qu;b;b&=b-1){
I y=__builtin_ctz((qv)b);
for(qb v:h[qu*m+y])eE(qu,k,y,x,rem,v);
}
}
}
eG+=fa;aF+=zm-qs;
if(!bH)zl
out=a;
for(zi m-1;i>=0;--i){if(!bH)zl Z qb z=aZ[bH];Z qb q=d.q[z.v];out.a[aU za]=q.a zj(qM>1)out.a[aU za+1]=q.b;bH=z.cq;}
out.qR()zj(bH||out.c!=aJ.c||out.g!=aJ.g||out.e!=aJ.r||!bM::e9(out))zl
++gN;eR zy(eR,af-qF);zC
}
}
qc dW{
qx I f9=11;
ql gV{I to;float ad;};
ql f5{I n;I a[9];J v;};
ql dt{z1 at;J ad;};
I he,ed,eD,gk,fu,hQ,cy;J aF,eR;
J qh(J G,ll d8,Z bs&e){F e.g-G*(bf*d8+zE e.e);}
zG dt>gg(Z ar&a,I b8,J aN){
Z J G zy(1,a.g),ij=b8==0?.88:b8==1?.23:1.41;
I P zW,O zW;
for(I k=1;k zc k){zw a.a zx;P zx=P[k-1]+zd p;O zx=O[k-1]+zd o;}
zG pair<float,I>>qG;
array<zG gV>,N>du;
qb bv=[&](zq,I j){
Z zw a zR,y=a.a zk;ll o=O[j-1],p=P[n]-P zk;
if(i<j)o-=zd o;qw p-=zd p;
ll ga=ll(O zI)*zd p+ll(P[n]-P za)*zd o;
F o*zd p+p*zd o-ga;
};
for zM{
if(!(i&7)&&zm>=aN)qk;
Z zw a zR;Z qb br=E[a.a zI]zf+E zf[a.a[i+1]];
zG gV>v;
for(zp zd l;j<=zd r zY)if(abs(i-j)>1){
Z I l=a.a[j-1],r=a.a[j+1],y=a.a zk;
Z qg a0=l&&aK zf[l],b0=r&&bW zf[r];
if((a0&&V[l].l==V[l].r)||(b0&&V[r].l==V[r].r))Y;
Z qb e=E[l]zf+E zf[r]-br;
J ad=qh(G,bv(i,j),e)+(1-ij)*G*bf*bv(i,j)-14500.*(a0+b0);
ad+=b8==1?45.*min(70,abs(i-j)):20.*min(25,abs(i-j));
if(ad>-45000.)v.qd({j,float(ad)});
}
qb ev=[](qb a,qb b){F a.ad>b.ad;};
if(v zo>f9){qz(v zu v.qj()+f9,v zz ev);v.resize(f9);}
if(!v zF){sort(v zu v zz ev);qG.emplace_back(-v zJ.ad,i);du za=qL(v);}
}
I eI zr(27,I(qG zo))zj(I(qG zo)>eI)qz(qG zu qG.qj()+eI,qG.qn());qG.resize(eI);sort(qG zu qG.qn());
zG dt>out,br;
qb b3=[&](Z f5&b,J cv){
z1 at(b.a,b.a+b.n);sort(at zu at.qn());cv+=480.*b.n;
for(qb&u:br)if(u.at==at){u.ad zy(u.ad,cv);F;}
br.qd({qL(at),cv});
};
qb cmp=[](qb a,qb b){F a.v>b.v;};
for(qb[_,u]:qG)if(zm<aN){
zG f5>bc{{1,{u},0.}},qp;float iA=-95000.f;
for(I d=1;d<=7&&!bc zF&&zm<aN zg d){
qp.clear zs
for(Z qb&b:bc)for(qb[j,ad]:du[b.a[d-1]]){
if(j==u&&d>=3){++gk;b3(b,b.v+ad);Y;}
if(d>=7||find(b.a,b.a+d,j)!=b.a+d||b.v+ad<iA)Y;
f5 v=b;v.a[d]=j;v.n=d+1;v.v+=ad;qp.qd(v)zg eD;
}
if(qp zo>11){qz(qp zu qp.qj()+11,qp zz cmp);qp.resize(11);}
bc.swap(qp);
}
}
qb qB=[](Z qb&a,Z qb&b){F a.ad>b.ad;};
sort(br zu br zz qB);Z I bY zr<I>(17,br zo);
fu+=br zo;
for(zK<bY zO){
if(zm>=aN)qk;
if(i<8)out.qd(br za);
for(zp i+1;j<bY zY){
z1 v;set_union(br za.at zu br za.at zz br zk.at zu br zk.at zz back_inserter(v));
if(v zo<5||v zo>b1::M||v==br za.at||v==br zk.at)Y;
qg dup=X ze(Z qb&z:out)if(z.at==v){dup=qr;qk;}
if(!dup)out.qd({qL(v),.56*(br za.ad+br zk.ad)+2500.});
if(out zo>=27)qk;
}
if(out zo>=27)qk;
}
sort(out zu out zz qB);F out;
}
qg eY(ar&out,Z ar&a,I b8,J qn){
Z J qs=zm zj(n<31||qn-qs<.025)zl
++he;qb a3=gg(a,b8,min(qn-.010,qs+.047))zj(a3 zF)F X zg ed;
ar af=a;qg good=X;I k zh
for(qb&[v,r]:a3){
if(zm+.004>=qn||k>=10)qk zg k zg hQ;
ar p zj(b1::aY(p,a,v,min(qn,zm+.018),19,1)&&p.qh()>af.qh()+1.e-13){
af=p;good=qr zg cy;
}
}
aF+=zm-qs;
if(!good)zl
out=af;eR zy(eR,af.qh()-a.qh());zC
}
}
qc bO{
Z I cH=22;
ql ax{I l,r,u,v;ll dx,dy,c;bs e;J ad;};
ql c8{zG ax>a;I gt zh J key zh};
I eQ,hu,dV,gl,gz,cy,cW,ea,ei,fN;
long long aq;
J bm,aF;
I ray(ll x,ll y){
if(x==0)F y?1:0;
if(y==0)F 0;
ll d=gcd(abs(x),abs(y))zj(x<0)d=-d;
x/=d;y/=d;
if(x>12||y<-12||y>12)F-1;
F 2+I(x)*25+I(y+12);
}
ql c6{
Z ar&a;array<I,N>cm{};ll O zn{},P zn{};
c6(Z ar&x):a(x){
for zM{I u=a zR;cm zB=i;O za=O zI+V zB.o;P za=P zI+V zB.p;}
}
I at(I j,I l,I r)Z{F a.a[j==l?r:j==r?l:j];}
qg dd(I l,I r)Z{
Z qb&x=V[a.a[l]];Z qb&y=V[a.a[r]];
F x.l<=r&&r<=x.r&&y.l<=l&&l<=y.r;
}
qg iT(I l,I r,ax&q)Z{
I u=a.a[l],v=a.a[r];
if(!dd(l,r))zl
for(I z:V zB.aX)if((z==v?l:cm[z])>=r)zl
for(I z:V zB.suc)if((z==v?l:cm[z])<=r)zl
for(I z:V[v].aX)if((z==u?r:cm[z])>=l)zl
for(I z:V[v].suc)if((z==u?r:cm[z])<=l)zl
ll dx=V[v].o-V zB.o,dy=V[v].p-V zB.p;
ll c=dx*(P[r-1]-P[l])-dy*(O[r-1]-O[l])+1LL*V[v].o*V zB.p-1LL*V zB.o*V[v].p;
bs e{};I p[]={l-1,l,r-1,r};sort(p,p+4);
for(I t zh t<4 zg t){zp p zA zj((t&&j==p[t-1])||j<=0||j>=n)Y;
e=e+E[at(j,l,r)][at(j+1,l,r)]-E[a.a zk][a.a[j+1]];
}
q={l,r,u,v,dx,dy,c,e,(J)e.g/max(1,a.g)-c*bf-zE e.e};
zC
}
qW qg b5(Z ax&x,Z ax&y){
if(abs(x.l-y.l)<=1||abs(x.l-y.r)<=1||abs(x.r-y.l)<=1||abs(x.r-y.r)<=1)zl
Z I u[2]={x.u,x.v},v[2]={y.u,y.v},s[2]={x.r,x.l},t[2]={y.r,y.l};
for(zK<2 zO)for(zL<2 zY){
if(s za>t zk&&bW[v zk].test(u za))zl
if(s za<t zk&&bW[u za].test(v zk))zl
}
F!((x.l<y.l&&y.l<x.r&&x.r<y.r)||(y.l<x.l&&x.l<y.r&&y.r<x.r))||x.dx*y.dy==y.dx*x.dy;
}
ql bt{ll c;I g,r;uint32_t qu;};
qW qg aO(Z bt&a,Z bt&b){F a.c<=b.c&&a.g>=b.g&&a.r<=b.r;}
qg aY(Z zG ax>&x,ar&out,J aN)Z{
if(x zF||x zo>cH)zl
ll qF=a.c;
for(qV i zh i<x zo zO){
for(qV j zh j<i zY)if(!b5(x za,x zk))zl
qF+=min(0LL,x za.c);
}
cW zy(cW,(I)x zo)zg gl;
if(qF>B)zl
Z ll hv=B-qF;
zG bt>qo{{0,a.g,a.e,0}},qT;
qv it zh
for(qV i zh i<x zo zO){
if(zm+.0013>=aN)zl
qT.clear zs qb v=x za;ll shift zr(0LL,v.c);
for(qb q:qo)for(qv b:{0u,1u}){
bt j{q.c+(b?v.c:0)-shift,q.g+(b?v.e.g:0),q.r+(b?v.e.e:0),q.qu|(b<<i)};
if(j.c>hv)Y;
++aq;
qg ok=qr;
for(qb t:qT){
if(!(++it&1023)&&zm+.001>=aN)zl
if(aO(t,j)){ok=X;qk;}
}
if(!ok)Y;
for(qV k zh k<qT zo;){
if(aO(j,qT zx)){qT zx=qT.back zs qT.pop_back zs}
qw++k;
}
qT.qd(j);
if(qT zo>4100)zl
}
swap(qo,qT);
}
++gz;
J af=a.qh()+1.e-13;bt aJ{};
for(qb q:qo){
if(!q.qu||q.g<=0)Y;
J y=log(J(q.g))-(q.c+qF)*bf-zE q.r;
if(y>af){af=y;aJ=q;}
}
if(!aJ.qu)zl
ar u=a;
for(qV i zh i<x zo zO)if(aJ.qu>>i&1)swap(u.a[x za.l],u.a[x za.r]);
u.qR zs
if(u.c!=aJ.c+qF||u.g!=aJ.g||u.e!=aJ.r||u.c>B)zl
bitset<N>bh;
for zM{
zp u zR zj(i<V zk.l||i>V zk.r||(bW zk&~bh).any())zl
bh.set(j);
}
++ea;out=u;zC
}
zG c8>cA(J aN)Z{
zG c8>j(338);
for(I l=1;l<n zg l){
if(!(l&7)&&zm>=aN)qk;
for(I r=l+3;r zc r){
I u=a.a[l],v=a.a[r]zj(!dd(l,r))Y;
++dV;
I g=ray(V[v].o-V zB.o,V[v].p-V zB.p)zj(g<0)Y;
ax x zj(!iT(l,r,x))Y;
++eQ;
qb&e=j[g]zg e.gt;
if(e.a zo>=96){


qb min=std::min_element(e.a zu e.a zz[](Z ax&u,Z ax&v){F u.ad<v.ad;});
if(x.ad>min->ad)*min=x;
qw if(x.c<0){
qb fy=std::max_element(e.a zu e.a zz[](Z ax&u,Z ax&v){F u.c<v.c;});
if(fy!=e.a.qn()&&fy->ad<.003&&x.c<fy->c)*fy=x;
}
}qw e.a.qd(x);
}
}
zG c8>aP;
for(qb&e:j){
if(e.gt<2)Y;
for(qb q:e.a)e.key zy(e.key,q.ad);
e.key+=.00006*min(100,e.gt);
aP.qd(qL(e));
}
fN+=aP zo;
if(aP zo>7){
qz(aP zu aP.qj()+7,aP zz[](Z c8&a,Z c8&b){F a.key>b.key;});
aP.resize(7);
}
sort(aP zu aP zz[](Z c8&a,Z c8&b){F a.key>b.key;});
F aP;
}
};
qg eY(ar&out,Z ar&a,J aN){
if(zm+.018>=aN||n<38)zl
Z J t=zm;c6 e(a);zG ax>ap;ap.reserve(n*4);
J cA zr(aN-.010,t+.032);
for(I l=1;l<n zg l){
if(!(l&3)&&zm>=cA)qk;
array<ax,5>aP{};
array<J,5>af;af.fill(-1e88);
for(I r=l+3;r zc r){
if(!(r&63)&&zm>=cA)qk;
if(!e.dd(l,r))Y zg dV;
ax x zj(!e.iT(l,r,x))Y zg eQ;
Z J ad=x.ad,d8=x.c*bf;
Z J iX[5]={ad,ad+1.2*d8,ad-2.4*d8,
ad+.41*d8+J(r-l)*.000004,
ad-.48*d8-J(r-l)*.000002};
for(I k zh k<5 zg k)if(iX zx>af zx){af zx=iX zx;aP zx=x;}
}
for(zK<5 zO)if(aP za.l&&none_of(aP zu aP.qj()+i,[&](Z ax&q){F q.r==aP za.r;}))
ap.qd(aP za);
}
if(ap zo<2){aF+=zm-t;zl}fN+=(I)ap zo;
z1 aQ(ap zo),ce(ap zo),cf(ap zo);
iota(aQ zu aQ zz 0);ce=cf=aQ;
qb bA=[&](I x,I y,J hc){
Z J u=ap zf.ad+hc*ap zf.c*bf,v=ap zt.ad+hc*ap zt.c*bf;
if(u!=v)F u>v;
F ap zf.l==ap zt.l?ap zf.r<ap zt.r:ap zf.l<ap zt.l;
};
sort(aQ zu aQ zz[&](I x,I y){F bA(x,y,0.);});
sort(ce zu ce zz[&](I x,I y){F bA(x,y,1.95);});
sort(cf zu cf zz[&](I x,I y){F bA(x,y,-2.6);});
qg iP=X;J qG=a.qh zs
for(I aE zh aE<10 zg aE){
if(zm+.0035>=aN)qk;
zG ax>aA;aA.reserve(cH);
qb b3=[&](I j){
if(j<0||j>=(I)ap zo)zl
ax q=ap zk;
if(any_of(aA zu aA zz[&](Z ax&x){F!c6::b5(x,q);}))zl
aA.qd(q);zC
};
if(aE==0)b3(aQ zJ);
if(aE>=1&&aE<=3)b3(ce[min(aE-1,(I)ce zo-1)]);
if(aE>=4&&aE<=6)b3(cf[min(aE-4,(I)cf zo-1)]);
if(aE>=7)b3(aQ[min(aE-6,(I)aQ zo-1)]);
if(aE>=1&&aE<=3){
for(I j:cf)if(ap zk.c<0&&b3(j))qk;
}
if(aE>=4&&aE<=6){
for(I j:ce)if(ap zk.c>0&&b3(j))qk;
}
Z qb&seq=aE<=3?aQ:(aE<=6?ce:cf);
for(I j:seq){if((I)aA zo>=cH)qk;b3(j);}
if(aA zo<2){++ei;Y;}
++hu;ar q;
if(e.aY(aA,q,min(aN,zm+.011))&&q.qh()>qG+1.e-13){
iP=qr;out=q;qG=q.qh zs bm zy(bm,qG-a.qh());
}
}
aF+=zm-t;F iP;
}

}

qt fj(J qn){if(zm>=qn)F;qo=af;qE zs hn zs bZ::init zs
for(zK<4096 zO){cu za=-log(-log((i+.5)/4096.));cu[i+4096]=-log(-log((4095.+(i+.5)/4096.)/4096.));}
J qs=zm,da=hm*aa ze(zK zc i)oldW zZ=W zZ[zv[i+1]];
I b2=0,bX zh ll eK=0,iI=0,hM=0,iB=0,aM zh J bc=qs;qm(qr){
if((ez&15)==0||aD-aM>=250000){bc=zm;aM=aD;}if(bc>=qn)F;
J aj=(bc-qs)/(qn-qs);qW qg f3=X;
if(!f3&&aj>.38&&n>=39&&qn-bc>.27){
f3=qr;ar q;
if(dW::eY(q,af,0,min(qn-.084,bc+.164))&&q.qh()>ag+1.e-13){
qo=q;qP zs qE()ze(zL zc j)oldW[zv zk]=W[zv zk][zv[j+1]];
}
bc=zm zj(bc>=qn)F;aj=(bc-qs)/(qn-qs);
}
qW qg bQ=X;
if(!bQ&&aj>.50&&n>=40&&qn-bc>.28){
bQ=qr;ar q;qg got=bO::eY(q,af,min(qn-.18,bc+.077));
#ifndef LAMINAR_KEEP
if(got&&q.qh()>ag+1.e-13){
qo=q;qP()zg bO::cy;qE zs
for(zL zc j)oldW[zv zk]=W[zv zk][zv[j+1]];
}
#endif
bc=zm zj(bc>=qn)F;aj=(bc-qs)/(qn-qs);
}
c7::fi(aj)zj(c7::bq&&aj>=c7::ip){
ar current=qo;J br=ag;g4::eY(qn);c7::final(qn);qo=ag>br+1e-12?af:current;qE zs
for(zK zc i)oldW zZ=W zZ[zv[i+1]];c7::bq zh bc=zm zj(bc>=qn)F;
aj=(bc-qs)/(qn-qs);}em r{};r.ac=aA(n+1);I iH=(d6&2)?aA(fK):3;
for(zL<iH zY){I d=aA(n+1);qb w=[](I k){F W[zv zx][zv[k+1]];}zj(w(d)<w(r.ac))r.ac=d;
}++ez;I lo=n,hi zh I b7=(d6&2)?ic+aA(hh):4+aA(14);ax aZ[64];
zH gW db;copy_n(zH hC,2,zH bu);qb cE=[&](I e){
zw zv[e],y=zv[e+1];I*p=&W z3;db.cV(*p,-zH S*(1+zH bc));};
J T=(d6&1)?da:aa*(hm*(1.-aj)+.006*aj);ar aP,gx=qo;
J gw=qo.qh(),gC=ag;J dF=-1e100;I bb zh as::fe ae{};
bT::g1 wait{},dM{};qg bF=X,dz=X,iU=X,dU=X,contains=X;
qg cQ=X,bB=X ze(I k zh k<b7 zg k){r.beta=(k+1==b7)?0.:hW+e8()*(hV-hW);
r.eg=aa*il*(1.-iz*aj)*e8 zs r.dB=qo.g*bf;zH bc=k;r.cL(wait,k+2<b7,k);r.scan zs
if(k&&bp&&aZ[k-1].b==aZ[k-1].c&&zH bu zJ&&aA(100)<dp){qb p=&aZ[k-1];
if(bp>1){bv<1>(r,p);bv<-1>(r,p);}qw if(dL()&1)bv<1>(r,p);qw bv<-1>(r,p);}
if(aA(100)<eb&&((dL()&1)?bv<1>(r):bv<-1>(r)))++d4 zj(k)g7::iv(r.ac,r.an);
if(ae.dT){qQ qc as zg fv;J cB=ae.aF+max(0.,r.an);
qg back=cB+dj*aa<ae.gb+g7::hd(ae.bo)zj(aE==2)back=back&&k<=2;
if(aE==3)back=back&&aj>.42 zj(back){
++fC;ae.reverse(db);wait=dM;bF=iU;dz=dU;--k;cQ=qr;
r.qL=ae.qT;r.qp=ae.bo;r.an=ae.gb;r.qK=-1.e100 zg ae.qf;}
ae.dT=X;}if(r.an<-1e10)qk;J qy=qo.qh zs I fw=db.used;zH bc=k;
dM=wait;iU=bF;dU=dz;bF|=dz;ax q=r.qL;aZ zx=q;q.gn zs
cE(q.a);cE(q.b);cE(q.d)zj(q.b!=q.c)cE(q.c);lo zr(lo,q.a);hi zy(hi,q.d);q.apply()zg dQ;
qb cO=[&](zq){I&w=W zZ[zv[i+1]];db.dn(w);oldW zZ=w;};
cO(q.a);cO(q.d);cO(q.a+q.d-q.c)zj(q.b!=q.c)cO(q.a+q.d-q.b);qP zs r.ac=r.qp;
if((bT::aE&1)&&k+1<b7)dz=wait.apply(q,r.ac);J val=qo.qh zs bZ::sample(r.ac,val);
if(val>dF){aP=qo;dF=val;bb=k+1;bB=cQ;contains=bF zj(cQ)++as::gN;}
if(as::aE&&ae.qf<as::fs&&r.an-r.qK<as::gG*aa&&k+1<b7){
J aF=(val-qy)*ao zj(aF<r.qK-as::fL*aa){
ae.a5=q;ae.qT=r.bk;ae.qF=fw;ae.aF=aF;ae.bo=r.aH;
ae.gb=r.qK-as::hk*r.eg*3.;ae.dT=qr;}}
if((dQ&63)==0||aD-aM>=250000){bc=zm;aM=aD zj(bc>=qn)qk;}if(d6&4){
J cY=(val-gw)*ao-min(0,W[zv[r.ac]][zv[r.ac+1]]);
if((bT::aE&4)&&k+1<b7)cY+=wait.gB()zj(cY<-(h9*aa+dY*T)&&!ae.dT)qk;}}
db.hU()zj(bZ::qf)bZ::cD(bZ::qf>=b7)zg bX;
if(bb&&dF>gw+T/ao*gv[dL()&65535]){qo=aP zj(dF!=gw){++b2;iI+=bb;}qw++iB;
if(ag>gC){++eK zj(contains)++bT::fB zj(bB)++as::d7;}}qw{++hM;
qo=gx;}if((d6&1)&&bX>=fm){J target=ik*pow(1.-aj,fl)+ef;
da=qS(da*exp(dP*(target-J(b2)/bX)),.004*aa,iG*aa);b2=bX zh}
if((d6&8)&&qo.qh()<ag-24.*T/ao){qo=af;lo zh hi=n;}if(hi>lo){if((hi-lo)*12>n)qE zs
qw bC(lo+1,hi)ze(zi lo;i<=hi zO)oldW zZ=W zZ[zv[i+1]];}bZ::sync zs}}qc h1{
qQ qc c7;I cs zP dA zP dN zP first zn zP ht[f6*8];ll cK zP dm,aq,eu,hT;
bG by zn;ql g6{ll qh;U qJ;I aT,k;}ah[f6*2];I gj(I t,Z bG&am){I d=t-1;
for(;;){I b=first zA[d],ck zQ(zK<8 zO)ck+=__builtin_popcountll(am zR&by[b]zR);
I qf=t-1-(b-dN[b])+ck zj(qf==dN[b])F b zj(qf<0||qf>=d)F 0;d=qf;}}
qg aY(J qn,I aC,qg ay,ll ba){++dm;aV*au=GA,*qp=GB;
aV&bD=au zJ;bD={};I qB zP l zP o zP p zP freq zW ze zM{cs za=i;
o za=ay?zX p:zX o;p za=ay?zX o:zX p;}sort(cs+1,cs+n+1,[&](I x,I y){
I z=o zf*p zt-o zt*p zf;F z?z<0:x<y;})ze(zK zc i){cnt za zh bg za={};qC za={};by za={};}
U bj=0,ci=479811351;ll dH=dr;op zJ zQ zM{zw cs za;qB zf=i;
dA za=ay?n+1-zd l:zd r;l za=ay?n+1-zd r:zd l;
++freq[dA za];qC[l za].set(i);by[dA za].set(i)zj(!(i&31))bD.aX[i/32]=bj;
op za=(U(p zf)<<32)+o zf;dH+=ll(I(bj))*p zf;bj+=op za;ci^=ci<<13;ci^=ci>>7;ci^=ci<<17;
bR za=ci;bD.am.set(i);bD.qJ^=bR za;}for zM{zw cs za;cK za zh
for(zp 1;j<i zY){I y=cs zk zj(dA za<=l zk||(ay?bW z3:aK z3))
cK za+=o zf*p zt-o zt*p zf;}dH+=cK za;Z qb&qH=ay?zd suc:zd aX;
if(qH zF)bD.aR.set(i)ze(I y:qH){
zp qB zt zj(!bg za.cb(j)){bg za.set(j);fF zk[cnt zk++]=i;}}freq za+=freq zI;dN za=i-freq za;
for(zL<8 zY){qC za.a zk|=qC zI.a zk;by za.a zk|=by zI.a zk;}}if(dH>ba)zl
for(zD n;t;--t)for(I d zh d zc d)first zA[d]=dN zA<=d?t:first[t+1][d];
for(zL<=n/8 zY)for(I k=1;k<256 zg k){zi j*8+__builtin_ctz(k);table zk zx=table zk[k&(k-1)]+(i<=n?op za:0);}
I qf=1,sz=8;qm(sz<8*aC)sz*=2;aL zJ.dc=dH ze zT{if(zm>=qn)zl
I ek zh ll c5=ba;qU(ht,0,sz*qD(I));qb fW=[&](){++hT;
qz(ah,ah+aC,ah+ek,[](Z g6&a,Z g6&b){
F a.qh==b.qh?a.qJ<b.qJ:a.qh<b.qh;});c5=ah[aC].qh;ek=aC;qU(ht,0,sz*qD(I));
for(zL<ek zY){I u=ah zk.qJ&(sz-1);qm(ht zB)u=(u+1)&(sz-1);ht zB=j+1;}}ze(I g zh g<qf zg g){
if(!(g&63)&&zm>=qn)zl qb&z=au[g];I b=gj(t,z.am)zg aq ze(zK<8 zO){
U qu=z.aR zR&qC zA zR&by[b]zR;qm(qu){I k=i*64+qq(qu);qu&=qu-1 zg eu;
U a=qy(z,k);ll bx=ll(I(op zx))*I(a>>32)-ll(I(a))*I(op zx>>32)-cK zx;
ll v=aL[g].dc+bx zj(v>c5)Y;U qJ=z.qJ^bR zx;I u=qJ&(sz-1);qm(ht zB){
qb&br=ah[ht zB-1]zj(br.qJ==qJ){bG x=z.am,y=au[br.aT].am;x.gm(k);y.gm(br.k);
if(!memcmp(&x,&y,qD x))qk;}u=(u+1)&(sz-1);}if(!ht zB){ht zB=++ek;ah[ek-1]={v,qJ,g,k};}
qw if(v<ah[ht zB-1].qh)ah[ht zB-1]={v,qJ,g,k}zj(ek==aC*2)fW zs}}}if(!ek)zl
if(ek>aC)fW zs qf=ek ze(zL<ek zY){qb u=ah zk;I k=u.k;
dG zA zk=(u.aT<<9)|k;aL zk.dc=u.qh;
qb&y=qp zk;y=au[u.aT];y.qJ=u.qJ;y.am.gm(k);y.aR.gm(k)ze(I d zh d<cnt zx zg d){
I v=fF zx[d]zj(!y.am.aS(bg[v]))y.aR.set(v);}for(I d=(k>>5)+1;d<=n/32 zg d)y.aX[d]-=op zx;}
swap(au,qp);}ar q=qo ze(zi n,h zh i;--i){I z=dG za[h];q.a[ay?n+1-i:i]=cs[z&511];h=z>>9;}
q.qR()zj(q.c!=aL zJ.dc||q.c>ba)zl qg bh zW ze zM{
zw q zR zj(!x||x>n||bh zf||zd l>i||zd r<i)F X ze(z2)if(!bh zt)zl
bh zf=qr;}qo=q;qP zs zC}qt find(J qn){for(I aC:{128,1024,4096})for(I r zh r<2 zg r){
if(ai||zm>=qn)F;aY(qn,aC,r,aC==128?al.c:B);}}}qc h4{qQ qc c7;
qg hy(Z z1&p,I*qy,I*bP,J qn,ar&res){qx I Q=11;
I n0=p zo,q=0,l[Q]={},a[Q]zP o[Q]zW,cn zW,aB zW,cX zn[Q]={};U bK[Q],gA=1;{
qQ qc ej ze(zi 1;i<=n0;i++){aW za=gS za=bI za zh
for(zp i+1;j<=n0;j++)if(aK[al.a[p zI]][al.a[p[j-1]]])target za[bI za++]=j;}
for(zi n0;i;--i)++aM,cz(i)ze(zi 1;i<=n0;i++)if(aW za)gS[aW za]=i;
for(zi 1;i<=n0;i++)if(!aW za){if(q==Q)F X ze(zp i;j;j=gS zk){I y=al.a[p[j-1]];
o[q][l[q]+1]=o[q][l[q]]+zN o;a[q][l[q]++]=y;}q++;}}I first zW,dH zP qG zn ze(I k zh k<n0;k++){
if(k)cn zx=cn[k-1]+(p zx!=p[k-1]+1)zj(k&&cn zx!=cn[k-1])first[cn zx]=k;aB[cn zx]=k;
zw al.a[p zx];dH zf zh qG zf=n0-1;qm(dH zf<n0&&!b4[dH zf].cb(x))dH zf++;
qm(qG zf>=0&&!b4[qG zf].cb(x))qG zf--;}if(q<2)zl I m=cn[n0-1],D=0,hX[Q][Q];
for(zK<q;i++){bK za=gA zj(gA>(~U(0))/(l za+1))zl gA*=l za+1;
for(zL<i;j++)hX zU=D,D+=(l za+1)*(l zk+1);
for(I k:p)for(I y zh y<l za;y++)if(bW[al.a zx][a za zt])cX[al.a zx]za=y+1;}Z ll fb=1LL<<60;
if(ll(D)*(m+1)>1300000||m>12||ll(n0+1)*D>4500000)zl I qF[Q],qM zh
for(zK<q;i++)qF za=qM,qM+=l za+1;zG ll>d((m+1)*D),f((m+1)*D),av(m*qM*q),mu(av zo);
ll gI zW;qb cm=[&](I b,zq,I s,I j){F((b*qM+qF za+s)*q+j);};
qb c1=[&](I k,zq,I s,I j,I t){I y=a za[s];qb&x=V zt;
qg fail=cX zt zk>t||max({s+t,dH zt,first[cn zx]})>min({s+t+n0-l za-l zk,qG zt,k});
F 4000000000LL*fail+ll(o za[s]+qy zx+(q-1)*o zk zA)*x.p+ll(bP zx)*x.o;}ze(I b zh b<m;b++){
I v=aB[b];I gp=bP[v]-bP[v+1],go=qy[v+1]-qy[v]ze(zK<q;i++){ll x zQ(I z=1;z<=l za;z++){
qb&u=V[a za[z-1]];x+=ll(gp)*u.o-ll(go)*u.p ze(zL<q;j++)if(i!=j)av[cm(b,i,z,j)]=-x;}}}I bq=m?20:0;
for(I it zh it<=bq;it++){fill(d zu d zz fb);fill(f zu f zz fb);fill(mu zu mu zz fb);
for(zi 1;i<q;i++)for(zL<i;j++){I w=l zk+1,h=hX zU;d[h+D*m+l za*w+l zk]=f[h]zh
for(I b=m;b>=0;b--)for(I s=l za;s>=0;s--)for(zD l zk;t>=0;t--){I r=h+D*b+s*w+t,k=aB[b];ll&v=d[r];
if(b<m)v=d[r+D]+av[cm(b,i,s,j)]+av[cm(b,j,t,i)]zj(s<l za)v zr(v,d[r+w]+c1(k,i,s,j,t));
if(t<l zk)v zr(v,d[r+1]+c1(k,j,t,i,s));}
if(it<bq)for(I b zh b<m;b++)for(I s zh s<=l za;s++)for(I t zh t<=l zk;t++){
I r=h+D*b+s*w+t,k=aB[b],u=cm(b,i,s,j),v=cm(b,j,t,i)zj(s<l za)f[r+w]zr(f[r+w],f[r]+c1(k,i,s,j,t));
if(t<l zk)f[r+1]zr(f[r+1],f[r]+c1(k,j,t,i,s));ll z=f[r]+av zB+av[v];f[r+D]zr(f[r+D],z);z+=d[r+D]-d[h];
mu zB zr(mu zB,z);mu[v]zr(mu[v],z);}if(zm>=qn)zl}for(I b=m-1;b>=0;b--){I dh=aB[b]+1;
zG ll>u(qM),cr((q+1)*(dh+1),fb),gH(cr)ze(zK<q;i++)for(I s zh s<=l za;s++){
for(zL<q;j++)if(j!=i)u[qF za+s]-=av[cm(b,i,s,j)];}I W=dh+1;cr zJ=gH[q*W]zh
for(I k zh k<q;k++)for(I y zh y<=dh;y++){I a=k*W+y,z=(q-k)*W+y zj(cr[a]!=fb)for(I s zh s<=min(l zx,dh-y);s++)
cr[a+W+s]zr(cr[a+W+s],cr[a]+u[qF zx+s])zj(gH[z]!=fb)for(I s zh s<=min(l[q-1-k],dh-y);s++)
gH[z-W+s]zr(gH[z-W+s],gH[z]+u[qF[q-1-k]+s]);}gI[b]=gI[b+1]+cr[q*W+dh]zj(it==bq)Y;
for(zK<q;i++)for(I s zh s<=l za;s++){ll h=fb;
for(I v zh v+s<=dh;v++)if(cr[i*W+v]!=fb&&gH[(i+1)*W+dh-s-v]!=fb)
h zr(h,cr[i*W+v]+gH[(i+1)*W+dh-s-v])zj(h==fb)Y;ll gP=h+u[qF za+s]-cr[q*W+dh];
for(zL<q;j++)if(i!=j)gP+=mu[cm(b,i,s,j)]ze(zL<q;j++)if(i!=j){
I k=cm(b,i,s,j);ll z=(gP/q-mu zx)/(m+1);av zx+=z zj(abs(av zx)>(1LL<<45))zl}}}}
zG ll>().swap(f);zG ll>().swap(d);zG ll>h6((n0+1)*D)ze(zi 1;i<q;i++)for(zL<i;j++){
I w=l zk+1,h=hX zU ze(I k=n0-1;k>=0;k--){I b=cn zx,io=aB[b]==k&&b<m;
for(I s=l za;s>=0;s--)for(zD l zk;t>=0;t--){I r=h+D*k+s*w+t;qb get=[&](I x,I y){
F h6[D*(k+1)+h+x*w+y]+(io?av[cm(b,i,x,j)]+av[cm(b,j,y,i)]:0LL);};ll z=get(s,t);
if(k==s+t+n0-l za-l zk)z+=4000000000000LL;
if(s<l za&&b4 zx.cb(a za[s])&&cX[a za[s]]zk<=t)z zr(z,get(s+1,t)+c1(k,i,s,j,t));
if(t<l zk&&b4 zx.cb(a zk zA)&&cX[a zk zA]za<=s)z zr(z,get(s,t+1)+c1(k,j,t,i,s));h6[r]=z;}}
if(zm>=qn)zl}ql bS{ll aF;U key;I qN,aT;};zG bS>bU={{0,0,0,-1}};
I ht zr(n0+2,19);z1 index(1<<ht);zG pair<ll,I>>cF={{0,0}};I ek zh qm(!cF zF){
pop_heap(cF zu cF.qn());qb[f,g]=cF.back zs cF.pop_back()zj(bU[g].qN<0)Y;
bU[g].qN=~bU[g].qN zj(!(++ek&255)&&zm>=qn)zl bS qo=bU[g];I x[Q],k=0,hs zh
for(zK<q;i++)x za=qo.key/bK za%(l za+1),k+=x za,hs+=o za[x za]zj(k==n0){res=al;
qm(k)res.a[p[--k]]=~bU[g].qN,g=bU[g].aT;zC}for(zK<q;i++)if(x za<l za){
I y=a za[x za]zj(!b4 zx.cb(y))Y;qg ok=qr ze(zL<q;j++)if(x zk<cX zt zk)ok=X;
if(!ok)Y;U key=qo.key+bK za;I h=(key*0xd15503cb18acdeb7ULL)>>(64-ht);
qm(index[h]&&bU[index[h]].key!=key)h=(h+1)&((1<<ht)-1);
ll d8=qo.aF+ll(hs+qy zx)*zN p+ll(bP zx)*zN o zj(!index[h]){if(bU zo>=200000){zl}
index[h]=bU zo;bU.qd({1LL<<60,key,0,0});}I id=index[h];qb&u=bU[id]zj(u.qN<0||u.aF<=d8)Y;
u={d8,key,y,g};I z0=k+1==n0?m:cn[k+1],h0=D*(k+1);ll ho=d8*(q-1)+gI[z0]zg x za;
for(I z=1;z<q;z++)for(zL<z;j++)ho+=h6[h0+hX[z]zk+x[z]*(l zk+1)+x zk];--x za;
if(cF zo>=450000)zl cF.emplace_back(-ho,id);push_heap(cF zu cF.qn());}}zl}
ll aq,eu;I hw,fn;qg iq(Z z1&p,J qn){I m=p zo zj(m<=1)zC
I qB zP qy zP bP zP lo zP hi zn;bG all ze zM qB[al zR]=i;
for(zq:p)all.set(al zR);U qJ=0,random=37499816439ULL ze(zL<m zY){
zw al.a[p zk],l=zd l,r=zd r;bg zf={};
for(z2)if(all.cb(y))bg zf.set(y);qw l zy(l,qB zt+1);
for(I y:zd suc)if(!all.cb(y))r zr(r,qB zt-1);
lo zf=l;hi zf=r ze(I t zh t<m zg t)if(l<=p zA&&p zA<=r)b4 zA.set(x);
random^=random<<13;random^=random>>7;random^=random<<17;bR zf=random;qJ^=random;}I o=0,w zh
for zM if(!all.cb(al zR))w+=V[al zR].p ze(zi 1,t zh i zc i){zw al zR;
if(all.cb(x)){qy zA=o;bP[t++]=w;}qw o+=zd o,w-=zd p;}ar q zj(hy(p,qy,bP,qn,q))goto fz;{
bG iQ zW ze(I z:p){I y=al.a[z]ze(I h:p){zw al.a[h];
if(y==x||hi zf>hi zt||bW z3||bW zt zf)Y;qg ok=qr;
for(I a:zN suc)if(all.cb(a)&&!aK zf[a]&&lo[a]<=hi zf){ok=X;qk;}if(!ok)Y;
I a=zN o-zd o,b=zd p-zN p;ll d=ll(zN o)*zd p-ll(zd o)*zN p zj(a<0||b<0){if(d<=0||m>96)Y;
for(zD 1;t<=n&&d>=0 zg t)if(t!=x&&t!=y){I ge=all.cb(t)?lo zA:qB zA,bY=all.cb(t)?hi zA:qB zA;
if(bY>max(lo zf,lo zt)&&ge<hi zf)
d+=min(0LL,ll(a)*V zA.p+ll(b)*V zA.o);}}if(d>0||(d==0&&x<y))iQ zt.set(x);}if(zm>=qn)zl}
ql fM{bG am;U h;I bn;ll val;};zG fM>a,b;zG qv>trace;
qW I dR[1<<17];I qs zn;a.assign(1,fM{all,qJ,0,0});trace.clear()ze(I t zh t<m zg t){
qs zA=trace zo zj(qs zA>12000000)zl qU(dR,0,qD dR);b.clear zs
for(zL<(I)a zo zY){if(!(++aq&63)&&zm>=qn)zl qb&u=a zk;bG aR;
for(I z zh z<8 zg z){U f=u.am.a[z]&b4 zA.a[z];qm(f){I y=z*64+qq(f);f&=f-1;
if(!u.am.aS(bg zt))aR.set(y);}}for(I z zh z<8 zg z){U f=aR.a[z];qm(f){
I y=z*64+qq(f);f&=f-1 zj(aR.aS(iQ zt))Y zg eu;
ll qh=u.val+ll(u.bn+qy zA)*zN p+ll(bP zA)*zN o;bG am=u.am;am.gm(y);U h=u.h^bR zt;
I id=h&131071;qm(dR[id]){qb&v=b[dR[id]-1]zj(h==v.h&&!memcmp(&v.am,&am,qD am))qk;
id=(id+1)&131071;}if(!dR[id]){if(b zo==65536)zl b.qd({am,h,u.bn+zN o,1LL<<61});
dR[id]=b zo;trace.qd(0);}I k=dR[id]-1 zj(qh<b zx.val)b zx.val=qh,trace[qs zA+k]=(j<<9)|y;}}}
if(b zF)zl a.swap(b);}q=al;
for(zi m-1,k zh i>=0;--i){qv h=trace[qs za+k];q.a[p za]=h&511;k=h>>9;}}fz:
q.qR zs I bh zW ze zM{zw q zR zj(x<1||x>n||bh zf||zd l>i||zd r<i)zl
for(z2)if(!bh zt)zl bh zf=1;}if(q.c<al.c){qo=q;qP zs}zC}
qt eY(J qn){zG zG I>>be(1)ze zM be zJ.qd(i);
qm(!be zF&&zm<qn){qb p=qL(be.back());be.pop_back zs I m=p zo,a=0,b=0,af zh
for(zK<m zO){I lo=n,hi zQ(zp i;j<m zY){qb&v=V[al.a[p zk]];lo zr(lo,v.l);hi zy(hi,v.r);
if(i&&lo<=p zI)qk zj(j+1<m&&hi>=p[j+1])Y;I d zr(j+1-i,m-j-1+i)zj(d>af)af=d,a=i,b=j+1;}}if(af){
be.emplace_back(p.qj()+a,p.qj()+b);p.erase(p.qj()+a,p.qj()+b);be.qd(qL(p));}qw{
++hw ze(zL<m zY)b4 zk={};fn+=iq(p,qn);}}}}qc h5{I cC zh qg bx(I x,I y){
F zd r<zN l||(aK zf&bW zt).any zs}qt eY(){for zS{
cC+=erase_if(zd suc,[&](I y){F bx(x,y);});erase_if(zd aX,[&](I y){F bx(y,x);});}}}
qc SP{
ql bL{I O,P;z1 v;};
I iw,iD,eX;
qg qy(Z bL&a,Z bL&b){F ll(a.P)*b.O>ll(b.P)*a.O;}
zG zG I>>b6(bitset<N>am,qg gi){
zG zG I>>z;
qm(am.any()){
qV x=am._Find_first zs am.qE(x);z.emplace_back(1,x);qb&v=z.back zs
for(qV i zh i<v zo zO){
I u=v za;qb qu=bW zB|aK zB;qu=(gi?qu:~qu)&am;am^=qu;
for(qV y=qu._Find_first zs y<N;y=qu._Find_next(y))v.qd(y);
}
}
F z;
}
qg aY(Z z1&eM,zG bL>&out,J qn){
if(zm>=qn)zl
++eX zj(eM zo==1){zw eM zJ;out.qd({zd o,zd p,{x}});zC}
bitset<N>qu ze(I x:eM)qu.set(x);
qb z=b6(qu,qr);qg cc=z zo>1;
if(!cc){
z=b6(qu,X)zj(z zo==1)zl
sort(z zu z zz[](Z z1&a,Z z1&b){F aK[a.front()][b.front()];})zg iD;
}qw++iw;
for(Z qb&v:z){
zG bL>p zj(!aY(v,p,qn))zl
for(qb&j:p){
out.qd(qL(j));
qm(!cc&&out zo>=2&&qy(out.back(),out[out zo-2])){
bL b=qL(out.back());out.pop_back zs qb&a=out.back zs
a.O+=b.O;a.P+=b.P;a.v.insert(a.v zz b.v zu b.v.qn());
}
}
}
if(cc)stable_sort(out zu out zz qy);
zC
}
qg iu(ar&q,J qn){
for zS if(zd l>1+(I)bW zf.qf()||zd r<n-(I)aK zf.qf())zl
z1 z(n);iota(z zu z zz 1);zG bL>ex;
if(!aY(z,ex,qn))zl
I p=0,at zW ze(Z qb&b:ex)for(I x:b.v){at zf=++p;q.a[p]=x;}
if(p!=n)zl
for zS{if(at zf<zd l||at zf>zd r)F X ze(I y:zd suc)if(at zf>=at zt)zl}
q.qR zs zC
}
qt dq(){if(n<20)F;ar z zj(iu(z,zm+.014)&&z.c<=B){qo=z;qP zs}}
}

I main(){read zs al.c=1LL<<62;construct(0.)zj(n>1){for(zK<65536 zO)gv za=log((i+.5)/65536.);
for(zK<8&&(!ai||i<2)zO)construct(e8()*.25)zj(!ai)SP::dq()zj(!ai){ds::fk zs construct(0.,qr);
if(!ai){qo=al;f0(bN*.8);}if(!ai)g0::aG(bN*.81)zj(!ai)h4::eY(bN*.26);
if(!ai)h1::find(bN*.68);}qo=al;qE()zj(!ai)en(zm,bN,qr);
if(ai&&zm+.002<bN){h5::eY zs qo=af;qE zs hr(Q+n*85000.);J fr=.09;
eL zs J bc=zm;en(bc,bc+(bN-bc)*fr,X);fj(bN);}}qb&res=ai?af:al;

for zM printf("%d%c",res zR," \n"[i==n]);}
