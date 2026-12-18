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
#define qc auto
#define qd push_back
#define qe inline
#define qf count
#define qg bool
#define qh value
#define qi break
#define qj while
#define qk struct
#define ql end
#define qm cur
#define qn next
#define qo __builtin_ctzll
#define qp start
#define qq true
#define qr unsigned
#define qs begin
#define qt void
#define qu size
#define qv constexpr
#define qw else
#define qx mask
#define qy before
#define qz include
#define qA span
#define qB nth_element
#define qC rank
#define qD release
#define qE sizeof
#define qF reset
#define qG prev
#define qH weak
#define qI hash
#define qJ second
#define qK last
#define qL memcpy
#define qM move
#define qN retain
#define qO using
#define qP high
#define qQ assess
#define qR base
#define qS clamp
#define qT left
#define qU memset
#define za [i]
#define zb <=n;++
#define zc V[x].
#define zd ;for
#define ze [x]
#define zf ;++
#define zg =0;
#define zh I i=
#define zi [j]
#define zj ;if
#define zk [N],
#define zl [N]
#define zm cpu()
#define zn F X;
#define zo I j=
#define zp I i
#define zq =min
#define zr ();
#define zs [y]
#define zt qm.a
#define zu I x=
#define zv .qu()
#define zw =max
#define zx [k]
#define zy [t]
#define zz .qs(),
#define zA [u]
#define zB .000002*
#define zC I t=
#define zD F qq;
#define zE .ql()
#define zF .empty()
#define zG ab::
#define zH qa<I>
#define zI [b]
#define zJ =0,
#define zK (zh 1;i zb i)
#define zL zp zg i
#define zM I j zg j
#define zN V zs.
#define zO (zC 1;t zb t)
#define zP za zi
#define zQ =0 zd
#define zR zf i
#define zS (zu 1;x zb x)
#define zT .a za
#define zU zf j
#define zV (zo 1;j zb j)
#define zW zl={}
#define zX V za.
#define zY [zt za]
#define zZ zm>=ql
#define z1 I y:zc aT
#define z2 ze zs
#line 16 "PermutedBands-short.cpp"
qO qb std;qO ll=long long;qv I N=508;J bK=4.52;
qe J zm{F clock()*(1./CLOCKS_PER_SEC);}qb g3{char ev[1<<16];zu 0,y zg
qe I qn(){if(x>=y){x zg y=(I)fread(ev,1,qE ev,stdin)zj(!y)F 0;}F ev[x++];}
ll read(qg f=X){I c=qn zr qj(c<=32&&c)c=qn zr ll a zg qj(c>='0'&&c<='9'){a=a*10+c-'0';c=qn zr}
if(f){I k=1000;a*=k zj(c=='.'){c=qn zr qj(c>='0'&&c<='9'){k/=10;a+=k*(c-'0');c=qn zr}}}F a;}}
uint64_t dp=14536031621304249141ULL;qe uint32_t dJ(){dp^=dp<<7;dp^=dp>>9;F(uint32_t)dp;}
qe I aF(I n){F I((uint64_t(dJ())*n)>>32);}qe J e9(){F(dJ()+.5)*0x1p-32;}
qk ba{I g,e;};qe ba operator+(ba a,ba b){F{a.g+b.g,a.e+b.e};}
qe ba operator-(ba a,ba b){F{a.g-b.g,a.e-b.e};}qk eh{I l,r,o,p;zH aT,suc;};
I n,m;ll B,dq;J bF;eh V zl;I Q;ba E zl zl;I bU zk nt;bitset<N>ci zk aI zl;I dl zl;
qk ap{I a zW;ll c zg I g zJ e zg qt qQ(){c=dq;g=Q;e zg ll o zQ zK{
zu a za;c+=o*zc p;o+=zc o;ba s=E[a[i-1]]ze;g+=s.g;e+=s.e;}}
J qh()Z{F(g==0&&n>1?-60.:log((J)max(g,1)))-c*bF-zB e;}}qm,af,ak;
J ae=-1e60;qg ah=X;qt read(){qO g3::read;n=read zr ll L=read zr B=read zr bF=1./B;
for zK{Q+=read(1);eh&h=V za;h.o=read zr h.p=read zr dq+=L*h.p+read()*h.o;}
for zK for zV E zP.g=read(1);
for zK for zV E zP.e=read(1);m=read zr
for(zh 1;i<=m zR){I u=read(),v=read zr V zA.suc.qd(v);V[v].aT.qd(u);}I cnt zl;
for zK{zX l=read zr zX r=read()zj(!(cnt za=(I)zX aT zv))bU[nt++]=i;}for(zL<n zR){
zu bU za;zc l zw(zc l,1+(I)ci ze.qf());
for(I y:zc suc){zN l zw(zN l,zc l+1);ci zs|=ci ze;ci zs ze=qq zj(!--cnt zs)bU[nt++]=y;}}
for(zh n-1;i>=0;--i){zu bU za;zc r zq(zc r,n-(I)aI ze.qf());
for(z1){zN r zq(zN r,zc r-1);aI zs|=aI ze;aI zs ze=qq;}++dl[zc r];}}qt qN(){
if(qm.c<ak.c)ak=qm zj(qm.c<=B){J v=qm.qh()zj(v>ae){ah=qq;af=qm;ae=v;}}}
qb dr{qk gV{I u,dI;ll eF;};qk Cut{qa<gV>dt[N+2];I eM[N+2],c4[N+2],q[N+2];
static qv I S zJ T=N;qt c6(I x,I y,ll av){
dt ze.qd({y,I(dt zs zv),av});dt zs.qd({x,I(dt ze zv)-1,0});}qg bfs(){
qU(eM,0,qE eM);eM[0]=1;q[0]zg I h zJ t=1;qj(h<t){zu q[h++];
for(qc&a:dt ze)if(a.eF>0&&!eM[a.u])eM[a.u]=eM ze+1,q[t++]=a.u;}F eM[T];}ll push(I x,ll av){
if(x==T)F av zd(I&k=c4 ze;k<(I)dt ze zv zf k){gV&a=dt ze zx zj(a.eF>0&&eM[a.u]==eM ze+1){
ll z=push(a.u,min(av,a.eF))zj(z>0){a.eF-=z;dt[a.u][a.dI].eF+=z;F z;}}}eM ze zg F 0;}qt eZ(){
qj(bfs()){qU(c4,0,qE c4);qj(push(S,1LL<<60)>0){}}}};Cut fW;I bQ zk cO;J pr zl;
qt e5(Z zH&s){ll O zJ P=0 zf cO;
for(I x:s)O+=zc o,P+=zc p,bQ ze=cO,fW.dt ze.clear()zj(s zv>1){
fW.dt[0].clear zr fW.dt zl.clear()zd(I x:s){ll z=zc p*O-zc o*P;
if(z>0)fW.c6(0,x,z);qw if(z<0)fW.c6(x,N,-z)zd(z1)if(bQ zs==cO)fW.c6(x,y,1LL<<58);}
fW.eZ zr zH a,b zd(I x:s)(fW.eM ze?a:b).qd(x);
if(!a zF&&!b zF){e5(a);e5(b);F;}}J f=5.*P/(O+5.*P)zd(I x:s)pr ze=f;}
qt fl(){zH all(n);iota(all zz all zE,1);e5(all);}}qg iF(I l,I r,J ql){
I k=r-l+1 zj(k<2||k>20)zn I id zW,pr[21]={},ok[21]={};I a[21];
for(zL<k zR){zu zt[l+i];a za=x;id ze=1<<i;}for(zL<k zR){
zu a za zd(z1)pr za|=id zs zd(zM<k zU)if(l+j>=zc l&&l+j<=zc r)ok zi|=1<<i;}
Z I L=1<<k;qv ll fV=1LL<<61;static ll f[1<<20];static I fy[1<<20];static qr char cl[1<<20];
fill(f+1,f+L,fV);f[0]zg fy[0]zQ(I s zg s<L-1 zf s)if(f[s]!=fV){if((s&8191)==0&&zm>ql)zn
I v=ok[__builtin_popcount(s)]&~s;qj(v){zo __builtin_ctz(v);v&=v-1 zj(pr zi&~s)Y;
zC s|(1<<j);eh&h=V[a zi];ll g=f[s]+ll(fy[s])*h.p zj(g<f zy){f zy=g;fy zy=fy[s]+h.o;cl zy=j;}}}
if(f[L-1]==fV)zn I z=L-1 zd(zh r;i>=l;--i){zo cl[z];z^=1<<j;zt za=a zi;}zD}
qt f2(J ql){I gD zJ l=1 zd(zh 1;i<=n&&zm<ql zR){gD zw(gD,V zY.r);
if(gD==i){iF(l,i,ql);l=i+1;}}qm.qQ zr qN zr}qb bI{qO Bits=bitset<N>;qO U=uint64_t;
qk Lot{U free[8]{},aJ zg I qn zk qG zk qP zJ aU zJ qC zg qt open(){qn[0]=1 zd zO{
qn zy=t+1;qG zy=t-1;I q=t>>6;free[q]|=U(1)<<(t&63);aJ|=U(1)<<q;}qG[n+1]=n;}qt put(I x){
I q=x>>6;U az=free[q]&(~U(0)<<(x&63))zj(!az){U qx=aJ&(~U(0)<<(q+1))zj(!qx){qP=n+1;F;}
q=qo(qx);az=free[q];}zo q*64+qo(az);free[q]^=az&-az zj(!free[q])aJ^=U(1)<<q;
qP zw(qP,j)zj(j<=aU){--qC zj(j==aU)aU=qG zi;}qn[qG zi]=qn zi;qG[qn zi]=qG zi;}
I qp(I d){if(d<=0)F 1;qj(qC<d)++qC,aU=qn[aU];qj(qC>d)--qC,aU=qG[aU];
F aU+1;}};Bits bx(Z I*eK,I k){if(k<1||k>n)F{};I l=1,r=n+1-k;Bits hw,aT,dm;
for(zL<k zR){zu eK za zj(hw ze||aT ze)F{};l zw(l,zc l-i);r zq(r,zc r-i)zj(l>r)F{};
hw.set(x);aT|=ci ze;dm|=aI ze;}aT&=~hw;dm&=~hw zj((aT&dm).any())F{};I bi zl{},link zl{};
for zK if(!hw za){if(aT za)l zw(l,zX l+1)zj(dm za)r zq(r,zX r-k);I d=aT za?1:zX r;
link za=bi[d];bi[d]=i;}if(l>r)F{};Lot p;p.open zr I m zJ delta zl{}zd(I b=1;b zb b){
for(zo bi zI;j;j=link zi){p.put(dm zi?n+1:V zi.l)zf m;}I h=b-k+1 zj(!m||p.qP<h)Y;
#line 77 "PermutedBands-short.cpp"
int lo=p.start(h-m),hi=min(b+1,p.high);assert(lo>=1&&lo<=hi);++delta[lo];--delta[hi+1];}Bits ans;
for(zC 1,v zg t<=r zf t){v+=delta zy zj(!v&&t>=l)ans.set(t);}F ans;}}qb g0{qv I K=20;
qO U=qr;I qT zk right zk cL zl zk cU zl[K],eS zl[K],aA zk cQ zl;
ll au,ep,h9;I width;qg fJ(J ql){for zK{if(!(i&31)&&zm>ql)zn
qc bx=bI::bx(&i,1)zj(bx.none())zn I a=1,b=n;qj(!bx[a])++a;
qj(!bx zI)--b;qT za=a;right za=b;}fill(dl,dl+n+1,0)zd zK{
zX l=qT za;zX r=right za zf dl[right za];}zD}ll dQ[K][2][1024];
qe ll at(I s,I c,I j){F cL[cU[s][c]][cU[s]zi];}qg aR(J ql){width zg
I id zW,qR zW,used zg fill(aA,aA+n+1,0);fill(cQ,cQ+n+1,0)zd zO{
for zS if(zc l==t){I h=__builtin_ctz(~U(used))zj(h==K){width=K+1;zn}
width zw(width,h+1);id ze=h;used|=1<<h zd(zo t;j<=zc r zU)cU zi[h]=x;cQ[zc r]|=1<<h;}
aA zy=used;used^=cQ zy;}if(zm>ql||!width)zn ll lower=dq zd zK for(zo 1;j<i zU){
I u=zX o*V zi.p,v=V zi.o*zX p;I af=(aI zP||zX r<=V zi.l)?u:(aI zi za||V zi.r<=zX l)?v:min(u,v);
lower+=af;cL zP zw(0,u-af);cL zi za zw(0,v-af);}if(lower>B)zn
Z I qu=1<<width,az=width/2,lo=1<<az,hi=qu>>az;I cr[K+1]={},bf zJ de zg
zH key(qu)zd(zM<qu zU)key zi=cr[__builtin_popcount(j)]++zd zO{
de+=__builtin_popcount(cQ zy);qR zy=bf;bf+=cr[t-de];}if(zm>ql)zn
qv ll fV=1LL<<61;qa<qr char>dA(bf);
qa<ll>as[]={qa<ll>(qu,fV),qa<ll>(qu,fV)};zH aJ[2];
as[0][0]=lower;aJ[0].qd(0)zd zO{if(zm>ql)zn
I a=(t-1)&1,b=1-a;aJ zI.clear zr ll constant[K]zd(I h zg h<width zf h)if(aA zy>>h&1){zu cU zy[h],q zg
for(z1)if(zN r>=t)q|=1<<id zs;eS zy[h]=q;ll z zQ zV if(V zi.r>=t)z+=cL ze zi;
constant[h]=z zd(zo 1;j<lo zU)dQ[h][0]zi=dQ[h][0][j&(j-1)]+at(t,h,__builtin_ctz(j));
for(zo 1;j<hi zU)dQ[h][1]zi=dQ[h][1][j&(j-1)]+at(t,h,az+__builtin_ctz(j));}for(I s:aJ[a]){
if(!(++au&8191)&&zm>ql)zn ll qh=as[a][s];as[a][s]=fV;
I ag=aA zy&~s,cI=ag&cQ zy zj(cI){if(cI&(cI-1))Y;ag=cI;}qj(ag){
I h=__builtin_ctz(ag);ag&=ag-1 zj(eS zy[h]&~s)Y;I qn=(s|(1<<h))&~cQ zy zf ep;
ll v=qh+constant[h]-dQ[h][0][s&(lo-1)]-dQ[h][1][s>>az]zj(v>B){++h9;Y;}if(v>=as zI[qn])Y;
if(as zI[qn]==fV)aJ zI.qd(qn);as zI[qn]=v;dA[qR zy+key[qn]]=h;}}
if(aJ zI zF)zn}ap q=qm;I s zQ(zh n;i;--i){I h=dA[qR za+key[s]];
q zT=cU za[h];s=(s|cQ za)^(1<<h);}q.qQ()zj(s||q.c!=as[n&1][0]||q.c>B)zn I qC zW;
for zK{zu q zT zj(!x||x>n||qC ze||zc l>i||zc r<i)zn
for(z1)if(!qC zs)zn qC ze=i;}qm=q;qN zr zD}qt aC(J ql){
if(!fJ(ql))F;qm=ak;f2(ql)zj(!ah)aR(ql);}}J a2 zl;
qt construct(J cs,qg iso=X){I cnt zk rem zW;J hX zl;ll O zk P zl zd(zh n-1;i>=0;--i){
zu bU za;O ze=zc o;P ze=zc p;cnt ze=zc aT.qu zr qc&s=zc suc;
if(s zv>1)sort(s zz s zE,[&](zp,I j){F O za*P zi<O zi*P za;});
for(I y:s)if(zN aT zv==1&&O ze*P zs>O zs*P ze){O ze+=O zs;P ze+=P zs;}
a2 ze=hX ze=5.*P ze/(O ze+5.*P ze)+cs*(e9()-.5)zj(iso)hX ze=dr::pr ze+cs*(e9()-.5);rem ze=dl ze;}
for zO{I aw=t,q zg qj(aw<n&&(q+=rem[aw])<aw-t+1)++aw;J key=-1.e80;I x zg
for zV if(!cnt zi&&V zi.l<=t&&V zi.r<=aw&&hX zi>key){x=j;key=hX zi;}
#line 118 "PermutedBands-short.cpp"
assert(x);cur.a[t]=x;cnt[x]=-1;--rem[V[x].r];for(int y:V[x].suc)--cnt[y];}cur.assess(); retain();}
I ix zk po zk pp zk bq zk a3 zl;I sl zk sr zl;ba cF zl;I f3 zl;qe I le(I x){
I v=bq ze zj(v)F v;v=zc l zd(z1)v zw(v,ix zs+1);F bq ze=v;}qe I ri(I x){
I v=a3 ze zj(v)F v;v=zc r zd(I y:zc suc)v zq(v,ix zs-1);F a3 ze=v;}
qe qt bt(I l,I r,qg qF=X){I*a=zt zd(zh l;i<=r zR){
zu a za;eh&h=V ze;ix ze=i;po za=po[i-1]+h.o;pp za=pp[i-1]+h.p;sl za=i-h.l;sr za=h.r-i;cF[i-1]=E[a[i-1]]ze;
if(!qF){for(I u:h.aT)a3 zA zQ(I u:h.suc)bq zA zg}}cF[r]=E[a[r]][a[r+1]];}qt qF(){
qU(bq,0,qE bq);qU(a3,0,qE a3);bt(1,n,qq);}
qe qg shift(I b,I c,I d){if(!d)zD I*z=d>0?sr:sl;I h=abs(d);
for(zo b+1;j<=c zU)if(z zi<h)zn zD}qe qg iR(I a,I b,I d){
if(b==a+1)F ri(zt zI)>=d zd(zh b;i>a;--i){if(sr za<d-b)zn
for(I j:V zY.suc)if(ix zi>b&&ix zi<=d)zn}zD}qe qg dI(I a,I c,I d){
if(c+1==d)F le(zt[d])<=a+1 zd(zh c+1;i<=d zR){if(sl za<c-a)zn
for(I j:V zY.aT)if(ix zi>a&&ix zi<=c)zn}zD}qk cw{I a,b,c,d;ll dc;ba dx;
qe qg ok()Z{if(b==c){if(b-a<=d-c)F iR(a,b,d)&&shift(c,d,a-b);F dI(a,c,d)&&shift(a,b,d-c);}
F iR(a,b,d)&&dI(a,c,d)&&shift(b,c,d-c-(b-a));}qe qt gr(){I*p=zt zj(b==c){
dx=E[p[a]][p[b+1]]+E[p zI][p[d+1]]+E[p[d]][p[a+1]]-cF[a]-cF zI-cF[d];
dc=ll(po[d]-po zI)*(pp zI-pp[a])-ll(po zI-po[a])*(pp[d]-pp zI);}qw{
dx=E[p[a]][p[c+1]]+E[p[d]][p[b+1]]+E[p[c]][p[a+1]]+E[p zI][p[d+1]]-cF[a]-cF zI-cF[c]-cF[d];
dc=ll(po[d]-po zI)*(pp zI-pp[a])-ll(po zI-po[a])*(pp[d]-pp zI)
+ll(po[d]-po[c])*(pp[c]-pp zI)-ll(po[c]-po zI)*(pp[d]-pp[c]);}}qe qt apply(){I*p=zt;zu b-a,y=c-b,z=d-c;
if(!y){if(x<=z){qL(f3,p+a+1,x*4);memmove(p+a+1,p+b+1,z*4);qL(p+a+z+1,f3,x*4);}
qw{qL(f3,p+b+1,z*4);memmove(p+a+z+1,p+a+1,x*4);qL(p+a+1,f3,z*4);}}qw if(x==z){
for(zh 1;i<=x zR)swap(p[a+i],p[c+i]);}qw{
qL(f3,p+a+1,x*4);qL(f3+x,p+c+1,z*4);memmove(p+a+z+1,p+b+1,y*4);
qL(p+a+1,f3+x,z*4);qL(p+c+z-x+1,f3,x*4);}qm.g+=dx.g;qm.e+=dx.e;qm.c+=dc zj(y&&x==z){
I u=po zI,v=pp zI;bt(a+1,b);u=po zI-u;v=pp zI-v zd(I k=b+1;k<=c zf k){po zx+=u;pp zx+=v;}bt(c+1,d);
}qw bt(a+1,d);}};J aa=1;I fK zk gR zl zl;qt hr(J an){J s zJ s2 zg I qf zg
for zK{qc h=[&](I j){F E zP.g-an*zB E zP.e;};I t zg
for zV if(i!=j&&!ci zP&&zX l+1<=V zi.r&&V zi.l<=zX r+1){
if(aI zP&&(aI za&ci zi).any())Y;gR za[t++]=j;s+=h(j);s2+=h(j)*h(j)zf qf;}
sort(gR za,gR za+t,[&](I x,I y){F h(x)>h(y);});fK za=t;}
if(qf)aa zw(50.,sqrt(max(0.,s2/qf-(s/qf)*(s/qf))));}qe I cP(I h){zC dJ()&7;
if(t<2)F h zj(t<5)F min(h,12)zj(t==5)F min(h,4);F 1+aF(h);}
qe I length(){F 1+__builtin_ctz((dJ()&0x3fff)|0x4000);}qe qg fH(cw&u,I fs){
zh 1+aF(n),x=zt za zj(fs<4){qg ia=dJ()&1;I h=ia?ri(x)-i:i-le(x)zj(h<1)zn
zo 1+aF(cP(h))zj(ia){u.a=i-1;u.b=u.c=i;u.d=i+j;}qw{u.a=i-j-1;u.b=u.c=i-1;u.d=i;}if(fs>=2&&j>1){
if(ia)u.c=u.d-1;qw u.b=u.a+1;}}qw if(fs<8){if(i==n)zn zo i+1+aF(cP(n-i));u.a=i-1;u.d=j;
if(fs<6){if(dJ()&1)u.c=u.b zq(i+length()-1,j-1);qw u.b=u.c zw(i,j-length());}qw{
I l=length(),r=(dJ()&1)?l:length()zj(l+r>j-i+1)zn u.b=u.a+l;u.c=u.d-r;}}qw{
I k=fK ze zj(!k)zn I v=gR ze[aF(min(k,8+aF(48)))];zo ix[v]zj(i+1==j)zn
zC length()zj(i+1<j){if(dJ()&1){u.a=i;u.b=u.c=j-1;u.d zq(n,j+t-1);}qw{u.a zw(0,i-t);u.b=u.c=i;u.d=j-1;}}qw{
u.a=j-1;u.d=i;u.b=u.c=(dJ()&1)?min(i-1,j+t-1):max(j,i-t);}}zD}ll hP zJ hq zJ cx zg
J gw[65536];qt ej(J qp,J bw,qg as){if(!(bw>qp))F;
J dC=as?2.5e8:aa*.65;J e8=as?4e4:aa*.038 zd(I hb zg zf hb){
J f=(zm-qp)/(bw-qp)zj(!(f<1.))qi;J T=dC*pow(e8/dC,f)zd(I k zg k<4096 zf k){
cw v zf hP zj(!fH(v,aF(as?8:12))||!v.ok())Y zf hq;v.gr()zj(!as&&qm.c+v.dc>B)Y;
J ey=as?-J(v.dc):v.dx.g-max(qm.g,1000)*(zB v.dx.e+v.dc*bF);
if(ey<0&&ey<T*gw[dJ()&65535])Y;v.apply()zf cx;qN()zj(as&&ah)F;}}}
alignas(64)I W zl zk oldW zl;J an;qb g5{I lo zk hi zk k0 zk delta zl zl;ll y0 zl zl;qt load(){
for(zu 1;x<=n;x++){I a zJ b zg ll z zQ(zh 1;i<=n;i++)if(i!=x){I c=zX o*zc p,d=zc o*zX p;
if(ci ze za||zX r<=zc l){++a;}qw if(!aI ze za&&zc r>zX l){delta ze[b++]=c-d;z+=max(0,d-c);}}
k0 ze=a;lo ze zw(a,zc l-1);hi ze zq(a+b,zc r-1);sort(delta ze,delta ze+b);y0 ze[a]=z;
for(I t zg t<b;t++)y0 ze[a+t+1]=y0 ze[a+t]+delta ze zy;}}ll h7(I x,I y){
I a zw(lo ze,lo zs-1),b zq(hi ze,hi zs-1)zj(a>b)F 1LL<<55;qj(a<b){zC(a+b)/2;
if(delta ze[t-k0 ze]+delta zs[t+1-k0 zs]<0)a=t+1;qw b=t;}
I d=aI z2||zc r<=zN l?0:max(0,zc o*zN p-zN o*zc p);F max<ll>(d,y0 ze[a]+y0 zs[a+1]-d);}}
I wk zl zl;qt hn(){an zw(qm.g,1);I u zW,v zW;static qg good zl zl;
for zS for(I t zg t<fK ze zf t)good ze[gR ze zy]=qq;
for(I x zg x zb x)for(I y zg y zb y)W z2=E z2.g-lround(zB an*E z2.e);g5::load zr
for(zu 1;x<=n;x++)for(zM<fK ze;j++){I y=gR ze zi;
wk z2=lround(min(aa*.47,g5::h7(x,y)*(an*bF*.22)));W z2-=wk z2;}for(I it zg it<3 zf it){
for zS{I a zk t zQ(I y=1;y zb y)if(good z2)a[t++]=W z2-v zs;
if(t){I h zq(3,(t-1)/5);qB(a,a+h,a+t,greater<I>());u ze=a[h];}}for(I y=1;y zb y){I a zk t zg
for zS if(good z2)a[t++]=W z2-u ze;
if(t){I h zq(3,(t-1)/5);qB(a,a+h,a+t,greater<I>());v zs=a[h];}}}u[0]=-accumulate(v+1,v+n+1,0)/n;
v[0]=-accumulate(u+1,u+n+1,0)/n zd(I x zg x zb x)for(I y zg y zb y)W z2-=u ze+v zs-wk z2;}
alignas(64)float cs[8192];qe J jitter(){uint32_t u=dJ(),j=u&4095 zj(j==4095)j=4096+((u>>12)&4095);
F cs zi;}long long ew,dN,imps,aB;I dL[11]zk fv=760,e7=97,ih=1;
#define Ck(a) oldW[p[a]]
qt eJ(){for(I h zg h<=10 zf h)for zS dL[h]ze=h==10?n:min(n,2+I(fv*(.22+h*.17)/x));}
I du=1,fh=645,aH zJ el=5;J em=.16,gd=.395;ll ek zJ en zJ eo zg
qk Arm{I floor zk qn zk gQ zk ok zl;}fi,ge;qb bO{I cm=7,qA=99,capacity=3;
J bH=.85,cH=.10,dh=0.,a7=.95;ll eA,eW,il,h8,fC;qk g1{
I qf zJ x[3],y[3];I c4(zo 0)Z{F j>=qf?-1:ix[x zi];}
I dd(zo 0)Z{F j>=qf?0:max(0,-W[x zi][y zi]);}J gB()Z{
qc v=[&](zp){F qS(dd(i)-cH*aa,0.,a7*aa);};F bH*v(0);}
qg apply(Z cw&q,I&p){I*a=zt;I r[7],m zJ qG=-1;qc key=[&](I j){F oldW[a zi];};
for(zL<qf zR){I z=ix[x za]zj(a[z+1]==y za){++il;r[m++]=z zj(qG<0)qG=z;}qw++h8;}
qg aD=qG>=0&&key(qG)+dh*aa<min(0,key(p))zj(aD){++eW;p=qG;}
r[m++]=q.a;r[m++]=q.d;r[m++]=q.a+q.d-q.b zj(q.b!=q.c)r[m++]=q.a+q.d-q.c;qf zQ(zL<m zR){
I z=r za,v=key(z)zj(z==p||v>=-cH*aa)Y;zo qf zj(j==capacity&&oldW[x[j-1]]<=v)Y;
if(j==capacity)--j;qw++qf;qj(j&&oldW[x[j-1]]>v){x zi=x[j-1];y zi=y[j-1];--j;}x zi=a[z];y zi=a[z+1]zf eA;
}F aD;}};}qb ab{qv I S=1<<23;I a8,hA[2]={51,51},bn[2];
J gJ[2]={.30,.08};qe I code(I x){F(S/2-x)>>23;}qe I iM(zp){F i!=a8;}
qe I eN(I&a,I&b,I&c,I&d,I m){I r=code(m),aA=iM(r)zj(!bn[aA])F-1;
if(m==a)a+=r*S;qw if(m==b)b+=r*S;qw if(m==c)c+=r*S;qw d+=r*S;F aA;}qk gZ{I*where,qy;};
qk gW{gZ a[512];I used zg qt bQ(I&x,I d){a[used++]={&x,x};x+=d;}qt hS(I b=0){
qj(used>b){qc[p,v]=a[--used];*p=v;}}qt dm(I&x){if(x<-S/2){I r=code(x),k=iM(r);
bQ(x,r*S);bQ(bn zx,-1);}}};}qk ei{I f[3],g[3],gz;J aL=0.,bp=0.,dF,av;qg ar;
qt cK(Z bO::g1&wait,qg iJ,I k=0){
gz=wait.qf zd(zL<3 zR){f za=wait.c4(i);g za zq(250000,wait.dd(i));}
ar=(bO::cm&2)&&(bO::qA<0?gz||k<-1-bO::qA:k<bO::qA);bp=iJ?bO::bH:0.;
dF=bO::cH*aa;av=bO::a7*aa;
aL=beta*max(g[0]+bp*qS(g[1]-dF,0.,av),bp*av)+.01;}
qe J c6(I a,I b,I c,I d,I x,I y,I z,zC 0){I qG[2]={},s zQ(zL<gz&&s<2 zR){
I h=f za zj(h!=a&&h!=b&&h!=c&&h!=d)qG[s++]=g za;}zo min(x,y),k zq(z,t),l zw(j,k),m zq(max(x,y),max(z,t));
I iT=qS(-min(j,k),0,250000),iJ=qS(-min(l,m),0,250000);I p zw({iJ,min(qG[0],iT),qG[1]});
F beta*(max(0,qG[0]-iT)+bp*qS(p-dF,0.,av));}I ac;J beta,eb,dz;
J am,qJ;cw qM,bg;I qn,aG;qe qt fX(J h,I a,I b,I c,I d,I nx){
if(h>am){qJ=am;bg=qM;aG=qn;am=h;qM.a=a;qM.b=b;qM.c=c;qM.d=d;qn=nx;}qw{
qJ=h;bg.a=a;bg.b=b;bg.c=c;bg.d=d;aG=nx;}}
template<qg reverse>qe qt a5(I a,I b,I d){++aB;I*p=zt;
zu W[p[a]][p[b+1]],y=W[p zI][p[d+1]],z=W[p[d]][p[a+1]];I qH zq(x,min(y,z)),aE=-1 zj(qH<-zG S/2){
I iK zg aE=zG eN(x,y,z,iK,qH);qH zq(x,min(y,z))zj(aE<0||qH<-zG S/2)F;}
ll dc=ll(po[d]-po zI)*(pp zI-pp[a])-ll(po zI-po[a])*(pp[d]-pp zI)zj(qm.c+dc>B)F;
J h=x+y+z-Ck(a)-Ck(b)-Ck(d)-beta*max(-250000,min(0,qH))-dz*dc+eb*jitter zr
if(aE>=0)h-=zG gJ[aE]*aa zj(ar&&h>qJ-aL)h+=c6(a,b,b,d,x,y,z);
if(h>qJ)fX(h,a,b,b,d,qH==x?a:qH==y?d:a+d-b);}template<qg reverse>qe qt ez(zp,I j){
++aB;I*p=zt;zu W[p[i-1]][p zi],y=W[p zi][p[i+1]];I z=W[p[j-1]][p za],t=W[p za][p[j+1]];
I qH zq(min(x,y),min(z,t)),aE=-1 zj(qH<-zG S/2){aE=zG eN(x,y,z,t,qH);
qH zq(min(x,y),min(z,t))zj(aE<0||qH<-zG S/2)F;}
ll dc=ll(po zi-po za)*(pp za-pp[i-1])-ll(po za-po[i-1])*(pp zi-pp za)
+ll(po zi-po[j-1])*(pp[j-1]-pp za)-ll(po[j-1]-po za)*(pp zi-pp[j-1])zj(qm.c+dc>B)F;
J h=x+y+z+t-Ck(i-1)-Ck(i)-Ck(j-1)-Ck(j)-beta*max(-250000,min(0,qH))-dz*dc+eb*jitter zr
if(aE>=0)h-=zG gJ[aE]*aa zj(ar&&h>qJ-aL)h+=c6(i-1,i,j-1,j,x,y,z,t);
if(h>qJ)fX(h,i-1,i,j-1,j,qH==x?i-1:qH==y?i:qH==z?j-1:j);}
template<I bG>qe I fU(Arm&f,Z I*aw,I hM){
Z zu bG>0?ac:n-ac,qK=n-x;I*p=zt;I hC zk et zk ct zk in zl;I f4=n,gt=n,gQ=n;
for(zC 1;t<=qK zf t){zh x+t,j=bG>0?i:n+1-i;I a=bG>0?i:n-i,b=ac;
I iE=bG>0?W[p zI][p[a+1]]:W[p[a]][p[b+1]];I bi=bG>0?W[p[a]][p[b+1]]:W[p zI][p[a+1]];
f.ok zy=iE-(oldW[p[a]]/2)>=hM;in zy=bi-(oldW[p[a]]/2)>=hM;I qT=bG>0?sl zi:sr zi,right=bG>0?sr zi:sl zi;
hC zy=f4 zq(f4,right);f.floor zy=gt zq(gt,qT);I z=qT zd(I y:(bG>0?V[p zi].aT:V[p zi].suc)){
I s=(bG>0?ix zs:n+1-ix zs)-x zj(s>0)z zq(z,s-1);qw if(bG<0)gQ zq(gQ,-s);}et zy=z;
if(bG<0)f.gQ zy zq(gQ,gt);}I bU zJ hL=qK+1,qn=qK+1,qf zg I b7 zl zd(zC qK;t>=1;--t){
f.qn zy=qn zj(f.ok zy)qn=t;b7 zy=hL zj(in zy)hL=t;}f.qn[0]=qn zd(zC qK-1;t>=1;--t){
if(et[t+1]<t)ct[bU++]=t+1;qj(bU&&et[ct[bU-1]]>=t)--bU;
I ql zq(t+min(hC zy,aw zy),bU?ct[bU-1]-1:qK);qf+=ql-t zj(f.ok zy){
if(bG>0)for(I u=t+1;u<=ql zf u)a5<X>(ac,ac+t,ac+u);
qw for(I u=t+1;u<=ql zf u)a5<qq>(ac-u,ac-t,ac);}qw{
if(bG>0)for(I u=b7 zy;u<=ql;u=b7 zA)a5<X>(ac,ac+t,ac+u);
qw for(I u=b7 zy;u<=ql;u=b7 zA)a5<qq>(ac-u,ac-t,ac);}}F qf;}
qe qt eD(Z I*aw){I hM=I(-aa*(em+e9()*(gd-em)));
++ek;ll qy=aB;I qf=fU<1>(fi,aw,hM);qf+=fU<-1>(ge,aw,hM);I av=n-ac;
for(zC 1;t<=ac zf t){av zq(av,ge.gQ zy);qj(av&&fi.floor[av]<t)--av zj(!av)qi;
I ql zq(aw zy,av);qf+=ql zj(ge.ok zy){for(I u=1;u<=ql zf u)a5<X>(ac-t,ac,ac+u);}
qw for(I u=fi.qn[0];u<=ql;u=fi.qn zA)a5<X>(ac-t,ac,ac+u);}
aH=(aH*15+qf)/16;en+=aB-qy;eo+=qf;}qt scan(){qJ=am=-1e100;
Z I*aw=dL[aF(1000)<ih?10:aF(10)];Z zu ac;I*p=zt zj(aF(100)<e7){
for(zh max(1,x);i<=min(x+1,n)zR){I l=le(p za),r=ri(p za)zd(zo l;j<=r zU){
if(j<i-1){if(ri(p zi)<i)Y;ez<qq>(j,i);}if(j>i+1){if(le(p zi)>i)Y;ez<X>(i,j);}}}}
if(du==2||(du&&aH>=fh&&aF(100)>=el)){eD(aw);F;}ll cl=aB;I av=n;
for(I b=x+1;b<n zf b){av zq(av,sr zI)zj(!av)qi;I ql zq(b+min(av,aw[b-x]),n);
if(le(p[b+1])>x+1)Y;a5<X>(x,b,b+1)zd(I d=b+2;d<=ql zf d){if(sl[d]<b-x)qi;qg bad=X;
for(I j:V[p[d]].aT)if(ix zi>x&&ix zi<=b){bad=qq;qi;}if(bad)qi;a5<X>(x,b,d);}}av=n;
for(I b=x-1;b>0;--b){av zq(av,sl[b+1])zj(!av)qi;I beg zw(b-min(av,aw[x-b]),0)zj(ri(p zI)<x)Y;
a5<qq>(b-1,b,x)zd(I a=b-2;a>=beg;--a){if(sr[a+1]<x-b)qi;qg bad=X;
for(I j:V[p[a+1]].suc)if(ix zi>b&&ix zi<=x){bad=qq;qi;}if(bad)qi;a5<qq>(a,b,x);}}av=n;
for(I a=x-1;a>=0;--a){av zq(av,sr[a+1])zd(I j:V[p[a+1]].suc)if(ix zi>x)av zq(av,ix zi-x-1)zj(!av)qi;
I ql zq(n,x+min(av,aw[x-a]))zd(I d=x+1;d<=ql zf d){if(sl[d]<x-a)qi;a5<X>(a,x,d);}}
aH=(15*aH+I(aB-cl))/16;}};I cg=36,d7=9,c0=6;
ll dX zJ dW zJ da zg I bk=3,dn=100;ll hD,hB,gE,rok;
template<I D>qg bo(ei&f,Z cw*aC=nullptr){Z zu D>0?f.ac:n-f.ac;I*p=zt;
qc aA=[](zp){F D>0?i:n+1-i;};qc node=[&](zp){F p[aA(i)];};
qc an=[&](zp,I j){F D>0?W[p za][p[j+1]]:W[p[n-j]][p[n-i+1]];};
qc rm=[](zp){F D>0?sr za:sl[n+1-i];};qc lm=[](zp){F D>0?sl za:sr[n+1-i];};
qk gX{I a,c,v,w;J key;};gX dg[10];I qf zg qc bU=[&](I a,I c){if(!rm(a+1))F;
if(D>0?le(p[c+1])>a+1:ri(p[n-c])<n-a)F;I v=an(a,c),w=an(c,a)zj(aC){I qH zq(v,w);
if(qH>=-zG S/2||zG code(qH)!=zG a8||!zG bn[0])F;
qH==v?v+=zG a8*zG S:w+=zG a8*zG S zj(min(v,w)<-zG S/2)F;
dg[qf++]={a,c,v,w,0.};F;}if(min(v,w)<-zG S/2)F;
J key=v+w-an(a,a)-an(c,c)-f.beta*min(0,min(v,w))*.83+f.eb*jitter zr
if(qf==c0&&key<=dg[qf-1].key)F;I dB=qf<c0?qf++:qf-1;
qj(dB&&dg[dB-1].key<key){dg[dB]=dg[dB-1];--dB;}dg[dB]={a,c,v,w,key};}zj(aC){++hD;
I h[]={aC->a,aC->a+aC->d-aC->b,aC->d}zd(zM<3 zU)for(I k=j+1;k<3 zf k){
I a=D>0?h zi:n-h zx,c=D>0?h zx:n-h zi zj((bk==3||x==a||x==c)&&c>=a+2&&c<n)bU(a,c);}}qw if(x<n){
for(I c=x+2;c<n zf c)bU(x,c)zd(I a zg a<x-1 zf a)bU(a,x);}I ml zk mr zl;qg gN=X zd(I u zg u<qf zf u){
++dW;qc[a,c,v,w,ignore]=dg zA;I iq=c-a,gL=a,hi=c zd(I d=c+1;d<=min(n,c+cg)zf d){
if(lm(d)<iq)qi;qg bad=X zj(d>c+1)for(I y:(D>0?V[node(d)].aT:V[node(d)].suc)){
zC aA(ix zs)zj(t>a&&t<=c){bad=qq;qi;}}if(bad)qi;hi=d;}if(hi==c)Y;ml[c]=mr[c]=n;
for(zh c-1;i>a;--i){ml za zq(ml[i+1],lm(i+1));mr za zq(mr[i+1],rm(i+1));}I df=n;
I ox=D>0?po[c]-po[a]:po[n-a]-po[n-c];I px=D>0?pp[c]-pp[a]:pp[n-a]-pp[n-c];
for(I b=a+1;b<=min(c-1,a+cg)zf b){df zq(df,rm(b))zj(!df)qi;
for(I y:(D>0?V[node(b)].suc:V[node(b)].aT)){zC aA(ix zs)zj(t<=c)gL zw(gL,t);}if(gL>b)Y;
I ql zq({hi,b+df,b+iq+mr zI})zd(I d zw(c+1,b+iq-ml zI);d<=ql zf d){if(b==a+1&&d==c+1)Y;
++da;gE+=aC!=nullptr;I oy=D>0?po[d]-po zI:po[n-b]-po[n-d];I py=D>0?pp[d]-pp zI:pp[n-b]-pp[n-d];
ll dc=D*(ll(px)*oy-ll(ox)*py)zj(qm.c+dc>B)Y;I m=an(b,d),t=an(d,b);
I qH zq(min(v,w),min(m,t))zj(qH<-zG S/2)Y;
J z=v+w+m+t-an(a,a)-an(b,b)-an(c,c)-an(d,d)-f.dz*dc-f.beta*max(-250000,min(qH,0))+f.eb*jitter zr
if(aC){++rok;z-=zG gJ[0]*aa;}
if(f.ar&&z>f.am-f.aL)z+=D>0?f.c6(a,b,c,d,v,w,m,t):f.c6(n-d,n-c,n-b,n-a,v,w,m,t)zj(z>f.am){
f.bg=f.qM;f.aG=f.qn;f.qJ=f.am;f.am=z;gN=qq;
if(D>0){f.qM.a=a;f.qM.b=b;f.qM.c=c;f.qM.d=d;}qw{f.qM.a=n-d;f.qM.b=n-c;f.qM.c=n-b;f.qM.d=n-a;}
I where=qH==v?a:qH==w?a+d-b:qH==m?d:a+d-c;f.qn=D>0?where:n-where;}}}}if(aC&&gN)++hB;F gN;}
qb bW{J out zk in zk err zg ll fE zJ d9 zg qk h1{I x,y,w;J qh;};
h1 eP[128];I qf zJ hh=2100,qK zg I eV zl zk iN=1;J hY=.039,bc=.1,dd=.25,f0=.03;
qt init(){for(zL zb i)qL(eV za,W za,qE W za);}qt sample(I k,J qh){
zu zt zx,y=zt[k+1];eP[qf++]={x,y,eV z2,qh};}qt cC(qg ed){
J bh=eP[qf-1].qh zd(zh qf-1;i>=0;--i){qc[x,y,w,qh]=eP za zj(i+1<qf||!ed){
J gap=(bh-qh)*an;J cR=(-w+out ze+in zs)zj(cR>bc*aa){
J e=qS(gap-cR,-aa,aa)zf fE;err+=abs(e);
out ze=qS((1.-hY*f0)*out ze+hY*e,-dd*aa,dd*aa);
in zs=qS((1.-hY*f0)*in zs+hY*e,-dd*aa,dd*aa);}}bh zw(bh,qh);}qf zg}
qt sync(){if(dN-qK<hh)F zf d9;qK=dN;
I x zk y zl zd(zL zb i)x za=I(out za),y za=I(in za);
for(zL zb i)for(zM zb j)W zP=eV zP-x za-y zi;
I*p=zt zd(zL zb i)oldW[p za]=W[p za][p[i+1]];}}qb c5{
qv I f8=4096,g2=f8*4,ga=8192;qO U=uint64_t;qk bC{U a[8]{};
qt set(zp){a[i>>6]|=U(1)<<(i&63);}qt gq(zp){a[i>>6]&=~(U(1)<<(i&63));}
qg b8(zp)Z{F(a[i>>6]>>(i&63))&1;}qg aN(Z bC&b)Z{
U v zQ(zM<8 zU)v|=a zi&b.a zi;F v!=0;}};qk aQ{bC al,aM;U aT[16],qI;I d,bi,bZ;
qg c7;};qk eg{ll dc;J val;float qC;I qG,hl,k,qn;};aQ GA[f8],GB[f8];
eg ca[g2],aJ[f8];I dE zl[f8],aA[ga],be,aW;bC bb zk qD zk ic zk b2 zl;
I fG zl zk cnt zl;U bM zk op zk table[64][256];
J w zl zk ha zk cG,gk,gu=-1.25,eH=-.22,gamma=-.11,hz=-.016;qg dI;
I bl=7,e4 zg J aX zJ fp=89;J used=0.,io=.862;
I ck=640,cb=120,aw=12,eU=1;qe I rk(I x){F dI&&x?n+1-x:x;}
ll gK zJ gv zJ hF zJ fI zJ dY zJ gM zg J cM,bP;ap aO;
I gO zk fZ zk hy zk fF zl;qg c2=X;J ce=.285,shift=0.,gi zl;qt aG(){shift=0.;
for zO{zu aO.a[rk(t)],k=rk(ix ze);gO zy=k;fZ zx=t;hy zx=gO[t-1];fF[gO[t-1]]=k;}
fF[gO[n]]zQ(zL zb i){J v zw(cG,w za[fF za]);gi za=v;shift+=ce*(v-ha za);}}
qe J db(I k,Z bC&r){zu fF zx;J a=k==n||r.b8(k+1)?ha zx:cG;
J b=!x||r.b8(x)?gi zx:cG;F a+ce*(b-a);}qe I fS(Z aQ&z,I t,I k){
F z.bZ+z.al.b8(gO zy)-(fZ zx<=t);}qt cK(){I*p=zt;
aQ&bu=GA[0];bu={};bu.c7=qq;bu.bi zg aJ[0]={0,0.,0.f,0,0,0,-1};aW=1;
J q=zB max(qm.g,1);gk zw(qm.g,1)*bF;cG=0.;U x=1399123439 zd(zL zb i){
qD za={};ic za={};bb za={};b2 za={};cnt za zg I u=p[rk(i)];
op za=dI?(U(V zA.o)<<32)+V zA.p:(U(V zA.p)<<32)+V zA.o;x^=x<<13;x^=x>>7;x^=x<<17;bM za=x zd(zM zb j){
I v=p[rk(j)];I r=dI?E[v]zA.e:E zA[v].e;w zP=(dI?W[v]zA:W zA[v])+lround(zB an*r)-q*r;
if(w zP>=aa*gu||j==i+1)b2 za.set(j);}ha za=w za[i==n?0:i+1];cG+=ha za;}
cG=cG/(n+1)+eH*aa;aG()zd zK{I u=p[rk(i)];Z eh&h=V zA;
ic[dI?n+1-h.l:h.r].set(i);qD[max(dI?n+1-h.r:h.l,i-cb)].set(i);Z qc&eS=dI?h.suc:h.aT;
if(eS zF)bu.aM.set(i)zd(I v:eS){
zo rk(ix[v])zj(!bb za.b8(j)){bb za.set(j);fG zi[cnt zi++]=i;}}bu.al.set(i);bu.qI^=bM za;}
aJ[0].val=shift-db(0,bu.al)zd(zC 2;t zb t)for(I q zg q<8 zf q)qD zy.a[q]|=qD[t-1].a[q];
U bf zQ zV{if(!(j&31))bu.aT[j/32]=bf;bf+=op zi;}
for(zM<=n/8 zU)for(I k=1;k<256 zf k){zh j*8+__builtin_ctz(k);table zi zx=table zi[k&(k-1)]+(i<=n?op za:0);}
}qe U qy(Z aQ&g,I k){zh k>>5,b=i*4;qr r=qr(g.al.a[k>>6]>>(i%2*32))&((1u<<(k&31))-1);
F g.aT za+table zI[r&255]+table[b+1][(r>>8)&255]+table[b+2][(r>>16)&255]+table[b+3][r>>24];}qb f9{
J ce=.41,av=1.25;float bh zl zl;qt init(){for zK{
zu zt[rk(i)],r=dI?n+1-zc l:zc r;ll af zQ(zC n;t>=i;--t){if(t<r&&!bb[t+1].b8(i)){
af+=ll(I(op za))*I(op[t+1]>>32)-ll(I(op za>>32))*I(op[t+1]);af zw(af,0LL);}qw af zg
bh zy za=float(ce*min(av*aa,gk*af));}}}qe J e6(Z aQ&g,I t,I first){
if(first>t)F 0.;J q=0. zd(zh first>>6;i<=(t>>6)zR){
U az=g.al zT zj(i==t>>6)az&=~U(0)>>(63-(t&63));
qj(az){q+=bh zy[64*i+qo(az)];az&=az-1;}}F q;}}qe float hQ(){
if(be<=ck)F-1e30f;
qB(ca,ca+ck,ca+be,[](Z eg&a,Z eg&b){F a.qC>b.qC;});be=ck;
F ca[ck].qC;}qg optimize(J ql){J bm=ae;cK zr f9::init zr aQ*ar=GA,*qn=GB;
for zO{if(zZ)zn be zg float c3=-1e30f zd(I g zg g<aW zf g){
if(!(g&255)&&zZ)zn aQ&z=ar[g]zf hF;I f zJ aj zQ(zL<8 zR){
U az=z.al zT zj(!f&&az)f=i*64+qo(az);U d=az&ic zy zT zj(d){
if(aj||(d&(d-1))){aj=-1;qi;}aj=i*64+qo(d);}}if(aj<0)Y;
if(t-f>cb){if(aj&&aj!=f)Y;aj=f;}J ie=f9::e6(z,t,f);
I d=z.d+z.al.b8(t);qc c6=[&](I k){++gK;I nd=d-(k<=t),bd=fS(z,t,k)zj(min(nd,bd)>aw)F;
U a=qy(z,k);ll ey=ll(I(op zx))*I(a>>32)-ll(I(a))*I(op zx>>32);J val=-1e100;I iC=-1;
for(I h=z.bi;h>=0;h=aJ[h].qn){++gv;J r=aJ[h].val+w[aJ[h].k]zx zj(r>val)val=r,iC=h;}
val-=gk*ey zj(z.al.b8(k-1))val+=(1.-ce)*(cG-ha[k-1]);
I b=hy zx zj(z.al.b8(b))val+=ce*(cG-gi zI)zj(t==n)val+=w zx[0]-db(k,z.al);
J iQ=c2?nd+ce*(bd-nd):J(min(nd,bd));
float a2=val+ie-(k<=t?f9::bh zy zx:0.f)+aa*iQ*(gamma+hz*iQ);
if(eU&&((k==t&&z.c7)||(k==gO zy&&!z.bZ)))a2=1e30f zj(a2<c3)F;
ca[be++]={aJ[iC].dc+ey,val,a2,iC,g,k,nd}zj(be==g2)c3=hQ zr}zj(aj){
if(z.aM.b8(aj)&&qD zy.b8(aj))c6(aj);}qw{for(zL<8 zR){
U az=z.aM zT&qD zy zT zj(!az)Y zj(gu>-9.){U h6 zg
for(I h=z.bi;h>=0;h=aJ[h].qn)h6|=b2[aJ[h].k]zT zj(i==f/64)h6|=U(1)<<(f&63);az&=h6;}
qj(az){I k=i*64+qo(az);az&=az-1;c6(k);}}}}if(!be)zn hQ zr fI+=be;
if(t==n)qi;qU(aA,0,qE aA);aW zQ(I h zg h<be zf h){qc u=ca[h];I k=u.k;
dE zy[h]=(u.qG<<9)+k;Z aQ&z=ar[u.hl];bC r=z.al;r.gq(k);
U qI=z.qI^bM zx;I dB=qI&(ga-1);qj(aA[dB]){qc&bm=qn[aA[dB]-1];
if(bm.qI==qI&&!memcmp(&bm.al,&r,qE r))qi;dB=(dB+1)&(ga-1);}if(!aA[dB]){
aQ&y=qn[aW];aA[dB]=++aW;y=z;y.qI=qI;y.al=r;y.bZ=fS(z,t,k);
y.d=u.qn;y.bi=-1;y.c7=!y.d;y.aM.gq(k)zd(zL<cnt zx zR){
I v=fG zx za zj(!r.aN(bb[v]))y.aM.set(v);}for(zh(k>>5)+1;i<=n/32 zR)y.aT za-=op zx;}
aQ&y=qn[aA[dB]-1];u.qn=y.bi;y.bi=h;u.val-=db(k,r);aJ[h]=u;}swap(ar,qn);}
++dY;cM=-1e90;I at=-1;
for(zL<be zR)if(ca za.val>cM&&qm.c+ca za.dc<=B)cM=ca za.val,at=i zj(at<0)zn
ap cu=qm;cu.a[rk(n)]=zt[rk(ca[at].k)];
for(zh n-1,h=ca[at].qG;i;--i){I z=dE za[h];cu.a[rk(i)]=zt[rk(z&511)];h=z>>9;}cu.qQ zr
if(cu.qh()>ae+1e-14){++gM;af=cu;ae=cu.qh zr
bP+=100.*(exp(ae)-exp(bm))/(Q+100000*(n-1));}zD}qg cc=X;qt fj(J ai){
if(!cc&&ai>=.25){aO=af;cc=qq;}}qt final(J ql){J qs=zm;
if(qs+.004>=ql)F;qm=af;qF zr aX=0. zj(!cc)aO=qm zd zK{zu zt za;
aX+=min(i-le(x),120)+min(ri(x)-i,120);}aX*=.5/n zj(aX>fp)F;
J bw=qs+(ql-qs)*(aX>53?.55:.92);J gs=sqrt(480./n)*qS(sqrt((bw-qs)/.49),.25,1.1);
I qR=qS(I(ck*gs),64,1800),di zg J d6=0. zd(zL<bl zR){J a=zm,qT=bw-a;
if(qT<.004||di>=3)qi;dI=(i+e4)&1;qm=af;qF zr c2=i>=3;ck=qR zj(i>=2){
ck=qS(I(qR*(.72+e9()*.93)),64,2048);cb=43+aF(137);gu=-.95-.55*e9 zr
gamma=-.038-.14*e9 zr eH=-.095-.215*e9 zr hz=-.004-.018*e9 zr}if(d6>0){if(qT<d6*74)qi;
ck zq(ck,I(min(3000.,qT*.82/d6)));}J bQ=ae zj(!optimize(bw))qi;J dM=(zm-a)/ck;
d6=d6?.4*d6+.6*dM:dM zj(ae>bQ+1e-14)di zg qw++di;}used+=zm-qs;}}qb g7{
J qh zk gP;J hc(I t){F qS(.83*qh zy,-.65*aa,.65*aa);}
qt iu(I t,J qn){J y zw(0.,qn)-max(0,-W[zt zy][zt[t+1]]);
J a=qS(y,-2.*aa,2.*aa);gP+=.0017*(a-gP);qh zy+=.116*(a-gP-qh zy);}}qb aq{
I cm=1,fu=5;J dh=.09,hj=.35,fM=.14,gG=.69;ll cJ,fD,gN,d4;
qk ff{cw aY,other;I bj,qR,qf;J aE,bZ;qg dR;
qt reverse(zG gW&c9){c9.hS(qR);I a=aY.a,b=aY.b,c=aY.c,d=aY.d;
cw m{a,a+d-c,a+d-b,d,0,{}};m.gr zr m.apply()zd(zp:{a,b,c,d})oldW zY=W zY[zt[i+1]];
--bW::qf;}};}I dZ=7;J hm=.275,ik=.067,hV=.94;J ij=.47,iG=.59,ea=.024,h8=.32;
J fm=1.,iz=.50,hU=1.012,dV=2.3,dM=.8;I ib=9,hg=43,fn=40,fL=3;qb ee{
qv I K=4;I ao zk bc zk aK,gS zk target zl zk bE zl;I q,cp[K]zk qu[K];
qg cy(zp){for(I k zg k<bE za zf k){zo target za zx zj(bc zi==aK)Y;
if(!ao zi){ao zi=i;zD}}for(I k zg k<bE za zf k){zo target za zx zj(bc zi==aK)Y;
bc zi=aK zj(cy(ao zi)){ao zi=i;zD}}zn}qg fQ(qg){for zK{
ao za=gS za=bE za zQ(zo i+1;j zb j){
zu zt za,y=zt zi zj(aI z2||zc r<=zN l)target za[bE za++]=j;}}
for(zh n;i;--i){++aK;cy(i);}q zQ zK if(ao za)gS[ao za]=i;qw++q;
if(q>K||q<2)zn q zQ zK if(!ao za){qu[q]zg
for(zo i;j;j=gS zi)cp[q][++qu[q]]=zt zi zf q;}zD}}
qb g4{qO fe=qr char;qv J eO=-1e90;qv I av=80000000;
I d[4],x[4]zk ch zk r zk O[4]zk P[4]zk lo[4]zk hi[4]zl;
I fR[4][4]zk qp[4]zk cC[4]zk beg zk L zk H zl;
I iO zl zk bU zl zk aK zl zk eX zk qT[4][4]zk right[4][4]zl;qk iL{I r zJ m zJ c zg
unique_ptr<J[]>ev;unique_ptr<I[]>dU;unique_ptr<fe[]>trace;qt reserve(I a,I b,I t){
if(r<a)ev.qF(),ev.qF(new J[r=a])zj(m<b)dU.qF(),dU.qF(new I[m=b]);
if(c<t)trace.qF(),trace.qF(new fe[c=t]);}}dv;J a zl zk b zl zk z zl zk w zl zk co;
I gU,au,hE,used;qe J d5(zp,I k,I y){
F co*(ll(O za[d za]-O za zx)*zN p-ll(P za[d za]-P za zx)*zN o);}qt hG(I dH){I id[]={0,1,2,3};
for(zL<ee::q zR)for(zM<i zU)if(ee::qu[id za]>ee::qu[id zi])swap(id za,id zi);
for(zL<4 zR){d za=i<ee::q?ee::qu[id za]:0 zd(I u=1;u<=d za zf u){
I y=x za zA=ee::cp[id za]zA;ch zs=i;r zs=u;O za zA=O za[u-1]+zN o;P za zA=P za[u-1]+zN p;}}
for(zL<4 zR){for(I u=1;u<=d za zf u){I y=x za zA;lo za zA zw(zN l,lo za[u-1]+1);
for(zM<4 zU)fR zP zA=fR zP[u-1]zd(I p:zN aT)fR za[ch[p]]zA zw(fR za[ch[p]]zA,r[p]);}
hi za[d za]=n zd(I u=d za;u;--u)hi za[u-1]zq(V[x za zA].r,hi za zA)-1;}I m zQ zK{
I y=zt za;eX zs=i zj(ch zs)beg[++m]=i;}beg[m+1]=n+1 zd(zo 1;j<4 zU){I k zQ(I u zg u<=d zi zf u){
if(u>dH)lo zi zA zw(lo zi zA,eX[x zi[u-dH]])zj(u+dH<d zi)hi zi zA zq(hi zi zA,eX[x zi[u+dH+1]]-1);
qj(k<d[0]&&fR[0]zi[k+1]<=u)++k;qp zi zA=fR zi[0]zA;cC zi zA=k;}}
for(zh 1;i<4 zR)for(zo 1;j<4 zU)if(i!=j){I a zJ b zQ(I u zg u<=d za zf u){
qj(a<=d zi&&(hi zi[a]<lo za zA||a<fR zP zA))++a;qj(b<d zi&&lo zi[b+1]<=hi za zA&&fR zi za[b+1]<=u)++b;
qT zP zA=a;right zP zA=b;}}I l zJ h zQ(zL<=m zR){qj(h<d[0]&&lo[0][h+1]-h-1<=i)++h;
qj(l<d[0]&&hi[0][l]-l<i)++l;L za zw(l,beg[max(0,i-dH)]-i);H za zq(h,beg[min(m,i+dH)+1]-1-i);}
J g zw(1,qm.g);co=g*bF;qc as=[&](I u,I v){F E zA[v].g-zB g*E zA[v].e;};
for(I v=1;v zb v){J qR=as(x[ch[v]][r[v]-1],v)zd(I u zg u zb u)w zA[v]=as(u,v)-qR;}
for(I u zg u zb u)for(I k zg k<=d[0]zf k){a zA zx=w[x[0]zx]zA;b zA zx=w zA[x[0]zx];z zA zx=d5(0,k,u);}}
qO D2[[gnu::vector_size(16)]]=J;qO I2[[gnu::vector_size(16)]]=long long;
qe D2 load(Z J*p){D2 v;qL(&v,p,16);F v;}
qe I2 fB(Z ll*p){I2 v;qL(&v,p,16);F v;}
qe qt store(qt*p,Z qc&v){qL(p,&v,16);}qe D2 mx(D2 x,D2 y){F x>y?x:y;}
J aR(I dH,ap&out,J ql){au=hE=used=gU zg if(!ee::fQ(X)||ee::q>4){gU=2;F eO;}
hG(dH);I K=d[0]+1,A=d[1]+1,B=d[2]+1,C=d[3]+1,sz=B*C*K;dv.reserve(4*sz,A*B*C,min(av,A*sz));
J*ev=dv.ev.get zr I*dU=dv.dU.get zr fe*trace=dv.trace.get zr qU(aK,-1,qE aK);
I v[4]={},cZ[]={0,0,C,1}zd(I&u=v[1];u<A zf u)
for(I v2=qT[1][2]zA;v2<=right[1][2]zA zf v2){v[2]=v2;
for(I v3 zw(qT[1][3]zA,qT[2][3][v2]),e zq(right[1][3]zA,right[2][3][v2]);v3<=e zf v3){
if(!(hE++&1023)&&zZ){gU=1;F eO;}v[3]=v3;I h=u+v2+v3;I l=L[h],p=H[h],id=v2*C+v3;
for(zh 1;i<4 zR){zo v za;l zw(l,max(qp zP,lo zP-h));p zq(p,min(cC zP,hi zP-h));}
if(l>p)Y zj(au+p-l+1>av){gU=3;F eO;}dU[u*B*C+id]=au-l;fe*hu=trace+au;
au+=p-l+1;ll gT zl;qU(gT+l,0,(p-l+1)*qE(ll));J*fT=ev+id*K;
I qK[]={0,x[1]zA,x[2][v2],x[3][v3]}zd(zh 1;i<4 zR){J*bR=fT+i*sz zj(!v za){
fill(bR+l,bR+p+1,eO)zj(!h)bR[0]zg Y;}zo v2-(i==2),k=v3-(i==3);
if(aK zi zx!=u-(i==1)){fill(bR+l,bR+p+1,eO);Y;}I ll zw(l,iO zi zx),rr zq(p,bU zi zx);
if(ll>rr){fill(bR+l,bR+p+1,eO);Y;}fill(bR+l,bR+ll,eO);fill(bR+rr+1,bR+p+1,eO);I y=qK za;J f zg
for(I c=1;c<i zf c)f+=d5(c,v[c],y);J d1=i==1?0:w[qK[1]]zs,d2=i==2?0:w[qK[2]]zs,d3=i==3?0:w[qK[3]]zs;
J*f1=fT-cZ za*K;I k0=ll zd(;k0<rr;k0+=2){I k=k0;
D2 e0=load(f1+k)+load(a zs+k),e1=load(f1+sz+k)+d1,e2=load(f1+2*sz+k)+d2,e3=load(f1+3*sz+k)+d3;
D2 p0=mx(e0,e1),p1=mx(e2,e3),e=mx(p0,p1);I2 s=p1>p0;I2 t=(s&2)|((s?(e3>e2):(e1>e0))&1);store(bR+k,e+load(z zs+k)+f);
store(gT+k,fB(gT+k)|(t<<(i*2)));}for(I k=k0;k<=rr zf k){
J e0=f1 zx+a zs zx,e1=f1[sz+k]+d1,e2=f1[2*sz+k]+d2,e3=f1[3*sz+k]+d3;J p0 zw(e0,e1),p1 zw(e2,e3);
zC((p1>p0)<<1)|((e3>e2)&(p1>p0))|((e1>e0)&(p1<=p0));bR zx zw(p0,p1)+z zs zx+f;gT zx|=t<<(i*2);}}
fT[l]=h?eO:0.;hu[0]=gT[l]zd(I k=l+1;k<=p zf k){
J e0=fT[k-1],e1=fT[sz+k-1]+b[qK[1]]zx,e2=fT[2*sz+k-1]+b[qK[2]]zx,e3=fT[3*sz+k-1]+b[qK[3]]zx;
J p0 zw(e0,e1),p1 zw(e2,e3);hu[k-l]=gT zx|((p1>p0)<<1)|((e3>e2)&(p1>p0))|((e1>e0)&(p1<=p0));
fT zx zw(p0,p1);}++used;aK[v2][v3]=u;iO[v2][v3]=l;bU[v2][v3]=p;}}J af=eO;I h=-1;
for(zL<4 zR)if(ev[(i+1)*sz-1]>af)af=ev[(i+1)*sz-1],h=i zj(h<0){gU=4;F eO;}
for(zL<4 zR)v za=d za;out=qm zd(zC n;t;--t){I where=dU[(v[1]*B+v[2])*C+v[3]]+v[0];
#line 473 "PermutedBands-short.cpp"
int prev=(trace[where]>>(2*h))&3;assert(v[h]>0);out.a[t]=x[h][v[h]--];h=prev;}out.assess();
J g zw(1,qm.g),iw=out.g-qm.g-co*(out.c-qm.c)-g*zB(out.e-qm.e);F iw;}}qb g4{
I cb=8,dk,gM,all;J hJ,a4;qg hI(){I ct[4],c zQ zK{
zu af zT,j zQ(;j<c zU){I z=ct zi zj(aI[z]ze||V[z].r<=zc l)qi;}if(j==c){if(c==4)zn
ct[c++]=x;}}zD}qt eZ(J ql){J qp=zm zj(qp+.01>=ql||!hI())F;qm=af;
if(!ee::fQ(X))F;I au=1 zd(zL<ee::q zR)au*=ee::qu za+1;
I dH=au<(ql-qp)*25.e6?n:min(n,cb);I di zQ(zL<20&&di<2&&zm+.005<ql zR){ap out;
J bP=aR(dH,out,ql-.003)zj(gU)qi zf dk;all+=dH==n;
if(bP>1.e-8&&out.c<=B&&out.qh()>ae+1.e-13){J bm=ae;qm=out;qN()zf gM;di zg
a4+=100.*(exp(ae)-exp(bm))/(Q+100000.*(n-1));}qw{if(dH==n)qi;dH zq(n,dH*2)zf di;}}
hJ=zm-qp;}}qb bJ{
qO Bits=bitset<N>;
J qh(ll c,I g,I r){F(g==0&&n>1?-60.:log((J)max(1,g)))-c*bF-zB r;}
qg fa(ap&p){
Bits used;
for zK{zu p zT zj(x<1||x>n||used ze||zc l>i||zc r<i||(ci ze&~used).any())zn used.set(x);}
F p.c<=B;
}
}
qb bX{
qv I M=10,T=1<<M;
qk h2{I a,b,o,p,qp,l,r;};
qk bN{ll c;I g,r,cl;};
qk g8{I cl,v;};
qk gY{
I m zJ L[M],R[M],bb[M],c1[M];h2 q[M];ba bP[M][M];
ll aV,a6[M][M];I cX,cY,ig[M+1];
ll O[T],P[T],b6[T],g9;
I bS[M],qx[M+1];
};
I gF,eE,fo,hN,cB,gN,he;J aE,eQ;
qg hH(gY&d,Z ap&a,Z zH&aP,I qA){
Z I m=d.m=aP zv zj(m<2||m>M)zn
I aZ zk qC zk eT zW,dG zW;fill(aZ,aZ+N,-1);
for(zL<m zR){
zC aP za zj(t<1||t+qA-1>n||(i&&aP[i-1]+qA>t))zn
zu a.a zy,y=a.a[t+qA-1];aZ ze=aZ zs=i;
d.q za={x,y,zc o+(qA>1?zN o:0),zc p+(qA>1?zN p:0),t,max(zc l,zN l-qA+1),min(zc r,zN r-qA+1)};
d.c1 za=i&&aP[i-1]+qA==t;
}
for zV{I z=a.a zi;qC[z]=j;qg fixed=aZ[z]<0;
eT zi=eT[j-1]+(fixed?V[z].o:0);dG zi=dG[j-1]+(fixed?V[z].p:0);
}
d.aV=a.c;d.cX=a.g;d.cY=a.e;d.g9 zg
for(I x zg x<m zf x){
qc&u=d.q ze;I l=u.l,r=u.r,iV zg
for(I z=1;z zb z)if(aZ[z]<0){
if(ci[u.a][z]||ci[u.b][z])l zw(l,qC[z]+1);
if(aI[u.a][z]||aI[u.b][z])r zq(r,qC[z]-qA);
}qw if(aZ[z]!=x&&(ci[u.a][z]||ci[u.b][z]))iV|=1<<aZ[z];
d.bb ze=iV;d.L ze=l;d.R ze=r;d.g9+=u.p;
for(I k zg k<m zf k){
Z zC aP zx;d.a6 zx ze=ll(eT[t-1])*u.p+ll(dG[n]-dG[t+qA-1])*u.o;
d.bP zx ze={0,0};
if(!d.c1 zx)d.bP zx ze=d.bP zx ze+E[a.a[t-1]][u.a];
if(k+1==m||!d.c1[k+1])d.bP zx ze=d.bP zx ze+E[u.b][a.a[t+qA]];
if(l<=t&&t<=r)d.bS zx|=1<<x;
}
d.aV-=d.a6 ze ze;d.cX-=d.bP ze ze.g;d.cY-=d.bP ze ze.e;
if(d.c1 ze){qc e=E[d.q[x-1].b][u.a];d.cX-=e.g;d.cY-=e.e;}
for(I y zg y<x zf y)d.aV-=ll(d.q zs.o)*u.p;
}
d.O[0]=d.P[0]=d.b6[0]zg Z I f6=(1<<m)-1;
for(I qx=1;qx<=f6 zf qx){
zu __builtin_ctz((qr)qx),k=qx^(1<<x);qc&u=d.q ze;
d.O[qx]=d.O zx+u.o;d.P[qx]=d.P zx+u.p;d.b6[qx]=d.b6 zx;
for(I v=k;v;v&=v-1){Z qc&y=d.q[__builtin_ctz((qr)v)];d.b6[qx]+=min(ll(u.o)*y.p,ll(y.o)*u.p);}
}
F d.aV>=0&&d.cX>=0&&d.cY>=0;
}
qg cq(Z bN&a,Z bN&b){F a.c<=b.c&&a.g>=b.g&&a.r<=b.r;}
qg c6(qa<bN>&v,bN a,I av){
for(Z qc&b:v)if(cq(b,a)){++cB;zn}
size_t n zQ(Z qc&b:v)if(!cq(a,b))v[n++]=b;v.resize(n);
if(av>0&&n>=size_t(av)){
qc key=[](Z bN&q)->J{F.000015*q.g-zB q.r-q.c*bF;};
qc it=min_element(v zz v zE,[&](qc x,qc y){F key(x)<key(y);});
if(key(*it)>=key(a)){++he;zn}*it=v.back zr v.pop_back()zf he;
}
zD
}
qg aR(ap&out,Z ap&a,Z zH&aP,J ql,I av,I qA=2){
Z J qp=zm zj(ql-qp<.003)zn
gY d{}zj(!hH(d,a,aP,qA))F X zf gF;
Z I m=d.m,f6=(1<<m)-1;qa<qa<bN>>h((1<<m)*m);
qa<g8>aS{{0,-1}};aS.reserve(4096);
J qR=a.qh(),af=qR;I bD zg bN cz{};
qc push=[&](I qx,I x,bN q){
if(qx==f6){J bv=bJ::qh(q.c,q.g,q.r)zj(bv<=af+1.e-13)F;
af=bv;bD=aS.qu zr aS.qd({q.cl,x});cz=q;
}qw{
qc&hf=h[qx*m+x]zj(!c6(hf,q,av))F;
aS.qd({q.cl,x});q.cl=I(aS zv)-1;hf.qd(q);
}
};
ll cS[M][M+1]={};
for(zM<m zU){
cS zi[m]=1LL<<55 zd(I k=m-1;k>=0;--k)cS zi zx=(d.bS zx&(1<<j))?min(d.a6 zx zi,cS zi[k+1]):cS zi[k+1];
}
qc eC=[&](I qx,I k,I y,I x,I rem,bN v){
qc e=d.bP zx ze zj(k&&d.c1 zx)e=e+E[d.q zs.b][d.q ze.a];
v.c+=d.a6 zx ze+d.O[qx]*d.q ze.p;v.g+=e.g;v.r+=e.e;
ll lower=d.b6[rem]+(d.O[qx]+d.q ze.o)*d.P[rem];
for(I d0=rem;d0;d0&=d0-1){lower+=cS[__builtin_ctz((qr)d0)][k+1]zj(v.c+lower>B)F;}
if(v.c+lower<=B){++hN;push(f6^rem,x,v);}
};
for(I x zg x<m zf x)if((d.bS[0]&(1<<x))&&!d.bb ze)eC(0,0,0,x,f6^(1<<x),{d.aV,d.cX,d.cY,0});
qg fb=qq;
for(I qx=1;qx<f6 zf qx){
if(zZ||aS zv>195000){fb=X;qi;}
I qT=d.bS[__builtin_popcount((qr)qx)]&~qx,k=__builtin_popcount((qr)qx)zj(!qT)Y;
++fo;
for(zh qT;i;i&=i-1){
zu __builtin_ctz((qr)i)zj(d.bb ze&~qx)Y;
Z I rem=f6^(qx|(1<<x));
for(I b=qx;b;b&=b-1){
I y=__builtin_ctz((qr)b);
for(qc v:h[qx*m+y])eC(qx,k,y,x,rem,v);
}
}
}
eE+=fb;aE+=zm-qp;
if(!bD)zn
out=a;
for(zh m-1;i>=0;--i){if(!bD)zn Z qc z=aS[bD];Z qc q=d.q[z.v];out.a[aP za]=q.a zj(qA>1)out.a[aP za+1]=q.b;bD=z.cl;}
out.qQ()zj(bD||out.c!=cz.c||out.g!=cz.g||out.e!=cz.r||!bJ::fa(out))zn
++gN;eQ zw(eQ,af-qR);zD
}
}
qb dT{
qv I gb=11;
qk gV{I to;float ax;};
qk f7{I n;I a[9];J v;};
qk ds{zH at;J ax;};
I hd,d8,eB,gn,fw,hO,fg;J aE,eQ;
J qh(J G,ll d5,Z ba&e){F e.g-G*(bF*d5+zB e.e);}
qa<ds>gj(Z ap&a,I b5,J bw){
Z J G zw(1,a.g),ii=b5==0?.88:b5==1?.23:1.41;
I P zW,O zW;
for(I k=1;k zb k){zu a.a zx;P zx=P[k-1]+zc p;O zx=O[k-1]+zc o;}
qa<pair<float,I>>qP;
array<qa<gV>,N>dt;
qc bo=[&](zp,I j){
Z zu a zT,y=a.a zi;ll o=O[j-1],p=P[n]-P zi;
if(i<j)o-=zc o;qw p-=zc p;
ll gc=ll(O[i-1])*zc p+ll(P[n]-P za)*zc o;
F o*zc p+p*zc o-gc;
};
for zK{
if(!(i&7)&&zm>=bw)qi;
Z zu a zT;Z qc bm=E[a.a[i-1]]ze+E ze[a.a[i+1]];
qa<gV>v;
for(zo zc l;j<=zc r zU)if(abs(i-j)>1){
Z I l=a.a[j-1],r=a.a[j+1],y=a.a zi;
Z qg a0=l&&aI ze[l],b0=r&&ci ze[r];
if((a0&&V[l].l==V[l].r)||(b0&&V[r].l==V[r].r))Y;
Z qc e=E[l]ze+E ze[r]-bm;
J ax=qh(G,bo(i,j),e)+(1-ii)*G*bF*bo(i,j)-14500.*(a0+b0);
ax+=b5==1?45.*min(70,abs(i-j)):20.*min(25,abs(i-j));
if(ax>-45000.)v.qd({j,float(ax)});
}
qc es=[](qc a,qc b){F a.ax>b.ax;};
if(v zv>gb){qB(v zz v.qs()+gb,v zE,es);v.resize(gb);}
if(!v zF){sort(v zz v zE,es);qP.emplace_back(-v[0].ax,i);dt za=qM(v);}
}
I eG zq(27,I(qP zv))zj(I(qP zv)>eG)qB(qP zz qP.qs()+eG,qP zE);qP.resize(eG);sort(qP zz qP zE);
qa<ds>out,bm;
qc c6=[&](Z f7&b,J bv){
zH at(b.a,b.a+b.n);sort(at zz at zE);bv+=480.*b.n;
for(qc&u:bm)if(u.at==at){u.ax zw(u.ax,bv);F;}
bm.qd({qM(at),bv});
};
qc cmp=[](qc a,qc b){F a.v>b.v;};
for(qc[_,u]:qP)if(zm<bw){
qa<f7>a8{{1,{u},0.}},qn;float iA=-95000.f;
for(I d=1;d<=7&&!a8 zF&&zm<bw zf d){
qn.clear zr
for(Z qc&b:a8)for(qc[j,ax]:dt[b.a[d-1]]){
if(j==u&&d>=3){++gn;c6(b,b.v+ax);Y;}
if(d>=7||find(b.a,b.a+d,j)!=b.a+d||b.v+ax<iA)Y;
f7 v=b;v.a[d]=j;v.n=d+1;v.v+=ax;qn.qd(v)zf eB;
}
if(qn zv>11){qB(qn zz qn.qs()+11,qn zE,cmp);qn.resize(11);}
a8.swap(qn);
}
}
qc qC=[](Z qc&a,Z qc&b){F a.ax>b.ax;};
sort(bm zz bm zE,qC);Z I bU zq<I>(17,bm zv);
fw+=bm.qu zr
for(zL<bU zR){
if(zm>=bw)qi;
if(i<8)out.qd(bm za);
for(zo i+1;j<bU zU){
zH v;set_union(bm za.at zz bm za.at zE,bm zi.at zz bm zi.at zE,back_inserter(v));
if(v zv<5||v zv>bX::M||v==bm za.at||v==bm zi.at)Y;
qg dup=X zd(Z qc&z:out)if(z.at==v){dup=qq;qi;}
if(!dup)out.qd({qM(v),.56*(bm za.ax+bm zi.ax)+2500.});
if(out zv>=27)qi;
}
if(out zv>=27)qi;
}
sort(out zz out zE,qC);F out;
}
qg eZ(ap&out,Z ap&a,I b5,J ql){
Z J qp=zm zj(n<31||ql-qp<.025)zn
++hd;qc aW=gj(a,b5,min(ql-.010,qp+.047))zj(aW zF)F X zf d8;
ap af=a;qg good=X;I k zg
for(qc&[v,r]:aW){
if(zm+.004>=ql||k>=10)qi zf k zf hO;
ap p zj(bX::aR(p,a,v,min(ql,zm+.018),19,1)&&p.qh()>af.qh()+1.e-13){
af=p;good=qq zf fg;
}
}
aE+=zm-qp;
if(!good)zn
out=af;eQ zw(eQ,af.qh()-a.qh());zD
}
}
qb bV{
qv I K=18;
qO Bits=bitset<N>;
qk bB{
I l zJ r zJ w zJ m zg J key=-1e90;I fN zg
I br(zp)Z{F fN==1?m-1-i:fN==2?(i+2)%m:i;}
I fq(zp)Z{F fN==1?m-1-i:fN==2?(i+m-2)%m:i;}
};
I cJ,ex,found,cx,big,aD,eR,dj;
long long bA,gf,gg,iU;
J eN,aE;
qk fO{
Z ap&a;
Z bB x;
I ao zk at zk bZ zk lo zk hi zk a6[K]{},bad[K][K][4]{};
ll O zl{},P zl{},d5[K]{},aL[K][K]{},dO[K]{},dP[K]{};
ba e[K]{},eL[K][K]{};
fO(Z ap&q,bB c):a(q),x(c){}
qg get(J ql){
Z I k=x.w,s=x.m;
fill(ao,ao+N,-1);
for zO{
I w=a.a zy;at[w]=bZ[w]=t;
O zy=O[t-1]+V[w].o;P zy=P[t-1]+V[w].p;
}
for(I u zg u<s zf u){
I l=x.l+u*k,r=x.r+x.br(u)*k;
for(zM<k zU){
I v=a.a[l+j],w=a.a[r+j];ao[v]=ao[w]=u;bZ[v]=r+j;bZ[w]=l+j;
a6 zA+=bZ[v]<V[v].l||bZ[v]>V[v].r;
a6 zA+=bZ[w]<V[w].l||bZ[w]>V[w].r;
}
ll a=O[l+k-1]-O[l-1],b=O[r+k-1]-O[r-1],c=P[l+k-1]-P[l-1],d=P[r+k-1]-P[r-1];
dO zA=b-a;dP zA=d-c;
d5 zA=dO zA*(P[r-1]-P[l+k-1])-dP zA*(O[r-1]-O[l+k-1])+b*c-a*d;
for(zM<u zU){
I m[2]={x.l+j*k,x.r+x.br(j)*k},z[2]={l,r};
ll v zg
for(I b zg b<2 zf b)for(I c zg c<2 zf c){
I sign=b==c?1:-1;
if(m zI<z[c])v+=sign*dO zi*dP zA;
qw v+=sign*dO zA*dP zi;
}
aL zi zA=aL zA zi=v;
}
}
for(zC 1;t<n zf t){
I a0=a.a zy,b0=a.a[t+1],i=ao[a0],j=ao[b0];
I a1=a.a[bZ[a0]],b1=a.a[bZ[b0]];
Z qc z=E[a0][b0];
if(i==j){if(i>=0)e za=e za+E[a1][b1]-z;Y;}
if(i>=0)e za=e za+E[a1][b0]-z;
if(j>=0)e zi=e zi+E[a0][b1]-z;
if(i>=0&&j>=0){
Z qc v=E[a1][b1]-E[a1][b0]-E[a0][b1]+z;
eL zP=eL zP+v;eL zi za=eL zi za+v;
}
}
for(I u=1;u zb u){
if(!(u&31)&&zZ)zn
for(I v:V zA.suc){
I p=ao zA,q=ao[v];
if(p<0&&q<0)Y;
if(p<0){a6[q]+=at zA>=bZ[v];Y;}
if(q<0){a6[p]+=bZ zA>=at[v];Y;}
if(p==q){a6[p]+=bZ zA>=bZ[v];Y;}
for(zL<2 zR)for(zM<2 zU){
I qT=i?bZ zA:at zA,right=j?bZ[v]:at[v];
if(qT>=right){
++bad[p][q][i+2*j]zf bad[q][p][j+2*i];
}
}
}
}
zD
}
qg aR(ap&out,J ql){
if(!get(ql))zn
Z qr av=1u<<x.m;
ll c=a.c;ba g{a.g,a.e};
qr state zJ a4 zg I cv zg J bQ=a.qh()+1.e-13;
qg de=qq;
for(qr t=1;t<av zf t){
if(!(t&1023)&&zm+.0005>=ql){de=X;qi;}
zh __builtin_ctz(t),v=state>>i&1,sign=v?-1:1;
ll q=d5 za;ba h=e za;I b=sign*a6 za;
for(zM<x.m zU)if(j!=i){
I m=2*(state>>j&1);
if(m){q+=aL zP;h=h+eL zP;}
b+=bad zP[m+1-v]-bad zP[m+v];
}
c+=sign*q;g.g+=sign*h.g;g.e+=sign*h.e;cv+=b;state^=1u<<i zf bA;
if(cv){++gg;Y;}
if(c>B){++gf;Y;}
if(g.g<=0)Y;
J z=log(J(g.g))-c*bF-zB g.e;
if(z>bQ){bQ=z;a4=state;}
}
ex+=de;
if(!a4)zn
ap q=a;
for(zM<x.m zU)if(a4>>j&1)for(I u zg u<x.w zf u)
swap(q.a[x.l+j*x.w+u],q.a[x.r+x.br(j)*x.w+u]);
q.qQ()zj(q.c>B||abs(q.qh()-bQ)>2.e-12)zn
Bits bc zd zK{
I y=q zT zj(i<zN l||i>zN r||(ci zs&~bc).any())zn
bc.set(y);
}
I k=__builtin_popcount(a4);big zw(big,k);aD zw(aD,k*x.w*2);
dj+=a4==av-1;
for(zL<x.m zR)if(a4>>i&1){
J hx=log(J(max(1,a.g+e za.g)))-(a.c+d5 za)*bF-zB(a.e+e za.e);
if(a.c+d5 za<=B&&hx>a.qh()+1.e-13)++eR;
}
out=q;zD
}
};
qa<bB>fz(Z ap&a,J bw){
qa<bB>af;
Z J ft zw(1,a.g),iy=zB ft;
for(qc[k,m]:{pair<I,I>{1,14},{2,12},{3,10},{1,18},{5,8},{7,7}}){
I qA=k*m zj(2*qA>n)Y;
if(zm>=bw)qi;
I l zk r zl;
for(zC 1;t+k-1 zb t){l zy=1;r zy=n-k+1;
for(zM<k zU){zu a.a[t+j];l zy zw(l zy,zc l-j);r zy zq(r zy,zc r-j);}
}
bB aF;
for(I z=1;z+2*qA-1<=n;z+=k){
if((z&7)==0&&zm>=bw)qi;
for(I y=z+qA;y+qA-1<=n;y+=k)for(I cm:{0,1,2}){
Z bB f{z,y,k,m,0.,cm};
qr hT zg
for(zM<m zU){I a=z+j*k,b=y+f.br(j)*k;
if(l[a]<=b&&b<=r[a]&&l zI<=a&&a<=r zI)hT|=1u<<j;
}
if(__builtin_popcount(hT)<m/2)Y;
qc iW=[&](I t,qg flip){
if(!flip)F a.a zy;
if(z<=t&&t<z+qA){zo(t-z)/k;F hT>>j&1?a.a[y+f.br(j)*k+(t-z)%k]:a.a zy;}
if(y<=t&&t<y+qA){zo f.fq((t-y)/k);F hT>>j&1?a.a[z+j*k+(t-y)%k]:a.a zy;}
F a.a zy;
};
J hk=0.,cV=0.;
for(zM<=m zU){
for(I s:{z+j*k-1,y+j*k-1}){
if(!s||s>=n||(s==z+qA-1&&s==y-1))Y;
qc v=[&](qg l,qg r){ba e=E[iW(s,l)][iW(s+1,r)];F e.g-iy*e.e;};
J z0=v(0,0),all=v(1,1);
hk+=all-z0;cV+=max({z0,all,v(0,1),v(1,0)})-z0;
}
}
J bv=hk+.13*cV+.05*((y-z)*.001*n)+3200*__builtin_popcount(hT);
if(bv>aF.key)aF={z,y,k,m,bv,cm};
}
}
if(aF.l)af.qd(aF);
}
sort(af zz af zE,[](qc a,qc b){F a.key>b.key;});
F af;
}
qg eZ(ap&out,Z ap&a,J ql){
if(n<47||zm+.013>=ql)zn
Z J qp=zm;qg ok=X;J v=a.qh zr
qc q=fz(a,min(ql-.012,qp+.068));
for(qc&s:q){
if(zm+.0012>=ql)qi;
++cJ;fO M(a,s);ap p;
if(M.aR(p,min(ql,zm+.033))&&p.qh()>v+1.e-13){ok=qq;out=p;v=p.qh zr}
}
if(ok){++found;eN zw(eN,v-a.qh());}
aE+=zm-qp;F ok;
}
}

