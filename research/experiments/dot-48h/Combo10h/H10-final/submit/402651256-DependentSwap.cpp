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
#define qb namespace
#define qc push_back
#define qd auto
#define qe inline
#define qf count
#define qg bool
#define qh value
#define qi while
#define qj struct
#define qk break
#define ql cur
#define qm next
#define qn true
#define qo __builtin_ctzll
#define qp begin
#define qq end
#define qr size
#define qs start
#define qt void
#define qu else
#define qv unsigned
#define qw mask
#define qx constexpr
#define qy before
#define qz include
#define qA nth_element
#define qB rank
#define qC release
#define qD sizeof
#define qE reset
#define qF prev
#define qG weak
#define qH hash
#define qI second
#define qJ span
#define qK last
#define qL memcpy
#define qM move
#define qN retain
#define qO static
#define qP high
#define qQ using
#define qR assess
#define qS base
#define qT clamp
#define qU used
#define qV memset
#define za [i]
#define zb I i=1;i<=n;++
#define zc <=n;++
#define zd V[x].
#define ze [x]
#define zf ;for
#define zg ;++
#define zh =0;
#define zi I i=
#define zj ;if
#define zk [j]
#define zl F X;
#define zm [N]
#define zn cpu()
#define zo I j=
#define zp I i
#define zq =min
#define zr [y]
#define zs ();
#define zt .qr()
#define zu I x=
#define zv ql.a
#define zw [k]
#define zx =max
#define zy F qn;
#define zz .qp(),
#define zA [t]
#define zB I t=
#define zC [u]
#define zD .000002*
#define zE .qq()
#define zF .empty()
#define zG qa<I>
#define zH ab::
#define zI [i-1]
#define zJ zp zh i
#define zK I j zh j
#define zL (zb i)
#define zM V zr.
#define zN zm,
#define zO zg i
#define zP =0 zf
#define zQ .a za
#define zR (zu 1;x zc x)
#define zS (zB 1;t zc t)
#define zT za zk
#define zU (zo 1;j zc j)
#define zV zm={}
#define zW V za.
#define zX [zv za]
#define zY zg j
#define zZ I y:zd aV
#define z1 I k zh k<
#define z2 ze zr
#define z3 zd r
#line 16 "DependentSwap-short.cpp"
qQ qb std;qQ ll=long long;qx I N=508;J bG=4.52;
qe J zn{F clock()*(1./CLOCKS_PER_SEC);}qb gZ{char ep[1<<16];zu 0,y zh
qe I qm(){if(x>=y){x zh y=(I)fread(ep,1,qD ep,stdin)zj(!y)F 0;}F ep[x++];}
ll read(qg f=X){I c=qm zs qi(c<=32&&c)c=qm zs ll a zh qi(c>='0'&&c<='9'){a=a*10+c-'0';c=qm zs}
if(f){I k=1000;a*=k zj(c=='.'){c=qm zs qi(c>='0'&&c<='9'){k/=10;a+=k*(c-'0');c=qm zs}}}F a;}}
uint64_t df=14536031621304249141ULL;qe uint32_t dB(){df^=df<<7;df^=df>>9;F(uint32_t)df;}
qe I aO(I n){F I((uint64_t(dB())*n)>>32);}qe J eY(){F(dB()+.5)*0x1p-32;}
qj bi{I g,e;};qe bi operator+(bi a,bi b){F{a.g+b.g,a.e+b.e};}
qe bi operator-(bi a,bi b){F{a.g-b.g,a.e-b.e};}qj ea{I l,r,o,p;zG aV,suc;};
I n,m;ll B,dg;J bN;ea V zm;I Q;bi E zm zm;I bR zN nt;bitset<N>bM zN aH zm;I dl zm;
qj au{I a zV;ll c zh I g=0,e zh qt qR(){c=dg;g=Q;e zh ll o zP zL{
zu a za;c+=o*zd p;o+=zd o;bi s=E[a zI]ze;g+=s.g;e+=s.e;}}
J qh()Z{F(g==0&&n>1?-60.:log((J)max(g,1)))-c*bN-zD e;}}ql,af,ak;
J ae=-1e60;qg ah=X;qt read(){qQ gZ::read;n=read zs ll L=read zs B=read zs bN=1./B;
for zL{Q+=read(1);ea&h=V za;h.o=read zs h.p=read zs dg+=L*h.p+read()*h.o;}
for zL for zU E zT.g=read(1);
for zL for zU E zT.e=read(1);m=read zs
for(zi 1;i<=m zO){I u=read(),v=read zs V zC.suc.qc(v);V[v].aV.qc(u);}I cnt zm;
for zL{zW l=read zs zW r=read()zj(!(cnt za=(I)zW aV zt))bR[nt++]=i;}for(zJ<n zO){
zu bR za;zd l zx(zd l,1+(I)bM ze.qf());
for(I y:zd suc){zM l zx(zM l,zd l+1);bM zr|=bM ze;bM zr ze=qn zj(!--cnt zr)bR[nt++]=y;}}
for(zi n-1;i>=0;--i){zu bR za;z3 zq(z3,n-(I)aH ze.qf());
for(zZ){zM r zq(zM r,z3-1);aH zr|=aH ze;aH zr ze=qn;}++dl[z3];}}qt qN(){
if(ql.c<ak.c)ak=ql zj(ql.c<=B){J v=ql.qh()zj(v>ae){ah=qn;af=ql;ae=v;}}}
qb dh{qj gR{I u,dA;ll eB;};qj Cut{qa<gR>dj[N+2];I eH[N+2],cb[N+2],q[N+2];
qO qx I S=0,T=N;qt cI(I x,I y,ll aA){
dj ze.qc({y,I(dj zr zt),aA});dj zr.qc({x,I(dj ze zt)-1,0});}qg bfs(){
qV(eH,0,qD eH);eH[0]=1;q[0]zh I h=0,t=1;qi(h<t){zu q[h++];
for(qd&a:dj ze)if(a.eB>0&&!eH[a.u])eH[a.u]=eH ze+1,q[t++]=a.u;}F eH[T];}ll push(I x,ll aA){
if(x==T)F aA zf(I&k=cb ze;k<(I)dj ze zt zg k){gR&a=dj ze zw zj(a.eB>0&&eH[a.u]==eH ze+1){
ll z=push(a.u,min(aA,a.eB))zj(z>0){a.eB-=z;dj[a.u][a.dA].eB+=z;F z;}}}eH ze zh F 0;}qt fB(){
qi(bfs()){qV(cb,0,qD cb);qi(push(S,1LL<<60)>0){}}}};Cut fS;I cO zN cG;J pr zm;
qt eT(Z zG&s){ll O=0,P=0 zg cG;
for(I x:s)O+=zd o,P+=zd p,cO ze=cG,fS.dj ze.clear()zj(s zt>1){
fS.dj[0].clear zs fS.dj zm.clear()zf(I x:s){ll z=zd p*O-zd o*P;
if(z>0)fS.cI(0,x,z);qu if(z<0)fS.cI(x,N,-z)zf(zZ)if(cO zr==cG)fS.cI(x,y,1LL<<58);}
fS.fB zs zG a,b zf(I x:s)(fS.eH ze?a:b).qc(x);
if(!a zF&&!b zF){eT(a);eT(b);F;}}J f=5.*P/(O+5.*P)zf(I x:s)pr ze=f;}
qt fe(){zG all(n);iota(all zz all zE,1);eT(all);}}qg iC(I l,I r,J qq){
I k=r-l+1 zj(k<2||k>20)zl I id zV,pr[21]={},ok[21]={};I a[21];
for(zJ<k zO){zu zv[l+i];a za=x;id ze=1<<i;}for(zJ<k zO){
zu a za zf(zZ)pr za|=id zr zf(zK<k zY)if(l+j>=zd l&&l+j<=z3)ok zk|=1<<i;}
Z I L=1<<k;qx ll fR=1LL<<61;qO ll f[1<<20];qO I fw[1<<20];qO qv char cf[1<<20];
fill(f+1,f+L,fR);f[0]zh fw[0]zP(I s zh s<L-1 zg s)if(f[s]!=fR){if((s&8191)==0&&zn>qq)zl
I v=ok[__builtin_popcount(s)]&~s;qi(v){zo __builtin_ctz(v);v&=v-1 zj(pr zk&~s)Y;
zB s|(1<<j);ea&h=V[a zk];ll g=f[s]+ll(fw[s])*h.p zj(g<f zA){f zA=g;fw zA=fw[s]+h.o;cf zA=j;}}}
if(f[L-1]==fR)zl I z=L-1 zf(zi r;i>=l;--i){zo cf[z];z^=1<<j;zv za=a zk;}zy}
qt fY(J qq){I gy=0,l=1 zf(zi 1;i<=n&&zn<qq zO){gy zx(gy,V zX.r);
if(gy==i){iC(l,i,qq);l=i+1;}}ql.qR zs qN zs}qb bE{qQ Bits=bitset<N>;qQ U=uint64_t;
qj Lot{U free[8]{},aI zh I qm zN qF zN qP=0,aY=0,qB zh qt open(){qm[0]=1 zf zS{
qm zA=t+1;qF zA=t-1;I q=t>>6;free[q]|=U(1)<<(t&63);aI|=U(1)<<q;}qF[n+1]=n;}qt put(I x){
I q=x>>6;U ay=free[q]&(~U(0)<<(x&63))zj(!ay){U qw=aI&(~U(0)<<(q+1))zj(!qw){qP=n+1;F;}
q=qo(qw);ay=free[q];}zo q*64+qo(ay);free[q]^=ay&-ay zj(!free[q])aI^=U(1)<<q;
qP zx(qP,j)zj(j<=aY){--qB zj(j==aY)aY=qF zk;}qm[qF zk]=qm zk;qF[qm zk]=qF zk;}
I qs(I d){if(d<=0)F 1;qi(qB<d)++qB,aY=qm[aY];qi(qB>d)--qB,aY=qF[aY];
F aY+1;}};Bits bw(Z I*eG,I k){if(k<1||k>n)F{};I l=1,r=n+1-k;Bits hu,aV,dd;
for(zJ<k zO){zu eG za zj(hu ze||aV ze)F{};l zx(l,zd l-i);r zq(r,z3-i)zj(l>r)F{};
hu.set(x);aV|=bM ze;dd|=aH ze;}aV&=~hu;dd&=~hu zj((aV&dd).any())F{};I bm zm{},link zm{};
for zL if(!hu za){if(aV za)l zx(l,zW l+1)zj(dd za)r zq(r,zW r-k);I d=aV za?1:zW r;
link za=bm[d];bm[d]=i;}if(l>r)F{};Lot p;p.open zs I m=0,delta zm{}zf(I b=1;b zc b){
for(zo bm[b];j;j=link zk){p.put(dd zk?n+1:V zk.l)zg m;}I h=b-k+1 zj(!m||p.qP<h)Y;
#line 77 "DependentSwap-short.cpp"
int lo=p.start(h-m),hi=min(b+1,p.high);assert(lo>=1&&lo<=hi);++delta[lo];--delta[hi+1];}Bits ans;
for(zB 1,v zh t<=r zg t){v+=delta zA zj(!v&&t>=l)ans.set(t);}F ans;}}qb gW{qx I K=20;
qQ U=qv;I left zN right zN cD zm zN cQ zm[K],eL zm[K],az zN cK zm;
ll as,ek,h5;I width;qg fH(J qq){for zL{if(!(i&31)&&zn>qq)zl
qd bw=bE::bw(&i,1)zj(bw.none())zl I a=1,b=n;qi(!bw[a])++a;
qi(!bw[b])--b;left za=a;right za=b;}fill(dl,dl+n+1,0)zf zL{
zW l=left za;zW r=right za zg dl[right za];}zy}ll dH[K][2][1024];
qe ll at(I s,I c,I j){F cD[cQ[s][c]][cQ[s]zk];}qg aW(J qq){width zh
I id zV,qS zV,qU zh fill(az,az+n+1,0);fill(cK,cK+n+1,0)zf zS{
for zR if(zd l==t){I h=__builtin_ctz(~U(qU))zj(h==K){width=K+1;zl}
width zx(width,h+1);id ze=h;qU|=1<<h zf(zo t;j<=z3 zY)cQ zk[h]=x;cK[z3]|=1<<h;}
az zA=qU;qU^=cK zA;}if(zn>qq||!width)zl ll lower=dg zf zL for(zo 1;j<i zY){
I u=zW o*V zk.p,v=V zk.o*zW p;I af=(aH zT||zW r<=V zk.l)?u:(aH zk za||V zk.r<=zW l)?v:min(u,v);
lower+=af;cD zT zx(0,u-af);cD zk za zx(0,v-af);}if(lower>B)zl
Z I qr=1<<width,ay=width/2,lo=1<<ay,hi=qr>>ay;I ck[K+1]={},bh=0,fh zh
zG key(qr)zf(zK<qr zY)key zk=ck[__builtin_popcount(j)]++zf zS{
fh+=__builtin_popcount(cK zA);qS zA=bh;bh+=ck[t-fh];}if(zn>qq)zl
qx ll fR=1LL<<61;qa<qv char>dr(bh);
qa<ll>ar[]={qa<ll>(qr,fR),qa<ll>(qr,fR)};zG aI[2];
ar[0][0]=lower;aI[0].qc(0)zf zS{if(zn>qq)zl
I a=(t-1)&1,b=1-a;aI[b].clear zs ll constant[K]zf(I h zh h<width zg h)if(az zA>>h&1){zu cQ zA[h],q zh
for(zZ)if(zM r>=t)q|=1<<id zr;eL zA[h]=q;ll z zP zU if(V zk.r>=t)z+=cD ze zk;
constant[h]=z zf(zo 1;j<lo zY)dH[h][0]zk=dH[h][0][j&(j-1)]+at(t,h,__builtin_ctz(j));
for(zo 1;j<hi zY)dH[h][1]zk=dH[h][1][j&(j-1)]+at(t,h,ay+__builtin_ctz(j));}for(I s:aI[a]){
if(!(++as&8191)&&zn>qq)zl ll qh=ar[a][s];ar[a][s]=fR;
I ag=az zA&~s,cB=ag&cK zA zj(cB){if(cB&(cB-1))Y;ag=cB;}qi(ag){
I h=__builtin_ctz(ag);ag&=ag-1 zj(eL zA[h]&~s)Y;I qm=(s|(1<<h))&~cK zA zg ek;
ll v=qh+constant[h]-dH[h][0][s&(lo-1)]-dH[h][1][s>>ay]zj(v>B){++h5;Y;}if(v>=ar[b][qm])Y;
if(ar[b][qm]==fR)aI[b].qc(qm);ar[b][qm]=v;dr[qS zA+key[qm]]=h;}}
if(aI[b]zF)zl}au q=ql;I s zP(zi n;i;--i){I h=dr[qS za+key[s]];
q zQ=cQ za[h];s=(s|cK za)^(1<<h);}q.qR()zj(s||q.c!=ar[n&1][0]||q.c>B)zl I qB zV;
for zL{zu q zQ zj(!x||x>n||qB ze||zd l>i||z3<i)zl
for(zZ)if(!qB zr)zl qB ze=i;}ql=q;qN zs zy}qt aD(J qq){
if(!fH(qq))F;ql=ak;fY(qq)zj(!ah)aW(qq);}}J a4 zm;
qt construct(J cl,qg iso=X){I cnt zN rem zV;J hT zm;ll O zN P zm zf(zi n-1;i>=0;--i){
zu bR za;O ze=zd o;P ze=zd p;cnt ze=zd aV.qr zs qd&s=zd suc;
if(s zt>1)sort(s zz s zE,[&](zp,I j){F O za*P zk<O zk*P za;});
for(I y:s)if(zM aV zt==1&&O ze*P zr>O zr*P ze){O ze+=O zr;P ze+=P zr;}
a4 ze=hT ze=5.*P ze/(O ze+5.*P ze)+cl*(eY()-.5)zj(iso)hT ze=dh::pr ze+cl*(eY()-.5);rem ze=dl ze;}
for zS{I av=t,q zh qi(av<n&&(q+=rem[av])<av-t+1)++av;J key=-1.e80;I x zh
for zU if(!cnt zk&&V zk.l<=t&&V zk.r<=av&&hT zk>key){x=j;key=hT zk;}
#line 118 "DependentSwap-short.cpp"
assert(x);cur.a[t]=x;cnt[x]=-1;--rem[V[x].r];for(int y:V[x].suc)--cnt[y];}cur.assess(); retain();}
I ix zN po zN pp zN bt zN a5 zm;I sl zN sr zm;bi cy zm;I fZ zm;qe I le(I x){
I v=bt ze zj(v)F v;v=zd l zf(zZ)v zx(v,ix zr+1);F bt ze=v;}qe I ri(I x){
I v=a5 ze zj(v)F v;v=z3 zf(I y:zd suc)v zq(v,ix zr-1);F a5 ze=v;}
qe qt bv(I l,I r,qg qE=X){I*a=zv zf(zi l;i<=r zO){
zu a za;ea&h=V ze;ix ze=i;po za=po zI+h.o;pp za=pp zI+h.p;sl za=i-h.l;sr za=h.r-i;cy zI=E[a zI]ze;
if(!qE){for(I u:h.aV)a5 zC zP(I u:h.suc)bt zC zh}}cy[r]=E[a[r]][a[r+1]];}qt qE(){
qV(bt,0,qD bt);qV(a5,0,qD a5);bv(1,n,qn);}
qe qg shift(I b,I c,I d){if(!d)zy I*z=d>0?sr:sl;I h=abs(d);
for(zo b+1;j<=c zY)if(z zk<h)zl zy}qe qg iO(I a,I b,I d){
if(b==a+1)F ri(zv[b])>=d zf(zi b;i>a;--i){if(sr za<d-b)zl
for(I j:V zX.suc)if(ix zk>b&&ix zk<=d)zl}zy}qe qg dA(I a,I c,I d){
if(c+1==d)F le(zv[d])<=a+1 zf(zi c+1;i<=d zO){if(sl za<c-a)zl
for(I j:V zX.aV)if(ix zk>a&&ix zk<=c)zl}zy}qj aC{I a,b,c,d;ll dc;bi dx;
qe qg ok()Z{if(b==c){if(b-a<=d-c)F iO(a,b,d)&&shift(c,d,a-b);F dA(a,c,d)&&shift(a,b,d-c);}
F iO(a,b,d)&&dA(a,c,d)&&shift(b,c,d-c-(b-a));}qe qt gk(){I*p=zv zj(b==c){
dx=E[p[a]][p[b+1]]+E[p[b]][p[d+1]]+E[p[d]][p[a+1]]-cy[a]-cy[b]-cy[d];
dc=ll(po[d]-po[b])*(pp[b]-pp[a])-ll(po[b]-po[a])*(pp[d]-pp[b]);}qu{
dx=E[p[a]][p[c+1]]+E[p[d]][p[b+1]]+E[p[c]][p[a+1]]+E[p[b]][p[d+1]]-cy[a]-cy[b]-cy[c]-cy[d];
dc=ll(po[d]-po[b])*(pp[b]-pp[a])-ll(po[b]-po[a])*(pp[d]-pp[b])
+ll(po[d]-po[c])*(pp[c]-pp[b])-ll(po[c]-po[b])*(pp[d]-pp[c]);}}qe qt apply(){I*p=zv;zu b-a,y=c-b,z=d-c;
if(!y){if(x<=z){qL(fZ,p+a+1,x*4);memmove(p+a+1,p+b+1,z*4);qL(p+a+z+1,fZ,x*4);}
qu{qL(fZ,p+b+1,z*4);memmove(p+a+z+1,p+a+1,x*4);qL(p+a+1,fZ,z*4);}}qu if(x==z){
for(zi 1;i<=x zO)swap(p[a+i],p[c+i]);}qu{
qL(fZ,p+a+1,x*4);qL(fZ+x,p+c+1,z*4);memmove(p+a+z+1,p+b+1,y*4);
qL(p+a+1,fZ+x,z*4);qL(p+c+z-x+1,fZ,x*4);}ql.g+=dx.g;ql.e+=dx.e;ql.c+=dc zj(y&&x==z){
I u=po[b],v=pp[b];bv(a+1,b);u=po[b]-u;v=pp[b]-v zf(I k=b+1;k<=c zg k){po zw+=u;pp zw+=v;}bv(c+1,d);
}qu bv(a+1,d);}};J aa=1;I fI zN gN zm zm;qt ho(J an){J s=0,s2 zh I qf zh
for zL{qd h=[&](I j){F E zT.g-an*zD E zT.e;};I t zh
for zU if(i!=j&&!bM zT&&zW l+1<=V zk.r&&V zk.l<=zW r+1){
if(aH zT&&(aH za&bM zk).any())Y;gN za[t++]=j;s+=h(j);s2+=h(j)*h(j)zg qf;}
sort(gN za,gN za+t,[&](I x,I y){F h(x)>h(y);});fI za=t;}
if(qf)aa zx(50.,sqrt(max(0.,s2/qf-(s/qf)*(s/qf))));}qe I cJ(I h){zB dB()&7;
if(t<2)F h zj(t<5)F min(h,12)zj(t==5)F min(h,4);F 1+aO(h);}
qe I length(){F 1+__builtin_ctz((dB()&0x3fff)|0x4000);}qe qg fF(aC&u,I fl){
zi 1+aO(n),x=zv za zj(fl<4){qg h6=dB()&1;I h=h6?ri(x)-i:i-le(x)zj(h<1)zl
zo 1+aO(cJ(h))zj(h6){u.a=i-1;u.b=u.c=i;u.d=i+j;}qu{u.a=i-j-1;u.b=u.c=i-1;u.d=i;}if(fl>=2&&j>1){
if(h6)u.c=u.d-1;qu u.b=u.a+1;}}qu if(fl<8){if(i==n)zl zo i+1+aO(cJ(n-i));u.a=i-1;u.d=j;
if(fl<6){if(dB()&1)u.c=u.b zq(i+length()-1,j-1);qu u.b=u.c zx(i,j-length());}qu{
I l=length(),r=(dB()&1)?l:length()zj(l+r>j-i+1)zl u.b=u.a+l;u.c=u.d-r;}}qu{
I k=fI ze zj(!k)zl I v=gN ze[aO(min(k,8+aO(48)))];zo ix[v]zj(i+1==j)zl
zB length()zj(i+1<j){if(dB()&1){u.a=i;u.b=u.c=j-1;u.d zq(n,j+t-1);}qu{u.a zx(0,i-t);u.b=u.c=i;u.d=j-1;}}qu{
u.a=j-1;u.d=i;u.b=u.c=(dB()&1)?min(i-1,j+t-1):max(j,i-t);}}zy}ll hL=0,hm=0,cq zh
J gr[65536];qt ee(J qs,J aQ,qg ar){if(!(aQ>qs))F;
J dt=ar?2.5e8:aa*.65;J eW=ar?4e4:aa*.038 zf(I g7 zh zg g7){
J f=(zn-qs)/(aQ-qs)zj(!(f<1.))qk;J T=dt*pow(eW/dt,f)zf(z1 4096 zg k){
aC v zg hL zj(!fF(v,aO(ar?8:12))||!v.ok())Y zg hm;v.gk()zj(!ar&&ql.c+v.dc>B)Y;
J es=ar?-J(v.dc):v.dx.g-max(ql.g,1000)*(zD v.dx.e+v.dc*bN);
if(es<0&&es<T*gr[dB()&65535])Y;v.apply()zg cq;qN()zj(ar&&ah)F;}}}
alignas(64)I W zm zN oldW zm;J an;qb g1{I lo zN hi zN k0 zN delta zm zm;ll y0 zm zm;qt load(){
for(zu 1;x<=n;x++){I a=0,b zh ll z zP(zi 1;i<=n;i++)if(i!=x){I c=zW o*zd p,d=zd o*zW p;
if(bM ze za||zW r<=zd l){++a;}qu if(!aH ze za&&z3>zW l){delta ze[b++]=c-d;z+=max(0,d-c);}}
k0 ze=a;lo ze zx(a,zd l-1);hi ze zq(a+b,z3-1);sort(delta ze,delta ze+b);y0 ze[a]=z;
for(I t zh t<b;t++)y0 ze[a+t+1]=y0 ze[a+t]+delta ze zA;}}ll h3(I x,I y){
I a zx(lo ze,lo zr-1),b zq(hi ze,hi zr-1)zj(a>b)F 1LL<<55;qi(a<b){zB(a+b)/2;
if(delta ze[t-k0 ze]+delta zr[t+1-k0 zr]<0)a=t+1;qu b=t;}
I d=aH z2||z3<=zM l?0:max(0,zd o*zM p-zM o*zd p);F max<ll>(d,y0 ze[a]+y0 zr[a+1]-d);}}
I wk zm zm;qt hh(){an zx(ql.g,1);I u zV,v zV;qO qg good zm zm;
for zR for(I t zh t<fI ze zg t)good ze[gN ze zA]=qn;
for(I x zh x zc x)for(I y zh y zc y)W z2=E z2.g-lround(zD an*E z2.e);g1::load zs
for(zu 1;x<=n;x++)for(zK<fI ze;j++){I y=gN ze zk;
wk z2=lround(min(aa*.47,g1::h3(x,y)*(an*bN*.22)));W z2-=wk z2;}for(I it zh it<3 zg it){
for zR{I a zN t zP(I y=1;y zc y)if(good z2)a[t++]=W z2-v zr;
if(t){I h zq(3,(t-1)/5);qA(a,a+h,a+t,greater<I>());u ze=a[h];}}for(I y=1;y zc y){I a zN t zh
for zR if(good z2)a[t++]=W z2-u ze;
if(t){I h zq(3,(t-1)/5);qA(a,a+h,a+t,greater<I>());v zr=a[h];}}}u[0]=-accumulate(v+1,v+n+1,0)/n;
v[0]=-accumulate(u+1,u+n+1,0)/n zf(I x zh x zc x)for(I y zh y zc y)W z2-=u ze+v zr-wk z2;}
alignas(64)float cl[8192];qe J jitter(){uint32_t u=dB(),j=u&4095 zj(j==4095)j=4096+((u>>12)&4095);
F cl zk;}long long er,dG,imps,aB;I dE[11]zN fn=760,eV=97,ib=1;
#define Ck(a) oldW[p[a]]
qt eF(){for(I h zh h<=10 zg h)for zR dE[h]ze=h==10?n:min(n,2+I(fn*(.22+h*.17)/x));}
I dk=1,e9=645,aG=0,eg=5;J eh=.16,ga=.395;ll ef=0,ei=0,ej zh
qj Arm{I floor zN qm zN gM zN ok zm;}fa,gb;qb bL{I da=7,qJ=99,capacity=3;
J bD=.85,cA=.10,c8=0.,a7=.95;ll eu,eP,ih,h4,fz;qj gX{
I qf=0,x[3],y[3];I cb(zo 0)Z{F j>=qf?-1:ix[x zk];}
I c6(zo 0)Z{F j>=qf?0:max(0,-W[x zk][y zk]);}J gw()Z{
qd v=[&](zp){F qT(c6(i)-cA*aa,0.,a7*aa);};F bD*v(0);}
qg apply(Z aC&q,I&p){I*a=zv;I r[7],m=0,qF=-1;qd key=[&](I j){F oldW[a zk];};
for(zJ<qf zO){I z=ix[x za]zj(a[z+1]==y za){++ih;r[m++]=z zj(qF<0)qF=z;}qu++h4;}
qg a8=qF>=0&&key(qF)+c8*aa<min(0,key(p))zj(a8){++eP;p=qF;}
r[m++]=q.a;r[m++]=q.d;r[m++]=q.a+q.d-q.b zj(q.b!=q.c)r[m++]=q.a+q.d-q.c;qf zP(zJ<m zO){
I z=r za,v=key(z)zj(z==p||v>=-cA*aa)Y;zo qf zj(j==capacity&&oldW[x[j-1]]<=v)Y;
if(j==capacity)--j;qu++qf;qi(j&&oldW[x[j-1]]>v){x zk=x[j-1];y zk=y[j-1];--j;}x zk=a[z];y zk=a[z+1]zg eu;
}F a8;}};}qb ab{qx I S=1<<23;I a9,hx[2]={51,51},br[2];
J gE[2]={.30,.08};qe I code(I x){F(S/2-x)>>23;}qe I iJ(zp){F i!=a9;}
qe I hn(I&a,I&b,I&c,I&d,I m){I r=code(m),az=iJ(r)zj(!br[az])F-1;
if(m==a)a+=r*S;qu if(m==b)b+=r*S;qu if(m==c)c+=r*S;qu d+=r*S;F az;}qj gV{I*where,qy;};
qj gS{gV a[512];I qU zh qt cO(I&x,I d){a[qU++]={&x,x};x+=d;}qt hO(I b=0){
qi(qU>b){qd[p,v]=a[--qU];*p=v;}}qt dd(I&x){if(x<-S/2){I r=code(x),k=iJ(r);
cO(x,r*S);cO(br zw,-1);}}};}qj eb{I f[3],g[3],gu;J aT=0.,bs=0.,dw,aA;qg aq;
qt cC(Z bL::gX&wait,qg iG,I k=0){
gu=wait.qf zf(zJ<3 zO){f za=wait.cb(i);g za zq(250000,wait.c6(i));}
aq=(bL::da&2)&&(bL::qJ<0?gu||k<-1-bL::qJ:k<bL::qJ);bs=iG?bL::bD:0.;
dw=bL::cA*aa;aA=bL::a7*aa;
aT=beta*max(g[0]+bs*qT(g[1]-dw,0.,aA),bs*aA)+.01;}
qe J cI(I a,I b,I c,I d,I x,I y,I z,zB 0){I qF[2]={},s zP(zJ<gu&&s<2 zO){
I h=f za zj(h!=a&&h!=b&&h!=c&&h!=d)qF[s++]=g za;}zo min(x,y),k zq(z,t),l zx(j,k),m zq(max(x,y),max(z,t));
I iQ=qT(-min(j,k),0,250000),iG=qT(-min(l,m),0,250000);I p zx({iG,min(qF[0],iQ),qF[1]});
F beta*(max(0,qF[0]-iQ)+bs*qT(p-dw,0.,aA));}I ac;J beta,dZ,dq;
J am,qI;aC qM,bj;I qm,aE;qe qt fT(J h,I a,I b,I c,I d,I nx){
if(h>am){qI=am;bj=qM;aE=qm;am=h;qM.a=a;qM.b=b;qM.c=c;qM.d=d;qm=nx;}qu{
qI=h;bj.a=a;bj.b=b;bj.c=c;bj.d=d;aE=nx;}}
template<qg reverse>qe qt a6(I a,I b,I d){++aB;I*p=zv;
zu W[p[a]][p[b+1]],y=W[p[b]][p[d+1]],z=W[p[d]][p[a+1]];I qG zq(x,min(y,z)),aK=-1 zj(qG<-zH S/2){
I iH zh aK=zH hn(x,y,z,iH,qG);qG zq(x,min(y,z))zj(aK<0||qG<-zH S/2)F;}
ll dc=ll(po[d]-po[b])*(pp[b]-pp[a])-ll(po[b]-po[a])*(pp[d]-pp[b])zj(ql.c+dc>B)F;
J h=x+y+z-Ck(a)-Ck(b)-Ck(d)-beta*max(-250000,min(0,qG))-dq*dc+dZ*jitter zs
if(aK>=0)h-=zH gE[aK]*aa zj(aq&&h>qI-aT)h+=cI(a,b,b,d,x,y,z);
if(h>qI)fT(h,a,b,b,d,qG==x?a:qG==y?d:a+d-b);}template<qg reverse>qe qt et(zp,I j){
++aB;I*p=zv;zu W[p zI][p zk],y=W[p zk][p[i+1]];I z=W[p[j-1]][p za],t=W[p za][p[j+1]];
I qG zq(min(x,y),min(z,t)),aK=-1 zj(qG<-zH S/2){aK=zH hn(x,y,z,t,qG);
qG zq(min(x,y),min(z,t))zj(aK<0||qG<-zH S/2)F;}
ll dc=ll(po zk-po za)*(pp za-pp zI)-ll(po za-po zI)*(pp zk-pp za)
+ll(po zk-po[j-1])*(pp[j-1]-pp za)-ll(po[j-1]-po za)*(pp zk-pp[j-1])zj(ql.c+dc>B)F;
J h=x+y+z+t-Ck(i-1)-Ck(i)-Ck(j-1)-Ck(j)-beta*max(-250000,min(0,qG))-dq*dc+dZ*jitter zs
if(aK>=0)h-=zH gE[aK]*aa zj(aq&&h>qI-aT)h+=cI(i-1,i,j-1,j,x,y,z,t);
if(h>qI)fT(h,i-1,i,j-1,j,qG==x?i-1:qG==y?i:qG==z?j-1:j);}
template<I bC>qe I fQ(Arm&f,Z I*av,I hJ){
Z zu bC>0?ac:n-ac,qK=n-x;I*p=zv;I hz zN em zN cn zN in zm;I f0=n,gm=n,gM=n;
for(zB 1;t<=qK zg t){zi x+t,j=bC>0?i:n+1-i;I a=bC>0?i:n-i,b=ac;
I iB=bC>0?W[p[b]][p[a+1]]:W[p[a]][p[b+1]];I bm=bC>0?W[p[a]][p[b+1]]:W[p[b]][p[a+1]];
f.ok zA=iB-(oldW[p[a]]/2)>=hJ;in zA=bm-(oldW[p[a]]/2)>=hJ;I left=bC>0?sl zk:sr zk,right=bC>0?sr zk:sl zk;
hz zA=f0 zq(f0,right);f.floor zA=gm zq(gm,left);I z=left zf(I y:(bC>0?V[p zk].aV:V[p zk].suc)){
I s=(bC>0?ix zr:n+1-ix zr)-x zj(s>0)z zq(z,s-1);qu if(bC<0)gM zq(gM,-s);}em zA=z;
if(bC<0)f.gM zA zq(gM,gm);}I bR=0,hI=qK+1,qm=qK+1,qf zh I b2 zm zf(zB qK;t>=1;--t){
f.qm zA=qm zj(f.ok zA)qm=t;b2 zA=hI zj(in zA)hI=t;}f.qm[0]=qm zf(zB qK-1;t>=1;--t){
if(em[t+1]<t)cn[bR++]=t+1;qi(bR&&em[cn[bR-1]]>=t)--bR;
I qq zq(t+min(hz zA,av zA),bR?cn[bR-1]-1:qK);qf+=qq-t zj(f.ok zA){
if(bC>0)for(I u=t+1;u<=qq zg u)a6<X>(ac,ac+t,ac+u);
qu for(I u=t+1;u<=qq zg u)a6<qn>(ac-u,ac-t,ac);}qu{
if(bC>0)for(I u=b2 zA;u<=qq;u=b2 zC)a6<X>(ac,ac+t,ac+u);
qu for(I u=b2 zA;u<=qq;u=b2 zC)a6<qn>(ac-u,ac-t,ac);}}F qf;}
qe qt ey(Z I*av){I hJ=I(-aa*(eh+eY()*(ga-eh)));
++ef;ll qy=aB;I qf=fQ<1>(fa,av,hJ);qf+=fQ<-1>(gb,av,hJ);I aA=n-ac;
for(zB 1;t<=ac zg t){aA zq(aA,gb.gM zA);qi(aA&&fa.floor[aA]<t)--aA zj(!aA)qk;
I qq zq(av zA,aA);qf+=qq zj(gb.ok zA){for(I u=1;u<=qq zg u)a6<X>(ac-t,ac,ac+u);}
qu for(I u=fa.qm[0];u<=qq;u=fa.qm zC)a6<X>(ac-t,ac,ac+u);}
aG=(aG*15+qf)/16;ei+=aB-qy;ej+=qf;}qt scan(){qI=am=-1e100;
Z I*av=dE[aO(1000)<ib?10:aO(10)];Z zu ac;I*p=zv zj(aO(100)<eV){
for(zi max(1,x);i<=min(x+1,n)zO){I l=le(p za),r=ri(p za)zf(zo l;j<=r zY){
if(j<i-1){if(ri(p zk)<i)Y;et<qn>(j,i);}if(j>i+1){if(le(p zk)>i)Y;et<X>(i,j);}}}}
if(dk==2||(dk&&aG>=e9&&aO(100)>=eg)){ey(av);F;}ll cf=aB;I aA=n;
for(I b=x+1;b<n zg b){aA zq(aA,sr[b])zj(!aA)qk;I qq zq(b+min(aA,av[b-x]),n);
if(le(p[b+1])>x+1)Y;a6<X>(x,b,b+1)zf(I d=b+2;d<=qq zg d){if(sl[d]<b-x)qk;qg bad=X;
for(I j:V[p[d]].aV)if(ix zk>x&&ix zk<=b){bad=qn;qk;}if(bad)qk;a6<X>(x,b,d);}}aA=n;
for(I b=x-1;b>0;--b){aA zq(aA,sl[b+1])zj(!aA)qk;I beg zx(b-min(aA,av[x-b]),0)zj(ri(p[b])<x)Y;
a6<qn>(b-1,b,x)zf(I a=b-2;a>=beg;--a){if(sr[a+1]<x-b)qk;qg bad=X;
for(I j:V[p[a+1]].suc)if(ix zk>b&&ix zk<=x){bad=qn;qk;}if(bad)qk;a6<qn>(a,b,x);}}aA=n;
for(I a=x-1;a>=0;--a){aA zq(aA,sr[a+1])zf(I j:V[p[a+1]].suc)if(ix zk>x)aA zq(aA,ix zk-x-1)zj(!aA)qk;
I qq zq(n,x+min(aA,av[x-a]))zf(I d=x+1;d<=qq zg d){if(sl[d]<x-a)qk;a6<X>(a,x,d);}}
aG=(15*aG+I(aB-cf))/16;}};I ca=36,dV=9,cW=6;
ll dP=0,dO=0,c4 zh I bo=3,de=100;ll hA,hy,gz,rok;
template<I D>qg aS(eb&f,Z aC*aD=nullptr){Z zu D>0?f.ac:n-f.ac;I*p=zv;
qd az=[](zp){F D>0?i:n+1-i;};qd node=[&](zp){F p[az(i)];};
qd an=[&](zp,I j){F D>0?W[p za][p[j+1]]:W[p[n-j]][p[n-i+1]];};
qd rm=[](zp){F D>0?sr za:sl[n+1-i];};qd lm=[](zp){F D>0?sl za:sr[n+1-i];};
qj gT{I a,c,v,w;J key;};gT c7[10];I qf zh qd bR=[&](I a,I c){if(!rm(a+1))F;
if(D>0?le(p[c+1])>a+1:ri(p[n-c])<n-a)F;I v=an(a,c),w=an(c,a)zj(aD){I qG zq(v,w);
if(qG>=-zH S/2||zH code(qG)!=zH a9||!zH br[0])F;
qG==v?v+=zH a9*zH S:w+=zH a9*zH S zj(min(v,w)<-zH S/2)F;
c7[qf++]={a,c,v,w,0.};F;}if(min(v,w)<-zH S/2)F;
J key=v+w-an(a,a)-an(c,c)-f.beta*min(0,min(v,w))*.83+f.dZ*jitter zs
if(qf==cW&&key<=c7[qf-1].key)F;I ds=qf<cW?qf++:qf-1;
qi(ds&&c7[ds-1].key<key){c7[ds]=c7[ds-1];--ds;}c7[ds]={a,c,v,w,key};}zj(aD){++hA;
I h[]={aD->a,aD->a+aD->d-aD->b,aD->d}zf(zK<3 zY)for(I k=j+1;k<3 zg k){
I a=D>0?h zk:n-h zw,c=D>0?h zw:n-h zk zj((bo==3||x==a||x==c)&&c>=a+2&&c<n)bR(a,c);}}qu if(x<n){
for(I c=x+2;c<n zg c)bR(x,c)zf(I a zh a<x-1 zg a)bR(a,x);}I ml zN mr zm;qg gI=X zf(I u zh u<qf zg u){
++dO;qd[a,c,v,w,ignore]=c7 zC;I il=c-a,gG=a,hi=c zf(I d=c+1;d<=min(n,c+ca)zg d){
if(lm(d)<il)qk;qg bad=X zj(d>c+1)for(I y:(D>0?V[node(d)].aV:V[node(d)].suc)){
zB az(ix zr)zj(t>a&&t<=c){bad=qn;qk;}}if(bad)qk;hi=d;}if(hi==c)Y;ml[c]=mr[c]=n;
for(zi c-1;i>a;--i){ml za zq(ml[i+1],lm(i+1));mr za zq(mr[i+1],rm(i+1));}I cN=n;
I ox=D>0?po[c]-po[a]:po[n-a]-po[n-c];I px=D>0?pp[c]-pp[a]:pp[n-a]-pp[n-c];
for(I b=a+1;b<=min(c-1,a+ca)zg b){cN zq(cN,rm(b))zj(!cN)qk;
for(I y:(D>0?V[node(b)].suc:V[node(b)].aV)){zB az(ix zr)zj(t<=c)gG zx(gG,t);}if(gG>b)Y;
I qq zq({hi,b+cN,b+il+mr[b]})zf(I d zx(c+1,b+il-ml[b]);d<=qq zg d){if(b==a+1&&d==c+1)Y;
++c4;gz+=aD!=nullptr;I oy=D>0?po[d]-po[b]:po[n-b]-po[n-d];I py=D>0?pp[d]-pp[b]:pp[n-b]-pp[n-d];
ll dc=D*(ll(px)*oy-ll(ox)*py)zj(ql.c+dc>B)Y;I m=an(b,d),t=an(d,b);
I qG zq(min(v,w),min(m,t))zj(qG<-zH S/2)Y;
J z=v+w+m+t-an(a,a)-an(b,b)-an(c,c)-an(d,d)-f.dq*dc-f.beta*max(-250000,min(qG,0))+f.dZ*jitter zs
if(aD){++rok;z-=zH gE[0]*aa;}
if(f.aq&&z>f.am-f.aT)z+=D>0?f.cI(a,b,c,d,v,w,m,t):f.cI(n-d,n-c,n-b,n-a,v,w,m,t)zj(z>f.am){
f.bj=f.qM;f.aE=f.qm;f.qI=f.am;f.am=z;gI=qn;
if(D>0){f.qM.a=a;f.qM.b=b;f.qM.c=c;f.qM.d=d;}qu{f.qM.a=n-d;f.qM.b=n-c;f.qM.c=n-b;f.qM.d=n-a;}
I where=qG==v?a:qG==w?a+d-b:qG==m?d:a+d-c;f.qm=D>0?where:n-where;}}}}if(aD&&gI)++hy;F gI;}
qb bS{J out zN in zN err zh ll fC=0,dX zh qj hW{I x,y,w;J qh;};
hW eJ[128];I qf=0,hd=2100,qK zh I eO zm zN iK=1;J hU=.039,be=.1,c6=.25,fW=.03;
qt init(){for(zJ zc i)qL(eO za,W za,qD W za);}qt sample(I k,J qh){
zu zv zw,y=zv[k+1];eJ[qf++]={x,y,eO z2,qh};}qt cv(qg d4){
J bk=eJ[qf-1].qh zf(zi qf-1;i>=0;--i){qd[x,y,w,qh]=eJ za zj(i+1<qf||!d4){
J gap=(bk-qh)*an;J cL=(-w+out ze+in zr)zj(cL>be*aa){
J e=qT(gap-cL,-aa,aa)zg fC;err+=abs(e);
out ze=qT((1.-hU*fW)*out ze+hU*e,-c6*aa,c6*aa);
in zr=qT((1.-hU*fW)*in zr+hU*e,-c6*aa,c6*aa);}}bk zx(bk,qh);}qf zh}
qt sync(){if(dG-qK<hd)F zg dX;qK=dG;
I x zN y zm zf(zJ zc i)x za=I(out za),y za=I(in za);
for(zJ zc i)for(zK zc j)W zT=eO zT-x za-y zk;
I*p=zv zf(zJ zc i)oldW[p za]=W[p za][p[i+1]];}}qb c0{
qx I f4=4096,gY=f4*4,f6=8192;qQ U=uint64_t;qj bz{U a[8]{};
qt set(zp){a[i>>6]|=U(1)<<(i&63);}qt gj(zp){a[i>>6]&=~(U(1)<<(i&63));}
qg bI(zp)Z{F(a[i>>6]>>(i&63))&1;}qg aM(Z bz&b)Z{
U v zP(zK<8 zY)v|=a zk&b.a zk;F v!=0;}};qj aR{bz al,aL;U aV[16],qH;I d,bm,f9;
qg c1;};qj d9{ll dc;J val;float qB;I qF,hf,k,qm;};aR GA[f4],GB[f4];
d9 b4[gY],aI[f4];I dv zm[f4],az[f6],bg,ao;bz bb zN qC zN h8 zN bV zm;
I fE zm zN cnt zm;U bJ zN op zN table[64][256];
J w zm zN g6 zN cz,gf,gn=-1.25,eD=-.22,gamma=-.11,hw=-.016;qg dA;
I bp=7,eS zh J a1=0,fk=89;J qU=0.,ij=.862;
I cd=640,b5=120,av=12,eN=1;qe I rk(I x){F dA&&x?n+1-x:x;}
ll gF=0,gq=0,hC=0,fG=0,dQ=0,gH zh J cE,bl;au aN;
I gJ zN fV zN hv zN fD zm;qg cY=X;J b8=.285,shift=0.,gd zm;qt aE(){shift=0.;
for zS{zu aN.a[rk(t)],k=rk(ix ze);gJ zA=k;fV zw=t;hv zw=gJ[t-1];fD[gJ[t-1]]=k;}
fD[gJ[n]]zP(zJ zc i){J v zx(cz,w za[fD za]);gd za=v;shift+=b8*(v-g6 za);}}
qe J c5(I k,Z bz&r){zu fD zw;J a=k==n||r.bI(k+1)?g6 zw:cz;
J b=!x||r.bI(x)?gd zw:cz;F a+b8*(b-a);}qe I fO(Z aR&z,I t,I k){
F z.f9+z.al.bI(gJ zA)-(fV zw<=t);}qt cC(){I*p=zv;
aR&bc=GA[0];bc={};bc.c1=qn;bc.bm zh aI[0]={0,0.,0.f,0,0,0,-1};ao=1;
J q=zD max(ql.g,1);gf zx(ql.g,1)*bN;cz=0.;U x=1399123439 zf(zJ zc i){
qC za={};h8 za={};bb za={};bV za={};cnt za zh I u=p[rk(i)];
op za=dA?(U(V zC.o)<<32)+V zC.p:(U(V zC.p)<<32)+V zC.o;x^=x<<13;x^=x>>7;x^=x<<17;bJ za=x zf(zK zc j){
I v=p[rk(j)];I r=dA?E[v]zC.e:E zC[v].e;w zT=(dA?W[v]zC:W zC[v])+lround(zD an*r)-q*r;
if(w zT>=aa*gn||j==i+1)bV za.set(j);}g6 za=w za[i==n?0:i+1];cz+=g6 za;}
cz=cz/(n+1)+eD*aa;aE()zf zL{I u=p[rk(i)];Z ea&h=V zC;
h8[dA?n+1-h.l:h.r].set(i);qC[max(dA?n+1-h.r:h.l,i-b5)].set(i);Z qd&eL=dA?h.suc:h.aV;
if(eL zF)bc.aL.set(i)zf(I v:eL){
zo rk(ix[v])zj(!bb za.bI(j)){bb za.set(j);fE zk[cnt zk++]=i;}}bc.al.set(i);bc.qH^=bJ za;}
aI[0].val=shift-c5(0,bc.al)zf(zB 2;t zc t)for(I q zh q<8 zg q)qC zA.a[q]|=qC[t-1].a[q];
U bh zP zU{if(!(j&31))bc.aV[j/32]=bh;bh+=op zk;}
for(zK<=n/8 zY)for(I k=1;k<256 zg k){zi j*8+__builtin_ctz(k);table zk zw=table zk[k&(k-1)]+(i<=n?op za:0);}
}qe U qy(Z aR&g,I k){zi k>>5,b=i*4;qv r=qv(g.al.a[k>>6]>>(i%2*32))&((1u<<(k&31))-1);
F g.aV za+table[b][r&255]+table[b+1][(r>>8)&255]+table[b+2][(r>>16)&255]+table[b+3][r>>24];}qb f5{
J b8=.41,aA=1.25;float bk zm zm;qt init(){for zL{
zu zv[rk(i)],r=dA?n+1-zd l:z3;ll af zP(zB n;t>=i;--t){if(t<r&&!bb[t+1].bI(i)){
af+=ll(I(op za))*I(op[t+1]>>32)-ll(I(op za>>32))*I(op[t+1]);af zx(af,0LL);}qu af zh
bk zA za=float(b8*min(aA*aa,gf*af));}}}qe J eU(Z aR&g,I t,I first){
if(first>t)F 0.;J q=0. zf(zi first>>6;i<=(t>>6)zO){
U ay=g.al zQ zj(i==t>>6)ay&=~U(0)>>(63-(t&63));
qi(ay){q+=bk zA[64*i+qo(ay)];ay&=ay-1;}}F q;}}qe float hM(){
if(bg<=cd)F-1e30f;
qA(b4,b4+cd,b4+bg,[](Z d9&a,Z d9&b){F a.qB>b.qB;});bg=cd;
F b4[cd].qB;}qg optimize(J qq){J bq=ae;cC zs f5::init zs aR*aq=GA,*qm=GB;
for zS{if(zn>=qq)zl bg zh float cZ=-1e30f zf(I g zh g<ao zg g){
if(!(g&255)&&zn>=qq)zl aR&z=aq[g]zg hC;I f=0,aj zP(zJ<8 zO){
U ay=z.al zQ zj(!f&&ay)f=i*64+qo(ay);U d=ay&h8 zA zQ zj(d){
if(aj||(d&(d-1))){aj=-1;qk;}aj=i*64+qo(d);}}if(aj<0)Y;
if(t-f>b5){if(aj&&aj!=f)Y;aj=f;}J h9=f5::eU(z,t,f);
I d=z.d+z.al.bI(t);qd cI=[&](I k){++gF;I nd=d-(k<=t),bd=fO(z,t,k)zj(min(nd,bd)>av)F;
U a=qy(z,k);ll es=ll(I(op zw))*I(a>>32)-ll(I(a))*I(op zw>>32);J val=-1e100;I iz=-1;
for(I h=z.bm;h>=0;h=aI[h].qm){++gq;J r=aI[h].val+w[aI[h].k]zw zj(r>val)val=r,iz=h;}
val-=gf*es zj(z.al.bI(k-1))val+=(1.-b8)*(cz-g6[k-1]);
I b=hv zw zj(z.al.bI(b))val+=b8*(cz-gd[b])zj(t==n)val+=w zw[0]-c5(k,z.al);
J iN=cY?nd+b8*(bd-nd):J(min(nd,bd));
float a4=val+h9-(k<=t?f5::bk zA zw:0.f)+aa*iN*(gamma+hw*iN);
if(eN&&((k==t&&z.c1)||(k==gJ zA&&!z.f9)))a4=1e30f zj(a4<cZ)F;
b4[bg++]={aI[iz].dc+es,val,a4,iz,g,k,nd}zj(bg==gY)cZ=hM zs}zj(aj){
if(z.aL.bI(aj)&&qC zA.bI(aj))cI(aj);}qu{for(zJ<8 zO){
U ay=z.aL zQ&qC zA zQ zj(!ay)Y zj(gn>-9.){U h2 zh
for(I h=z.bm;h>=0;h=aI[h].qm)h2|=bV[aI[h].k]zQ zj(i==f/64)h2|=U(1)<<(f&63);ay&=h2;}
qi(ay){I k=i*64+qo(ay);ay&=ay-1;cI(k);}}}}if(!bg)zl hM zs fG+=bg;
if(t==n)qk;qV(az,0,qD az);ao zP(I h zh h<bg zg h){qd u=b4[h];I k=u.k;
dv zA[h]=(u.qF<<9)+k;Z aR&z=aq[u.hf];bz r=z.al;r.gj(k);
U qH=z.qH^bJ zw;I ds=qH&(f6-1);qi(az[ds]){qd&bq=qm[az[ds]-1];
if(bq.qH==qH&&!memcmp(&bq.al,&r,qD r))qk;ds=(ds+1)&(f6-1);}if(!az[ds]){
aR&y=qm[ao];az[ds]=++ao;y=z;y.qH=qH;y.al=r;y.f9=fO(z,t,k);
y.d=u.qm;y.bm=-1;y.c1=!y.d;y.aL.gj(k)zf(zJ<cnt zw zO){
I v=fE zw za zj(!r.aM(bb[v]))y.aL.set(v);}for(zi(k>>5)+1;i<=n/32 zO)y.aV za-=op zw;}
aR&y=qm[az[ds]-1];u.qm=y.bm;y.bm=h;u.val-=c5(k,r);aI[h]=u;}swap(aq,qm);}
++dQ;cE=-1e90;I at=-1;
for(zJ<bg zO)if(b4 za.val>cE&&ql.c+b4 za.dc<=B)cE=b4 za.val,at=i zj(at<0)zl
au cp=ql;cp.a[rk(n)]=zv[rk(b4[at].k)];
for(zi n-1,h=b4[at].qF;i;--i){I z=dv za[h];cp.a[rk(i)]=zv[rk(z&511)];h=z>>9;}cp.qR zs
if(cp.qh()>ae+1e-14){++gH;af=cp;ae=cp.qh zs
bl+=100.*(exp(ae)-exp(bq))/(Q+100000*(n-1));}zy}qg b6=X;qt fb(J ai){
if(!b6&&ai>=.25){aN=af;b6=qn;}}qt final(J qq){J qp=zn;
if(qp+.004>=qq)F;ql=af;qE zs a1=0. zj(!b6)aN=ql zf zL{zu zv za;
a1+=min(i-le(x),120)+min(ri(x)-i,120);}a1*=.5/n zj(a1>fk)F;
J aQ=qp+(qq-qp)*(a1>53?.55:.92);J gl=sqrt(480./n)*qT(sqrt((aQ-qp)/.49),.25,1.1);
I qS=qT(I(cd*gl),64,1800),c9 zh J dU=0. zf(zJ<bp zO){J a=zn,left=aQ-a;
if(left<.004||c9>=3)qk;dA=(i+eS)&1;ql=af;qE zs cY=i>=3;cd=qS zj(i>=2){
cd=qT(I(qS*(.72+eY()*.93)),64,2048);b5=43+aO(137);gn=-.95-.55*eY zs
gamma=-.038-.14*eY zs eD=-.095-.215*eY zs hw=-.004-.018*eY zs}if(dU>0){if(left<dU*74)qk;
cd zq(cd,I(min(3000.,left*.82/dU)));}J cO=ae zj(!optimize(aQ))qk;J dF=(zn-a)/cd;
dU=dU?.4*dU+.6*dF:dF zj(ae>cO+1e-14)c9 zh qu++c9;}qU+=zn-qp;}}qb g3{
J qh zN gK;J g8(I t){F qT(.83*qh zA,-.65*aa,.65*aa);}
qt ip(I t,J qm){J y zx(0.,qm)-max(0,-W[zv zA][zv[t+1]]);
J a=qT(y,-2.*aa,2.*aa);gK+=.0017*(a-gK);qh zA+=.116*(a-gK-qh zA);}}qb ap{
I da=1,fm=5;J c8=.09,he=.35,fK=.14,gB=.69;ll ft,fA,gI,dS;
qj e7{aC a2,other;I bn,qS,qf;J aK,f9;qg dJ;
qt reverse(zH gS&c3){c3.hO(qS);I a=a2.a,b=a2.b,c=a2.c,d=a2.d;
aC m{a,a+d-c,a+d-b,d,0,{}};m.gk zs m.apply()zf(zp:{a,b,c,d})oldW zX=W zX[zv[i+1]];
--bS::qf;}};}I dR=7;J hg=.275,ig=.067,hR=.94;J ie=.47,iD=.59,dY=.024,h4=.32;
J ff=1.,iv=.50,hP=1.012,dN=2.3,dF=.8;I h7=9,hc=43,fg=40,fJ=3;qb d5{
qx I K=4;I aU zN be zN aJ,gO zN target zm zN bB zm;I q,ci[K]zN qr[K];
qg cr(zp){for(z1 bB za zg k){zo target za zw zj(be zk==aJ)Y;
if(!aU zk){aU zk=i;zy}}for(z1 bB za zg k){zo target za zw zj(be zk==aJ)Y;
be zk=aJ zj(cr(aU zk)){aU zk=i;zy}}zl}qg fM(qg){for zL{
aU za=gO za=bB za zP(zo i+1;j zc j){
zu zv za,y=zv zk zj(aH z2||z3<=zM l)target za[bB za++]=j;}}
for(zi n;i;--i){++aJ;cr(i);}q zP zL if(aU za)gO[aU za]=i;qu++q;
if(q>K||q<2)zl q zP zL if(!aU za){qr[q]zh
for(zo i;j;j=gO zk)ci[q][++qr[q]]=zv zk zg q;}zy}}
qb g0{qQ e6=qv char;qx J eI=-1e90;qx I aA=80000000;
I d[4],x[4]zN ch zN r zN O[4]zN P[4]zN lo[4]zN hi[4]zm;
I fN[4][4]zN qs[4]zN cv[4]zN beg zN L zN H zm;
I iL zm zN bR zm zN aJ zm zN eQ zN left[4][4]zN right[4][4]zm;qj iI{I r=0,m=0,c zh
unique_ptr<J[]>ep;unique_ptr<I[]>dM;unique_ptr<e6[]>trace;qt reserve(I a,I b,I t){
if(r<a)ep.qE(),ep.qE(new J[r=a])zj(m<b)dM.qE(),dM.qE(new I[m=b]);
if(c<t)trace.qE(),trace.qE(new e6[c=t]);}}dm;J a zm zN b zm zN z zm zN w zm zN co;
I gQ,as,hB,qU;qe J d6(zp,I k,I y){
F co*(ll(O za[d za]-O za zw)*zM p-ll(P za[d za]-P za zw)*zM o);}qt hD(I dz){I id[]={0,1,2,3};
for(zJ<d5::q zO)for(zK<i zY)if(d5::qr[id za]>d5::qr[id zk])swap(id za,id zk);
for(zJ<4 zO){d za=i<d5::q?d5::qr[id za]:0 zf(I u=1;u<=d za zg u){
I y=x za zC=d5::ci[id za]zC;ch zr=i;r zr=u;O za zC=O za[u-1]+zM o;P za zC=P za[u-1]+zM p;}}
for(zJ<4 zO){for(I u=1;u<=d za zg u){I y=x za zC;lo za zC zx(zM l,lo za[u-1]+1);
for(zK<4 zY)fN zT zC=fN zT[u-1]zf(I p:zM aV)fN za[ch[p]]zC zx(fN za[ch[p]]zC,r[p]);}
hi za[d za]=n zf(I u=d za;u;--u)hi za[u-1]zq(V[x za zC].r,hi za zC)-1;}I m zP zL{
I y=zv za;eQ zr=i zj(ch zr)beg[++m]=i;}beg[m+1]=n+1 zf(zo 1;j<4 zY){I k zP(I u zh u<=d zk zg u){
if(u>dz)lo zk zC zx(lo zk zC,eQ[x zk[u-dz]])zj(u+dz<d zk)hi zk zC zq(hi zk zC,eQ[x zk[u+dz+1]]-1);
qi(k<d[0]&&fN[0]zk[k+1]<=u)++k;qs zk zC=fN zk[0]zC;cv zk zC=k;}}
for(zi 1;i<4 zO)for(zo 1;j<4 zY)if(i!=j){I a=0,b zP(I u zh u<=d za zg u){
qi(a<=d zk&&(hi zk[a]<lo za zC||a<fN zT zC))++a;qi(b<d zk&&lo zk[b+1]<=hi za zC&&fN zk za[b+1]<=u)++b;
left zT zC=a;right zT zC=b;}}I l=0,h zP(zJ<=m zO){qi(h<d[0]&&lo[0][h+1]-h-1<=i)++h;
qi(l<d[0]&&hi[0][l]-l<i)++l;L za zx(l,beg[max(0,i-dz)]-i);H za zq(h,beg[min(m,i+dz)+1]-1-i);}
J g zx(1,ql.g);co=g*bN;qd ar=[&](I u,I v){F E zC[v].g-zD g*E zC[v].e;};
for(I v=1;v zc v){J qS=ar(x[ch[v]][r[v]-1],v)zf(I u zh u zc u)w zC[v]=ar(u,v)-qS;}
for(I u zh u zc u)for(I k zh k<=d[0]zg k){a zC zw=w[x[0]zw]zC;b zC zw=w zC[x[0]zw];z zC zw=d6(0,k,u);}}
qQ D2[[gnu::vector_size(16)]]=J;qQ I2[[gnu::vector_size(16)]]=long long;
qe D2 load(Z J*p){D2 v;qL(&v,p,16);F v;}
qe I2 fy(Z ll*p){I2 v;qL(&v,p,16);F v;}
qe qt store(qt*p,Z qd&v){qL(p,&v,16);}qe D2 mx(D2 x,D2 y){F x>y?x:y;}
J aW(I dz,au&out,J qq){as=hB=qU=gQ zh if(!d5::fM(X)||d5::q>4){gQ=2;F eI;}
hD(dz);I K=d[0]+1,A=d[1]+1,B=d[2]+1,C=d[3]+1,sz=B*C*K;dm.reserve(4*sz,A*B*C,min(aA,A*sz));
J*ep=dm.ep.get zs I*dM=dm.dM.get zs e6*trace=dm.trace.get zs qV(aJ,-1,qD aJ);
I v[4]={},cU[]={0,0,C,1}zf(I&u=v[1];u<A zg u)
for(I v2=left[1][2]zC;v2<=right[1][2]zC zg v2){v[2]=v2;
for(I v3 zx(left[1][3]zC,left[2][3][v2]),e zq(right[1][3]zC,right[2][3][v2]);v3<=e zg v3){
if(!(hB++&1023)&&zn>=qq){gQ=1;F eI;}v[3]=v3;I h=u+v2+v3;I l=L[h],p=H[h],id=v2*C+v3;
for(zi 1;i<4 zO){zo v za;l zx(l,max(qs zT,lo zT-h));p zq(p,min(cv zT,hi zT-h));}
if(l>p)Y zj(as+p-l+1>aA){gQ=3;F eI;}dM[u*B*C+id]=as-l;e6*hr=trace+as;
as+=p-l+1;ll gP zm;qV(gP+l,0,(p-l+1)*qD(ll));J*fP=ep+id*K;
I qK[]={0,x[1]zC,x[2][v2],x[3][v3]}zf(zi 1;i<4 zO){J*bO=fP+i*sz zj(!v za){
fill(bO+l,bO+p+1,eI)zj(!h)bO[0]zh Y;}zo v2-(i==2),k=v3-(i==3);
if(aJ zk zw!=u-(i==1)){fill(bO+l,bO+p+1,eI);Y;}I ll zx(l,iL zk zw),rr zq(p,bR zk zw);
if(ll>rr){fill(bO+l,bO+p+1,eI);Y;}fill(bO+l,bO+ll,eI);fill(bO+rr+1,bO+p+1,eI);I y=qK za;J f zh
for(I c=1;c<i zg c)f+=d6(c,v[c],y);J d1=i==1?0:w[qK[1]]zr,d2=i==2?0:w[qK[2]]zr,d3=i==3?0:w[qK[3]]zr;
J*fX=fP-cU za*K;I k0=ll zf(;k0<rr;k0+=2){I k=k0;
D2 e0=load(fX+k)+load(a zr+k),e1=load(fX+sz+k)+d1,e2=load(fX+2*sz+k)+d2,e3=load(fX+3*sz+k)+d3;
D2 p0=mx(e0,e1),p1=mx(e2,e3),e=mx(p0,p1);I2 s=p1>p0;I2 t=(s&2)|((s?(e3>e2):(e1>e0))&1);store(bO+k,e+load(z zr+k)+f);
store(gP+k,fy(gP+k)|(t<<(i*2)));}for(I k=k0;k<=rr zg k){
J e0=fX zw+a zr zw,e1=fX[sz+k]+d1,e2=fX[2*sz+k]+d2,e3=fX[3*sz+k]+d3;J p0 zx(e0,e1),p1 zx(e2,e3);
zB((p1>p0)<<1)|((e3>e2)&(p1>p0))|((e1>e0)&(p1<=p0));bO zw zx(p0,p1)+z zr zw+f;gP zw|=t<<(i*2);}}
fP[l]=h?eI:0.;hr[0]=gP[l]zf(I k=l+1;k<=p zg k){
J e0=fP[k-1],e1=fP[sz+k-1]+b[qK[1]]zw,e2=fP[2*sz+k-1]+b[qK[2]]zw,e3=fP[3*sz+k-1]+b[qK[3]]zw;
J p0 zx(e0,e1),p1 zx(e2,e3);hr[k-l]=gP zw|((p1>p0)<<1)|((e3>e2)&(p1>p0))|((e1>e0)&(p1<=p0));
fP zw zx(p0,p1);}++qU;aJ[v2][v3]=u;iL[v2][v3]=l;bR[v2][v3]=p;}}J af=eI;I h=-1;
for(zJ<4 zO)if(ep[(i+1)*sz-1]>af)af=ep[(i+1)*sz-1],h=i zj(h<0){gQ=4;F eI;}
for(zJ<4 zO)v za=d za;out=ql zf(zB n;t;--t){I where=dM[(v[1]*B+v[2])*C+v[3]]+v[0];
#line 473 "DependentSwap-short.cpp"
int prev=(trace[where]>>(2*h))&3;assert(v[h]>0);out.a[t]=x[h][v[h]--];h=prev;}out.assess();
J g zx(1,ql.g),iu=out.g-ql.g-co*(out.c-ql.c)-g*zD(out.e-ql.e);F iu;}}qb g0{
I b5=8,db,gH,all;J hG,dC;qg hF(){I cn[4],c zP zL{
zu af zQ,j zP(;j<c zY){I z=cn zk zj(aH[z]ze||V[z].r<=zd l)qk;}if(j==c){if(c==4)zl
cn[c++]=x;}}zy}qt fB(J qq){J qs=zn zj(qs+.01>=qq||!hF())F;ql=af;
if(!d5::fM(X))F;I as=1 zf(zJ<d5::q zO)as*=d5::qr za+1;
I dz=as<(qq-qs)*25.e6?n:min(n,b5);I c9 zP(zJ<20&&c9<2&&zn+.005<qq zO){au out;
J bl=aW(dz,out,qq-.003)zj(gQ)qk zg db;all+=dz==n;
if(bl>1.e-8&&out.c<=B&&out.qh()>ae+1.e-13){J bq=ae;ql=out;qN()zg gH;c9 zh
dC+=100.*(exp(ae)-exp(bq))/(Q+100000.*(n-1));}qu{if(dz==n)qk;dz zq(n,dz*2)zg c9;}}
hG=zn-qs;}}qb bF{
qQ Bits=bitset<N>;
J qh(ll c,I g,I r){F(g==0&&n>1?-60.:log((J)max(1,g)))-c*bN-zD r;}
qg eZ(au&p){
Bits qU;
for zL{zu p zQ zj(x<1||x>n||qU ze||zd l>i||z3<i||(bM ze&~qU).any())zl qU.set(x);}
F p.c<=B;
}
}
qb bT{
qx I M=10,T=1<<M;
qj hX{I a,b,o,p,qs,l,r;};
qj bK{ll c;I g,r,cf;};
qj g4{I cf,v;};
qj gU{
I m=0,L[M],R[M],bb[M],cX[M];hX q[M];bi bl[M][M];
ll aZ,dI[M][M];I cS,cT,ia[M+1];
ll O[T],P[T],b1[T],g5;
I bP[M],qw[M+1];
};
I gA,ez,fi,hK,cu,gI,ha;J aK,eK;
qg hE(gU&d,Z au&a,Z zG&aP,I qJ){
Z I m=d.m=aP zt zj(m<2||m>M)zl
I a3 zN qB zN eM zV,dy zV;fill(a3,a3+N,-1);
for(zJ<m zO){
zB aP za zj(t<1||t+qJ-1>n||(i&&aP zI+qJ>t))zl
zu a.a zA,y=a.a[t+qJ-1];a3 ze=a3 zr=i;
d.q za={x,y,zd o+(qJ>1?zM o:0),zd p+(qJ>1?zM p:0),t,max(zd l,zM l-qJ+1),min(z3,zM r-qJ+1)};
d.cX za=i&&aP zI+qJ==t;
}
for zU{I z=a.a zk;qB[z]=j;qg fixed=a3[z]<0;
eM zk=eM[j-1]+(fixed?V[z].o:0);dy zk=dy[j-1]+(fixed?V[z].p:0);
}
d.aZ=a.c;d.cS=a.g;d.cT=a.e;d.g5 zh
for(I x zh x<m zg x){
qd&u=d.q ze;I l=u.l,r=u.r,iR zh
for(I z=1;z zc z)if(a3[z]<0){
if(bM[u.a][z]||bM[u.b][z])l zx(l,qB[z]+1);
if(aH[u.a][z]||aH[u.b][z])r zq(r,qB[z]-qJ);
}qu if(a3[z]!=x&&(bM[u.a][z]||bM[u.b][z]))iR|=1<<a3[z];
d.bb ze=iR;d.L ze=l;d.R ze=r;d.g5+=u.p;
for(z1 m zg k){
Z zB aP zw;d.dI zw ze=ll(eM[t-1])*u.p+ll(dy[n]-dy[t+qJ-1])*u.o;
d.bl zw ze={0,0};
if(!d.cX zw)d.bl zw ze=d.bl zw ze+E[a.a[t-1]][u.a];
if(k+1==m||!d.cX[k+1])d.bl zw ze=d.bl zw ze+E[u.b][a.a[t+qJ]];
if(l<=t&&t<=r)d.bP zw|=1<<x;
}
d.aZ-=d.dI ze ze;d.cS-=d.bl ze ze.g;d.cT-=d.bl ze ze.e;
if(d.cX ze){qd e=E[d.q[x-1].b][u.a];d.cS-=e.g;d.cT-=e.e;}
for(I y zh y<x zg y)d.aZ-=ll(d.q zr.o)*u.p;
}
d.O[0]=d.P[0]=d.b1[0]zh Z I f2=(1<<m)-1;
for(I qw=1;qw<=f2 zg qw){
zu __builtin_ctz((qv)qw),k=qw^(1<<x);qd&u=d.q ze;
d.O[qw]=d.O zw+u.o;d.P[qw]=d.P zw+u.p;d.b1[qw]=d.b1 zw;
for(I v=k;v;v&=v-1){Z qd&y=d.q[__builtin_ctz((qv)v)];d.b1[qw]+=min(ll(u.o)*y.p,ll(y.o)*u.p);}
}
F d.aZ>=0&&d.cS>=0&&d.cT>=0;
}
qg cj(Z bK&a,Z bK&b){F a.c<=b.c&&a.g>=b.g&&a.r<=b.r;}
qg cI(qa<bK>&v,bK a,I aA){
for(Z qd&b:v)if(cj(b,a)){++cu;zl}
size_t n zP(Z qd&b:v)if(!cj(a,b))v[n++]=b;v.resize(n);
if(aA>0&&n>=size_t(aA)){
qd key=[](Z bK&q)->J{F.000015*q.g-zD q.r-q.c*bN;};
qd it=min_element(v zz v zE,[&](qd x,qd y){F key(x)<key(y);});
if(key(*it)>=key(a)){++ha;zl}*it=v.back zs v.pop_back()zg ha;
}
zy
}
qg aW(au&out,Z au&a,Z zG&aP,J qq,I aA,I qJ=2){
Z J qs=zn zj(qq-qs<.003)zl
gU d{}zj(!hE(d,a,aP,qJ))F X zg gA;
Z I m=d.m,f2=(1<<m)-1;qa<qa<bK>>h((1<<m)*m);
qa<g4>aX{{0,-1}};aX.reserve(4096);
J qS=a.qh(),af=qS;I bA zh bK cs{};
qd push=[&](I qw,I x,bK q){
if(qw==f2){J cm=bF::qh(q.c,q.g,q.r)zj(cm<=af+1.e-13)F;
af=cm;bA=aX.qr zs aX.qc({q.cf,x});cs=q;
}qu{
qd&hb=h[qw*m+x]zj(!cI(hb,q,aA))F;
aX.qc({q.cf,x});q.cf=I(aX zt)-1;hb.qc(q);
}
};
ll cM[M][M+1]={};
for(zK<m zY){
cM zk[m]=1LL<<55 zf(I k=m-1;k>=0;--k)cM zk zw=(d.bP zw&(1<<j))?min(d.dI zw zk,cM zk[k+1]):cM zk[k+1];
}
qd ex=[&](I qw,I k,I y,I x,I rem,bK v){
qd e=d.bl zw ze zj(k&&d.cX zw)e=e+E[d.q zr.b][d.q ze.a];
v.c+=d.dI zw ze+d.O[qw]*d.q ze.p;v.g+=e.g;v.r+=e.e;
ll lower=d.b1[rem]+(d.O[qw]+d.q ze.o)*d.P[rem];
for(I d0=rem;d0;d0&=d0-1){lower+=cM[__builtin_ctz((qv)d0)][k+1]zj(v.c+lower>B)F;}
if(v.c+lower<=B){++hK;push(f2^rem,x,v);}
};
for(I x zh x<m zg x)if((d.bP[0]&(1<<x))&&!d.bb ze)ex(0,0,0,x,f2^(1<<x),{d.aZ,d.cS,d.cT,0});
qg e4=qn;
for(I qw=1;qw<f2 zg qw){
if(zn>=qq||aX zt>195000){e4=X;qk;}
I left=d.bP[__builtin_popcount((qv)qw)]&~qw,k=__builtin_popcount((qv)qw)zj(!left)Y;
++fi;
for(zi left;i;i&=i-1){
zu __builtin_ctz((qv)i)zj(d.bb ze&~qw)Y;
Z I rem=f2^(qw|(1<<x));
for(I b=qw;b;b&=b-1){
I y=__builtin_ctz((qv)b);
for(qd v:h[qw*m+y])ex(qw,k,y,x,rem,v);
}
}
}
ez+=e4;aK+=zn-qs;
if(!bA)zl
out=a;
for(zi m-1;i>=0;--i){if(!bA)zl Z qd z=aX[bA];Z qd q=d.q[z.v];out.a[aP za]=q.a zj(qJ>1)out.a[aP za+1]=q.b;bA=z.cf;}
out.qR()zj(bA||out.c!=cs.c||out.g!=cs.g||out.e!=cs.r||!bF::eZ(out))zl
++gI;eK zx(eK,af-qS);zy
}
}
qb dL{
qx I f7=11;
qj gR{I to;float aw;};
qj f3{I n;I a[9];J v;};
qj di{zG at;J aw;};
I g9,dW,ew,gi,fq,eX,e8;J aK,eK;
J qh(J G,ll d6,Z bi&e){F e.g-G*(bN*d6+zD e.e);}
qa<di>ge(Z au&a,I bZ,J aQ){
Z J G zx(1,a.g),ic=bZ==0?.88:bZ==1?.23:1.41;
I P zV,O zV;
for(I k=1;k zc k){zu a.a zw;P zw=P[k-1]+zd p;O zw=O[k-1]+zd o;}
qa<pair<float,I>>qP;
array<qa<gR>,N>dj;
qd aS=[&](zp,I j){
Z zu a zQ,y=a.a zk;ll o=O[j-1],p=P[n]-P zk;
if(i<j)o-=zd o;qu p-=zd p;
ll f8=ll(O zI)*zd p+ll(P[n]-P za)*zd o;
F o*zd p+p*zd o-f8;
};
for zL{
if(!(i&7)&&zn>=aQ)qk;
Z zu a zQ;Z qd bq=E[a.a zI]ze+E ze[a.a[i+1]];
qa<gR>v;
for(zo zd l;j<=z3 zY)if(abs(i-j)>1){
Z I l=a.a[j-1],r=a.a[j+1],y=a.a zk;
Z qg a0=l&&aH ze[l],b0=r&&bM ze[r];
if((a0&&V[l].l==V[l].r)||(b0&&V[r].l==V[r].r))Y;
Z qd e=E[l]ze+E ze[r]-bq;
J aw=qh(G,aS(i,j),e)+(1-ic)*G*bN*aS(i,j)-14500.*(a0+b0);
aw+=bZ==1?45.*min(70,abs(i-j)):20.*min(25,abs(i-j));
if(aw>-45000.)v.qc({j,float(aw)});
}
qd el=[](qd a,qd b){F a.aw>b.aw;};
if(v zt>f7){qA(v zz v.qp()+f7,v zE,el);v.resize(f7);}
if(!v zF){sort(v zz v zE,el);qP.emplace_back(-v[0].aw,i);dj za=qM(v);}
}
I eC zq(27,I(qP zt))zj(I(qP zt)>eC)qA(qP zz qP.qp()+eC,qP zE);qP.resize(eC);sort(qP zz qP zE);
qa<di>out,bq;
qd cI=[&](Z f3&b,J cm){
zG at(b.a,b.a+b.n);sort(at zz at zE);cm+=480.*b.n;
for(qd&u:bq)if(u.at==at){u.aw zx(u.aw,cm);F;}
bq.qc({qM(at),cm});
};
qd cmp=[](qd a,qd b){F a.v>b.v;};
for(qd[_,u]:qP)if(zn<aQ){
qa<f3>a9{{1,{u},0.}},qm;float iw=-95000.f;
for(I d=1;d<=7&&!a9 zF&&zn<aQ zg d){
qm.clear zs
for(Z qd&b:a9)for(qd[j,aw]:dj[b.a[d-1]]){
if(j==u&&d>=3){++gi;cI(b,b.v+aw);Y;}
if(d>=7||find(b.a,b.a+d,j)!=b.a+d||b.v+aw<iw)Y;
f3 v=b;v.a[d]=j;v.n=d+1;v.v+=aw;qm.qc(v)zg ew;
}
if(qm zt>11){qA(qm zz qm.qp()+11,qm zE,cmp);qm.resize(11);}
a9.swap(qm);
}
}
qd qB=[](Z qd&a,Z qd&b){F a.aw>b.aw;};
sort(bq zz bq zE,qB);Z I bR zq<I>(17,bq zt);
fq+=bq.qr zs
for(zJ<bR zO){
if(zn>=aQ)qk;
if(i<8)out.qc(bq za);
for(zo i+1;j<bR zY){
zG v;set_union(bq za.at zz bq za.at zE,bq zk.at zz bq zk.at zE,back_inserter(v));
if(v zt<5||v zt>bT::M||v==bq za.at||v==bq zk.at)Y;
qg dup=X zf(Z qd&z:out)if(z.at==v){dup=qn;qk;}
if(!dup)out.qc({qM(v),.56*(bq za.aw+bq zk.aw)+2500.});
if(out zt>=27)qk;
}
if(out zt>=27)qk;
}
sort(out zz out zE,qB);F out;
}
qg fB(au&out,Z au&a,I bZ,J qq){
Z J qs=zn zj(n<31||qq-qs<.025)zl
++g9;qd ao=ge(a,bZ,min(qq-.010,qs+.047))zj(ao zF)F X zg dW;
au af=a;qg good=X;I k zh
for(qd&[v,r]:ao){
if(zn+.004>=qq||k>=10)qk zg k zg eX;
au p zj(bT::aW(p,a,v,min(qq,zn+.018),19,1)&&p.qh()>af.qh()+1.e-13){
af=p;good=qn zg e8;
}
}
aK+=zn-qs;
if(!good)zl
out=af;eK zx(eK,af.qh()-a.qh());zy
}
}
qb bf{
qj aC{I l,r,x,y,v=-1,aF zh ll o,p,c;bi e;};
I dT,fp,hl,fv,eo,eA,cq;
long long eX,ce,iq,ed,fs;
J bl,qU;
qj d8{
Z au&a;I cb zm{};ll O zm{},P zm{};qa<aC>ao;
zG ev zm;
d8(Z au&bc):a(bc){
for zL{zu a zQ;cb ze=i;O za=O zI+zd o;P za=P zI+zd p;}
}
qO I position(I u,Z aC&x,I qy){
F u==x.x?x.r:u==x.y?x.l:qy;
}
I hQ(I t,Z aC&x)Z{
F a.a[t==x.l?x.r:t==x.r?x.l:t];
}
I hQ(I t,Z aC&x,Z aC&y)Z{
F a.a[t==x.l?x.r:t==x.r?x.l:t==y.l?y.r:t==y.r?y.l:t];
}
qO qg bI(Z aC&x,I u){F u<0||x.x==u||x.y==u;}
qg fo(I l,I r,aC&q)Z{
zu a.a[l],y=a.a[r];
if(zd l>r||z3<r||zM l>l||zM r<l)zl
if(bM zr.test(x))zl
q={l,r,x,y,-1,0,0,0,0,{}};
qd cI=[&](I u,I aF){
if(u==x||u==y)zl
if(q.v<0){q.v=u;q.aF=aF;zy}
if(u==q.v&&aF==q.aF)zy
++hl;zl
};



for(I u:zd aV)if(position(u,q,cb zC)>=r)zl
for(I u:zd suc)if(position(u,q,cb zC)<=r&&!cI(u,1))zl
for(I u:zM aV)if(position(u,q,cb zC)>=l&&!cI(u,-1))zl
for(I u:zM suc)if(position(u,q,cb zC)<=l)zl
q.o=zM o-zd o;q.p=zM p-zd p;
q.c=q.o*(P[r-1]-P[l])-q.p*(O[r-1]-O[l])+1LL*zM o*zd p-1LL*zd o*zM p;
I p[]={l-1,l,r-1,r};sort(p,p+4);
for(z1 4 zg k){zo p zw zj((k&&j==p[k-1])||j<=0||j>=n)Y;
q.e=q.e+E[hQ(j,q)][hQ(j+1,q)]-E[a.a zk][a.a[j+1]];
}
zy
}
qg generate(J aQ){
ao.reserve(min(52400,n*n/10));
for(zi 1;i<n zO){
if(zn+.001>=aQ)zl
for(zo i+1;j zc j){
if(!(j&47)&&zn+.0005>=aQ)zl
aC q zj(!fo(i,j,q))Y;
I k=ao.qr zs
if(k>=89200)zl
ev[q.x].qc(k);ev[q.y].qc(k);
ao.qc(q)zg dT;
if(q.v>=0)++fp;
}
}
zy
}
qO ll aS(Z aC&u,Z aC&v){
if(v.l<u.l)F aS(v,u);
F u.l<v.l&&v.l<u.r&&u.r<v.r?u.o*v.p-v.o*u.p:0;
}
qO qg cV(Z aC&x,Z aC&y){
if(x.v<0)zy
F x.aF>0?(y.x==x.v&&y.r>x.r):(y.y==x.v&&y.l<x.l);
}
qg fj(Z aC&x,Z aC&y,au&out,J&af)Z{
if(!cV(x,y)||!cV(y,x)||bI(x,y.x)||bI(x,y.y))zl
++eX;
I u[]={x.x,x.y};I v[]={y.x,y.y};I p[]={x.r,x.l};I q[]={y.r,y.l};
for(zJ<2 zO)for(zK<2 zY){
if(p za>q zk&&bM[v zk].test(u za))zl
if(p za<q zk&&bM[u za].test(v zk))zl
}
++ce;
ll aT=aS(x,y);fs+=aT!=0;
ll d6=a.c+x.c+y.c+aT zj(d6>B){++iq;zl}
bi e=x.e+y.e;
qg io=abs(x.l-y.l)==1||abs(x.l-y.r)==1||abs(x.r-y.l)==1||abs(x.r-y.r)==1;
if(io){
++ed;e=bi{};
I f[]={x.l-1,x.l,x.r-1,x.r,y.l-1,y.l,y.r-1,y.r};sort(f,f+8);
for(z1 8 zg k){zo f zw zj((k&&j==f[k-1])||j<=0||j>=n)Y;
e=e+E[hQ(j,x,y)][hQ(j+1,x,y)]-E[a.a zk][a.a[j+1]];
}
}
if(a.g+e.g<=0)zl
J s=log(J(a.g+e.g))-d6*bN-zD(a.e+e.e);
if(s<=af+1.e-13)zl
au z=a;swap(z.a[x.l],z.a[x.r]);swap(z.a[y.l],z.a[y.r]);z.qR zs
if(z.c!=d6||z.g!=a.g+e.g||z.e!=a.e+e.e)zl
bitset<N>be;
for zL{
zu z zQ zj(i<zd l||i>z3||(bM ze&~be).any())zl
be.set(x);
}
if(y.v>=0)++eo;qu++fv;
out=z;af=s;zy
}
qg aW(au&out,J aQ){
J qp=zn;
qg all=generate(qp+.58*(aQ-qp));qg gL=X;
J af=a.qh zs
qv cN zh
for(size_t i zh i<ao zt zO){
if(!(i&127)&&zn+.001>=aQ){all=X;qk;}
Z aC&x=ao za zj(x.v<0)Y;
for(I j:ev[x.v]){
if(!(++cN&511)&&zn+.0008>=aQ){all=X;qk;}
if(size_t(j)>i||ao zk.v<0)gL=fj(x,ao zk,out,af)||gL;
}
if(!all&&zn+.001>=aQ)qk;
}
if(all)++eA;
if(gL)bl zx(bl,af-a.qh());
qU+=zn-qp;F gL;
}
};
}

