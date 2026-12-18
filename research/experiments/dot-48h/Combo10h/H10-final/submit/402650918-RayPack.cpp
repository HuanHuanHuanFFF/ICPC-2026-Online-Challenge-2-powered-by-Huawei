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
#define Y const
#define Z continue
#define qa vector
#define qb auto
#define qc namespace
#define qd push_back
#define qe inline
#define qf count
#define qg bool
#define qh value
#define qi struct
#define qj begin
#define qk while
#define ql size
#define qm break
#define qn cur
#define qo end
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
#define zm [N]
#define zn cpu()
#define zo .ql()
#define zp I j=
#define zq I i
#define zr ();
#define zs =min
#define zt [y]
#define zu qn.a
#define zv I x=
#define zw .qj(),
#define zx =max
#define zy [k]
#define zz .qo()
#define zA [t]
#define zB [u]
#define zC I t=
#define zD F qr;
#define zE .000002*
#define zF .empty()
#define zG qa<
#define zH ab::
#define zI [i-1]
#define zJ zq zh i
#define zK I j zh j
#define zL (zb i)
#define zM V zt.
#define zN zg i
#define zO zm,
#define zP =0 ze
#define zQ .a za
#define zR (zv 1;x zc x)
#define zS (zC 1;t zc t)
#define zT za zk
#define zU (zp 1;j zc j)
#define zV zm={}
#define zW V za.
#define zX zg j
#define zY [zu za]
#define zZ I y:zd aT
#define z1 zf zt
#define z2 zG I>
#line 16 "RayPack-short.cpp"
qQ qc std;qQ ll=long long;qx I N=508;J bK=4.52;
qe J zn{F clock()*(1./CLOCKS_PER_SEC);}qc g0{char es[1<<16];zv 0,y zh
qe I qp(){if(x>=y){x zh y=(I)fread(es,1,qD es,stdin)zj(!y)F 0;}F es[x++];}
ll read(qg f=X){I c=qp zr qk(c<=32&&c)c=qp zr ll a zh qk(c>='0'&&c<='9'){a=a*10+c-'0';c=qp zr}
if(f){I k=1000;a*=k zj(c=='.'){c=qp zr qk(c>='0'&&c<='9'){k/=10;a+=k*(c-'0');c=qp zr}}}F a;}}
uint64_t dh=14536031621304249141ULL;qe uint32_t dG(){dh^=dh<<7;dh^=dh>>9;F(uint32_t)dh;}
qe I av(I n){F I((uint64_t(dG())*n)>>32);}qe J eY(){F(dG()+.5)*0x1p-32;}
qi bo{I g,e;};qe bo operator+(bo a,bo b){F{a.g+b.g,a.e+b.e};}
qe bo operator-(bo a,bo b){F{a.g-b.g,a.e-b.e};}qi ee{I l,r,o,p;z2 aT,suc;};
I n,m;ll B,di;J bj;ee V zm;I Q;bo E zm zm;I bT zO nt;bitset<N>bR zO aI zm;I dl zm;
qi aq{I a zV;ll c zh I g=0,e zh qt qR(){c=di;g=Q;e zh ll o zP zL{
zv a za;c+=o*zd p;o+=zd o;bo s=E[a zI]zf;g+=s.g;e+=s.e;}}
J qh()Y{F(g==0&&n>1?-60.:log((J)max(g,1)))-c*bj-zE e;}}qn,aj,af;
J ae=-1e60;qg ah=X;qt read(){qQ g0::read;n=read zr ll L=read zr B=read zr bj=1./B;
for zL{Q+=read(1);ee&h=V za;h.o=read zr h.p=read zr di+=L*h.p+read()*h.o;}
for zL for zU E zT.g=read(1);
for zL for zU E zT.e=read(1);m=read zr
for(zi 1;i<=m zN){I u=read(),v=read zr V zB.suc.qd(v);V[v].aT.qd(u);}I cnt zm;
for zL{zW l=read zr zW r=read()zj(!(cnt za=(I)zW aT zo))bT[nt++]=i;}for(zJ<n zN){
zv bT za;zd l zx(zd l,1+(I)bR zf.qf());
for(I y:zd suc){zM l zx(zM l,zd l+1);bR zt|=bR zf;bR zt zf=qr zj(!--cnt zt)bT[nt++]=y;}}
for(zi n-1;i>=0;--i){zv bT za;zd r zs(zd r,n-(I)aI zf.qf());
for(zZ){zM r zs(zM r,zd r-1);aI zt|=aI zf;aI zt zf=qr;}++dl[zd r];}}qt qP(){
if(qn.c<af.c)af=qn zj(qn.c<=B){J v=qn.qh()zj(v>ae){ah=qr;aj=qn;ae=v;}}}
qc dj{qi gS{I u,dF;ll eB;};qi Cut{zG gS>dp[N+2];I eH[N+2],ce[N+2],q[N+2];
qW qx I S=0,T=N;qt c2(I x,I y,ll aA){
dp zf.qd({y,I(dp zt zo),aA});dp zt.qd({x,I(dp zf zo)-1,0});}qg bfs(){
qU(eH,0,qD eH);eH[0]=1;q[0]zh I h=0,t=1;qk(h<t){zv q[h++];
for(qb&a:dp zf)if(a.eB>0&&!eH[a.u])eH[a.u]=eH zf+1,q[t++]=a.u;}F eH[T];}ll push(I x,ll aA){
if(x==T)F aA ze(I&k=ce zf;k<(I)dp zf zo zg k){gS&a=dp zf zy zj(a.eB>0&&eH[a.u]==eH zf+1){
ll z=push(a.u,min(aA,a.eB))zj(z>0){a.eB-=z;dp[a.u][a.dF].eB+=z;F z;}}}eH zf zh F 0;}qt eS(){
qk(bfs()){qU(ce,0,qD ce);qk(push(S,1LL<<60)>0){}}}};Cut fQ;I cN zO cH;J pr zm;
qt eU(Y z2&s){ll O=0,P=0 zg cH;
for(I x:s)O+=zd o,P+=zd p,cN zf=cH,fQ.dp zf.clear()zj(s zo>1){
fQ.dp[0].clear zr fQ.dp zm.clear()ze(I x:s){ll z=zd p*O-zd o*P;
if(z>0)fQ.c2(0,x,z);qw if(z<0)fQ.c2(x,N,-z)ze(zZ)if(cN zt==cH)fQ.c2(x,y,1LL<<58);}
fQ.eS zr z2 a,b ze(I x:s)(fQ.eH zf?a:b).qd(x);
if(!a zF&&!b zF){eU(a);eU(b);F;}}J f=5.*P/(O+5.*P)ze(I x:s)pr zf=f;}
qt ff(){z2 all(n);iota(all zw all zz,1);eU(all);}}qg iE(I l,I r,J qo){
I k=r-l+1 zj(k<2||k>20)zl I id zV,pr[21]={},ok[21]={};I a[21];
for(zJ<k zN){zv zu[l+i];a za=x;id zf=1<<i;}for(zJ<k zN){
zv a za ze(zZ)pr za|=id zt ze(zK<k zX)if(l+j>=zd l&&l+j<=zd r)ok zk|=1<<i;}
Y I L=1<<k;qx ll fP=1LL<<61;qW ll f[1<<20];qW I fs[1<<20];qW qv char ci[1<<20];
fill(f+1,f+L,fP);f[0]zh fs[0]zP(I s zh s<L-1 zg s)if(f[s]!=fP){if((s&8191)==0&&zn>qo)zl
I v=ok[__builtin_popcount(s)]&~s;qk(v){zp __builtin_ctz(v);v&=v-1 zj(pr zk&~s)Z;
zC s|(1<<j);ee&h=V[a zk];ll g=f[s]+ll(fs[s])*h.p zj(g<f zA){f zA=g;fs zA=fs[s]+h.o;ci zA=j;}}}
if(f[L-1]==fP)zl I z=L-1 ze(zi r;i>=l;--i){zp ci[z];z^=1<<j;zu za=a zk;}zD}
qt fW(J qo){I gA=0,l=1 ze(zi 1;i<=n&&zn<qo zN){gA zx(gA,V zY.r);
if(gA==i){iE(l,i,qo);l=i+1;}}qn.qR zr qP zr}qc bI{qQ Bits=bitset<N>;qQ U=uint64_t;
qi Lot{U free[8]{},aJ zh I qp zO qH zO qG=0,aW=0,qB zh qt open(){qp[0]=1 ze zS{
qp zA=t+1;qH zA=t-1;I q=t>>6;free[q]|=U(1)<<(t&63);aJ|=U(1)<<q;}qH[n+1]=n;}qt put(I x){
I q=x>>6;U ay=free[q]&(~U(0)<<(x&63))zj(!ay){U qu=aJ&(~U(0)<<(q+1))zj(!qu){qG=n+1;F;}
q=qq(qu);ay=free[q];}zp q*64+qq(ay);free[q]^=ay&-ay zj(!free[q])aJ^=U(1)<<q;
qG zx(qG,j)zj(j<=aW){--qB zj(j==aW)aW=qH zk;}qp[qH zk]=qp zk;qH[qp zk]=qH zk;}
I qs(I d){if(d<=0)F 1;qk(qB<d)++qB,aW=qp[aW];qk(qB>d)--qB,aW=qH[aW];
F aW+1;}};Bits bz(Y I*eG,I k){if(k<1||k>n)F{};I l=1,r=n+1-k;Bits hx,aT,df;
for(zJ<k zN){zv eG za zj(hx zf||aT zf)F{};l zx(l,zd l-i);r zs(r,zd r-i)zj(l>r)F{};
hx.set(x);aT|=bR zf;df|=aI zf;}aT&=~hx;df&=~hx zj((aT&df).any())F{};I bi zm{},link zm{};
for zL if(!hx za){if(aT za)l zx(l,zW l+1)zj(df za)r zs(r,zW r-k);I d=aT za?1:zW r;
link za=bi[d];bi[d]=i;}if(l>r)F{};Lot p;p.open zr I m=0,delta zm{}ze(I b=1;b zc b){
for(zp bi[b];j;j=link zk){p.put(df zk?n+1:V zk.l)zg m;}I h=b-k+1 zj(!m||p.qG<h)Z;
#line 77 "RayPack-short.cpp"
int lo=p.start(h-m),hi=min(b+1,p.high);assert(lo>=1&&lo<=hi);++delta[lo];--delta[hi+1];}Bits ans;
for(zC 1,v zh t<=r zg t){v+=delta zA zj(!v&&t>=l)ans.set(t);}F ans;}}qc gX{qx I K=20;
qQ U=qv;I left zO right zO cE zm zO cQ zm[K],eL zm[K],az zO cK zm;
ll ap,em,h8;I width;qg fD(J qo){for zL{if(!(i&31)&&zn>qo)zl
qb bz=bI::bz(&i,1)zj(bz.none())zl I a=1,b=n;qk(!bz[a])++a;
qk(!bz[b])--b;left za=a;right za=b;}fill(dl,dl+n+1,0)ze zL{
zW l=left za;zW r=right za zg dl[right za];}zD}ll dM[K][2][1024];
qe ll at(I s,I c,I j){F cE[cQ[s][c]][cQ[s]zk];}qg aU(J qo){width zh
I id zV,qF zV,used zh fill(az,az+n+1,0);fill(cK,cK+n+1,0)ze zS{
for zR if(zd l==t){I h=__builtin_ctz(~U(used))zj(h==K){width=K+1;zl}
width zx(width,h+1);id zf=h;used|=1<<h ze(zp t;j<=zd r zX)cQ zk[h]=x;cK[zd r]|=1<<h;}
az zA=used;used^=cK zA;}if(zn>qo||!width)zl ll lower=di ze zL for(zp 1;j<i zX){
I u=zW o*V zk.p,v=V zk.o*zW p;I aj=(aI zT||zW r<=V zk.l)?u:(aI zk za||V zk.r<=zW l)?v:min(u,v);
lower+=aj;cE zT zx(0,u-aj);cE zk za zx(0,v-aj);}if(lower>B)zl
Y I ql=1<<width,ay=width/2,lo=1<<ay,hi=ql>>ay;I cl[K+1]={},be=0,fi zh
z2 key(ql)ze(zK<ql zX)key zk=cl[__builtin_popcount(j)]++ze zS{
fi+=__builtin_popcount(cK zA);qF zA=be;be+=cl[t-fi];}if(zn>qo)zl
qx ll fP=1LL<<61;zG qv char>dv(be);
zG ll>au[]={zG ll>(ql,fP),zG ll>(ql,fP)};z2 aJ[2];
au[0][0]=lower;aJ[0].qd(0)ze zS{if(zn>qo)zl
I a=(t-1)&1,b=1-a;aJ[b].clear zr ll constant[K]ze(I h zh h<width zg h)if(az zA>>h&1){zv cQ zA[h],q zh
for(zZ)if(zM r>=t)q|=1<<id zt;eL zA[h]=q;ll z zP zU if(V zk.r>=t)z+=cE zf zk;
constant[h]=z ze(zp 1;j<lo zX)dM[h][0]zk=dM[h][0][j&(j-1)]+at(t,h,__builtin_ctz(j));
for(zp 1;j<hi zX)dM[h][1]zk=dM[h][1][j&(j-1)]+at(t,h,ay+__builtin_ctz(j));}for(I s:aJ[a]){
if(!(++ap&8191)&&zn>qo)zl ll qh=au[a][s];au[a][s]=fP;
I ag=az zA&~s,cC=ag&cK zA zj(cC){if(cC&(cC-1))Z;ag=cC;}qk(ag){
I h=__builtin_ctz(ag);ag&=ag-1 zj(eL zA[h]&~s)Z;I qp=(s|(1<<h))&~cK zA zg em;
ll v=qh+constant[h]-dM[h][0][s&(lo-1)]-dM[h][1][s>>ay]zj(v>B){++h8;Z;}if(v>=au[b][qp])Z;
if(au[b][qp]==fP)aJ[b].qd(qp);au[b][qp]=v;dv[qF zA+key[qp]]=h;}}
if(aJ[b]zF)zl}aq q=qn;I s zP(zi n;i;--i){I h=dv[qF za+key[s]];
q zQ=cQ za[h];s=(s|cK za)^(1<<h);}q.qR()zj(s||q.c!=au[n&1][0]||q.c>B)zl I qB zV;
for zL{zv q zQ zj(!x||x>n||qB zf||zd l>i||zd r<i)zl
for(zZ)if(!qB zt)zl qB zf=i;}qn=q;qP zr zD}qt aE(J qo){
if(!fD(qo))F;qn=af;fW(qo)zj(!ah)aU(qo);}}J a3 zm;
qt construct(J cm,qg iso=X){I cnt zO rem zV;J hW zm;ll O zO P zm ze(zi n-1;i>=0;--i){
zv bT za;O zf=zd o;P zf=zd p;cnt zf=zd aT zo;qb&s=zd suc;
if(s zo>1)sort(s zw s zz,[&](zq,I j){F O za*P zk<O zk*P za;});
for(I y:s)if(zM aT zo==1&&O zf*P zt>O zt*P zf){O zf+=O zt;P zf+=P zt;}
a3 zf=hW zf=5.*P zf/(O zf+5.*P zf)+cm*(eY()-.5)zj(iso)hW zf=dj::pr zf+cm*(eY()-.5);rem zf=dl zf;}
for zS{I aw=t,q zh qk(aw<n&&(q+=rem[aw])<aw-t+1)++aw;J key=-1.e80;I x zh
for zU if(!cnt zk&&V zk.l<=t&&V zk.r<=aw&&hW zk>key){x=j;key=hW zk;}
#line 118 "RayPack-short.cpp"
assert(x);cur.a[t]=x;cnt[x]=-1;--rem[V[x].r];for(int y:V[x].suc)--cnt[y];}cur.assess(); retain();}
I ix zO po zO pp zO bu zO a4 zm;I sl zO sr zm;bo cy zm;I fX zm;qe I le(I x){
I v=bu zf zj(v)F v;v=zd l ze(zZ)v zx(v,ix zt+1);F bu zf=v;}qe I ri(I x){
I v=a4 zf zj(v)F v;v=zd r ze(I y:zd suc)v zs(v,ix zt-1);F a4 zf=v;}
qe qt bw(I l,I r,qg qE=X){I*a=zu ze(zi l;i<=r zN){
zv a za;ee&h=V zf;ix zf=i;po za=po zI+h.o;pp za=pp zI+h.p;sl za=i-h.l;sr za=h.r-i;cy zI=E[a zI]zf;
if(!qE){for(I u:h.aT)a4 zB zP(I u:h.suc)bu zB zh}}cy[r]=E[a[r]][a[r+1]];}qt qE(){
qU(bu,0,qD bu);qU(a4,0,qD a4);bw(1,n,qr);}
qe qg shift(I b,I c,I d){if(!d)zD I*z=d>0?sr:sl;I h=abs(d);
for(zp b+1;j<=c zX)if(z zk<h)zl zD}qe qg iQ(I a,I b,I d){
if(b==a+1)F ri(zu[b])>=d ze(zi b;i>a;--i){if(sr za<d-b)zl
for(I j:V zY.suc)if(ix zk>b&&ix zk<=d)zl}zD}qe qg dF(I a,I c,I d){
if(c+1==d)F le(zu[d])<=a+1 ze(zi c+1;i<=d zN){if(sl za<c-a)zl
for(I j:V zY.aT)if(ix zk>a&&ix zk<=c)zl}zD}qi aC{I a,b,c,d;ll dc;bo dx;
qe qg ok()Y{if(b==c){if(b-a<=d-c)F iQ(a,b,d)&&shift(c,d,a-b);F dF(a,c,d)&&shift(a,b,d-c);}
F iQ(a,b,d)&&dF(a,c,d)&&shift(b,c,d-c-(b-a));}qe qt gj(){I*p=zu zj(b==c){
dx=E[p[a]][p[b+1]]+E[p[b]][p[d+1]]+E[p[d]][p[a+1]]-cy[a]-cy[b]-cy[d];
dc=ll(po[d]-po[b])*(pp[b]-pp[a])-ll(po[b]-po[a])*(pp[d]-pp[b]);}qw{
dx=E[p[a]][p[c+1]]+E[p[d]][p[b+1]]+E[p[c]][p[a+1]]+E[p[b]][p[d+1]]-cy[a]-cy[b]-cy[c]-cy[d];
dc=ll(po[d]-po[b])*(pp[b]-pp[a])-ll(po[b]-po[a])*(pp[d]-pp[b])
+ll(po[d]-po[c])*(pp[c]-pp[b])-ll(po[c]-po[b])*(pp[d]-pp[c]);}}qe qt apply(){I*p=zu;zv b-a,y=c-b,z=d-c;
if(!y){if(x<=z){qO(fX,p+a+1,x*4);memmove(p+a+1,p+b+1,z*4);qO(p+a+z+1,fX,x*4);}
qw{qO(fX,p+b+1,z*4);memmove(p+a+z+1,p+a+1,x*4);qO(p+a+1,fX,z*4);}}qw if(x==z){
for(zi 1;i<=x zN)swap(p[a+i],p[c+i]);}qw{
qO(fX,p+a+1,x*4);qO(fX+x,p+c+1,z*4);memmove(p+a+z+1,p+b+1,y*4);
qO(p+a+1,fX+x,z*4);qO(p+c+z-x+1,fX,x*4);}qn.g+=dx.g;qn.e+=dx.e;qn.c+=dc zj(y&&x==z){
I u=po[b],v=pp[b];bw(a+1,b);u=po[b]-u;v=pp[b]-v ze(I k=b+1;k<=c zg k){po zy+=u;pp zy+=v;}bw(c+1,d);
}qw bw(a+1,d);}};J aa=1;I fE zO gO zm zm;qt hp(J ao){J s=0,s2 zh I qf zh
for zL{qb h=[&](I j){F E zT.g-ao*zE E zT.e;};I t zh
for zU if(i!=j&&!bR zT&&zW l+1<=V zk.r&&V zk.l<=zW r+1){
if(aI zT&&(aI za&bR zk).any())Z;gO za[t++]=j;s+=h(j);s2+=h(j)*h(j)zg qf;}
sort(gO za,gO za+t,[&](I x,I y){F h(x)>h(y);});fE za=t;}
if(qf)aa zx(50.,sqrt(max(0.,s2/qf-(s/qf)*(s/qf))));}qe I cJ(I h){zC dG()&7;
if(t<2)F h zj(t<5)F min(h,12)zj(t==5)F min(h,4);F 1+av(h);}
qe I length(){F 1+__builtin_ctz((dG()&0x3fff)|0x4000);}qe qg fB(aC&u,I fl){
zi 1+av(n),x=zu za zj(fl<4){qg ia=dG()&1;I h=ia?ri(x)-i:i-le(x)zj(h<1)zl
zp 1+av(cJ(h))zj(ia){u.a=i-1;u.b=u.c=i;u.d=i+j;}qw{u.a=i-j-1;u.b=u.c=i-1;u.d=i;}if(fl>=2&&j>1){
if(ia)u.c=u.d-1;qw u.b=u.a+1;}}qw if(fl<8){if(i==n)zl zp i+1+av(cJ(n-i));u.a=i-1;u.d=j;
if(fl<6){if(dG()&1)u.c=u.b zs(i+length()-1,j-1);qw u.b=u.c zx(i,j-length());}qw{
I l=length(),r=(dG()&1)?l:length()zj(l+r>j-i+1)zl u.b=u.a+l;u.c=u.d-r;}}qw{
I k=fE zf zj(!k)zl I v=gO zf[av(min(k,8+av(48)))];zp ix[v]zj(i+1==j)zl
zC length()zj(i+1<j){if(dG()&1){u.a=i;u.b=u.c=j-1;u.d zs(n,j+t-1);}qw{u.a zx(0,i-t);u.b=u.c=i;u.d=j-1;}}qw{
u.a=j-1;u.d=i;u.b=u.c=(dG()&1)?min(i-1,j+t-1):max(j,i-t);}}zD}ll hP=0,hn=0,e8 zh
J gr[65536];qt eg(J qs,J aL,qg au){if(!(aL>qs))F;
J dz=au?2.5e8:aa*.65;J eX=au?4e4:aa*.038 ze(I g9 zh zg g9){
J f=(zn-qs)/(aL-qs)zj(!(f<1.))qm;J T=dz*pow(eX/dz,f)ze(I k zh k<4096 zg k){
aC v zg hP zj(!fB(v,av(au?8:12))||!v.ok())Z zg hn;v.gj()zj(!au&&qn.c+v.dc>B)Z;
J eu=au?-J(v.dc):v.dx.g-max(qn.g,1000)*(zE v.dx.e+v.dc*bj);
if(eu<0&&eu<T*gr[dG()&65535])Z;v.apply()zg e8;qP()zj(au&&ah)F;}}}
alignas(64)I W zm zO oldW zm;J ao;qc g2{I lo zO hi zO k0 zO delta zm zm;ll y0 zm zm;qt load(){
for(zv 1;x<=n;x++){I a=0,b zh ll z zP(zi 1;i<=n;i++)if(i!=x){I c=zW o*zd p,d=zd o*zW p;
if(bR zf za||zW r<=zd l){++a;}qw if(!aI zf za&&zd r>zW l){delta zf[b++]=c-d;z+=max(0,d-c);}}
k0 zf=a;lo zf zx(a,zd l-1);hi zf zs(a+b,zd r-1);sort(delta zf,delta zf+b);y0 zf[a]=z;
for(I t zh t<b;t++)y0 zf[a+t+1]=y0 zf[a+t]+delta zf zA;}}ll h6(I x,I y){
I a zx(lo zf,lo zt-1),b zs(hi zf,hi zt-1)zj(a>b)F 1LL<<55;qk(a<b){zC(a+b)/2;
if(delta zf[t-k0 zf]+delta zt[t+1-k0 zt]<0)a=t+1;qw b=t;}
I d=aI z1||zd r<=zM l?0:max(0,zd o*zM p-zM o*zd p);F max<ll>(d,y0 zf[a]+y0 zt[a+1]-d);}}
I wk zm zm;qt hl(){ao zx(qn.g,1);I u zV,v zV;qW qg good zm zm;
for zR for(I t zh t<fE zf zg t)good zf[gO zf zA]=qr;
for(I x zh x zc x)for(I y zh y zc y)W z1=E z1.g-lround(zE ao*E z1.e);g2::load zr
for(zv 1;x<=n;x++)for(zK<fE zf;j++){I y=gO zf zk;
wk z1=lround(min(aa*.47,g2::h6(x,y)*(ao*bj*.22)));W z1-=wk z1;}for(I it zh it<3 zg it){
for zR{I a zO t zP(I y=1;y zc y)if(good z1)a[t++]=W z1-v zt;
if(t){I h zs(3,(t-1)/5);qz(a,a+h,a+t,greater<I>());u zf=a[h];}}for(I y=1;y zc y){I a zO t zh
for zR if(good z1)a[t++]=W z1-u zf;
if(t){I h zs(3,(t-1)/5);qz(a,a+h,a+t,greater<I>());v zt=a[h];}}}u[0]=-accumulate(v+1,v+n+1,0)/n;
v[0]=-accumulate(u+1,u+n+1,0)/n ze(I x zh x zc x)for(I y zh y zc y)W z1-=u zf+v zt-wk z1;}
alignas(64)float cm[8192];qe J jitter(){uint32_t u=dG(),j=u&4095 zj(j==4095)j=4096+((u>>12)&4095);
F cm zk;}long long et,dL,imps,aB;I dJ[11]zO fn=760,eW=97,ih=1;
#define Ck(a) oldW[p[a]]
qt eF(){for(I h zh h<=10 zg h)for zR dJ[h]zf=h==10?n:min(n,2+I(fn*(.22+h*.17)/x));}
I dq=1,e9=645,aG=0,ei=5;J ej=.16,f8=.395;ll eh=0,ek=0,el zh
qi Arm{I floor zO qp zO gN zO ok zm;}fa,f9;qc bO{I bF=7,qM=99,capacity=3;
J bH=.85,cB=.10,db=0.,a6=.95;ll ew,eP,il,h7,fw;qi gY{
I qf=0,x[3],y[3];I ce(zp 0)Y{F j>=qf?-1:ix[x zk];}
I c8(zp 0)Y{F j>=qf?0:max(0,-W[x zk][y zk]);}J gy()Y{
qb v=[&](zq){F qS(c8(i)-cB*aa,0.,a6*aa);};F bH*v(0);}
qg apply(Y aC&q,I&p){I*a=zu;I r[7],m=0,qH=-1;qb key=[&](I j){F oldW[a zk];};
for(zJ<qf zN){I z=ix[x za]zj(a[z+1]==y za){++il;r[m++]=z zj(qH<0)qH=z;}qw++h7;}
qg a7=qH>=0&&key(qH)+db*aa<min(0,key(p))zj(a7){++eP;p=qH;}
r[m++]=q.a;r[m++]=q.d;r[m++]=q.a+q.d-q.b zj(q.b!=q.c)r[m++]=q.a+q.d-q.c;qf zP(zJ<m zN){
I z=r za,v=key(z)zj(z==p||v>=-cB*aa)Z;zp qf zj(j==capacity&&oldW[x[j-1]]<=v)Z;
if(j==capacity)--j;qw++qf;qk(j&&oldW[x[j-1]]>v){x zk=x[j-1];y zk=y[j-1];--j;}x zk=a[z];y zk=a[z+1]zg ew;
}F a7;}};}qc ab{qx I S=1<<23;I a8,hA[2]={51,51},bq[2];
J gG[2]={.30,.08};qe I code(I x){F(S/2-x)>>23;}qe I iL(zq){F i!=a8;}
qe I ho(I&a,I&b,I&c,I&d,I m){I r=code(m),az=iL(r)zj(!bq[az])F-1;
if(m==a)a+=r*S;qw if(m==b)b+=r*S;qw if(m==c)c+=r*S;qw d+=r*S;F az;}qi gW{I*where,qy;};
qi gT{gW a[512];I used zh qt cN(I&x,I d){a[used++]={&x,x};x+=d;}qt hS(I b=0){
qk(used>b){qb[p,v]=a[--used];*p=v;}}qt df(I&x){if(x<-S/2){I r=code(x),k=iL(r);
cN(x,r*S);cN(bq zy,-1);}}};}qi ef{I f[3],g[3],gv;J bt=0.,bs=0.,dC,aA;qg as;
qt cD(Y bO::gY&wait,qg iI,I k=0){
gv=wait.qf ze(zJ<3 zN){f za=wait.ce(i);g za zs(250000,wait.c8(i));}
as=(bO::bF&2)&&(bO::qM<0?gv||k<-1-bO::qM:k<bO::qM);bs=iI?bO::bH:0.;
dC=bO::cB*aa;aA=bO::a6*aa;
bt=beta*max(g[0]+bs*qS(g[1]-dC,0.,aA),bs*aA)+.01;}
qe J c2(I a,I b,I c,I d,I x,I y,I z,zC 0){I qH[2]={},s zP(zJ<gv&&s<2 zN){
I h=f za zj(h!=a&&h!=b&&h!=c&&h!=d)qH[s++]=g za;}zp min(x,y),k zs(z,t),l zx(j,k),m zs(max(x,y),max(z,t));
I iS=qS(-min(j,k),0,250000),iI=qS(-min(l,m),0,250000);I p zx({iI,min(qH[0],iS),qH[1]});
F beta*(max(0,qH[0]-iS)+bs*qS(p-dC,0.,aA));}I ac;J beta,d8,du;
J an,qK;aC qL,bf;I qp,aF;qe qt fR(J h,I a,I b,I c,I d,I nx){
if(h>an){qK=an;bf=qL;aF=qp;an=h;qL.a=a;qL.b=b;qL.c=c;qL.d=d;qp=nx;}qw{
qK=h;bf.a=a;bf.b=b;bf.c=c;bf.d=d;aF=nx;}}
template<qg reverse>qe qt a5(I a,I b,I d){++aB;I*p=zu;
zv W[p[a]][p[b+1]],y=W[p[b]][p[d+1]],z=W[p[d]][p[a+1]];I qI zs(x,min(y,z)),aD=-1 zj(qI<-zH S/2){
I iJ zh aD=zH ho(x,y,z,iJ,qI);qI zs(x,min(y,z))zj(aD<0||qI<-zH S/2)F;}
ll dc=ll(po[d]-po[b])*(pp[b]-pp[a])-ll(po[b]-po[a])*(pp[d]-pp[b])zj(qn.c+dc>B)F;
J h=x+y+z-Ck(a)-Ck(b)-Ck(d)-beta*max(-250000,min(0,qI))-du*dc+d8*jitter zr
if(aD>=0)h-=zH gG[aD]*aa zj(as&&h>qK-bt)h+=c2(a,b,b,d,x,y,z);
if(h>qK)fR(h,a,b,b,d,qI==x?a:qI==y?d:a+d-b);}template<qg reverse>qe qt ev(zq,I j){
++aB;I*p=zu;zv W[p zI][p zk],y=W[p zk][p[i+1]];I z=W[p[j-1]][p za],t=W[p za][p[j+1]];
I qI zs(min(x,y),min(z,t)),aD=-1 zj(qI<-zH S/2){aD=zH ho(x,y,z,t,qI);
qI zs(min(x,y),min(z,t))zj(aD<0||qI<-zH S/2)F;}
ll dc=ll(po zk-po za)*(pp za-pp zI)-ll(po za-po zI)*(pp zk-pp za)
+ll(po zk-po[j-1])*(pp[j-1]-pp za)-ll(po[j-1]-po za)*(pp zk-pp[j-1])zj(qn.c+dc>B)F;
J h=x+y+z+t-Ck(i-1)-Ck(i)-Ck(j-1)-Ck(j)-beta*max(-250000,min(0,qI))-du*dc+d8*jitter zr
if(aD>=0)h-=zH gG[aD]*aa zj(as&&h>qK-bt)h+=c2(i-1,i,j-1,j,x,y,z,t);
if(h>qK)fR(h,i-1,i,j-1,j,qI==x?i-1:qI==y?i:qI==z?j-1:j);}
template<I bG>qe I fO(Arm&f,Y I*aw,I hM){
Y zv bG>0?ac:n-ac,qN=n-x;I*p=zu;I hC zO eo zO cp zO in zm;I fY=n,gl=n,gN=n;
for(zC 1;t<=qN zg t){zi x+t,j=bG>0?i:n+1-i;I a=bG>0?i:n-i,b=ac;
I iD=bG>0?W[p[b]][p[a+1]]:W[p[a]][p[b+1]];I bi=bG>0?W[p[a]][p[b+1]]:W[p[b]][p[a+1]];
f.ok zA=iD-(oldW[p[a]]/2)>=hM;in zA=bi-(oldW[p[a]]/2)>=hM;I left=bG>0?sl zk:sr zk,right=bG>0?sr zk:sl zk;
hC zA=fY zs(fY,right);f.floor zA=gl zs(gl,left);I z=left ze(I y:(bG>0?V[p zk].aT:V[p zk].suc)){
I s=(bG>0?ix zt:n+1-ix zt)-x zj(s>0)z zs(z,s-1);qw if(bG<0)gN zs(gN,-s);}eo zA=z;
if(bG<0)f.gN zA zs(gN,gl);}I bT=0,hL=qN+1,qp=qN+1,qf zh I b4 zm ze(zC qN;t>=1;--t){
f.qp zA=qp zj(f.ok zA)qp=t;b4 zA=hL zj(in zA)hL=t;}f.qp[0]=qp ze(zC qN-1;t>=1;--t){
if(eo[t+1]<t)cp[bT++]=t+1;qk(bT&&eo[cp[bT-1]]>=t)--bT;
I qo zs(t+min(hC zA,aw zA),bT?cp[bT-1]-1:qN);qf+=qo-t zj(f.ok zA){
if(bG>0)for(I u=t+1;u<=qo zg u)a5<X>(ac,ac+t,ac+u);
qw for(I u=t+1;u<=qo zg u)a5<qr>(ac-u,ac-t,ac);}qw{
if(bG>0)for(I u=b4 zA;u<=qo;u=b4 zB)a5<X>(ac,ac+t,ac+u);
qw for(I u=b4 zA;u<=qo;u=b4 zB)a5<qr>(ac-u,ac-t,ac);}}F qf;}
qe qt ez(Y I*aw){I hM=I(-aa*(ej+eY()*(f8-ej)));
++eh;ll qy=aB;I qf=fO<1>(fa,aw,hM);qf+=fO<-1>(f9,aw,hM);I aA=n-ac;
for(zC 1;t<=ac zg t){aA zs(aA,f9.gN zA);qk(aA&&fa.floor[aA]<t)--aA zj(!aA)qm;
I qo zs(aw zA,aA);qf+=qo zj(f9.ok zA){for(I u=1;u<=qo zg u)a5<X>(ac-t,ac,ac+u);}
qw for(I u=fa.qp[0];u<=qo;u=fa.qp zB)a5<X>(ac-t,ac,ac+u);}
aG=(aG*15+qf)/16;ek+=aB-qy;el+=qf;}qt scan(){qK=an=-1e100;
Y I*aw=dJ[av(1000)<ih?10:av(10)];Y zv ac;I*p=zu zj(av(100)<eW){
for(zi max(1,x);i<=min(x+1,n)zN){I l=le(p za),r=ri(p za)ze(zp l;j<=r zX){
if(j<i-1){if(ri(p zk)<i)Z;ev<qr>(j,i);}if(j>i+1){if(le(p zk)>i)Z;ev<X>(i,j);}}}}
if(dq==2||(dq&&aG>=e9&&av(100)>=ei)){ez(aw);F;}ll ci=aB;I aA=n;
for(I b=x+1;b<n zg b){aA zs(aA,sr[b])zj(!aA)qm;I qo zs(b+min(aA,aw[b-x]),n);
if(le(p[b+1])>x+1)Z;a5<X>(x,b,b+1)ze(I d=b+2;d<=qo zg d){if(sl[d]<b-x)qm;qg bad=X;
for(I j:V[p[d]].aT)if(ix zk>x&&ix zk<=b){bad=qr;qm;}if(bad)qm;a5<X>(x,b,d);}}aA=n;
for(I b=x-1;b>0;--b){aA zs(aA,sl[b+1])zj(!aA)qm;I beg zx(b-min(aA,aw[x-b]),0)zj(ri(p[b])<x)Z;
a5<qr>(b-1,b,x)ze(I a=b-2;a>=beg;--a){if(sr[a+1]<x-b)qm;qg bad=X;
for(I j:V[p[a+1]].suc)if(ix zk>b&&ix zk<=x){bad=qr;qm;}if(bad)qm;a5<qr>(a,b,x);}}aA=n;
for(I a=x-1;a>=0;--a){aA zs(aA,sr[a+1])ze(I j:V[p[a+1]].suc)if(ix zk>x)aA zs(aA,ix zk-x-1)zj(!aA)qm;
I qo zs(n,x+min(aA,aw[x-a]))ze(I d=x+1;d<=qo zg d){if(sl[d]<x-a)qm;a5<X>(a,x,d);}}
aG=(15*aG+I(aB-ci))/16;}};I cd=36,d4=9,cV=6;
ll dU=0,dT=0,c6 zh I bl=3,dg=100;ll hD,hB,gB,rok;
template<I D>qg br(ef&f,Y aC*aE=nullptr){Y zv D>0?f.ac:n-f.ac;I*p=zu;
qb az=[](zq){F D>0?i:n+1-i;};qb node=[&](zq){F p[az(i)];};
qb ao=[&](zq,I j){F D>0?W[p za][p[j+1]]:W[p[n-j]][p[n-i+1]];};
qb rm=[](zq){F D>0?sr za:sl[n+1-i];};qb lm=[](zq){F D>0?sl za:sr[n+1-i];};
qi gU{I a,c,v,w;J key;};gU da[10];I qf zh qb bT=[&](I a,I c){if(!rm(a+1))F;
if(D>0?le(p[c+1])>a+1:ri(p[n-c])<n-a)F;I v=ao(a,c),w=ao(c,a)zj(aE){I qI zs(v,w);
if(qI>=-zH S/2||zH code(qI)!=zH a8||!zH bq[0])F;
qI==v?v+=zH a8*zH S:w+=zH a8*zH S zj(min(v,w)<-zH S/2)F;
da[qf++]={a,c,v,w,0.};F;}if(min(v,w)<-zH S/2)F;
J key=v+w-ao(a,a)-ao(c,c)-f.beta*min(0,min(v,w))*.83+f.d8*jitter zr
if(qf==cV&&key<=da[qf-1].key)F;I dw=qf<cV?qf++:qf-1;
qk(dw&&da[dw-1].key<key){da[dw]=da[dw-1];--dw;}da[dw]={a,c,v,w,key};}zj(aE){++hD;
I h[]={aE->a,aE->a+aE->d-aE->b,aE->d}ze(zK<3 zX)for(I k=j+1;k<3 zg k){
I a=D>0?h zk:n-h zy,c=D>0?h zy:n-h zk zj((bl==3||x==a||x==c)&&c>=a+2&&c<n)bT(a,c);}}qw if(x<n){
for(I c=x+2;c<n zg c)bT(x,c)ze(I a zh a<x-1 zg a)bT(a,x);}I ml zO mr zm;qg gK=X ze(I u zh u<qf zg u){
++dT;qb[a,c,v,w,ignore]=da zB;I iq=c-a,gI=a,hi=c ze(I d=c+1;d<=min(n,c+cd)zg d){
if(lm(d)<iq)qm;qg bad=X zj(d>c+1)for(I y:(D>0?V[node(d)].aT:V[node(d)].suc)){
zC az(ix zt)zj(t>a&&t<=c){bad=qr;qm;}}if(bad)qm;hi=d;}if(hi==c)Z;ml[c]=mr[c]=n;
for(zi c-1;i>a;--i){ml za zs(ml[i+1],lm(i+1));mr za zs(mr[i+1],rm(i+1));}I c9=n;
I ox=D>0?po[c]-po[a]:po[n-a]-po[n-c];I px=D>0?pp[c]-pp[a]:pp[n-a]-pp[n-c];
for(I b=a+1;b<=min(c-1,a+cd)zg b){c9 zs(c9,rm(b))zj(!c9)qm;
for(I y:(D>0?V[node(b)].suc:V[node(b)].aT)){zC az(ix zt)zj(t<=c)gI zx(gI,t);}if(gI>b)Z;
I qo zs({hi,b+c9,b+iq+mr[b]})ze(I d zx(c+1,b+iq-ml[b]);d<=qo zg d){if(b==a+1&&d==c+1)Z;
++c6;gB+=aE!=nullptr;I oy=D>0?po[d]-po[b]:po[n-b]-po[n-d];I py=D>0?pp[d]-pp[b]:pp[n-b]-pp[n-d];
ll dc=D*(ll(px)*oy-ll(ox)*py)zj(qn.c+dc>B)Z;I m=ao(b,d),t=ao(d,b);
I qI zs(min(v,w),min(m,t))zj(qI<-zH S/2)Z;
J z=v+w+m+t-ao(a,a)-ao(b,b)-ao(c,c)-ao(d,d)-f.du*dc-f.beta*max(-250000,min(qI,0))+f.d8*jitter zr
if(aE){++rok;z-=zH gG[0]*aa;}
if(f.as&&z>f.an-f.bt)z+=D>0?f.c2(a,b,c,d,v,w,m,t):f.c2(n-d,n-c,n-b,n-a,v,w,m,t)zj(z>f.an){
f.bf=f.qL;f.aF=f.qp;f.qK=f.an;f.an=z;gK=qr;
if(D>0){f.qL.a=a;f.qL.b=b;f.qL.c=c;f.qL.d=d;}qw{f.qL.a=n-d;f.qL.b=n-c;f.qL.c=n-b;f.qL.d=n-a;}
I where=qI==v?a:qI==w?a+d-b:qI==m?d:a+d-c;f.qp=D>0?where:n-where;}}}}if(aE&&gK)++hB;F gK;}
qc bU{J out zO in zO err zh ll fy=0,d6 zh qi hZ{I x,y,w;J qh;};
hZ eJ[128];I qf=0,hg=2100,qN zh I eO zm zO iM=1;J hX=.039,bb=.1,c8=.25,fU=.03;
qt init(){for(zJ zc i)qO(eO za,W za,qD W za);}qt sample(I k,J qh){
zv zu zy,y=zu[k+1];eJ[qf++]={x,y,eO z1,qh};}qt cv(qg d9){
J bg=eJ[qf-1].qh ze(zi qf-1;i>=0;--i){qb[x,y,w,qh]=eJ za zj(i+1<qf||!d9){
J gap=(bg-qh)*ao;J cL=(-w+out zf+in zt)zj(cL>bb*aa){
J e=qS(gap-cL,-aa,aa)zg fy;err+=abs(e);
out zf=qS((1.-hX*fU)*out zf+hX*e,-c8*aa,c8*aa);
in zt=qS((1.-hX*fU)*in zt+hX*e,-c8*aa,c8*aa);}}bg zx(bg,qh);}qf zh}
qt sync(){if(dL-qN<hg)F zg d6;qN=dL;
I x zO y zm ze(zJ zc i)x za=I(out za),y za=I(in za);
for(zJ zc i)for(zK zc j)W zT=eO zT-x za-y zk;
I*p=zu ze(zJ zc i)oldW[p za]=W[p za][p[i+1]];}}qc c0{
qx I f2=4096,gZ=f2*4,f4=8192;qQ U=uint64_t;qi bB{U a[8]{};
qt set(zq){a[i>>6]|=U(1)<<(i&63);}qt gi(zq){a[i>>6]&=~(U(1)<<(i&63));}
qg b5(zq)Y{F(a[i>>6]>>(i&63))&1;}qg aO(Y bB&b)Y{
U v zP(zK<8 zX)v|=a zk&b.a zk;F v!=0;}};qi aR{bB am,aN;U aT[16],qJ;I d,bi,f7;
qg c3;};qi bp{ll dc;J val;float qB;I qH,hj,k,qp;};aR GA[f2],GB[f2];
bp b7[gZ],aJ[f2];I dB zm[f2],az[f4],bc,aY;bB ba zO qC zO ic zO bX zm;
I fA zm zO cnt zm;U bM zO op zO table[64][256];
J w zm zO g7 zO cA,gd,gm=-1.25,eD=-.22,gamma=-.11,hz=-.016;qg dF;
I bm=7,eT zh J aZ=0,fk=89;J used=0.,io=.862;
I cg=640,b8=120,aw=12,eN=1;qe I rk(I x){F dF&&x?n+1-x:x;}
ll gH=0,gq=0,hF=0,fC=0,dV=0,gJ zh J cF,bh;aq aP;
I gL zO fT zO hy zO fz zm;qg cX=X;J cb=.285,shift=0.,gb zm;qt aF(){shift=0.;
for zS{zv aP.a[rk(t)],k=rk(ix zf);gL zA=k;fT zy=t;hy zy=gL[t-1];fz[gL[t-1]]=k;}
fz[gL[n]]zP(zJ zc i){J v zx(cA,w za[fz za]);gb za=v;shift+=cb*(v-g7 za);}}
qe J c7(I k,Y bB&r){zv fz zy;J a=k==n||r.b5(k+1)?g7 zy:cA;
J b=!x||r.b5(x)?gb zy:cA;F a+cb*(b-a);}qe I fL(Y aR&z,I t,I k){
F z.f7+z.am.b5(gL zA)-(fT zy<=t);}qt cD(){I*p=zu;
aR&bx=GA[0];bx={};bx.c3=qr;bx.bi zh aJ[0]={0,0.,0.f,0,0,0,-1};aY=1;
J q=zE max(qn.g,1);gd zx(qn.g,1)*bj;cA=0.;U x=1399123439 ze(zJ zc i){
qC za={};ic za={};ba za={};bX za={};cnt za zh I u=p[rk(i)];
op za=dF?(U(V zB.o)<<32)+V zB.p:(U(V zB.p)<<32)+V zB.o;x^=x<<13;x^=x>>7;x^=x<<17;bM za=x ze(zK zc j){
I v=p[rk(j)];I r=dF?E[v]zB.e:E zB[v].e;w zT=(dF?W[v]zB:W zB[v])+lround(zE ao*r)-q*r;
if(w zT>=aa*gm||j==i+1)bX za.set(j);}g7 za=w za[i==n?0:i+1];cA+=g7 za;}
cA=cA/(n+1)+eD*aa;aF()ze zL{I u=p[rk(i)];Y ee&h=V zB;
ic[dF?n+1-h.l:h.r].set(i);qC[max(dF?n+1-h.r:h.l,i-b8)].set(i);Y qb&eL=dF?h.suc:h.aT;
if(eL zF)bx.aN.set(i)ze(I v:eL){
zp rk(ix[v])zj(!ba za.b5(j)){ba za.set(j);fA zk[cnt zk++]=i;}}bx.am.set(i);bx.qJ^=bM za;}
aJ[0].val=shift-c7(0,bx.am)ze(zC 2;t zc t)for(I q zh q<8 zg q)qC zA.a[q]|=qC[t-1].a[q];
U be zP zU{if(!(j&31))bx.aT[j/32]=be;be+=op zk;}
for(zK<=n/8 zX)for(I k=1;k<256 zg k){zi j*8+__builtin_ctz(k);table zk zy=table zk[k&(k-1)]+(i<=n?op za:0);}
}qe U qy(Y aR&g,I k){zi k>>5,b=i*4;qv r=qv(g.am.a[k>>6]>>(i%2*32))&((1u<<(k&31))-1);
F g.aT za+table[b][r&255]+table[b+1][(r>>8)&255]+table[b+2][(r>>16)&255]+table[b+3][r>>24];}qc f3{
J cb=.41,aA=1.25;float bg zm zm;qt init(){for zL{
zv zu[rk(i)],r=dF?n+1-zd l:zd r;ll aj zP(zC n;t>=i;--t){if(t<r&&!ba[t+1].b5(i)){
aj+=ll(I(op za))*I(op[t+1]>>32)-ll(I(op za>>32))*I(op[t+1]);aj zx(aj,0LL);}qw aj zh
bg zA za=float(cb*min(aA*aa,gd*aj));}}}qe J eV(Y aR&g,I t,I first){
if(first>t)F 0.;J q=0. ze(zi first>>6;i<=(t>>6)zN){
U ay=g.am zQ zj(i==t>>6)ay&=~U(0)>>(63-(t&63));
qk(ay){q+=bg zA[64*i+qq(ay)];ay&=ay-1;}}F q;}}qe float hQ(){
if(bc<=cg)F-1e30f;
qz(b7,b7+cg,b7+bc,[](Y bp&a,Y bp&b){F a.qB>b.qB;});bc=cg;
F b7[cg].qB;}qg optimize(J qo){J bn=ae;cD zr f3::init zr aR*as=GA,*qp=GB;
for zS{if(zn>=qo)zl bc zh float cY=-1e30f ze(I g zh g<aY zg g){
if(!(g&255)&&zn>=qo)zl aR&z=as[g]zg hF;I f=0,ak zP(zJ<8 zN){
U ay=z.am zQ zj(!f&&ay)f=i*64+qq(ay);U d=ay&ic zA zQ zj(d){
if(ak||(d&(d-1))){ak=-1;qm;}ak=i*64+qq(d);}}if(ak<0)Z;
if(t-f>b8){if(ak&&ak!=f)Z;ak=f;}J ie=f3::eV(z,t,f);
I d=z.d+z.am.b5(t);qb c2=[&](I k){++gH;I nd=d-(k<=t),bd=fL(z,t,k)zj(min(nd,bd)>aw)F;
U a=qy(z,k);ll eu=ll(I(op zy))*I(a>>32)-ll(I(a))*I(op zy>>32);J val=-1e100;I iB=-1;
for(I h=z.bi;h>=0;h=aJ[h].qp){++gq;J r=aJ[h].val+w[aJ[h].k]zy zj(r>val)val=r,iB=h;}
val-=gd*eu zj(z.am.b5(k-1))val+=(1.-cb)*(cA-g7[k-1]);
I b=hy zy zj(z.am.b5(b))val+=cb*(cA-gb[b])zj(t==n)val+=w zy[0]-c7(k,z.am);
J iP=cX?nd+cb*(bd-nd):J(min(nd,bd));
float a3=val+ie-(k<=t?f3::bg zA zy:0.f)+aa*iP*(gamma+hz*iP);
if(eN&&((k==t&&z.c3)||(k==gL zA&&!z.f7)))a3=1e30f zj(a3<cY)F;
b7[bc++]={aJ[iB].dc+eu,val,a3,iB,g,k,nd}zj(bc==gZ)cY=hQ zr}zj(ak){
if(z.aN.b5(ak)&&qC zA.b5(ak))c2(ak);}qw{for(zJ<8 zN){
U ay=z.aN zQ&qC zA zQ zj(!ay)Z zj(gm>-9.){U h5 zh
for(I h=z.bi;h>=0;h=aJ[h].qp)h5|=bX[aJ[h].k]zQ zj(i==f/64)h5|=U(1)<<(f&63);ay&=h5;}
qk(ay){I k=i*64+qq(ay);ay&=ay-1;c2(k);}}}}if(!bc)zl hQ zr fC+=bc;
if(t==n)qm;qU(az,0,qD az);aY zP(I h zh h<bc zg h){qb u=b7[h];I k=u.k;
dB zA[h]=(u.qH<<9)+k;Y aR&z=as[u.hj];bB r=z.am;r.gi(k);
U qJ=z.qJ^bM zy;I dw=qJ&(f4-1);qk(az[dw]){qb&bn=qp[az[dw]-1];
if(bn.qJ==qJ&&!memcmp(&bn.am,&r,qD r))qm;dw=(dw+1)&(f4-1);}if(!az[dw]){
aR&y=qp[aY];az[dw]=++aY;y=z;y.qJ=qJ;y.am=r;y.f7=fL(z,t,k);
y.d=u.qp;y.bi=-1;y.c3=!y.d;y.aN.gi(k)ze(zJ<cnt zy zN){
I v=fA zy za zj(!r.aO(ba[v]))y.aN.set(v);}for(zi(k>>5)+1;i<=n/32 zN)y.aT za-=op zy;}
aR&y=qp[az[dw]-1];u.qp=y.bi;y.bi=h;u.val-=c7(k,r);aJ[h]=u;}swap(as,qp);}
++dV;cF=-1e90;I at=-1;
for(zJ<bc zN)if(b7 za.val>cF&&qn.c+b7 za.dc<=B)cF=b7 za.val,at=i zj(at<0)zl
aq cq=qn;cq.a[rk(n)]=zu[rk(b7[at].k)];
for(zi n-1,h=b7[at].qH;i;--i){I z=dB za[h];cq.a[rk(i)]=zu[rk(z&511)];h=z>>9;}cq.qR zr
if(cq.qh()>ae+1e-14){++gJ;aj=cq;ae=cq.qh zr
bh+=100.*(exp(ae)-exp(bn))/(Q+100000*(n-1));}zD}qg b9=X;qt fb(J ai){
if(!b9&&ai>=.25){aP=aj;b9=qr;}}qt final(J qo){J qj=zn;
if(qj+.004>=qo)F;qn=aj;qE zr aZ=0. zj(!b9)aP=qn ze zL{zv zu za;
aZ+=min(i-le(x),120)+min(ri(x)-i,120);}aZ*=.5/n zj(aZ>fk)F;
J aL=qj+(qo-qj)*(aZ>53?.55:.92);J gk=sqrt(480./n)*qS(sqrt((aL-qj)/.49),.25,1.1);
I qF=qS(I(cg*gk),64,1800),dd zh J dY=0. ze(zJ<bm zN){J a=zn,left=aL-a;
if(left<.004||dd>=3)qm;dF=(i+eT)&1;qn=aj;qE zr cX=i>=3;cg=qF zj(i>=2){
cg=qS(I(qF*(.72+eY()*.93)),64,2048);b8=43+av(137);gm=-.95-.55*eY zr
gamma=-.038-.14*eY zr eD=-.095-.215*eY zr hz=-.004-.018*eY zr}if(dY>0){if(left<dY*74)qm;
cg zs(cg,I(min(3000.,left*.82/dY)));}J cN=ae zj(!optimize(aL))qm;J dK=(zn-a)/cg;
dY=dY?.4*dY+.6*dK:dK zj(ae>cN+1e-14)dd zh qw++dd;}used+=zn-qj;}}qc g4{
J qh zO gM;J hb(I t){F qS(.83*qh zA,-.65*aa,.65*aa);}
qt iu(I t,J qp){J y zx(0.,qp)-max(0,-W[zu zA][zu[t+1]]);
J a=qS(y,-2.*aa,2.*aa);gM+=.0017*(a-gM);qh zA+=.116*(a-gM-qh zA);}}qc ar{
I bF=1,fm=5;J db=.09,hh=.35,fG=.14,gD=.69;ll fp,fx,gK,dX;
qi e7{aC a1,qT;I bk,qF,qf;J aD,f7;qg dO;
qt reverse(zH gT&c5){c5.hS(qF);I a=a1.a,b=a1.b,c=a1.c,d=a1.d;
aC m{a,a+d-c,a+d-b,d,0,{}};m.gj zr m.apply()ze(zq:{a,b,c,d})oldW zY=W zY[zu[i+1]];
--bU::qf;}};}I dW=7;J hk=.275,ik=.067,hU=.94;J ij=.47,iF=.59,d7=.024,h7=.32;
J fg=1.,iy=.50,hT=1.012,dS=2.3,dK=.8;I ib=9,hf=43,fh=40,fF=3;qc eb{
qx I K=4;I aS zO bb zO aK,gP zO target zm zO bD zm;I q,ck[K]zO ql[K];
qg cs(zq){for(I k zh k<bD za zg k){zp target za zy zj(bb zk==aK)Z;
if(!aS zk){aS zk=i;zD}}for(I k zh k<bD za zg k){zp target za zy zj(bb zk==aK)Z;
bb zk=aK zj(cs(aS zk)){aS zk=i;zD}}zl}qg fJ(qg){for zL{
aS za=gP za=bD za zP(zp i+1;j zc j){
zv zu za,y=zu zk zj(aI z1||zd r<=zM l)target za[bD za++]=j;}}
for(zi n;i;--i){++aK;cs(i);}q zP zL if(aS za)gP[aS za]=i;qw++q;
if(q>K||q<2)zl q zP zL if(!aS za){ql[q]zh
for(zp i;j;j=gP zk)ck[q][++ql[q]]=zu zk zg q;}zD}}
qc g1{qQ e6=qv char;qx J eI=-1e90;qx I aA=80000000;
I d[4],x[4]zO ch zO r zO O[4]zO P[4]zO lo[4]zO hi[4]zm;
I fK[4][4]zO qs[4]zO cv[4]zO beg zO L zO H zm;
I iN zm zO bT zm zO aK zm zO eQ zO left[4][4]zO right[4][4]zm;qi iK{I r=0,m=0,c zh
unique_ptr<J[]>es;unique_ptr<I[]>dR;unique_ptr<e6[]>trace;qt reserve(I a,I b,I t){
if(r<a)es.qE(),es.qE(new J[r=a])zj(m<b)dR.qE(),dR.qE(new I[m=b]);
if(c<t)trace.qE(),trace.qE(new e6[c=t]);}}dr;J a zm zO b zm zO z zm zO w zm zO co;
I gR,ap,hE,used;qe J fN(zq,I k,I y){
F co*(ll(O za[d za]-O za zy)*zM p-ll(P za[d za]-P za zy)*zM o);}qt hG(I dE){I id[]={0,1,2,3};
for(zJ<eb::q zN)for(zK<i zX)if(eb::ql[id za]>eb::ql[id zk])swap(id za,id zk);
for(zJ<4 zN){d za=i<eb::q?eb::ql[id za]:0 ze(I u=1;u<=d za zg u){
I y=x za zB=eb::ck[id za]zB;ch zt=i;r zt=u;O za zB=O za[u-1]+zM o;P za zB=P za[u-1]+zM p;}}
for(zJ<4 zN){for(I u=1;u<=d za zg u){I y=x za zB;lo za zB zx(zM l,lo za[u-1]+1);
for(zK<4 zX)fK zT zB=fK zT[u-1]ze(I p:zM aT)fK za[ch[p]]zB zx(fK za[ch[p]]zB,r[p]);}
hi za[d za]=n ze(I u=d za;u;--u)hi za[u-1]zs(V[x za zB].r,hi za zB)-1;}I m zP zL{
I y=zu za;eQ zt=i zj(ch zt)beg[++m]=i;}beg[m+1]=n+1 ze(zp 1;j<4 zX){I k zP(I u zh u<=d zk zg u){
if(u>dE)lo zk zB zx(lo zk zB,eQ[x zk[u-dE]])zj(u+dE<d zk)hi zk zB zs(hi zk zB,eQ[x zk[u+dE+1]]-1);
qk(k<d[0]&&fK[0]zk[k+1]<=u)++k;qs zk zB=fK zk[0]zB;cv zk zB=k;}}
for(zi 1;i<4 zN)for(zp 1;j<4 zX)if(i!=j){I a=0,b zP(I u zh u<=d za zg u){
qk(a<=d zk&&(hi zk[a]<lo za zB||a<fK zT zB))++a;qk(b<d zk&&lo zk[b+1]<=hi za zB&&fK zk za[b+1]<=u)++b;
left zT zB=a;right zT zB=b;}}I l=0,h zP(zJ<=m zN){qk(h<d[0]&&lo[0][h+1]-h-1<=i)++h;
qk(l<d[0]&&hi[0][l]-l<i)++l;L za zx(l,beg[max(0,i-dE)]-i);H za zs(h,beg[min(m,i+dE)+1]-1-i);}
J g zx(1,qn.g);co=g*bj;qb au=[&](I u,I v){F E zB[v].g-zE g*E zB[v].e;};
for(I v=1;v zc v){J qF=au(x[ch[v]][r[v]-1],v)ze(I u zh u zc u)w zB[v]=au(u,v)-qF;}
for(I u zh u zc u)for(I k zh k<=d[0]zg k){a zB zy=w[x[0]zy]zB;b zB zy=w zB[x[0]zy];z zB zy=fN(0,k,u);}}
qQ D2[[gnu::vector_size(16)]]=J;qQ I2[[gnu::vector_size(16)]]=long long;
qe D2 load(Y J*p){D2 v;qO(&v,p,16);F v;}
qe I2 fv(Y ll*p){I2 v;qO(&v,p,16);F v;}
qe qt store(qt*p,Y qb&v){qO(p,&v,16);}qe D2 mx(D2 x,D2 y){F x>y?x:y;}
J aU(I dE,aq&out,J qo){ap=hE=used=gR zh if(!eb::fJ(X)||eb::q>4){gR=2;F eI;}
hG(dE);I K=d[0]+1,A=d[1]+1,B=d[2]+1,C=d[3]+1,sz=B*C*K;dr.reserve(4*sz,A*B*C,min(aA,A*sz));
J*es=dr.es.get zr I*dR=dr.dR.get zr e6*trace=dr.trace.get zr qU(aK,-1,qD aK);
I v[4]={},cU[]={0,0,C,1}ze(I&u=v[1];u<A zg u)
for(I v2=left[1][2]zB;v2<=right[1][2]zB zg v2){v[2]=v2;
for(I v3 zx(left[1][3]zB,left[2][3][v2]),e zs(right[1][3]zB,right[2][3][v2]);v3<=e zg v3){
if(!(hE++&1023)&&zn>=qo){gR=1;F eI;}v[3]=v3;I h=u+v2+v3;I l=L[h],p=H[h],id=v2*C+v3;
for(zi 1;i<4 zN){zp v za;l zx(l,max(qs zT,lo zT-h));p zs(p,min(cv zT,hi zT-h));}
if(l>p)Z zj(ap+p-l+1>aA){gR=3;F eI;}dR[u*B*C+id]=ap-l;e6*hv=trace+ap;
ap+=p-l+1;ll gQ zm;qU(gQ+l,0,(p-l+1)*qD(ll));J*fM=es+id*K;
I qN[]={0,x[1]zB,x[2][v2],x[3][v3]}ze(zi 1;i<4 zN){J*bP=fM+i*sz zj(!v za){
fill(bP+l,bP+p+1,eI)zj(!h)bP[0]zh Z;}zp v2-(i==2),k=v3-(i==3);
if(aK zk zy!=u-(i==1)){fill(bP+l,bP+p+1,eI);Z;}I ll zx(l,iN zk zy),rr zs(p,bT zk zy);
if(ll>rr){fill(bP+l,bP+p+1,eI);Z;}fill(bP+l,bP+ll,eI);fill(bP+rr+1,bP+p+1,eI);I y=qN za;J f zh
for(I c=1;c<i zg c)f+=fN(c,v[c],y);J d1=i==1?0:w[qN[1]]zt,d2=i==2?0:w[qN[2]]zt,d3=i==3?0:w[qN[3]]zt;
J*fV=fM-cU za*K;I k0=ll ze(;k0<rr;k0+=2){I k=k0;
D2 e0=load(fV+k)+load(a zt+k),e1=load(fV+sz+k)+d1,e2=load(fV+2*sz+k)+d2,e3=load(fV+3*sz+k)+d3;
D2 p0=mx(e0,e1),p1=mx(e2,e3),e=mx(p0,p1);I2 s=p1>p0;I2 t=(s&2)|((s?(e3>e2):(e1>e0))&1);store(bP+k,e+load(z zt+k)+f);
store(gQ+k,fv(gQ+k)|(t<<(i*2)));}for(I k=k0;k<=rr zg k){
J e0=fV zy+a zt zy,e1=fV[sz+k]+d1,e2=fV[2*sz+k]+d2,e3=fV[3*sz+k]+d3;J p0 zx(e0,e1),p1 zx(e2,e3);
zC((p1>p0)<<1)|((e3>e2)&(p1>p0))|((e1>e0)&(p1<=p0));bP zy zx(p0,p1)+z zt zy+f;gQ zy|=t<<(i*2);}}
fM[l]=h?eI:0.;hv[0]=gQ[l]ze(I k=l+1;k<=p zg k){
J e0=fM[k-1],e1=fM[sz+k-1]+b[qN[1]]zy,e2=fM[2*sz+k-1]+b[qN[2]]zy,e3=fM[3*sz+k-1]+b[qN[3]]zy;
J p0 zx(e0,e1),p1 zx(e2,e3);hv[k-l]=gQ zy|((p1>p0)<<1)|((e3>e2)&(p1>p0))|((e1>e0)&(p1<=p0));
fM zy zx(p0,p1);}++used;aK[v2][v3]=u;iN[v2][v3]=l;bT[v2][v3]=p;}}J aj=eI;I h=-1;
for(zJ<4 zN)if(es[(i+1)*sz-1]>aj)aj=es[(i+1)*sz-1],h=i zj(h<0){gR=4;F eI;}
for(zJ<4 zN)v za=d za;out=qn ze(zC n;t;--t){I where=dR[(v[1]*B+v[2])*C+v[3]]+v[0];
#line 473 "RayPack-short.cpp"
int prev=(trace[where]>>(2*h))&3;assert(v[h]>0);out.a[t]=x[h][v[h]--];h=prev;}out.assess();
J g zx(1,qn.g),iw=out.g-qn.g-co*(out.c-qn.c)-g*zE(out.e-qn.e);F iw;}}qc g1{
I b8=8,de,gJ,all;J hJ,dH;qg hI(){I cp[4],c zP zL{
zv aj zQ,j zP(;j<c zX){I z=cp zk zj(aI[z]zf||V[z].r<=zd l)qm;}if(j==c){if(c==4)zl
cp[c++]=x;}}zD}qt eS(J qo){J qs=zn zj(qs+.01>=qo||!hI())F;qn=aj;
if(!eb::fJ(X))F;I ap=1 ze(zJ<eb::q zN)ap*=eb::ql za+1;
I dE=ap<(qo-qs)*25.e6?n:min(n,b8);I dd zP(zJ<20&&dd<2&&zn+.005<qo zN){aq out;
J bh=aU(dE,out,qo-.003)zj(gR)qm zg de;all+=dE==n;
if(bh>1.e-8&&out.c<=B&&out.qh()>ae+1.e-13){J bn=ae;qn=out;qP()zg gJ;dd zh
dH+=100.*(exp(ae)-exp(bn))/(Q+100000.*(n-1));}qw{if(dE==n)qm;dE zs(n,dE*2)zg dd;}}
hJ=zn-qs;}}qc bJ{
qQ Bits=bitset<N>;
J qh(ll c,I g,I r){F(g==0&&n>1?-60.:log((J)max(1,g)))-c*bj-zE r;}
qg eZ(aq&p){
Bits used;
for zL{zv p zQ zj(x<1||x>n||used zf||zd l>i||zd r<i||(bR zf&~used).any())zl used.set(x);}
F p.c<=B;
}
}
qc bV{
qx I M=10,T=1<<M;
qi h1{I a,b,o,p,qs,l,r;};
qi bN{ll c;I g,r,ci;};
qi g5{I ci,v;};
qi gV{
I m=0,L[M],R[M],ba[M],cW[M];h1 q[M];bo bh[M][M];
ll aX,dN[M][M];I cS,cT,ig[M+1];
ll O[T],P[T],b3[T],g6;
I bQ[M],qu[M+1];
};
I gC,eA,fj,hN,cu,gK,hd;J aD,eK;
qg hH(gV&d,Y aq&a,Y z2&aQ,I qM){
Y I m=d.m=aQ zo zj(m<2||m>M)zl
I a2 zO qB zO eM zV,dD zV;fill(a2,a2+N,-1);
for(zJ<m zN){
zC aQ za zj(t<1||t+qM-1>n||(i&&aQ zI+qM>t))zl
zv a.a zA,y=a.a[t+qM-1];a2 zf=a2 zt=i;
d.q za={x,y,zd o+(qM>1?zM o:0),zd p+(qM>1?zM p:0),t,max(zd l,zM l-qM+1),min(zd r,zM r-qM+1)};
d.cW za=i&&aQ zI+qM==t;
}
for zU{I z=a.a zk;qB[z]=j;qg fixed=a2[z]<0;
eM zk=eM[j-1]+(fixed?V[z].o:0);dD zk=dD[j-1]+(fixed?V[z].p:0);
}
d.aX=a.c;d.cS=a.g;d.cT=a.e;d.g6 zh
for(I x zh x<m zg x){
qb&u=d.q zf;I l=u.l,r=u.r,iT zh
for(I z=1;z zc z)if(a2[z]<0){
if(bR[u.a][z]||bR[u.b][z])l zx(l,qB[z]+1);
if(aI[u.a][z]||aI[u.b][z])r zs(r,qB[z]-qM);
}qw if(a2[z]!=x&&(bR[u.a][z]||bR[u.b][z]))iT|=1<<a2[z];
d.ba zf=iT;d.L zf=l;d.R zf=r;d.g6+=u.p;
for(I k zh k<m zg k){
Y zC aQ zy;d.dN zy zf=ll(eM[t-1])*u.p+ll(dD[n]-dD[t+qM-1])*u.o;
d.bh zy zf={0,0};
if(!d.cW zy)d.bh zy zf=d.bh zy zf+E[a.a[t-1]][u.a];
if(k+1==m||!d.cW[k+1])d.bh zy zf=d.bh zy zf+E[u.b][a.a[t+qM]];
if(l<=t&&t<=r)d.bQ zy|=1<<x;
}
d.aX-=d.dN zf zf;d.cS-=d.bh zf zf.g;d.cT-=d.bh zf zf.e;
if(d.cW zf){qb e=E[d.q[x-1].b][u.a];d.cS-=e.g;d.cT-=e.e;}
for(I y zh y<x zg y)d.aX-=ll(d.q zt.o)*u.p;
}
d.O[0]=d.P[0]=d.b3[0]zh Y I f0=(1<<m)-1;
for(I qu=1;qu<=f0 zg qu){
zv __builtin_ctz((qv)qu),k=qu^(1<<x);qb&u=d.q zf;
d.O[qu]=d.O zy+u.o;d.P[qu]=d.P zy+u.p;d.b3[qu]=d.b3 zy;
for(I v=k;v;v&=v-1){Y qb&y=d.q[__builtin_ctz((qv)v)];d.b3[qu]+=min(ll(u.o)*y.p,ll(y.o)*u.p);}
}
F d.aX>=0&&d.cS>=0&&d.cT>=0;
}
qg aM(Y bN&a,Y bN&b){F a.c<=b.c&&a.g>=b.g&&a.r<=b.r;}
qg c2(zG bN>&v,bN a,I aA){
for(Y qb&b:v)if(aM(b,a)){++cu;zl}
qV n zP(Y qb&b:v)if(!aM(a,b))v[n++]=b;v.resize(n);
if(aA>0&&n>=qV(aA)){
qb key=[](Y bN&q)->J{F.000015*q.g-zE q.r-q.c*bj;};
qb it=min_element(v zw v zz,[&](qb x,qb y){F key(x)<key(y);});
if(key(*it)>=key(a)){++hd;zl}*it=v.back zr v.pop_back()zg hd;
}
zD
}
qg aU(aq&out,Y aq&a,Y z2&aQ,J qo,I aA,I qM=2){
Y J qs=zn zj(qo-qs<.003)zl
gV d{}zj(!hH(d,a,aQ,qM))F X zg gC;
Y I m=d.m,f0=(1<<m)-1;zG zG bN>>h((1<<m)*m);
zG g5>aV{{0,-1}};aV.reserve(4096);
J qF=a.qh(),aj=qF;I bC zh bN aH{};
qb push=[&](I qu,I x,bN q){
if(qu==f0){J cn=bJ::qh(q.c,q.g,q.r)zj(cn<=aj+1.e-13)F;
aj=cn;bC=aV zo;aV.qd({q.ci,x});aH=q;
}qw{
qb&he=h[qu*m+x]zj(!c2(he,q,aA))F;
aV.qd({q.ci,x});q.ci=I(aV zo)-1;he.qd(q);
}
};
ll cM[M][M+1]={};
for(zK<m zX){
cM zk[m]=1LL<<55 ze(I k=m-1;k>=0;--k)cM zk zy=(d.bQ zy&(1<<j))?min(d.dN zy zk,cM zk[k+1]):cM zk[k+1];
}
qb ey=[&](I qu,I k,I y,I x,I rem,bN v){
qb e=d.bh zy zf zj(k&&d.cW zy)e=e+E[d.q zt.b][d.q zf.a];
v.c+=d.dN zy zf+d.O[qu]*d.q zf.p;v.g+=e.g;v.r+=e.e;
ll lower=d.b3[rem]+(d.O[qu]+d.q zf.o)*d.P[rem];
for(I d0=rem;d0;d0&=d0-1){lower+=cM[__builtin_ctz((qv)d0)][k+1]zj(v.c+lower>B)F;}
if(v.c+lower<=B){++hN;push(f0^rem,x,v);}
};
for(I x zh x<m zg x)if((d.bQ[0]&(1<<x))&&!d.ba zf)ey(0,0,0,x,f0^(1<<x),{d.aX,d.cS,d.cT,0});
qg e4=qr;
for(I qu=1;qu<f0 zg qu){
if(zn>=qo||aV zo>195000){e4=X;qm;}
I left=d.bQ[__builtin_popcount((qv)qu)]&~qu,k=__builtin_popcount((qv)qu)zj(!left)Z;
++fj;
for(zi left;i;i&=i-1){
zv __builtin_ctz((qv)i)zj(d.ba zf&~qu)Z;
Y I rem=f0^(qu|(1<<x));
for(I b=qu;b;b&=b-1){
I y=__builtin_ctz((qv)b);
for(qb v:h[qu*m+y])ey(qu,k,y,x,rem,v);
}
}
}
eA+=e4;aD+=zn-qs;
if(!bC)zl
out=a;
for(zi m-1;i>=0;--i){if(!bC)zl Y qb z=aV[bC];Y qb q=d.q[z.v];out.a[aQ za]=q.a zj(qM>1)out.a[aQ za+1]=q.b;bC=z.ci;}
out.qR()zj(bC||out.c!=aH.c||out.g!=aH.g||out.e!=aH.r||!bJ::eZ(out))zl
++gK;eK zx(eK,aj-qF);zD
}
}
qc dQ{
qx I f5=11;
qi gS{I to;float al;};
qi f1{I n;I a[9];J v;};
qi dn{z2 at;J al;};
I hc,d5,ex,gg,fo,hO,cr;J aD,eK;
J qh(J G,ll fN,Y bo&e){F e.g-G*(bj*fN+zE e.e);}
zG dn>gc(Y aq&a,I b2,J aL){
Y J G zx(1,a.g),ii=b2==0?.88:b2==1?.23:1.41;
I P zV,O zV;
for(I k=1;k zc k){zv a.a zy;P zy=P[k-1]+zd p;O zy=O[k-1]+zd o;}
zG pair<float,I>>qG;
array<zG gS>,N>dp;
qb br=[&](zq,I j){
Y zv a zQ,y=a.a zk;ll o=O[j-1],p=P[n]-P zk;
if(i<j)o-=zd o;qw p-=zd p;
ll f6=ll(O zI)*zd p+ll(P[n]-P za)*zd o;
F o*zd p+p*zd o-f6;
};
for zL{
if(!(i&7)&&zn>=aL)qm;
Y zv a zQ;Y qb bn=E[a.a zI]zf+E zf[a.a[i+1]];
zG gS>v;
for(zp zd l;j<=zd r zX)if(abs(i-j)>1){
Y I l=a.a[j-1],r=a.a[j+1],y=a.a zk;
Y qg a0=l&&aI zf[l],b0=r&&bR zf[r];
if((a0&&V[l].l==V[l].r)||(b0&&V[r].l==V[r].r))Z;
Y qb e=E[l]zf+E zf[r]-bn;
J al=qh(G,br(i,j),e)+(1-ii)*G*bj*br(i,j)-14500.*(a0+b0);
al+=b2==1?45.*min(70,abs(i-j)):20.*min(25,abs(i-j));
if(al>-45000.)v.qd({j,float(al)});
}
qb en=[](qb a,qb b){F a.al>b.al;};
if(v zo>f5){qz(v zw v.qj()+f5,v zz,en);v.resize(f5);}
if(!v zF){sort(v zw v zz,en);qG.emplace_back(-v[0].al,i);dp za=qL(v);}
}
I eC zs(27,I(qG zo))zj(I(qG zo)>eC)qz(qG zw qG.qj()+eC,qG zz);qG.resize(eC);sort(qG zw qG zz);
zG dn>out,bn;
qb c2=[&](Y f1&b,J cn){
z2 at(b.a,b.a+b.n);sort(at zw at zz);cn+=480.*b.n;
for(qb&u:bn)if(u.at==at){u.al zx(u.al,cn);F;}
bn.qd({qL(at),cn});
};
qb cmp=[](qb a,qb b){F a.v>b.v;};
for(qb[_,u]:qG)if(zn<aL){
zG f1>a8{{1,{u},0.}},qp;float iz=-95000.f;
for(I d=1;d<=7&&!a8 zF&&zn<aL zg d){
qp.clear zr
for(Y qb&b:a8)for(qb[j,al]:dp[b.a[d-1]]){
if(j==u&&d>=3){++gg;c2(b,b.v+al);Z;}
if(d>=7||find(b.a,b.a+d,j)!=b.a+d||b.v+al<iz)Z;
f1 v=b;v.a[d]=j;v.n=d+1;v.v+=al;qp.qd(v)zg ex;
}
if(qp zo>11){qz(qp zw qp.qj()+11,qp zz,cmp);qp.resize(11);}
a8.swap(qp);
}
}
qb qB=[](Y qb&a,Y qb&b){F a.al>b.al;};
sort(bn zw bn zz,qB);Y I bT zs<I>(17,bn zo);
fo+=bn zo;
for(zJ<bT zN){
if(zn>=aL)qm;
if(i<8)out.qd(bn za);
for(zp i+1;j<bT zX){
z2 v;set_union(bn za.at zw bn za.at zz,bn zk.at zw bn zk.at zz,back_inserter(v));
if(v zo<5||v zo>bV::M||v==bn za.at||v==bn zk.at)Z;
qg dup=X ze(Y qb&z:out)if(z.at==v){dup=qr;qm;}
if(!dup)out.qd({qL(v),.56*(bn za.al+bn zk.al)+2500.});
if(out zo>=27)qm;
}
if(out zo>=27)qm;
}
sort(out zw out zz,qB);F out;
}
qg eS(aq&out,Y aq&a,I b2,J qo){
Y J qs=zn zj(n<31||qo-qs<.025)zl
++hc;qb aY=gc(a,b2,min(qo-.010,qs+.047))zj(aY zF)F X zg d5;
aq aj=a;qg good=X;I k zh
for(qb&[v,r]:aY){
if(zn+.004>=qo||k>=10)qm zg k zg hO;
aq p zj(bV::aU(p,a,v,min(qo,zn+.018),19,1)&&p.qh()>aj.qh()+1.e-13){
aj=p;good=qr zg cr;
}
}
aD+=zn-qs;
if(!good)zl
out=aj;eK zx(eK,aj.qh()-a.qh());zD
}
}
qc dm{
Y I cz=22;
qi aC{I l,r,u,v;ll dx,dy,c;bo e;J al;};
qi c1{zG aC>a;I gn zh J key zh};
I gs,hr,fH,gh,gw,cr,cO,dZ,ea,g8;
long long ap;
J bh,aD;
I ray(ll x,ll y){
if(x==0)F y?1:0;
if(y==0)F 0;
ll d=gcd(abs(x),abs(y))zj(x<0)d=-d;
x/=d;y/=d;
if(x>12||y<-12||y>12)F-1;
F 2+I(x)*25+I(y+12);
}
qi cZ{
Y aq&a;array<I,N>ce{};ll O zm{},P zm{};
cZ(Y aq&x):a(x){
for zL{I u=a zQ;ce zB=i;O za=O zI+V zB.o;P za=P zI+V zB.p;}
}
I at(I j,I l,I r)Y{F a.a[j==l?r:j==r?l:j];}
qg er(I l,I r)Y{
Y qb&x=V[a.a[l]];Y qb&y=V[a.a[r]];
F x.l<=r&&r<=x.r&&y.l<=l&&l<=y.r;
}
qg gen(I l,I r,aC&q)Y{
I u=a.a[l],v=a.a[r];
if(!er(l,r))zl
for(I z:V zB.aT)if((z==v?l:ce[z])>=r)zl
for(I z:V zB.suc)if((z==v?l:ce[z])<=r)zl
for(I z:V[v].aT)if((z==u?r:ce[z])>=l)zl
for(I z:V[v].suc)if((z==u?r:ce[z])<=l)zl
ll dx=V[v].o-V zB.o,dy=V[v].p-V zB.p;
ll c=dx*(P[r-1]-P[l])-dy*(O[r-1]-O[l])+1LL*V[v].o*V zB.p-1LL*V zB.o*V[v].p;
bo e{};I p[]={l-1,l,r-1,r};sort(p,p+4);
for(I t zh t<4 zg t){zp p zA zj((t&&j==p[t-1])||j<=0||j>=n)Z;
e=e+E[at(j,l,r)][at(j+1,l,r)]-E[a.a zk][a.a[j+1]];
}
q={l,r,u,v,dx,dy,c,e,(J)e.g/max(1,a.g)-c*bj-zE e.e};
zD
}
qW qg bY(Y aC&x,Y aC&y){
if(abs(x.l-y.l)<=1||abs(x.l-y.r)<=1||abs(x.r-y.l)<=1||abs(x.r-y.r)<=1)zl
Y I u[2]={x.u,x.v},v[2]={y.u,y.v},s[2]={x.r,x.l},t[2]={y.r,y.l};
for(zJ<2 zN)for(zK<2 zX){
if(s za>t zk&&bR[v zk].test(u za))zl
if(s za<t zk&&bR[u za].test(v zk))zl
}
F!((x.l<y.l&&y.l<x.r&&x.r<y.r)||(y.l<x.l&&x.l<y.r&&y.r<x.r))||x.dx*y.dy==y.dx*x.dy;
}
qi bp{ll c;I g,r;uint32_t qu;};
qW qg aM(Y bp&a,Y bp&b){F a.c<=b.c&&a.g>=b.g&&a.r<=b.r;}
qg aU(Y zG aC>&x,aq&out,J aL)Y{
if(x zF||x zo>cz)zl
ll qF=a.c;
for(qV i zh i<x zo zN){
for(qV j zh j<i zX)if(!bY(x za,x zk))zl
qF+=min(0LL,x za.c);
}
cO zx(cO,(I)x zo)zg gh;
if(qF>B)zl
Y ll hs=B-qF;
zG bp>qn{{0,a.g,a.e,0}},qT;
qv it zh
for(qV i zh i<x zo zN){
if(zn+.0013>=aL)zl
qT.clear zr qb v=x za;ll shift zs(0LL,v.c);
for(qb q:qn)for(qv b:{0u,1u}){
bp j{q.c+(b?v.c:0)-shift,q.g+(b?v.e.g:0),q.r+(b?v.e.e:0),q.qu|(b<<i)};
if(j.c>hs)Z;
++ap;
qg ok=qr;
for(qb t:qT){
if(!(++it&1023)&&zn+.001>=aL)zl
if(aM(t,j)){ok=X;qm;}
}
if(!ok)Z;
for(qV k zh k<qT zo;){
if(aM(j,qT zy)){qT zy=qT.back zr qT.pop_back zr}
qw++k;
}
qT.qd(j);
if(qT zo>4100)zl
}
swap(qn,qT);
}
++gw;
J aj=a.qh()+1.e-13;bp aH{};
for(qb q:qn){
if(!q.qu||q.g<=0)Z;
J y=log(J(q.g))-(q.c+qF)*bj-zE q.r;
if(y>aj){aj=y;aH=q;}
}
if(!aH.qu)zl
aq u=a;
for(qV i zh i<x zo zN)if(aH.qu>>i&1)swap(u.a[x za.l],u.a[x za.r]);
u.qR zr
if(u.c!=aH.c+qF||u.g!=aH.g||u.e!=aH.r||u.c>B)zl
bitset<N>bb;
for zL{
zp u zQ zj(i<V zk.l||i>V zk.r||(bR zk&~bb).any())zl
bb.set(j);
}
++dZ;out=u;zD
}
zG c1>fe(J aL)Y{
zG c1>j(338);
for(I l=1;l<n zg l){
if(!(l&7)&&zn>=aL)qm;
for(I r=l+3;r zc r){
I u=a.a[l],v=a.a[r]zj(!er(l,r))Z;
++fH;
I g=ray(V[v].o-V zB.o,V[v].p-V zB.p)zj(g<0)Z;
aC x zj(!gen(l,r,x))Z;
++gs;
qb&e=j[g]zg e.gn;
if(e.a zo>=96){


qb min=std::min_element(e.a zw e.a zz,[](Y aC&u,Y aC&v){F u.al<v.al;});
if(x.al>min->al)*min=x;
qw if(x.c<0){
qb ft=std::max_element(e.a zw e.a zz,[](Y aC&u,Y aC&v){F u.c<v.c;});
if(ft!=e.a zz&&ft->al<.003&&x.c<ft->c)*ft=x;
}
}qw e.a.qd(x);
}
}
zG c1>bE;
for(qb&e:j){
if(e.gn<2)Z;
for(qb q:e.a)e.key zx(e.key,q.al);
e.key+=.00006*min(100,e.gn);
bE.qd(qL(e));
}
g8+=bE zo;
if(bE zo>7){
qz(bE zw bE.qj()+7,bE zz,[](Y c1&a,Y c1&b){F a.key>b.key;});
bE.resize(7);
}
sort(bE zw bE zz,[](Y c1&a,Y c1&b){F a.key>b.key;});
F bE;
}
};
qg eS(aq&out,Y aq&a,J aL){
if(zn+.012>=aL||n<38)zl
J t=zn;cZ e(a);qb v=e.fe(min(aL-.006,t+.023));
qg h9=X;J qG=a.qh zr
for(qb&set:v)for(I bF zh bF<3 zg bF){
if(zn+.0028>=aL){aD+=zn-t;F h9;}
Y J ha=bF==1?.8:(bF==2?-.6:0.);
sort(set.a zw set.a zz,[&](Y aC&x,Y aC&y){
Y J u=x.al-ha*x.c*bj,v=y.al-ha*y.c*bj;
if(u!=v)F u>v;
F x.l==y.l?x.r<y.r:x.l<y.l;
});
zG aC>av;av.reserve(cz);
if(bF==2){
qb af=std::min_element(set.a zw set.a zz,[](Y aC&x,Y aC&y){F x.c<y.c;});
if(af!=set.a zz&&af->c<0)av.qd(*af);
}
for(qb x:set.a){
if((I)av zo==cz)qm;
if(none_of(av zw av zz,[&](Y aC&y){F!cZ::bY(x,y);}))av.qd(x);
}
if(av zo<2){++ea;Z;}
++hr;
aq q;
if(e.aU(av,q,min(aL,zn+.011))&&q.qh()>qG+1.e-13){
h9=qr;out=q;qG=q.qh zr bh zx(bh,qG-a.qh());
}
}
aD+=zn-t;F h9;
}
}