qt fk(J ql){if(zZ)F;qm=af;qF zr hn zr bW::init zr
for(zL<4096 zR){cs za=-log(-log((i+.5)/4096.));cs[i+4096]=-log(-log((4095.+(i+.5)/4096.)/4096.));}
J qp=zm,c8=hm*aa zd(zL zb i)oldW zY=W zY[zt[i+1]];
I bY zJ bT zg ll eI zJ iI zJ hK zJ iB zJ aK zg J a8=qp;qj(qq){
if((ew&15)==0||aB-aK>=250000){a8=zm;aK=aB;}if(a8>=ql)F;
J ai=(a8-qp)/(ql-qp);static qg f5=X;
if(!f5&&ai>.38&&n>=39&&ql-a8>.27){
f5=qq;ap q;
if(dT::eZ(q,af,0,min(ql-.084,a8+.164))&&q.qh()>ae+1.e-13){
qm=q;qN zr qF()zd(zM zb j)oldW[zt zi]=W[zt zi][zt[j+1]];
}
a8=zm zj(a8>=ql)F;ai=(a8-qp)/(ql-qp);
}
static qg er=X;
if(!er&&ai>.58&&n>=49&&ql-a8>.30){
er=qq;ap q;qg got=bV::eZ(q,af,min(ql-.19,a8+.141));
#ifndef BAND_SWITCH_HOLD
if(got&&q.qh()>ae+1.e-13){
qm=q;qN()zf bV::cx;qF zr
for(zM zb j)oldW[zt zi]=W[zt zi][zt[j+1]];
}
#endif
a8=zm zj(a8>=ql)F;ai=(a8-qp)/(ql-qp);
}
c5::fj(ai)zj(c5::bl&&ai>=c5::io){
ap current=qm;J bm=ae;g4::eZ(ql);c5::final(ql);qm=ae>bm+1e-12?af:current;qF zr
for(zL zb i)oldW zY=W zY[zt[i+1]];c5::bl zg a8=zm zj(a8>=ql)F;
ai=(a8-qp)/(ql-qp);}ei r{};r.ac=aF(n+1);I iH=(dZ&2)?aF(fL):3;
for(zM<iH zU){I d=aF(n+1);qc w=[](I k){F W[zt zx][zt[k+1]];}zj(w(d)<w(r.ac))r.ac=d;
}++ew;I lo=n,hi zg I b4=(dZ&2)?ib+aF(hg):4+aF(14);cw aS[64];
zG gW c9;copy_n(zG hA,2,zG bn);qc cD=[&](I e){
zu zt[e],y=zt[e+1];I*p=&W z2;c9.bQ(*p,-zG S*(1+zG a8));};
J T=(dZ&1)?c8:aa*(hm*(1.-ai)+.006*ai);ap ho,gy=qm;
J gx=qm.qh(),gC=ae;J dD=-1e100;I aD zg aq::ff ad{};
bO::g1 wait{},a4{};qg bz=X,dw=X,iS=X,dS=X,contains=X;
qg bA=X,bs=X zd(I k zg k<b4 zf k){r.beta=(k+1==b4)?0.:hV+e9()*(hU-hV);
r.eb=aa*ik*(1.-iz*ai)*e9 zr r.dz=qm.g*bF;zG a8=k;r.cK(wait,k+2<b4,k);r.scan zr
if(k&&bk&&aS[k-1].b==aS[k-1].c&&zG bn[0]&&aF(100)<dn){qc p=&aS[k-1];
if(bk>1){bo<1>(r,p);bo<-1>(r,p);}qw if(dJ()&1)bo<1>(r,p);qw bo<-1>(r,p);}
if(aF(100)<d7&&((dJ()&1)?bo<1>(r):bo<-1>(r)))++dX zj(k)g7::iu(r.ac,r.am);
if(ad.dR){qO qb aq zf cJ;J cA=ad.aE+max(0.,r.am);
qg back=cA+dh*aa<ad.bZ+g7::hc(ad.bj)zj(cm==2)back=back&&k<=2;
if(cm==3)back=back&&ai>.42 zj(back){
++fD;ad.reverse(c9);wait=a4;bz=iS;dw=dS;--k;bA=qq;
r.qM=ad.other;r.qn=ad.bj;r.am=ad.bZ;r.qJ=-1.e100 zf ad.qf;}
ad.dR=X;}if(r.am<-1e10)qi;J qy=qm.qh zr I fx=c9.used;zG a8=k;
a4=wait;iS=bz;dS=dw;bz|=dw;cw q=r.qM;aS zx=q;q.gr zr
cD(q.a);cD(q.b);cD(q.d)zj(q.b!=q.c)cD(q.c);lo zq(lo,q.a);hi zw(hi,q.d);q.apply()zf dN;
qc cN=[&](zp){I&w=W zY[zt[i+1]];c9.dm(w);oldW zY=w;};
cN(q.a);cN(q.d);cN(q.a+q.d-q.c)zj(q.b!=q.c)cN(q.a+q.d-q.b);qN zr r.ac=r.qn;
if((bO::cm&1)&&k+1<b4)dw=wait.apply(q,r.ac);J val=qm.qh zr bW::sample(r.ac,val);
if(val>dD){ho=qm;dD=val;aD=k+1;bs=bA;contains=bz zj(bA)++aq::gN;}
if(aq::cm&&ad.qf<aq::fu&&r.am-r.qJ<aq::gG*aa&&k+1<b4){
J aE=(val-qy)*an zj(aE<r.qJ-aq::fM*aa){
ad.aY=q;ad.other=r.bg;ad.qR=fx;ad.aE=aE;ad.bj=r.aG;
ad.bZ=r.qJ-aq::hj*r.eb*3.;ad.dR=qq;}}
if((dN&63)==0||aB-aK>=250000){a8=zm;aK=aB zj(a8>=ql)qi;}if(dZ&4){
J cW=(val-gx)*an-min(0,W[zt[r.ac]][zt[r.ac+1]]);
if((bO::cm&4)&&k+1<b4)cW+=wait.gB()zj(cW<-(h8*aa+dV*T)&&!ad.dR)qi;}}
c9.hS()zj(bW::qf)bW::cC(bW::qf>=b4)zf bT;
if(aD&&dD>gx+T/an*gw[dJ()&65535]){qm=ho zj(dD!=gx){++bY;iI+=aD;}qw++iB;
if(ae>gC){++eI zj(contains)++bO::fC zj(bs)++aq::d4;}}qw{++hK;
qm=gy;}if((dZ&1)&&bT>=fn){J target=ij*pow(1.-ai,fm)+ea;
c8=qS(c8*exp(dM*(target-J(bY)/bT)),.004*aa,iG*aa);bY=bT zg}
if((dZ&8)&&qm.qh()<ae-24.*T/an){qm=af;lo zg hi=n;}if(hi>lo){if((hi-lo)*12>n)qF zr
qw bt(lo+1,hi)zd(zh lo;i<=hi zR)oldW zY=W zY[zt[i+1]];}bW::sync zr}}qb hZ{
qO qb c5;I cp zk dy zk dK zk first zl zk ht[f8*8];ll cI zk dk,au,ep,hR;
bC by zl;qk g6{ll qh;U qI;I aO,k;}ag[f8*2];I gm(I t,Z bC&al){I d=t-1;
for(;;){I b=first zy[d],cf zQ(zL<8 zR)cf+=__builtin_popcountll(al zT&by zI zT);
I qf=t-1-(b-dK zI)+cf zj(qf==dK zI)F b zj(qf<0||qf>=d)F 0;d=qf;}}
qg aR(J ql,I av,qg ay,ll a7){++dk;aQ*ar=GA,*qn=GB;
aQ&bu=ar[0];bu={};I qC zk l zk o zk p zk freq zW zd zK{cp za=i;
o za=ay?zX p:zX o;p za=ay?zX o:zX p;}sort(cp+1,cp+n+1,[&](I x,I y){
I z=o ze*p zs-o zs*p ze;F z?z<0:x<y;})zd(zL zb i){cnt za zg bb za={};qD za={};by za={};}
U bf zJ cd=479811351;ll dF=dq;op[0]zQ zK{zu cp za;qC ze=i;
dy za=ay?n+1-zc l:zc r;l za=ay?n+1-zc r:zc l;
++freq[dy za];qD[l za].set(i);by[dy za].set(i)zj(!(i&31))bu.aT[i/32]=bf;
op za=(U(p ze)<<32)+o ze;dF+=ll(I(bf))*p ze;bf+=op za;cd^=cd<<13;cd^=cd>>7;cd^=cd<<17;
bM za=cd;bu.al.set(i);bu.qI^=bM za;}for zK{zu cp za;cI za zg
for(zo 1;j<i zU){I y=cp zi zj(dy za<=l zi||(ay?ci z2:aI z2))
cI za+=o ze*p zs-o zs*p ze;}dF+=cI za;Z qc&qG=ay?zc suc:zc aT;
if(qG zF)bu.aM.set(i)zd(I y:qG){
zo qC zs zj(!bb za.b8(j)){bb za.set(j);fG zi[cnt zi++]=i;}}freq za+=freq[i-1];dK za=i-freq za;
for(zM<8 zU){qD za.a zi|=qD[i-1].a zi;by za.a zi|=by[i-1].a zi;}}if(dF>a7)zn
for(zC n;t;--t)for(I d zg d zb d)first zy[d]=dK zy<=d?t:first[t+1][d];
for(zM<=n/8 zU)for(I k=1;k<256 zf k){zh j*8+__builtin_ctz(k);table zi zx=table zi[k&(k-1)]+(i<=n?op za:0);}
I qf=1,sz=8;qj(sz<8*av)sz*=2;aJ[0].dc=dF zd zO{if(zZ)zn
I ef zg ll c3=a7;qU(ht,0,sz*qE(I));qc fY=[&](){++hR;
qB(ag,ag+av,ag+ef,[](Z g6&a,Z g6&b){
F a.qh==b.qh?a.qI<b.qI:a.qh<b.qh;});c3=ag[av].qh;ef=av;qU(ht,0,sz*qE(I));
for(zM<ef zU){I u=ag zi.qI&(sz-1);qj(ht zA)u=(u+1)&(sz-1);ht zA=j+1;}}zd(I g zg g<qf zf g){
if(!(g&63)&&zZ)zn qc&z=ar[g];I b=gm(t,z.al)zf au zd(zL<8 zR){
U qx=z.aM zT&qD zy zT&by zI zT;qj(qx){I k=i*64+qo(qx);qx&=qx-1 zf ep;
U a=qy(z,k);ll aL=ll(I(op zx))*I(a>>32)-ll(I(a))*I(op zx>>32)-cI zx;
ll v=aJ[g].dc+aL zj(v>c3)Y;U qI=z.qI^bM zx;I u=qI&(sz-1);qj(ht zA){
qc&bm=ag[ht zA-1]zj(bm.qI==qI){bC x=z.al,y=ar[bm.aO].al;x.gq(k);y.gq(bm.k);
if(!memcmp(&x,&y,qE x))qi;}u=(u+1)&(sz-1);}if(!ht zA){ht zA=++ef;ag[ef-1]={v,qI,g,k};}
qw if(v<ag[ht zA-1].qh)ag[ht zA-1]={v,qI,g,k}zj(ef==av*2)fY zr}}}if(!ef)zn
if(ef>av)fY zr qf=ef zd(zM<ef zU){qc u=ag zi;I k=u.k;
dE zy zi=(u.aO<<9)|k;aJ zi.dc=u.qh;
qc&y=qn zi;y=ar[u.aO];y.qI=u.qI;y.al.gq(k);y.aM.gq(k)zd(I d zg d<cnt zx zf d){
I v=fG zx[d]zj(!y.al.aN(bb[v]))y.aM.set(v);}for(I d=(k>>5)+1;d<=n/32 zf d)y.aT[d]-=op zx;}
swap(ar,qn);}ap q=qm zd(zh n,h zg i;--i){I z=dE za[h];q.a[ay?n+1-i:i]=cp[z&511];h=z>>9;}
q.qQ()zj(q.c!=aJ[0].dc||q.c>a7)zn qg bc zW zd zK{
zu q zT zj(!x||x>n||bc ze||zc l>i||zc r<i)F X zd(z1)if(!bc zs)zn
bc ze=qq;}qm=q;qN zr zD}qt find(J ql){for(I av:{128,1024,4096})for(I r zg r<2 zf r){
if(ah||zZ)F;aR(ql,av,r,av==128?ak.c:B);}}}qb h3{qO qb c5;
qg hv(Z zH&p,I*qy,I*bL,J ql,ap&res){qv I Q=11;
I n0=p zv,q zJ l[Q]={},a[Q]zk o[Q]zW,cj zW,aA zW,cT zl[Q]={};U bH[Q],gA=1;{
qO qb ee zd(zh 1;i<=n0;i++){ao za=gS za=bE za zg
for(zo i+1;j<=n0;j++)if(aI[ak.a[p[i-1]]][ak.a[p[j-1]]])target za[bE za++]=j;}
for(zh n0;i;--i)++aK,cy(i)zd(zh 1;i<=n0;i++)if(ao za)gS[ao za]=i;
for(zh 1;i<=n0;i++)if(!ao za){if(q==Q)F X zd(zo i;j;j=gS zi){I y=ak.a[p[j-1]];
o[q][l[q]+1]=o[q][l[q]]+zN o;a[q][l[q]++]=y;}q++;}}I first zW,dF zk qP zl zd(I k zg k<n0;k++){
if(k)cj zx=cj[k-1]+(p zx!=p[k-1]+1)zj(k&&cj zx!=cj[k-1])first[cj zx]=k;aA[cj zx]=k;
zu ak.a[p zx];dF ze zg qP ze=n0-1;qj(dF ze<n0&&!b2[dF ze].b8(x))dF ze++;
qj(qP ze>=0&&!b2[qP ze].b8(x))qP ze--;}if(q<2)zn I m=cj[n0-1],D zJ hW[Q][Q];
for(zL<q;i++){bH za=gA zj(gA>(~U(0))/(l za+1))zn gA*=l za+1;
for(zM<i;j++)hW zP=D,D+=(l za+1)*(l zi+1);
for(I k:p)for(I y zg y<l za;y++)if(ci[ak.a zx][a za zs])cT[ak.a zx]za=y+1;}Z ll fc=1LL<<60;
if(ll(D)*(m+1)>1300000||m>12||ll(n0+1)*D>4500000)zn I qR[Q],qA zg
for(zL<q;i++)qR za=qA,qA+=l za+1;qa<ll>d((m+1)*D),f((m+1)*D),as(m*qA*q),mu(as zv);
ll gI zW;qc c4=[&](I b,zp,I s,I j){F((b*qA+qR za+s)*q+j);};
qc cZ=[&](I k,zp,I s,I j,I t){I y=a za[s];qc&x=V zs;
qg fail=cT zs zi>t||max({s+t,dF zs,first[cj zx]})>min({s+t+n0-l za-l zi,qP zs,k});
F 4000000000LL*fail+ll(o za[s]+qy zx+(q-1)*o zi zy)*x.p+ll(bL zx)*x.o;}zd(I b zg b<m;b++){
I v=aA zI;I gp=bL[v]-bL[v+1],go=qy[v+1]-qy[v]zd(zL<q;i++){ll x zQ(I z=1;z<=l za;z++){
qc&u=V[a za[z-1]];x+=ll(gp)*u.o-ll(go)*u.p zd(zM<q;j++)if(i!=j)as[c4(b,i,z,j)]=-x;}}}I bl=m?20:0;
for(I it zg it<=bl;it++){fill(d zz d zE,fc);fill(f zz f zE,fc);fill(mu zz mu zE,fc);
for(zh 1;i<q;i++)for(zM<i;j++){I w=l zi+1,h=hW zP;d[h+D*m+l za*w+l zi]=f[h]zg
for(I b=m;b>=0;b--)for(I s=l za;s>=0;s--)for(zC l zi;t>=0;t--){I r=h+D*b+s*w+t,k=aA zI;ll&v=d[r];
if(b<m)v=d[r+D]+as[c4(b,i,s,j)]+as[c4(b,j,t,i)]zj(s<l za)v zq(v,d[r+w]+cZ(k,i,s,j,t));
if(t<l zi)v zq(v,d[r+1]+cZ(k,j,t,i,s));}
if(it<bl)for(I b zg b<m;b++)for(I s zg s<=l za;s++)for(I t zg t<=l zi;t++){
I r=h+D*b+s*w+t,k=aA zI,u=c4(b,i,s,j),v=c4(b,j,t,i)zj(s<l za)f[r+w]zq(f[r+w],f[r]+cZ(k,i,s,j,t));
if(t<l zi)f[r+1]zq(f[r+1],f[r]+cZ(k,j,t,i,s));ll z=f[r]+as zA+as[v];f[r+D]zq(f[r+D],z);z+=d[r+D]-d[h];
mu zA zq(mu zA,z);mu[v]zq(mu[v],z);}if(zZ)zn}for(I b=m-1;b>=0;b--){I df=aA zI+1;
qa<ll>u(qA),cn((q+1)*(df+1),fc),gH(cn)zd(zL<q;i++)for(I s zg s<=l za;s++){
for(zM<q;j++)if(j!=i)u[qR za+s]-=as[c4(b,i,s,j)];}I W=df+1;cn[0]=gH[q*W]zg
for(I k zg k<q;k++)for(I y zg y<=df;y++){I a=k*W+y,z=(q-k)*W+y zj(cn[a]!=fc)for(I s zg s<=min(l zx,df-y);s++)
cn[a+W+s]zq(cn[a+W+s],cn[a]+u[qR zx+s])zj(gH[z]!=fc)for(I s zg s<=min(l[q-1-k],df-y);s++)
gH[z-W+s]zq(gH[z-W+s],gH[z]+u[qR[q-1-k]+s]);}gI zI=gI[b+1]+cn[q*W+df]zj(it==bl)Y;
for(zL<q;i++)for(I s zg s<=l za;s++){ll h=fc;
for(I v zg v+s<=df;v++)if(cn[i*W+v]!=fc&&gH[(i+1)*W+df-s-v]!=fc)
h zq(h,cn[i*W+v]+gH[(i+1)*W+df-s-v])zj(h==fc)Y;ll gP=h+u[qR za+s]-cn[q*W+df];
for(zM<q;j++)if(i!=j)gP+=mu[c4(b,i,s,j)]zd(zM<q;j++)if(i!=j){
I k=c4(b,i,s,j);ll z=(gP/q-mu zx)/(m+1);as zx+=z zj(abs(as zx)>(1LL<<45))zn}}}}
qa<ll>().swap(f);qa<ll>().swap(d);qa<ll>h5((n0+1)*D)zd(zh 1;i<q;i++)for(zM<i;j++){
I w=l zi+1,h=hW zP zd(I k=n0-1;k>=0;k--){I b=cj zx,im=aA zI==k&&b<m;
for(I s=l za;s>=0;s--)for(zC l zi;t>=0;t--){I r=h+D*k+s*w+t;qc get=[&](I x,I y){
F h5[D*(k+1)+h+x*w+y]+(im?as[c4(b,i,x,j)]+as[c4(b,j,y,i)]:0LL);};ll z=get(s,t);
if(k==s+t+n0-l za-l zi)z+=4000000000000LL;
if(s<l za&&b2 zx.b8(a za[s])&&cT[a za[s]]zi<=t)z zq(z,get(s+1,t)+cZ(k,i,s,j,t));
if(t<l zi&&b2 zx.b8(a zi zy)&&cT[a zi zy]za<=s)z zq(z,get(s,t+1)+cZ(k,j,t,i,s));h5[r]=z;}}
if(zZ)zn}qk bN{ll aE;U key;I qK,aO;};qa<bN>bR={{0,0,0,-1}};
I ht zq(n0+2,19);zH index(1<<ht);qa<pair<ll,I>>cE={{0,0}};I ef zg qj(!cE zF){
pop_heap(cE zz cE zE);qc[f,g]=cE.back zr cE.pop_back()zj(bR[g].qK<0)Y;
bR[g].qK=~bR[g].qK zj(!(++ef&255)&&zZ)zn bN qm=bR[g];I x[Q],k zJ ft zg
for(zL<q;i++)x za=qm.key/bH za%(l za+1),k+=x za,ft+=o za[x za]zj(k==n0){res=ak;
qj(k)res.a[p[--k]]=~bR[g].qK,g=bR[g].aO;zD}for(zL<q;i++)if(x za<l za){
I y=a za[x za]zj(!b2 zx.b8(y))Y;qg ok=qq zd(zM<q;j++)if(x zi<cT zs zi)ok=X;
if(!ok)Y;U key=qm.key+bH za;I h=(key*0xd15503cb18acdeb7ULL)>>(64-ht);
qj(index[h]&&bR[index[h]].key!=key)h=(h+1)&((1<<ht)-1);
ll d5=qm.aE+ll(ft+qy zx)*zN p+ll(bL zx)*zN o zj(!index[h]){if(bR zv>=200000){zn}
index[h]=bR.qu zr bR.qd({1LL<<60,key,0,0});}I id=index[h];qc&u=bR[id]zj(u.qK<0||u.aE<=d5)Y;
u={d5,key,y,g};I z0=k+1==n0?m:cj[k+1],h0=D*(k+1);ll hp=d5*(q-1)+gI[z0]zf x za;
for(I z=1;z<q;z++)for(zM<z;j++)hp+=h5[h0+hW[z]zi+x[z]*(l zi+1)+x zi];--x za;
if(cE zv>=450000)zn cE.emplace_back(-hp,id);push_heap(cE zz cE zE);}}zn}
ll au,ep;I hs,de;qg ip(Z zH&p,J ql){I m=p zv zj(m<=1)zD
I qC zk qy zk bL zk lo zk hi zl;bC all zd zK qC[ak zT]=i;
for(zp:p)all.set(ak zT);U qI zJ random=37499816439ULL zd(zM<m zU){
zu ak.a[p zi],l=zc l,r=zc r;bb ze={};
for(z1)if(all.b8(y))bb ze.set(y);qw l zw(l,qC zs+1);
for(I y:zc suc)if(!all.b8(y))r zq(r,qC zs-1);
lo ze=l;hi ze=r zd(I t zg t<m zf t)if(l<=p zy&&p zy<=r)b2 zy.set(x);
random^=random<<13;random^=random>>7;random^=random<<17;bM ze=random;qI^=random;}I o zJ w zg
for zK if(!all.b8(ak zT))w+=V[ak zT].p zd(zh 1,t zg i zb i){zu ak zT;
if(all.b8(x)){qy zy=o;bL[t++]=w;}qw o+=zc o,w-=zc p;}ap q zj(hv(p,qy,bL,ql,q))goto fA;{
bC iP zW zd(I z:p){I y=ak.a[z]zd(I h:p){zu ak.a[h];
if(y==x||hi ze>hi zs||ci z2||ci zs ze)Y;qg ok=qq;
for(I a:zN suc)if(all.b8(a)&&!aI ze[a]&&lo[a]<=hi ze){ok=X;qi;}if(!ok)Y;
I a=zN o-zc o,b=zc p-zN p;ll d=ll(zN o)*zc p-ll(zc o)*zN p zj(a<0||b<0){if(d<=0||m>96)Y;
for(zC 1;t<=n&&d>=0 zf t)if(t!=x&&t!=y){I gh=all.b8(t)?lo zy:qC zy,bU=all.b8(t)?hi zy:qC zy;
if(bU>max(lo ze,lo zs)&&gh<hi ze)
d+=min(0LL,ll(a)*V zy.p+ll(b)*V zy.o);}}if(d>0||(d==0&&x<y))iP zs.set(x);}if(zZ)zn}
qk fP{bC al;U h;I bi;ll val;};qa<fP>a,b;qa<qr>trace;
static I dQ[1<<17];I qp zl;a.assign(1,fP{all,qI,0,0});trace.clear()zd(I t zg t<m zf t){
qp zy=trace zv zj(qp zy>12000000)zn qU(dQ,0,qE dQ);b.clear zr
for(zM<(I)a zv zU){if(!(++au&63)&&zZ)zn qc&u=a zi;bC aM;
for(I z zg z<8 zf z){U f=u.al.a[z]&b2 zy.a[z];qj(f){I y=z*64+qo(f);f&=f-1;
if(!u.al.aN(bb zs))aM.set(y);}}for(I z zg z<8 zf z){U f=aM.a[z];qj(f){
I y=z*64+qo(f);f&=f-1 zj(aM.aN(iP zs))Y zf ep;
ll qh=u.val+ll(u.bi+qy zy)*zN p+ll(bL zy)*zN o;bC al=u.al;al.gq(y);U h=u.h^bM zs;
I id=h&131071;qj(dQ[id]){qc&v=b[dQ[id]-1]zj(h==v.h&&!memcmp(&v.al,&al,qE al))qi;
id=(id+1)&131071;}if(!dQ[id]){if(b zv==65536)zn b.qd({al,h,u.bi+zN o,1LL<<61});
dQ[id]=b.qu zr trace.qd(0);}I k=dQ[id]-1 zj(qh<b zx.val)b zx.val=qh,trace[qp zy+k]=(j<<9)|y;}}}
if(b zF)zn a.swap(b);}q=ak;
for(zh m-1,k zg i>=0;--i){qr h=trace[qp za+k];q.a[p za]=h&511;k=h>>9;}}fA:
q.qQ zr I bc zW zd zK{zu q zT zj(x<1||x>n||bc ze||zc l>i||zc r<i)zn
for(z1)if(!bc zs)zn bc ze=1;}if(q.c<ak.c){qm=q;qN zr}zD}
qt eZ(J ql){qa<qa<I>>a9(1)zd zK a9[0].qd(i);
qj(!a9 zF&&zm<ql){qc p=qM(a9.back());a9.pop_back zr I m=p zv,a zJ b zJ af zg
for(zL<m zR){I lo=n,hi zQ(zo i;j<m zU){qc&v=V[ak.a[p zi]];lo zq(lo,v.l);hi zw(hi,v.r);
if(i&&lo<=p[i-1])qi zj(j+1<m&&hi>=p[j+1])Y;I d zq(j+1-i,m-j-1+i)zj(d>af)af=d,a=i,b=j+1;}}if(af){
a9.emplace_back(p.qs()+a,p.qs()+b);p.erase(p.qs()+a,p.qs()+b);a9.qd(qM(p));}qw{
++hs zd(zM<m zU)b2 zi={};de+=ip(p,ql);}}}}qb h4{I cB zg qg aL(I x,I y){
F zc r<zN l||(aI ze&ci zs).any zr}qt eZ(){for zS{
cB+=erase_if(zc suc,[&](I y){F aL(x,y);});erase_if(zc aT,[&](I y){F aL(y,x);});}}}
qb SP{
qk bI{I O,P;zH v;};
I iv,iD,eY;
qg qy(Z bI&a,Z bI&b){F ll(a.P)*b.O>ll(b.P)*a.O;}
qa<qa<I>>b3(bitset<N>al,qg gl){
qa<qa<I>>z;
qj(al.any()){
size_t x=al._Find_first zr al.qF(x);z.emplace_back(1,x);qc&v=z.back zr
for(size_t i zg i<v zv zR){
I u=v za;qc qx=ci zA|aI zA;qx=(gl?qx:~qx)&al;al^=qx;
for(size_t y=qx._Find_first zr y<N;y=qx._Find_next(y))v.qd(y);
}
}
F z;
}
qg aR(Z zH&eK,qa<bI>&out,J ql){
if(zZ)zn
++eY zj(eK zv==1){zu eK[0];out.qd({zc o,zc p,{x}});zD}
bitset<N>qx zd(I x:eK)qx.set(x);
qc z=b3(qx,qq);qg b9=z zv>1;
if(!b9){
z=b3(qx,X)zj(z zv==1)zn
sort(z zz z zE,[](Z zH&a,Z zH&b){F aI[a.front()][b.front()];})zf iD;
}qw++iv;
for(Z qc&v:z){
qa<bI>p zj(!aR(v,p,ql))zn
for(qc&j:p){
out.qd(qM(j));
qj(!b9&&out zv>=2&&qy(out.back(),out[out zv-2])){
bI b=qM(out.back());out.pop_back zr qc&a=out.back zr
a.O+=b.O;a.P+=b.P;a.v.insert(a.v zE,b.v zz b.v zE);
}
}
}
if(b9)stable_sort(out zz out zE,qy);
zD
}
qg ir(ap&q,J ql){
for zS if(zc l>1+(I)ci ze.qf()||zc r<n-(I)aI ze.qf())zn
zH z(n);iota(z zz z zE,1);qa<bI>eu;
if(!aR(z,eu,ql))zn
I p zJ at zW zd(Z qc&b:eu)for(I x:b.v){at ze=++p;q.a[p]=x;}
if(p!=n)zn
for zS{if(at ze<zc l||at ze>zc r)F X zd(I y:zc suc)if(at ze>=at zs)zn}
q.qQ zr zD
}
qt dp(){if(n<20)F;ap z zj(ir(z,zm+.014)&&z.c<=B){qm=z;qN zr}}
}

I main(){read zr ak.c=1LL<<62;construct(0.)zj(n>1){for(zL<65536 zR)gw za=log((i+.5)/65536.);
for(zL<8&&(!ah||i<2)zR)construct(e9()*.25)zj(!ah)SP::dp()zj(!ah){dr::fl zr construct(0.,qq);
if(!ah){qm=ak;f2(bK*.8);}if(!ah)g0::aC(bK*.81)zj(!ah)h3::eZ(bK*.26);
if(!ah)hZ::find(bK*.68);}qm=ak;qF()zj(!ah)ej(zm,bK,qq);
if(ah&&zm+.002<bK){h4::eZ zr qm=af;qF zr hr(Q+n*85000.);J fr=.09;
eJ zr J a8=zm;ej(a8,a8+(bK-a8)*fr,X);fk(bK);}}qc&res=ah?af:ak;

for zK printf("%d%c",res zT," \n"[i==n]);}