qt fc(J qq){if(zn>=qq)F;ql=af;qE zs hh zs bS::init zs
for(zJ<4096 zO){cl za=-log(-log((i+.5)/4096.));cl[i+4096]=-log(-log((4095.+(i+.5)/4096.)/4096.));}
J qs=zn,c2=hg*aa zf(zJ zc i)oldW zX=W zX[zv[i+1]];
I bU=0,bQ zh ll eE=0,iF=0,hH=0,iy=0,aJ zh J a9=qs;qi(qn){
if((er&15)==0||aB-aJ>=250000){a9=zn;aJ=aB;}if(a9>=qq)F;
J ai=(a9-qs)/(qq-qs);qO qg f1=X;
if(!f1&&ai>.38&&n>=39&&qq-a9>.27){
f1=qn;au q;
if(dL::fB(q,af,0,min(qq-.084,a9+.164))&&q.qh()>ae+1.e-13){
ql=q;qN zs qE()zf(zK zc j)oldW[zv zk]=W[zv zk][zv[j+1]];
}
a9=zn zj(a9>=qq)F;ai=(a9-qs)/(qq-qs);
}
qO qg bX=X;
if(!bX&&ai>.54&&n>=42&&m>0&&qq-a9>.30){
bX=qn;au q;bf::d8 f(af);
qg gL=f.aW(q,min(qq-.18,a9+.079));
#ifndef DEPENDENT_KEEP
if(gL&&q.qh()>ae+1.e-13){
ql=q;qN()zg bf::cq;qE zs
for(zK zc j)oldW[zv zk]=W[zv zk][zv[j+1]];
}
#endif
a9=zn zj(a9>=qq)F;ai=(a9-qs)/(qq-qs);
}
c0::fb(ai)zj(c0::bp&&ai>=c0::ij){
au current=ql;J bq=ae;g0::fB(qq);c0::final(qq);ql=ae>bq+1e-12?af:current;qE zs
for(zJ zc i)oldW zX=W zX[zv[i+1]];c0::bp zh a9=zn zj(a9>=qq)F;
ai=(a9-qs)/(qq-qs);}eb r{};r.ac=aO(n+1);I iE=(dR&2)?aO(fJ):3;
for(zK<iE zY){I d=aO(n+1);qd w=[](I k){F W[zv zw][zv[k+1]];}zj(w(d)<w(r.ac))r.ac=d;
}++er;I lo=n,hi zh I bY=(dR&2)?h7+aO(hc):4+aO(14);aC aX[64];
zH gS c3;copy_n(zH hx,2,zH br);qd cw=[&](I e){
zu zv[e],y=zv[e+1];I*p=&W z2;c3.cO(*p,-zH S*(1+zH a9));};
J T=(dR&1)?c2:aa*(hg*(1.-ai)+.006*ai);au hj,gt=ql;
J gs=ql.qh(),gx=ae;J du=-1e100;I a8 zh ap::e7 ad{};
bL::gX wait{},dC{};qg bx=X,dn=X,iP=X,dK=X,contains=X;
qg cH=X,bu=X zf(z1 bY zg k){r.beta=(k+1==bY)?0.:hR+eY()*(hP-hR);
r.dZ=aa*ig*(1.-iv*ai)*eY zs r.dq=ql.g*bN;zH a9=k;r.cC(wait,k+2<bY,k);r.scan zs
if(k&&bo&&aX[k-1].b==aX[k-1].c&&zH br[0]&&aO(100)<de){qd p=&aX[k-1];
if(bo>1){aS<1>(r,p);aS<-1>(r,p);}qu if(dB()&1)aS<1>(r,p);qu aS<-1>(r,p);}
if(aO(100)<dV&&((dB()&1)?aS<1>(r):aS<-1>(r)))++dP zj(k)g3::ip(r.ac,r.am);
if(ad.dJ){qQ qb ap zg ft;J ct=ad.aK+max(0.,r.am);
qg back=ct+c8*aa<ad.f9+g3::g8(ad.bn)zj(da==2)back=back&&k<=2;
if(da==3)back=back&&ai>.42 zj(back){
++fA;ad.reverse(c3);wait=dC;bx=iP;dn=dK;--k;cH=qn;
r.qM=ad.other;r.qm=ad.bn;r.am=ad.f9;r.qI=-1.e100 zg ad.qf;}
ad.dJ=X;}if(r.am<-1e10)qk;J qy=ql.qh zs I fu=c3.qU;zH a9=k;
dC=wait;iP=bx;dK=dn;bx|=dn;aC q=r.qM;aX zw=q;q.gk zs
cw(q.a);cw(q.b);cw(q.d)zj(q.b!=q.c)cw(q.c);lo zq(lo,q.a);hi zx(hi,q.d);q.apply()zg dG;
qd cF=[&](zp){I&w=W zX[zv[i+1]];c3.dd(w);oldW zX=w;};
cF(q.a);cF(q.d);cF(q.a+q.d-q.c)zj(q.b!=q.c)cF(q.a+q.d-q.b);qN zs r.ac=r.qm;
if((bL::da&1)&&k+1<bY)dn=wait.apply(q,r.ac);J val=ql.qh zs bS::sample(r.ac,val);
if(val>du){hj=ql;du=val;a8=k+1;bu=cH;contains=bx zj(cH)++ap::gI;}
if(ap::da&&ad.qf<ap::fm&&r.am-r.qI<ap::gB*aa&&k+1<bY){
J aK=(val-qy)*an zj(aK<r.qI-ap::fK*aa){
ad.a2=q;ad.other=r.bj;ad.qS=fu;ad.aK=aK;ad.bn=r.aE;
ad.f9=r.qI-ap::he*r.dZ*3.;ad.dJ=qn;}}
if((dG&63)==0||aB-aJ>=250000){a9=zn;aJ=aB zj(a9>=qq)qk;}if(dR&4){
J cR=(val-gs)*an-min(0,W[zv[r.ac]][zv[r.ac+1]]);
if((bL::da&4)&&k+1<bY)cR+=wait.gw()zj(cR<-(h4*aa+dN*T)&&!ad.dJ)qk;}}
c3.hO()zj(bS::qf)bS::cv(bS::qf>=bY)zg bQ;
if(a8&&du>gs+T/an*gr[dB()&65535]){ql=hj zj(du!=gs){++bU;iF+=a8;}qu++iy;
if(ae>gx){++eE zj(contains)++bL::fz zj(bu)++ap::dS;}}qu{++hH;
ql=gt;}if((dR&1)&&bQ>=fg){J target=ie*pow(1.-ai,ff)+dY;
c2=qT(c2*exp(dF*(target-J(bU)/bQ)),.004*aa,iD*aa);bU=bQ zh}
if((dR&8)&&ql.qh()<ae-24.*T/an){ql=af;lo zh hi=n;}if(hi>lo){if((hi-lo)*12>n)qE zs
qu bv(lo+1,hi)zf(zi lo;i<=hi zO)oldW zX=W zX[zv[i+1]];}bS::sync zs}}qb hV{
qQ qb c0;I ci zN dp zN dD zN first zm zN ht[f4*8];ll cB zN db,as,ek,hN;
bz by zm;qj g2{ll qh;U qH;I aN,k;}ag[f4*2];I gh(I t,Z bz&al){I d=t-1;
for(;;){I b=first zA[d],b9 zP(zJ<8 zO)b9+=__builtin_popcountll(al zQ&by[b]zQ);
I qf=t-1-(b-dD[b])+b9 zj(qf==dD[b])F b zj(qf<0||qf>=d)F 0;d=qf;}}
qg aW(J qq,I aA,qg ax,ll a7){++db;aR*aq=GA,*qm=GB;
aR&bc=aq[0];bc={};I qB zN l zN o zN p zN freq zV zf zL{ci za=i;
o za=ax?zW p:zW o;p za=ax?zW o:zW p;}sort(ci+1,ci+n+1,[&](I x,I y){
I z=o ze*p zr-o zr*p ze;F z?z<0:x<y;})zf(zJ zc i){cnt za zh bb za={};qC za={};by za={};}
U bh=0,b7=479811351;ll dw=dg;op[0]zP zL{zu ci za;qB ze=i;
dp za=ax?n+1-zd l:z3;l za=ax?n+1-z3:zd l;
++freq[dp za];qC[l za].set(i);by[dp za].set(i)zj(!(i&31))bc.aV[i/32]=bh;
op za=(U(p ze)<<32)+o ze;dw+=ll(I(bh))*p ze;bh+=op za;b7^=b7<<13;b7^=b7>>7;b7^=b7<<17;
bJ za=b7;bc.al.set(i);bc.qH^=bJ za;}for zL{zu ci za;cB za zh
for(zo 1;j<i zY){I y=ci zk zj(dp za<=l zk||(ax?bM z2:aH z2))
cB za+=o ze*p zr-o zr*p ze;}dw+=cB za;Z qd&qF=ax?zd suc:zd aV;
if(qF zF)bc.aL.set(i)zf(I y:qF){
zo qB zr zj(!bb za.bI(j)){bb za.set(j);fE zk[cnt zk++]=i;}}freq za+=freq zI;dD za=i-freq za;
for(zK<8 zY){qC za.a zk|=qC zI.a zk;by za.a zk|=by zI.a zk;}}if(dw>a7)zl
for(zB n;t;--t)for(I d zh d zc d)first zA[d]=dD zA<=d?t:first[t+1][d];
for(zK<=n/8 zY)for(I k=1;k<256 zg k){zi j*8+__builtin_ctz(k);table zk zw=table zk[k&(k-1)]+(i<=n?op za:0);}
I qf=1,sz=8;qi(sz<8*aA)sz*=2;aI[0].dc=dw zf zS{if(zn>=qq)zl
I d7 zh ll cZ=a7;qV(ht,0,sz*qD(I));qd fU=[&](){++hN;
qA(ag,ag+aA,ag+d7,[](Z g2&a,Z g2&b){
F a.qh==b.qh?a.qH<b.qH:a.qh<b.qh;});cZ=ag[aA].qh;d7=aA;qV(ht,0,sz*qD(I));
for(zK<d7 zY){I u=ag zk.qH&(sz-1);qi(ht zC)u=(u+1)&(sz-1);ht zC=j+1;}}zf(I g zh g<qf zg g){
if(!(g&63)&&zn>=qq)zl qd&z=aq[g];I b=gh(t,z.al)zg as zf(zJ<8 zO){
U qw=z.aL zQ&qC zA zQ&by[b]zQ;qi(qw){I k=i*64+qo(qw);qw&=qw-1 zg ek;
U a=qy(z,k);ll aT=ll(I(op zw))*I(a>>32)-ll(I(a))*I(op zw>>32)-cB zw;
ll v=aI[g].dc+aT zj(v>cZ)Y;U qH=z.qH^bJ zw;I u=qH&(sz-1);qi(ht zC){
qd&bq=ag[ht zC-1]zj(bq.qH==qH){bz x=z.al,y=aq[bq.aN].al;x.gj(k);y.gj(bq.k);
if(!memcmp(&x,&y,qD x))qk;}u=(u+1)&(sz-1);}if(!ht zC){ht zC=++d7;ag[d7-1]={v,qH,g,k};}
qu if(v<ag[ht zC-1].qh)ag[ht zC-1]={v,qH,g,k}zj(d7==aA*2)fU zs}}}if(!d7)zl
if(d7>aA)fU zs qf=d7 zf(zK<d7 zY){qd u=ag zk;I k=u.k;
dv zA zk=(u.aN<<9)|k;aI zk.dc=u.qh;
qd&y=qm zk;y=aq[u.aN];y.qH=u.qH;y.al.gj(k);y.aL.gj(k)zf(I d zh d<cnt zw zg d){
I v=fE zw[d]zj(!y.al.aM(bb[v]))y.aL.set(v);}for(I d=(k>>5)+1;d<=n/32 zg d)y.aV[d]-=op zw;}
swap(aq,qm);}au q=ql zf(zi n,h zh i;--i){I z=dv za[h];q.a[ax?n+1-i:i]=ci[z&511];h=z>>9;}
q.qR()zj(q.c!=aI[0].dc||q.c>a7)zl qg be zV zf zL{
zu q zQ zj(!x||x>n||be ze||zd l>i||z3<i)F X zf(zZ)if(!be zr)zl
be ze=qn;}ql=q;qN zs zy}qt find(J qq){for(I aA:{128,1024,4096})for(I r zh r<2 zg r){
if(ah||zn>=qq)F;aW(qq,aA,r,aA==128?ak.c:B);}}}qb hY{qQ qb c0;
qg hs(Z zG&p,I*qy,I*bH,J qq,au&res){qx I Q=11;
I n0=p zt,q=0,l[Q]={},a[Q]zN o[Q]zV,cc zV,az zV,cP zm[Q]={};U bD[Q],gv=1;{
qQ qb d5 zf(zi 1;i<=n0;i++){aU za=gO za=bB za zh
for(zo i+1;j<=n0;j++)if(aH[ak.a[p zI]][ak.a[p[j-1]]])target za[bB za++]=j;}
for(zi n0;i;--i)++aJ,cr(i)zf(zi 1;i<=n0;i++)if(aU za)gO[aU za]=i;
for(zi 1;i<=n0;i++)if(!aU za){if(q==Q)F X zf(zo i;j;j=gO zk){I y=ak.a[p[j-1]];
o[q][l[q]+1]=o[q][l[q]]+zM o;a[q][l[q]++]=y;}q++;}}I first zV,dw zN qP zm zf(z1 n0;k++){
if(k)cc zw=cc[k-1]+(p zw!=p[k-1]+1)zj(k&&cc zw!=cc[k-1])first[cc zw]=k;az[cc zw]=k;
zu ak.a[p zw];dw ze zh qP ze=n0-1;qi(dw ze<n0&&!bV[dw ze].bI(x))dw ze++;
qi(qP ze>=0&&!bV[qP ze].bI(x))qP ze--;}if(q<2)zl I m=cc[n0-1],D=0,hS[Q][Q];
for(zJ<q;i++){bD za=gv zj(gv>(~U(0))/(l za+1))zl gv*=l za+1;
for(zK<i;j++)hS zT=D,D+=(l za+1)*(l zk+1);
for(I k:p)for(I y zh y<l za;y++)if(bM[ak.a zw][a za zr])cP[ak.a zw]za=y+1;}Z ll e5=1LL<<60;
if(ll(D)*(m+1)>1300000||m>12||ll(n0+1)*D>4500000)zl I qS[Q],qJ zh
for(zJ<q;i++)qS za=qJ,qJ+=l za+1;qa<ll>d((m+1)*D),f((m+1)*D),ar(m*qJ*q),mu(ar zt);
ll gD zV;qd cb=[&](I b,zp,I s,I j){F((b*qJ+qS za+s)*q+j);};
qd cU=[&](I k,zp,I s,I j,I t){I y=a za[s];qd&x=V zr;
qg fail=cP zr zk>t||max({s+t,dw zr,first[cc zw]})>min({s+t+n0-l za-l zk,qP zr,k});
F 4000000000LL*fail+ll(o za[s]+qy zw+(q-1)*o zk zA)*x.p+ll(bH zw)*x.o;}zf(I b zh b<m;b++){
I v=az[b];I gp=bH[v]-bH[v+1],go=qy[v+1]-qy[v]zf(zJ<q;i++){ll x zP(I z=1;z<=l za;z++){
qd&u=V[a za[z-1]];x+=ll(gp)*u.o-ll(go)*u.p zf(zK<q;j++)if(i!=j)ar[cb(b,i,z,j)]=-x;}}}I bp=m?20:0;
for(I it zh it<=bp;it++){fill(d zz d zE,e5);fill(f zz f zE,e5);fill(mu zz mu zE,e5);
for(zi 1;i<q;i++)for(zK<i;j++){I w=l zk+1,h=hS zT;d[h+D*m+l za*w+l zk]=f[h]zh
for(I b=m;b>=0;b--)for(I s=l za;s>=0;s--)for(zB l zk;t>=0;t--){I r=h+D*b+s*w+t,k=az[b];ll&v=d[r];
if(b<m)v=d[r+D]+ar[cb(b,i,s,j)]+ar[cb(b,j,t,i)]zj(s<l za)v zq(v,d[r+w]+cU(k,i,s,j,t));
if(t<l zk)v zq(v,d[r+1]+cU(k,j,t,i,s));}
if(it<bp)for(I b zh b<m;b++)for(I s zh s<=l za;s++)for(I t zh t<=l zk;t++){
I r=h+D*b+s*w+t,k=az[b],u=cb(b,i,s,j),v=cb(b,j,t,i)zj(s<l za)f[r+w]zq(f[r+w],f[r]+cU(k,i,s,j,t));
if(t<l zk)f[r+1]zq(f[r+1],f[r]+cU(k,j,t,i,s));ll z=f[r]+ar zC+ar[v];f[r+D]zq(f[r+D],z);z+=d[r+D]-d[h];
mu zC zq(mu zC,z);mu[v]zq(mu[v],z);}if(zn>=qq)zl}for(I b=m-1;b>=0;b--){I cN=az[b]+1;
qa<ll>u(qJ),cg((q+1)*(cN+1),e5),gC(cg)zf(zJ<q;i++)for(I s zh s<=l za;s++){
for(zK<q;j++)if(j!=i)u[qS za+s]-=ar[cb(b,i,s,j)];}I W=cN+1;cg[0]=gC[q*W]zh
for(z1 q;k++)for(I y zh y<=cN;y++){I a=k*W+y,z=(q-k)*W+y zj(cg[a]!=e5)for(I s zh s<=min(l zw,cN-y);s++)
cg[a+W+s]zq(cg[a+W+s],cg[a]+u[qS zw+s])zj(gC[z]!=e5)for(I s zh s<=min(l[q-1-k],cN-y);s++)
gC[z-W+s]zq(gC[z-W+s],gC[z]+u[qS[q-1-k]+s]);}gD[b]=gD[b+1]+cg[q*W+cN]zj(it==bp)Y;
for(zJ<q;i++)for(I s zh s<=l za;s++){ll h=e5;
for(I v zh v+s<=cN;v++)if(cg[i*W+v]!=e5&&gC[(i+1)*W+cN-s-v]!=e5)
h zq(h,cg[i*W+v]+gC[(i+1)*W+cN-s-v])zj(h==e5)Y;ll gK=h+u[qS za+s]-cg[q*W+cN];
for(zK<q;j++)if(i!=j)gK+=mu[cb(b,i,s,j)]zf(zK<q;j++)if(i!=j){
I k=cb(b,i,s,j);ll z=(gK/q-mu zw)/(m+1);ar zw+=z zj(abs(ar zw)>(1LL<<45))zl}}}}
qa<ll>().swap(f);qa<ll>().swap(d);qa<ll>h1((n0+1)*D)zf(zi 1;i<q;i++)for(zK<i;j++){
I w=l zk+1,h=hS zT zf(I k=n0-1;k>=0;k--){I b=cc zw,ii=az[b]==k&&b<m;
for(I s=l za;s>=0;s--)for(zB l zk;t>=0;t--){I r=h+D*k+s*w+t;qd get=[&](I x,I y){
F h1[D*(k+1)+h+x*w+y]+(ii?ar[cb(b,i,x,j)]+ar[cb(b,j,y,i)]:0LL);};ll z=get(s,t);
if(k==s+t+n0-l za-l zk)z+=4000000000000LL;
if(s<l za&&bV zw.bI(a za[s])&&cP[a za[s]]zk<=t)z zq(z,get(s+1,t)+cU(k,i,s,j,t));
if(t<l zk&&bV zw.bI(a zk zA)&&cP[a zk zA]za<=s)z zq(z,get(s,t+1)+cU(k,j,t,i,s));h1[r]=z;}}
if(zn>=qq)zl}qj bK{ll aK;U key;I qK,aN;};qa<bK>bO={{0,0,0,-1}};
I ht zq(n0+2,19);zG index(1<<ht);qa<pair<ll,I>>cx={{0,0}};I d7 zh qi(!cx zF){
pop_heap(cx zz cx zE);qd[f,g]=cx.back zs cx.pop_back()zj(bO[g].qK<0)Y;
bO[g].qK=~bO[g].qK zj(!(++d7&255)&&zn>=qq)zl bK ql=bO[g];I x[Q],k=0,hp zh
for(zJ<q;i++)x za=ql.key/bD za%(l za+1),k+=x za,hp+=o za[x za]zj(k==n0){res=ak;
qi(k)res.a[p[--k]]=~bO[g].qK,g=bO[g].aN;zy}for(zJ<q;i++)if(x za<l za){
I y=a za[x za]zj(!bV zw.bI(y))Y;qg ok=qn zf(zK<q;j++)if(x zk<cP zr zk)ok=X;
if(!ok)Y;U key=ql.key+bD za;I h=(key*0xd15503cb18acdeb7ULL)>>(64-ht);
qi(index[h]&&bO[index[h]].key!=key)h=(h+1)&((1<<ht)-1);
ll d6=ql.aK+ll(hp+qy zw)*zM p+ll(bH zw)*zM o zj(!index[h]){if(bO zt>=200000){zl}
index[h]=bO.qr zs bO.qc({1LL<<60,key,0,0});}I id=index[h];qd&u=bO[id]zj(u.qK<0||u.aK<=d6)Y;
u={d6,key,y,g};I z0=k+1==n0?m:cc[k+1],h0=D*(k+1);ll hk=d6*(q-1)+gD[z0]zg x za;
for(I z=1;z<q;z++)for(zK<z;j++)hk+=h1[h0+hS[z]zk+x[z]*(l zk+1)+x zk];--x za;
if(cx zt>=450000)zl cx.emplace_back(-hk,id);push_heap(cx zz cx zE);}}zl}
ll as,ek;I hq,fh;qg ik(Z zG&p,J qq){I m=p zt zj(m<=1)zy
I qB zN qy zN bH zN lo zN hi zm;bz all zf zL qB[ak zQ]=i;
for(zp:p)all.set(ak zQ);U qH=0,random=37499816439ULL zf(zK<m zY){
zu ak.a[p zk],l=zd l,r=z3;bb ze={};
for(zZ)if(all.bI(y))bb ze.set(y);qu l zx(l,qB zr+1);
for(I y:zd suc)if(!all.bI(y))r zq(r,qB zr-1);
lo ze=l;hi ze=r zf(I t zh t<m zg t)if(l<=p zA&&p zA<=r)bV zA.set(x);
random^=random<<13;random^=random>>7;random^=random<<17;bJ ze=random;qH^=random;}I o=0,w zh
for zL if(!all.bI(ak zQ))w+=V[ak zQ].p zf(zi 1,t zh i zc i){zu ak zQ;
if(all.bI(x)){qy zA=o;bH[t++]=w;}qu o+=zd o,w-=zd p;}au q zj(hs(p,qy,bH,qq,q))goto fx;{
bz iM zV zf(I z:p){I y=ak.a[z]zf(I h:p){zu ak.a[h];
if(y==x||hi ze>hi zr||bM z2||bM zr ze)Y;qg ok=qn;
for(I a:zM suc)if(all.bI(a)&&!aH ze[a]&&lo[a]<=hi ze){ok=X;qk;}if(!ok)Y;
I a=zM o-zd o,b=zd p-zM p;ll d=ll(zM o)*zd p-ll(zd o)*zM p zj(a<0||b<0){if(d<=0||m>96)Y;
for(zB 1;t<=n&&d>=0 zg t)if(t!=x&&t!=y){I gc=all.bI(t)?lo zA:qB zA,bR=all.bI(t)?hi zA:qB zA;
if(bR>max(lo ze,lo zr)&&gc<hi ze)
d+=min(0LL,ll(a)*V zA.p+ll(b)*V zA.o);}}if(d>0||(d==0&&x<y))iM zr.set(x);}if(zn>=qq)zl}
qj fL{bz al;U h;I bm;ll val;};qa<fL>a,b;qa<qv>trace;
qO I dH[1<<17];I qs zm;a.assign(1,fL{all,qH,0,0});trace.clear()zf(I t zh t<m zg t){
qs zA=trace zt zj(qs zA>12000000)zl qV(dH,0,qD dH);b.clear zs
for(zK<(I)a zt zY){if(!(++as&63)&&zn>=qq)zl qd&u=a zk;bz aL;
for(I z zh z<8 zg z){U f=u.al.a[z]&bV zA.a[z];qi(f){I y=z*64+qo(f);f&=f-1;
if(!u.al.aM(bb zr))aL.set(y);}}for(I z zh z<8 zg z){U f=aL.a[z];qi(f){
I y=z*64+qo(f);f&=f-1 zj(aL.aM(iM zr))Y zg ek;
ll qh=u.val+ll(u.bm+qy zA)*zM p+ll(bH zA)*zM o;bz al=u.al;al.gj(y);U h=u.h^bJ zr;
I id=h&131071;qi(dH[id]){qd&v=b[dH[id]-1]zj(h==v.h&&!memcmp(&v.al,&al,qD al))qk;
id=(id+1)&131071;}if(!dH[id]){if(b zt==65536)zl b.qc({al,h,u.bm+zM o,1LL<<61});
dH[id]=b.qr zs trace.qc(0);}I k=dH[id]-1 zj(qh<b zw.val)b zw.val=qh,trace[qs zA+k]=(j<<9)|y;}}}
if(b zF)zl a.swap(b);}q=ak;
for(zi m-1,k zh i>=0;--i){qv h=trace[qs za+k];q.a[p za]=h&511;k=h>>9;}}fx:
q.qR zs I be zV zf zL{zu q zQ zj(x<1||x>n||be ze||zd l>i||z3<i)zl
for(zZ)if(!be zr)zl be ze=1;}if(q.c<ak.c){ql=q;qN zs}zy}
qt fB(J qq){qa<qa<I>>ba(1)zf zL ba[0].qc(i);
qi(!ba zF&&zn<qq){qd p=qM(ba.back());ba.pop_back zs I m=p zt,a=0,b=0,af zh
for(zJ<m zO){I lo=n,hi zP(zo i;j<m zY){qd&v=V[ak.a[p zk]];lo zq(lo,v.l);hi zx(hi,v.r);
if(i&&lo<=p zI)qk zj(j+1<m&&hi>=p[j+1])Y;I d zq(j+1-i,m-j-1+i)zj(d>af)af=d,a=i,b=j+1;}}if(af){
ba.emplace_back(p.qp()+a,p.qp()+b);p.erase(p.qp()+a,p.qp()+b);ba.qc(qM(p));}qu{
++hq zf(zK<m zY)bV zk={};fh+=ik(p,qq);}}}}qb hZ{I cu zh qg aT(I x,I y){
F z3<zM l||(aH ze&bM zr).any zs}qt fB(){for zR{
cu+=erase_if(zd suc,[&](I y){F aT(x,y);});erase_if(zd aV,[&](I y){F aT(y,x);});}}}
qb SP{
qj bE{I O,P;zG v;};
I ir,iA,eR;
qg qy(Z bE&a,Z bE&b){F ll(a.P)*b.O>ll(b.P)*a.O;}
qa<qa<I>>bW(bitset<N>al,qg gg){
qa<qa<I>>z;
qi(al.any()){
size_t x=al._Find_first zs al.qE(x);z.emplace_back(1,x);qd&v=z.back zs
for(size_t i zh i<v zt zO){
I u=v za;qd qw=bM zC|aH zC;qw=(gg?qw:~qw)&al;al^=qw;
for(size_t y=qw._Find_first zs y<N;y=qw._Find_next(y))v.qc(y);
}
}
F z;
}
qg aW(Z zG&eG,qa<bE>&out,J qq){
if(zn>=qq)zl
++eR zj(eG zt==1){zu eG[0];out.qc({zd o,zd p,{x}});zy}
bitset<N>qw zf(I x:eG)qw.set(x);
qd z=bW(qw,qn);qg b3=z zt>1;
if(!b3){
z=bW(qw,X)zj(z zt==1)zl
sort(z zz z zE,[](Z zG&a,Z zG&b){F aH[a.front()][b.front()];})zg iA;
}qu++ir;
for(Z qd&v:z){
qa<bE>p zj(!aW(v,p,qq))zl
for(qd&j:p){
out.qc(qM(j));
qi(!b3&&out zt>=2&&qy(out.back(),out[out zt-2])){
bE b=qM(out.back());out.pop_back zs qd&a=out.back zs
a.O+=b.O;a.P+=b.P;a.v.insert(a.v zE,b.v zz b.v zE);
}
}
}
if(b3)stable_sort(out zz out zE,qy);
zy
}
qg im(au&q,J qq){
for zR if(zd l>1+(I)bM ze.qf()||z3<n-(I)aH ze.qf())zl
zG z(n);iota(z zz z zE,1);qa<bE>en;
if(!aW(z,en,qq))zl
I p=0,at zV zf(Z qd&b:en)for(I x:b.v){at ze=++p;q.a[p]=x;}
if(p!=n)zl
for zR{if(at ze<zd l||at ze>z3)F X zf(I y:zd suc)if(at ze>=at zr)zl}
q.qR zs zy
}
qt df(){if(n<20)F;au z zj(im(z,zn+.014)&&z.c<=B){ql=z;qN zs}}
}

I main(){read zs ak.c=1LL<<62;construct(0.)zj(n>1){for(zJ<65536 zO)gr za=log((i+.5)/65536.);
for(zJ<8&&(!ah||i<2)zO)construct(eY()*.25)zj(!ah)SP::df()zj(!ah){dh::fe zs construct(0.,qn);
if(!ah){ql=ak;fY(bG*.8);}if(!ah)gW::aD(bG*.81)zj(!ah)hY::fB(bG*.26);
if(!ah)hV::find(bG*.68);}ql=ak;qE()zj(!ah)ee(zn,bG,qn);
if(ah&&zn+.002<bG){hZ::fB zs ql=af;qE zs ho(Q+n*85000.);J fr=.09;
eF zs J a9=zn;ee(a9,a9+(bG-a9)*fr,X);fc(bG);}}qd&res=ah?af:ak;

for zL printf("%d%c",res zQ," \n"[i==n]);}