qt fc(J qo){if(zn>=qo)F;qn=aj;qE zr hl zr bU::init zr
for(zJ<4096 zN){cm za=-log(-log((i+.5)/4096.));cm[i+4096]=-log(-log((4095.+(i+.5)/4096.)/4096.));}
J qs=zn,c4=hk*aa ze(zJ zc i)oldW zY=W zY[zu[i+1]];
I bW=0,bS zh ll eE=0,iH=0,hK=0,iA=0,aK zh J a8=qs;qk(qr){
if((et&15)==0||aB-aK>=250000){a8=zn;aK=aB;}if(a8>=qo)F;
J ai=(a8-qs)/(qo-qs);qW qg fZ=X;
if(!fZ&&ai>.38&&n>=39&&qo-a8>.27){
fZ=qr;aq q;
if(dQ::eS(q,aj,0,min(qo-.084,a8+.164))&&q.qh()>ae+1.e-13){
qn=q;qP zr qE()ze(zK zc j)oldW[zu zk]=W[zu zk][zu[j+1]];
}
a8=zn zj(a8>=qo)F;ai=(a8-qs)/(qo-qs);
}
qW qg dk=X;
if(!dk&&ai>.49&&n>=40&&qo-a8>.27){
dk=qr;aq q;qg got=dm::eS(q,aj,min(qo-.18,a8+.066));
#ifndef RAY_KEEP
if(got&&q.qh()>ae+1.e-13){
qn=q;qP()zg dm::cr;qE zr
for(zK zc j)oldW[zu zk]=W[zu zk][zu[j+1]];
}
#endif
a8=zn zj(a8>=qo)F;ai=(a8-qs)/(qo-qs);
}
c0::fb(ai)zj(c0::bm&&ai>=c0::io){
aq current=qn;J bn=ae;g1::eS(qo);c0::final(qo);qn=ae>bn+1e-12?aj:current;qE zr
for(zJ zc i)oldW zY=W zY[zu[i+1]];c0::bm zh a8=zn zj(a8>=qo)F;
ai=(a8-qs)/(qo-qs);}ef r{};r.ac=av(n+1);I iG=(dW&2)?av(fF):3;
for(zK<iG zX){I d=av(n+1);qb w=[](I k){F W[zu zy][zu[k+1]];}zj(w(d)<w(r.ac))r.ac=d;
}++et;I lo=n,hi zh I b1=(dW&2)?ib+av(hf):4+av(14);aC aV[64];
zH gT c5;copy_n(zH hA,2,zH bq);qb cw=[&](I e){
zv zu[e],y=zu[e+1];I*p=&W z1;c5.cN(*p,-zH S*(1+zH a8));};
J T=(dW&1)?c4:aa*(hk*(1.-ai)+.006*ai);aq bE,gu=qn;
J gt=qn.qh(),gz=ae;J dA=-1e100;I a7 zh ar::e7 ad{};
bO::gY wait{},dH{};qg bA=X,ds=X,iR=X,dP=X,contains=X;
qg cI=X,bv=X ze(I k zh k<b1 zg k){r.beta=(k+1==b1)?0.:hU+eY()*(hT-hU);
r.d8=aa*ik*(1.-iy*ai)*eY zr r.du=qn.g*bj;zH a8=k;r.cD(wait,k+2<b1,k);r.scan zr
if(k&&bl&&aV[k-1].b==aV[k-1].c&&zH bq[0]&&av(100)<dg){qb p=&aV[k-1];
if(bl>1){br<1>(r,p);br<-1>(r,p);}qw if(dG()&1)br<1>(r,p);qw br<-1>(r,p);}
if(av(100)<d4&&((dG()&1)?br<1>(r):br<-1>(r)))++dU zj(k)g4::iu(r.ac,r.an);
if(ad.dO){qQ qc ar zg fp;J ct=ad.aD+max(0.,r.an);
qg back=ct+db*aa<ad.f7+g4::hb(ad.bk)zj(bF==2)back=back&&k<=2;
if(bF==3)back=back&&ai>.42 zj(back){
++fx;ad.reverse(c5);wait=dH;bA=iR;ds=dP;--k;cI=qr;
r.qL=ad.qT;r.qp=ad.bk;r.an=ad.f7;r.qK=-1.e100 zg ad.qf;}
ad.dO=X;}if(r.an<-1e10)qm;J qy=qn.qh zr I fq=c5.used;zH a8=k;
dH=wait;iR=bA;dP=ds;bA|=ds;aC q=r.qL;aV zy=q;q.gj zr
cw(q.a);cw(q.b);cw(q.d)zj(q.b!=q.c)cw(q.c);lo zs(lo,q.a);hi zx(hi,q.d);q.apply()zg dL;
qb cG=[&](zq){I&w=W zY[zu[i+1]];c5.df(w);oldW zY=w;};
cG(q.a);cG(q.d);cG(q.a+q.d-q.c)zj(q.b!=q.c)cG(q.a+q.d-q.b);qP zr r.ac=r.qp;
if((bO::bF&1)&&k+1<b1)ds=wait.apply(q,r.ac);J val=qn.qh zr bU::sample(r.ac,val);
if(val>dA){bE=qn;dA=val;a7=k+1;bv=cI;contains=bA zj(cI)++ar::gK;}
if(ar::bF&&ad.qf<ar::fm&&r.an-r.qK<ar::gD*aa&&k+1<b1){
J aD=(val-qy)*ao zj(aD<r.qK-ar::fG*aa){
ad.a1=q;ad.qT=r.bf;ad.qF=fq;ad.aD=aD;ad.bk=r.aF;
ad.f7=r.qK-ar::hh*r.d8*3.;ad.dO=qr;}}
if((dL&63)==0||aB-aK>=250000){a8=zn;aK=aB zj(a8>=qo)qm;}if(dW&4){
J cR=(val-gt)*ao-min(0,W[zu[r.ac]][zu[r.ac+1]]);
if((bO::bF&4)&&k+1<b1)cR+=wait.gy()zj(cR<-(h7*aa+dS*T)&&!ad.dO)qm;}}
c5.hS()zj(bU::qf)bU::cv(bU::qf>=b1)zg bS;
if(a7&&dA>gt+T/ao*gr[dG()&65535]){qn=bE zj(dA!=gt){++bW;iH+=a7;}qw++iA;
if(ae>gz){++eE zj(contains)++bO::fw zj(bv)++ar::dX;}}qw{++hK;
qn=gu;}if((dW&1)&&bS>=fh){J target=ij*pow(1.-ai,fg)+d7;
c4=qS(c4*exp(dK*(target-J(bW)/bS)),.004*aa,iF*aa);bW=bS zh}
if((dW&8)&&qn.qh()<ae-24.*T/ao){qn=aj;lo zh hi=n;}if(hi>lo){if((hi-lo)*12>n)qE zr
qw bw(lo+1,hi)ze(zi lo;i<=hi zN)oldW zY=W zY[zu[i+1]];}bU::sync zr}}qc hY{
qQ qc c0;I ck zO dt zO dI zO first zm zO ht[f2*8];ll cC zO de,ap,em,hR;
bB by zm;qi g3{ll qh;U qJ;I aP,k;}ag[f2*2];I gf(I t,Y bB&am){I d=t-1;
for(;;){I b=first zA[d],cc zP(zJ<8 zN)cc+=__builtin_popcountll(am zQ&by[b]zQ);
I qf=t-1-(b-dI[b])+cc zj(qf==dI[b])F b zj(qf<0||qf>=d)F 0;d=qf;}}
qg aU(J qo,I aA,qg ax,ll a6){++de;aR*as=GA,*qp=GB;
aR&bx=as[0];bx={};I qB zO l zO o zO p zO freq zV ze zL{ck za=i;
o za=ax?zW p:zW o;p za=ax?zW o:zW p;}sort(ck+1,ck+n+1,[&](I x,I y){
I z=o zf*p zt-o zt*p zf;F z?z<0:x<y;})ze(zJ zc i){cnt za zh ba za={};qC za={};by za={};}
U be=0,ca=479811351;ll dC=di;op[0]zP zL{zv ck za;qB zf=i;
dt za=ax?n+1-zd l:zd r;l za=ax?n+1-zd r:zd l;
++freq[dt za];qC[l za].set(i);by[dt za].set(i)zj(!(i&31))bx.aT[i/32]=be;
op za=(U(p zf)<<32)+o zf;dC+=ll(I(be))*p zf;be+=op za;ca^=ca<<13;ca^=ca>>7;ca^=ca<<17;
bM za=ca;bx.am.set(i);bx.qJ^=bM za;}for zL{zv ck za;cC za zh
for(zp 1;j<i zX){I y=ck zk zj(dt za<=l zk||(ax?bR z1:aI z1))
cC za+=o zf*p zt-o zt*p zf;}dC+=cC za;Y qb&qH=ax?zd suc:zd aT;
if(qH zF)bx.aN.set(i)ze(I y:qH){
zp qB zt zj(!ba za.b5(j)){ba za.set(j);fA zk[cnt zk++]=i;}}freq za+=freq zI;dI za=i-freq za;
for(zK<8 zX){qC za.a zk|=qC zI.a zk;by za.a zk|=by zI.a zk;}}if(dC>a6)zl
for(zC n;t;--t)for(I d zh d zc d)first zA[d]=dI zA<=d?t:first[t+1][d];
for(zK<=n/8 zX)for(I k=1;k<256 zg k){zi j*8+__builtin_ctz(k);table zk zy=table zk[k&(k-1)]+(i<=n?op za:0);}
I qf=1,sz=8;qk(sz<8*aA)sz*=2;aJ[0].dc=dC ze zS{if(zn>=qo)zl
I ed zh ll cY=a6;qU(ht,0,sz*qD(I));qb fS=[&](){++hR;
qz(ag,ag+aA,ag+ed,[](Y g3&a,Y g3&b){
F a.qh==b.qh?a.qJ<b.qJ:a.qh<b.qh;});cY=ag[aA].qh;ed=aA;qU(ht,0,sz*qD(I));
for(zK<ed zX){I u=ag zk.qJ&(sz-1);qk(ht zB)u=(u+1)&(sz-1);ht zB=j+1;}}ze(I g zh g<qf zg g){
if(!(g&63)&&zn>=qo)zl qb&z=as[g];I b=gf(t,z.am)zg ap ze(zJ<8 zN){
U qu=z.aN zQ&qC zA zQ&by[b]zQ;qk(qu){I k=i*64+qq(qu);qu&=qu-1 zg em;
U a=qy(z,k);ll bt=ll(I(op zy))*I(a>>32)-ll(I(a))*I(op zy>>32)-cC zy;
ll v=aJ[g].dc+bt zj(v>cY)Z;U qJ=z.qJ^bM zy;I u=qJ&(sz-1);qk(ht zB){
qb&bn=ag[ht zB-1]zj(bn.qJ==qJ){bB x=z.am,y=as[bn.aP].am;x.gi(k);y.gi(bn.k);
if(!memcmp(&x,&y,qD x))qm;}u=(u+1)&(sz-1);}if(!ht zB){ht zB=++ed;ag[ed-1]={v,qJ,g,k};}
qw if(v<ag[ht zB-1].qh)ag[ht zB-1]={v,qJ,g,k}zj(ed==aA*2)fS zr}}}if(!ed)zl
if(ed>aA)fS zr qf=ed ze(zK<ed zX){qb u=ag zk;I k=u.k;
dB zA zk=(u.aP<<9)|k;aJ zk.dc=u.qh;
qb&y=qp zk;y=as[u.aP];y.qJ=u.qJ;y.am.gi(k);y.aN.gi(k)ze(I d zh d<cnt zy zg d){
I v=fA zy[d]zj(!y.am.aO(ba[v]))y.aN.set(v);}for(I d=(k>>5)+1;d<=n/32 zg d)y.aT[d]-=op zy;}
swap(as,qp);}aq q=qn ze(zi n,h zh i;--i){I z=dB za[h];q.a[ax?n+1-i:i]=ck[z&511];h=z>>9;}
q.qR()zj(q.c!=aJ[0].dc||q.c>a6)zl qg bb zV ze zL{
zv q zQ zj(!x||x>n||bb zf||zd l>i||zd r<i)F X ze(zZ)if(!bb zt)zl
bb zf=qr;}qn=q;qP zr zD}qt find(J qo){for(I aA:{128,1024,4096})for(I r zh r<2 zg r){
if(ah||zn>=qo)F;aU(qo,aA,r,aA==128?af.c:B);}}}qc h2{qQ qc c0;
qg hw(Y z2&p,I*qy,I*bL,J qo,aq&res){qx I Q=11;
I n0=p zo,q=0,l[Q]={},a[Q]zO o[Q]zV,cf zV,az zV,cP zm[Q]={};U bH[Q],gx=1;{
qQ qc eb ze(zi 1;i<=n0;i++){aS za=gP za=bD za zh
for(zp i+1;j<=n0;j++)if(aI[af.a[p zI]][af.a[p[j-1]]])target za[bD za++]=j;}
for(zi n0;i;--i)++aK,cs(i)ze(zi 1;i<=n0;i++)if(aS za)gP[aS za]=i;
for(zi 1;i<=n0;i++)if(!aS za){if(q==Q)F X ze(zp i;j;j=gP zk){I y=af.a[p[j-1]];
o[q][l[q]+1]=o[q][l[q]]+zM o;a[q][l[q]++]=y;}q++;}}I first zV,dC zO qG zm ze(I k zh k<n0;k++){
if(k)cf zy=cf[k-1]+(p zy!=p[k-1]+1)zj(k&&cf zy!=cf[k-1])first[cf zy]=k;az[cf zy]=k;
zv af.a[p zy];dC zf zh qG zf=n0-1;qk(dC zf<n0&&!bX[dC zf].b5(x))dC zf++;
qk(qG zf>=0&&!bX[qG zf].b5(x))qG zf--;}if(q<2)zl I m=cf[n0-1],D=0,hV[Q][Q];
for(zJ<q;i++){bH za=gx zj(gx>(~U(0))/(l za+1))zl gx*=l za+1;
for(zK<i;j++)hV zT=D,D+=(l za+1)*(l zk+1);
for(I k:p)for(I y zh y<l za;y++)if(bR[af.a zy][a za zt])cP[af.a zy]za=y+1;}Y ll e5=1LL<<60;
if(ll(D)*(m+1)>1300000||m>12||ll(n0+1)*D>4500000)zl I qF[Q],qM zh
for(zJ<q;i++)qF za=qM,qM+=l za+1;zG ll>d((m+1)*D),f((m+1)*D),au(m*qM*q),mu(au zo);
ll gF zV;qb ce=[&](I b,zq,I s,I j){F((b*qM+qF za+s)*q+j);};
qb cU=[&](I k,zq,I s,I j,I t){I y=a za[s];qb&x=V zt;
qg fail=cP zt zk>t||max({s+t,dC zt,first[cf zy]})>min({s+t+n0-l za-l zk,qG zt,k});
F 4000000000LL*fail+ll(o za[s]+qy zy+(q-1)*o zk zA)*x.p+ll(bL zy)*x.o;}ze(I b zh b<m;b++){
I v=az[b];I gp=bL[v]-bL[v+1],go=qy[v+1]-qy[v]ze(zJ<q;i++){ll x zP(I z=1;z<=l za;z++){
qb&u=V[a za[z-1]];x+=ll(gp)*u.o-ll(go)*u.p ze(zK<q;j++)if(i!=j)au[ce(b,i,z,j)]=-x;}}}I bm=m?20:0;
for(I it zh it<=bm;it++){fill(d zw d zz,e5);fill(f zw f zz,e5);fill(mu zw mu zz,e5);
for(zi 1;i<q;i++)for(zK<i;j++){I w=l zk+1,h=hV zT;d[h+D*m+l za*w+l zk]=f[h]zh
for(I b=m;b>=0;b--)for(I s=l za;s>=0;s--)for(zC l zk;t>=0;t--){I r=h+D*b+s*w+t,k=az[b];ll&v=d[r];
if(b<m)v=d[r+D]+au[ce(b,i,s,j)]+au[ce(b,j,t,i)]zj(s<l za)v zs(v,d[r+w]+cU(k,i,s,j,t));
if(t<l zk)v zs(v,d[r+1]+cU(k,j,t,i,s));}
if(it<bm)for(I b zh b<m;b++)for(I s zh s<=l za;s++)for(I t zh t<=l zk;t++){
I r=h+D*b+s*w+t,k=az[b],u=ce(b,i,s,j),v=ce(b,j,t,i)zj(s<l za)f[r+w]zs(f[r+w],f[r]+cU(k,i,s,j,t));
if(t<l zk)f[r+1]zs(f[r+1],f[r]+cU(k,j,t,i,s));ll z=f[r]+au zB+au[v];f[r+D]zs(f[r+D],z);z+=d[r+D]-d[h];
mu zB zs(mu zB,z);mu[v]zs(mu[v],z);}if(zn>=qo)zl}for(I b=m-1;b>=0;b--){I c9=az[b]+1;
zG ll>u(qM),cj((q+1)*(c9+1),e5),gE(cj)ze(zJ<q;i++)for(I s zh s<=l za;s++){
for(zK<q;j++)if(j!=i)u[qF za+s]-=au[ce(b,i,s,j)];}I W=c9+1;cj[0]=gE[q*W]zh
for(I k zh k<q;k++)for(I y zh y<=c9;y++){I a=k*W+y,z=(q-k)*W+y zj(cj[a]!=e5)for(I s zh s<=min(l zy,c9-y);s++)
cj[a+W+s]zs(cj[a+W+s],cj[a]+u[qF zy+s])zj(gE[z]!=e5)for(I s zh s<=min(l[q-1-k],c9-y);s++)
gE[z-W+s]zs(gE[z-W+s],gE[z]+u[qF[q-1-k]+s]);}gF[b]=gF[b+1]+cj[q*W+c9]zj(it==bm)Z;
for(zJ<q;i++)for(I s zh s<=l za;s++){ll h=e5;
for(I v zh v+s<=c9;v++)if(cj[i*W+v]!=e5&&gE[(i+1)*W+c9-s-v]!=e5)
h zs(h,cj[i*W+v]+gE[(i+1)*W+c9-s-v])zj(h==e5)Z;ll gM=h+u[qF za+s]-cj[q*W+c9];
for(zK<q;j++)if(i!=j)gM+=mu[ce(b,i,s,j)]ze(zK<q;j++)if(i!=j){
I k=ce(b,i,s,j);ll z=(gM/q-mu zy)/(m+1);au zy+=z zj(abs(au zy)>(1LL<<45))zl}}}}
zG ll>().swap(f);zG ll>().swap(d);zG ll>h4((n0+1)*D)ze(zi 1;i<q;i++)for(zK<i;j++){
I w=l zk+1,h=hV zT ze(I k=n0-1;k>=0;k--){I b=cf zy,im=az[b]==k&&b<m;
for(I s=l za;s>=0;s--)for(zC l zk;t>=0;t--){I r=h+D*k+s*w+t;qb get=[&](I x,I y){
F h4[D*(k+1)+h+x*w+y]+(im?au[ce(b,i,x,j)]+au[ce(b,j,y,i)]:0LL);};ll z=get(s,t);
if(k==s+t+n0-l za-l zk)z+=4000000000000LL;
if(s<l za&&bX zy.b5(a za[s])&&cP[a za[s]]zk<=t)z zs(z,get(s+1,t)+cU(k,i,s,j,t));
if(t<l zk&&bX zy.b5(a zk zA)&&cP[a zk zA]za<=s)z zs(z,get(s,t+1)+cU(k,j,t,i,s));h4[r]=z;}}
if(zn>=qo)zl}qi bN{ll aD;U key;I qN,aP;};zG bN>bP={{0,0,0,-1}};
I ht zs(n0+2,19);z2 index(1<<ht);zG pair<ll,I>>cx={{0,0}};I ed zh qk(!cx zF){
pop_heap(cx zw cx zz);qb[f,g]=cx.back zr cx.pop_back()zj(bP[g].qN<0)Z;
bP[g].qN=~bP[g].qN zj(!(++ed&255)&&zn>=qo)zl bN qn=bP[g];I x[Q],k=0,hq zh
for(zJ<q;i++)x za=qn.key/bH za%(l za+1),k+=x za,hq+=o za[x za]zj(k==n0){res=af;
qk(k)res.a[p[--k]]=~bP[g].qN,g=bP[g].aP;zD}for(zJ<q;i++)if(x za<l za){
I y=a za[x za]zj(!bX zy.b5(y))Z;qg ok=qr ze(zK<q;j++)if(x zk<cP zt zk)ok=X;
if(!ok)Z;U key=qn.key+bH za;I h=(key*0xd15503cb18acdeb7ULL)>>(64-ht);
qk(index[h]&&bP[index[h]].key!=key)h=(h+1)&((1<<ht)-1);
ll fN=qn.aD+ll(hq+qy zy)*zM p+ll(bL zy)*zM o zj(!index[h]){if(bP zo>=200000){zl}
index[h]=bP zo;bP.qd({1LL<<60,key,0,0});}I id=index[h];qb&u=bP[id]zj(u.qN<0||u.aD<=fN)Z;
u={fN,key,y,g};I z0=k+1==n0?m:cf[k+1],h0=D*(k+1);ll hm=fN*(q-1)+gF[z0]zg x za;
for(I z=1;z<q;z++)for(zK<z;j++)hm+=h4[h0+hV[z]zk+x[z]*(l zk+1)+x zk];--x za;
if(cx zo>=450000)zl cx.emplace_back(-hm,id);push_heap(cx zw cx zz);}}zl}
ll ap,em;I hu,fi;qg ip(Y z2&p,J qo){I m=p zo zj(m<=1)zD
I qB zO qy zO bL zO lo zO hi zm;bB all ze zL qB[af zQ]=i;
for(zq:p)all.set(af zQ);U qJ=0,random=37499816439ULL ze(zK<m zX){
zv af.a[p zk],l=zd l,r=zd r;ba zf={};
for(zZ)if(all.b5(y))ba zf.set(y);qw l zx(l,qB zt+1);
for(I y:zd suc)if(!all.b5(y))r zs(r,qB zt-1);
lo zf=l;hi zf=r ze(I t zh t<m zg t)if(l<=p zA&&p zA<=r)bX zA.set(x);
random^=random<<13;random^=random>>7;random^=random<<17;bM zf=random;qJ^=random;}I o=0,w zh
for zL if(!all.b5(af zQ))w+=V[af zQ].p ze(zi 1,t zh i zc i){zv af zQ;
if(all.b5(x)){qy zA=o;bL[t++]=w;}qw o+=zd o,w-=zd p;}aq q zj(hw(p,qy,bL,qo,q))goto fu;{
bB iO zV ze(I z:p){I y=af.a[z]ze(I h:p){zv af.a[h];
if(y==x||hi zf>hi zt||bR z1||bR zt zf)Z;qg ok=qr;
for(I a:zM suc)if(all.b5(a)&&!aI zf[a]&&lo[a]<=hi zf){ok=X;qm;}if(!ok)Z;
I a=zM o-zd o,b=zd p-zM p;ll d=ll(zM o)*zd p-ll(zd o)*zM p zj(a<0||b<0){if(d<=0||m>96)Z;
for(zC 1;t<=n&&d>=0 zg t)if(t!=x&&t!=y){I ga=all.b5(t)?lo zA:qB zA,bT=all.b5(t)?hi zA:qB zA;
if(bT>max(lo zf,lo zt)&&ga<hi zf)
d+=min(0LL,ll(a)*V zA.p+ll(b)*V zA.o);}}if(d>0||(d==0&&x<y))iO zt.set(x);}if(zn>=qo)zl}
qi fI{bB am;U h;I bi;ll val;};zG fI>a,b;zG qv>trace;
qW I dM[1<<17];I qs zm;a.assign(1,fI{all,qJ,0,0});trace.clear()ze(I t zh t<m zg t){
qs zA=trace zo zj(qs zA>12000000)zl qU(dM,0,qD dM);b.clear zr
for(zK<(I)a zo zX){if(!(++ap&63)&&zn>=qo)zl qb&u=a zk;bB aN;
for(I z zh z<8 zg z){U f=u.am.a[z]&bX zA.a[z];qk(f){I y=z*64+qq(f);f&=f-1;
if(!u.am.aO(ba zt))aN.set(y);}}for(I z zh z<8 zg z){U f=aN.a[z];qk(f){
I y=z*64+qq(f);f&=f-1 zj(aN.aO(iO zt))Z zg em;
ll qh=u.val+ll(u.bi+qy zA)*zM p+ll(bL zA)*zM o;bB am=u.am;am.gi(y);U h=u.h^bM zt;
I id=h&131071;qk(dM[id]){qb&v=b[dM[id]-1]zj(h==v.h&&!memcmp(&v.am,&am,qD am))qm;
id=(id+1)&131071;}if(!dM[id]){if(b zo==65536)zl b.qd({am,h,u.bi+zM o,1LL<<61});
dM[id]=b zo;trace.qd(0);}I k=dM[id]-1 zj(qh<b zy.val)b zy.val=qh,trace[qs zA+k]=(j<<9)|y;}}}
if(b zF)zl a.swap(b);}q=af;
for(zi m-1,k zh i>=0;--i){qv h=trace[qs za+k];q.a[p za]=h&511;k=h>>9;}}fu:
q.qR zr I bb zV ze zL{zv q zQ zj(x<1||x>n||bb zf||zd l>i||zd r<i)zl
for(zZ)if(!bb zt)zl bb zf=1;}if(q.c<af.c){qn=q;qP zr}zD}
qt eS(J qo){zG zG I>>a9(1)ze zL a9[0].qd(i);
qk(!a9 zF&&zn<qo){qb p=qL(a9.back());a9.pop_back zr I m=p zo,a=0,b=0,aj zh
for(zJ<m zN){I lo=n,hi zP(zp i;j<m zX){qb&v=V[af.a[p zk]];lo zs(lo,v.l);hi zx(hi,v.r);
if(i&&lo<=p zI)qm zj(j+1<m&&hi>=p[j+1])Z;I d zs(j+1-i,m-j-1+i)zj(d>aj)aj=d,a=i,b=j+1;}}if(aj){
a9.emplace_back(p.qj()+a,p.qj()+b);p.erase(p.qj()+a,p.qj()+b);a9.qd(qL(p));}qw{
++hu ze(zK<m zX)bX zk={};fi+=ip(p,qo);}}}}qc h3{I cu zh qg bt(I x,I y){
F zd r<zM l||(aI zf&bR zt).any zr}qt eS(){for zR{
cu+=erase_if(zd suc,[&](I y){F bt(x,y);});erase_if(zd aT,[&](I y){F bt(y,x);});}}}
qc SP{
qi bI{I O,P;z2 v;};
I iv,iC,eR;
qg qy(Y bI&a,Y bI&b){F ll(a.P)*b.O>ll(b.P)*a.O;}
zG zG I>>bZ(bitset<N>am,qg ge){
zG zG I>>z;
qk(am.any()){
qV x=am._Find_first zr am.qE(x);z.emplace_back(1,x);qb&v=z.back zr
for(qV i zh i<v zo zN){
I u=v za;qb qu=bR zB|aI zB;qu=(ge?qu:~qu)&am;am^=qu;
for(qV y=qu._Find_first zr y<N;y=qu._Find_next(y))v.qd(y);
}
}
F z;
}
qg aU(Y z2&eG,zG bI>&out,J qo){
if(zn>=qo)zl
++eR zj(eG zo==1){zv eG[0];out.qd({zd o,zd p,{x}});zD}
bitset<N>qu ze(I x:eG)qu.set(x);
qb z=bZ(qu,qr);qg b6=z zo>1;
if(!b6){
z=bZ(qu,X)zj(z zo==1)zl
sort(z zw z zz,[](Y z2&a,Y z2&b){F aI[a.front()][b.front()];})zg iC;
}qw++iv;
for(Y qb&v:z){
zG bI>p zj(!aU(v,p,qo))zl
for(qb&j:p){
out.qd(qL(j));
qk(!b6&&out zo>=2&&qy(out.back(),out[out zo-2])){
bI b=qL(out.back());out.pop_back zr qb&a=out.back zr
a.O+=b.O;a.P+=b.P;a.v.insert(a.v zz,b.v zw b.v zz);
}
}
}
if(b6)stable_sort(out zw out zz,qy);
zD
}
qg ir(aq&q,J qo){
for zR if(zd l>1+(I)bR zf.qf()||zd r<n-(I)aI zf.qf())zl
z2 z(n);iota(z zw z zz,1);zG bI>ep;
if(!aU(z,ep,qo))zl
I p=0,at zV ze(Y qb&b:ep)for(I x:b.v){at zf=++p;q.a[p]=x;}
if(p!=n)zl
for zR{if(at zf<zd l||at zf>zd r)F X ze(I y:zd suc)if(at zf>=at zt)zl}
q.qR zr zD
}
qt dh(){if(n<20)F;aq z zj(ir(z,zn+.014)&&z.c<=B){qn=z;qP zr}}
}

I main(){read zr af.c=1LL<<62;construct(0.)zj(n>1){for(zJ<65536 zN)gr za=log((i+.5)/65536.);
for(zJ<8&&(!ah||i<2)zN)construct(eY()*.25)zj(!ah)SP::dh()zj(!ah){dj::ff zr construct(0.,qr);
if(!ah){qn=af;fW(bK*.8);}if(!ah)gX::aE(bK*.81)zj(!ah)h2::eS(bK*.26);
if(!ah)hY::find(bK*.68);}qn=af;qE()zj(!ah)eg(zn,bK,qr);
if(ah&&zn+.002<bK){h3::eS zr qn=aj;qE zr hp(Q+n*85000.);J fr=.09;
eF zr J a8=zn;eg(a8,a8+(bK-a8)*fr,X);fc(bK);}}qb&res=ah?aj:af;

for zL printf("%d%c",res zQ," \n"[i==n]);}
