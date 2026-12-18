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
#define qe count
#define qf inline
#define qg bool
#define qh value
#define qi next
#define qj end
#define qk struct
#define ql begin
#define qm while
#define qn break
#define qo cur
#define qp true
#define qq __builtin_ctzll
#define qr size
#define qs start
#define qt void
#define qu constexpr
#define qv else
#define qw mask
#define qx unsigned
#define qy before
#define qz include
#define qA high
#define qB nth_element
#define qC rank
#define qD release
#define qE sizeof
#define qF span
#define qG reset
#define qH size_t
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
#define zg =0;
#define zh I i=
#define zi ;if
#define zj [j]
#define zk [N]
#define zl cpu()
#define zm F X;
#define zn I j=
#define zo I i
#define zp ();
#define zq [y]
#define zr =min
#define zs .qr()
#define zt I x=
#define zu .ql(),
#define zv qo.a
#define zw =max
#define zx [k]
#define zy .qj()
#define zz [t]
#define zA .set(i);
#define zB I t=
#define zC F qp;
#define zD .empty()
#define zE [u]
#define zF .000002*
#define zG qa<I>
#define zH ab::
#define zI =0,
#define zJ (zh 1;i zb i)
#define zK zo zg i
#define zL I j zg j
#define zM V zq.
#define zN zf i
#define zO zk,
#define zP (zt 1;x zb x)
#define zQ =0 ze
#define zR .a za
#define zS (zB 1;t zb t)
#define zT za zj
#define zU (zn 1;j zb j)
#define zV zk={}
#define zW V za.
#define zX zf j
#define zY [zv za]
#define zZ I y:zc aY
#define z1 zd zq
#define z2 zc r
#line 16 "ImplicationClosure-short.cpp"
qQ qb std;qQ ll=long long;qu I N=508;J bI=4.52;
qf J zl{F clock()*(1./CLOCKS_PER_SEC);}qb g5{char ev[1<<16];zt 0,y zg
qf I qi(){if(x>=y){x zg y=(I)fread(ev,1,qE ev,stdin)zi(!y)F 0;}F ev[x++];}
ll read(qg f=X){I c=qi zp qm(c<=32&&c)c=qi zp ll a zg qm(c>='0'&&c<='9'){a=a*10+c-'0';c=qi zp}
if(f){I k=1000;a*=k zi(c=='.'){c=qi zp qm(c>='0'&&c<='9'){k/=10;a+=k*(c-'0');c=qi zp}}}F a;}}
uint64_t dj=14536031621304249141ULL;qf uint32_t dG(){dj^=dj<<7;dj^=dj>>9;F(uint32_t)dj;}
qf I aR(I n){F I((uint64_t(dG())*n)>>32);}qf J e9(){F(dG()+.5)*0x1p-32;}
qk bM{I g,e;};qf bM operator+(bM a,bM b){F{a.g+b.g,a.e+b.e};}
qf bM operator-(bM a,bM b){F{a.g-b.g,a.e-b.e};}qk eh{I l,r,o,p;zG aY,suc;};
I n,m;ll B,dk;J b3;eh V zk;I Q;bM E zk zk;I aO zO nt;bitset<N>cc zO aI zk;I dl zk;
qk am{I a zV;ll c zg I g zI e zg qt qR(){c=dk;g=Q;e zg ll o zQ zJ{
zt a za;c+=o*zc p;o+=zc o;bM s=E[a[i-1]]zd;g+=s.g;e+=s.e;}}
J qh()Z{F(g==0&&n>1?-60.:log((J)max(g,1)))-c*b3-zF e;}}qo,aj,ad;
J af=-1e60;qg ah=X;qt read(){qQ g5::read;n=read zp ll L=read zp B=read zp b3=1./B;
for zJ{Q+=read(1);eh&h=V za;h.o=read zp h.p=read zp dk+=L*h.p+read()*h.o;}
for zJ for zU E zT.g=read(1);
for zJ for zU E zT.e=read(1);m=read zp
for(zh 1;i<=m zN){I u=read(),v=read zp V zE.suc.qc(v);V[v].aY.qc(u);}I cnt zk;
for zJ{zW l=read zp zW r=read()zi(!(cnt za=(I)zW aY zs))aO[nt++]=i;}for(zK<n zN){
zt aO za;zc l zw(zc l,1+(I)cc zd.qe());
for(I y:zc suc){zM l zw(zM l,zc l+1);cc zq|=cc zd;cc zq zd=qp zi(!--cnt zq)aO[nt++]=y;}}
for(zh n-1;i>=0;--i){zt aO za;z2 zr(z2,n-(I)aI zd.qe());
for(zZ){zM r zr(zM r,z2-1);aI zq|=aI zd;aI zq zd=qp;}++dl[z2];}}qt qP(){
if(qo.c<ad.c)ad=qo zi(qo.c<=B){J v=qo.qh()zi(v>af){ah=qp;aj=qo;af=v;}}}
qb dm{qk gX{I u,dF;ll eH;};qk Cut{qa<gX>dp[N+2];I eN[N+2],c0[N+2],q[N+2];
static qu I S zI T=N;qt c2(I x,I y,ll az){
dp zd.qc({y,I(dp zq zs),az});dp zq.qc({x,I(dp zd zs)-1,0});}qg bfs(){
qV(eN,0,qE eN);eN[0]=1;q[0]zg I h zI t=1;qm(h<t){zt q[h++];
for(qd&a:dp zd)if(a.eH>0&&!eN[a.u])eN[a.u]=eN zd+1,q[t++]=a.u;}F eN[T];}ll push(I x,ll az){
if(x==T)F az ze(I&k=c0 zd;k<(I)dp zd zs zf k){gX&a=dp zd zx zi(a.eH>0&&eN[a.u]==eN zd+1){
ll z=push(a.u,min(az,a.eH))zi(z>0){a.eH-=z;dp[a.u][a.dF].eH+=z;F z;}}}eN zd zg F 0;}qt eY(){
qm(bfs()){qV(c0,0,qE c0);qm(push(S,1LL<<60)>0){}}}};Cut fX;I cO zO cH;J pr zk;
qt e5(Z zG&s){ll O zI P=0 zf cH;
for(I x:s)O+=zc o,P+=zc p,cO zd=cH,fX.dp zd.clear()zi(s zs>1){
fX.dp[0].clear zp fX.dp zk.clear()ze(I x:s){ll z=zc p*O-zc o*P;
if(z>0)fX.c2(0,x,z);qv if(z<0)fX.c2(x,N,-z)ze(zZ)if(cO zq==cH)fX.c2(x,y,1LL<<58);}
fX.eY zp zG a,b ze(I x:s)(fX.eN zd?a:b).qc(x);
if(!a zD&&!b zD){e5(a);e5(b);F;}}J f=5.*P/(O+5.*P)ze(I x:s)pr zd=f;}
qt fm(){zG all(n);iota(all zu all zy,1);e5(all);}}qg iH(I l,I r,J qj){
I k=r-l+1 zi(k<2||k>20)zm I id zV,pr[21]={},ok[21]={};I a[21];
for(zK<k zN){zt zv[l+i];a za=x;id zd=1<<i;}for(zK<k zN){
zt a za ze(zZ)pr za|=id zq ze(zL<k zX)if(l+j>=zc l&&l+j<=z2)ok zj|=1<<i;}
Z I L=1<<k;qu ll fV=1LL<<61;static ll f[1<<20];static I fy[1<<20];static qx char cf[1<<20];
fill(f+1,f+L,fV);f[0]zg fy[0]zQ(I s zg s<L-1 zf s)if(f[s]!=fV){if((s&8191)==0&&zl>qj)zm
I v=ok[__builtin_popcount(s)]&~s;qm(v){zn __builtin_ctz(v);v&=v-1 zi(pr zj&~s)Y;
zB s|(1<<j);eh&h=V[a zj];ll g=f[s]+ll(fy[s])*h.p zi(g<f zz){f zz=g;fy zz=fy[s]+h.o;cf zz=j;}}}
if(f[L-1]==fV)zm I z=L-1 ze(zh r;i>=l;--i){zn cf[z];z^=1<<j;zv za=a zj;}zC}
qt f3(J qj){I gF zI l=1 ze(zh 1;i<=n&&zl<qj zN){gF zw(gF,V zY.r);
if(gF==i){iH(l,i,qj);l=i+1;}}qo.qR zp qP zp}qb bG{qQ Bits=bitset<N>;qQ U=uint64_t;
qk Lot{U free[8]{},aJ zg I qi zO qI zO qA zI aZ zI qC zg qt open(){qi[0]=1 ze zS{
qi zz=t+1;qI zz=t-1;I q=t>>6;free[q]|=U(1)<<(t&63);aJ|=U(1)<<q;}qI[n+1]=n;}qt put(I x){
I q=x>>6;U ax=free[q]&(~U(0)<<(x&63))zi(!ax){U qw=aJ&(~U(0)<<(q+1))zi(!qw){qA=n+1;F;}
q=qq(qw);ax=free[q];}zn q*64+qq(ax);free[q]^=ax&-ax zi(!free[q])aJ^=U(1)<<q;
qA zw(qA,j)zi(j<=aZ){--qC zi(j==aZ)aZ=qI zj;}qi[qI zj]=qi zj;qI[qi zj]=qI zj;}
I qs(I d){if(d<=0)F 1;qm(qC<d)++qC,aZ=qi[aZ];qm(qC>d)--qC,aZ=qI[aZ];
F aZ+1;}};Bits bz(Z I*eM,I k){if(k<1||k>n)F{};I l=1,r=n+1-k;Bits hD,aY,dh;
for(zK<k zN){zt eM za zi(hD zd||aY zd)F{};l zw(l,zc l-i);r zr(r,z2-i)zi(l>r)F{};
hD.set(x);aY|=cc zd;dh|=aI zd;}aY&=~hD;dh&=~hD zi((aY&dh).any())F{};I bl zk{},link zk{};
for zJ if(!hD za){if(aY za)l zw(l,zW l+1)zi(dh za)r zr(r,zW r-k);I d=aY za?1:zW r;
link za=bl[d];bl[d]=i;}if(l>r)F{};Lot p;p.open zp I m zI delta zk{}ze(I b=1;b zb b){
for(zn bl[b];j;j=link zj){p.put(dh zj?n+1:V zj.l)zf m;}I h=b-k+1 zi(!m||p.qA<h)Y;
#line 77 "ImplicationClosure-short.cpp"
int lo=p.start(h-m),hi=min(b+1,p.high);assert(lo>=1&&lo<=hi);++delta[lo];--delta[hi+1];}Bits ans;
for(zB 1,v zg t<=r zf t){v+=delta zz zi(!v&&t>=l)ans.set(t);}F ans;}}qb g2{qu I K=20;
qQ U=qx;I left zO right zO cE zk zO cQ zk[K],eR zk[K],ay zO cL zk;
ll as,ep,ic;I width;qg fJ(J qj){for zJ{if(!(i&31)&&zl>qj)zm
qd bz=bG::bz(&i,1)zi(bz.none())zm I a=1,b=n;qm(!bz[a])++a;
qm(!bz[b])--b;left za=a;right za=b;}fill(dl,dl+n+1,0)ze zJ{
zW l=left za;zW r=right za zf dl[right za];}zC}ll dM[K][2][1024];
qf ll at(I s,I c,I j){F cE[cQ[s][c]][cQ[s]zj];}qg bg(J qj){width zg
I id zV,qS zV,qU zg fill(ay,ay+n+1,0);fill(cL,cL+n+1,0)ze zS{
for zP if(zc l==t){I h=__builtin_ctz(~U(qU))zi(h==K){width=K+1;zm}
width zw(width,h+1);id zd=h;qU|=1<<h ze(zn t;j<=z2 zX)cQ zj[h]=x;cL[z2]|=1<<h;}
ay zz=qU;qU^=cL zz;}if(zl>qj||!width)zm ll lower=dk ze zJ for(zn 1;j<i zX){
I u=zW o*V zj.p,v=V zj.o*zW p;I aj=(aI zT||zW r<=V zj.l)?u:(aI zj za||V zj.r<=zW l)?v:min(u,v);
lower+=aj;cE zT zw(0,u-aj);cE zj za zw(0,v-aj);}if(lower>B)zm
Z I qr=1<<width,ax=width/2,lo=1<<ax,hi=qr>>ax;I cl[K+1]={},bh zI fp zg
zG key(qr)ze(zL<qr zX)key zj=cl[__builtin_popcount(j)]++ze zS{
fp+=__builtin_popcount(cL zz);qS zz=bh;bh+=cl[t-fp];}if(zl>qj)zm
qu ll fV=1LL<<61;qa<qx char>dv(bh);
qa<ll>ar[]={qa<ll>(qr,fV),qa<ll>(qr,fV)};zG aJ[2];
ar[0][0]=lower;aJ[0].qc(0)ze zS{if(zl>qj)zm
I a=(t-1)&1,b=1-a;aJ[b].clear zp ll constant[K]ze(I h zg h<width zf h)if(ay zz>>h&1){zt cQ zz[h],q zg
for(zZ)if(zM r>=t)q|=1<<id zq;eR zz[h]=q;ll z zQ zU if(V zj.r>=t)z+=cE zd zj;
constant[h]=z ze(zn 1;j<lo zX)dM[h][0]zj=dM[h][0][j&(j-1)]+at(t,h,__builtin_ctz(j));
for(zn 1;j<hi zX)dM[h][1]zj=dM[h][1][j&(j-1)]+at(t,h,ax+__builtin_ctz(j));}for(I s:aJ[a]){
if(!(++as&8191)&&zl>qj)zm ll qh=ar[a][s];ar[a][s]=fV;
I ag=ay zz&~s,cC=ag&cL zz zi(cC){if(cC&(cC-1))Y;ag=cC;}qm(ag){
I h=__builtin_ctz(ag);ag&=ag-1 zi(eR zz[h]&~s)Y;I qi=(s|(1<<h))&~cL zz zf ep;
ll v=qh+constant[h]-dM[h][0][s&(lo-1)]-dM[h][1][s>>ax]zi(v>B){++ic;Y;}if(v>=ar[b][qi])Y;
if(ar[b][qi]==fV)aJ[b].qc(qi);ar[b][qi]=v;dv[qS zz+key[qi]]=h;}}
if(aJ[b]zD)zm}am q=qo;I s zQ(zh n;i;--i){I h=dv[qS za+key[s]];
q zR=cQ za[h];s=(s|cL za)^(1<<h);}q.qR()zi(s||q.c!=ar[n&1][0]||q.c>B)zm I qC zV;
for zJ{zt q zR zi(!x||x>n||qC zd||zc l>i||z2<i)zm
for(zZ)if(!qC zq)zm qC zd=i;}qo=q;qP zp zC}qt aC(J qj){
if(!fJ(qj))F;qo=ad;f3(qj)zi(!ah)bg(qj);}}J a6 zk;
qt construct(J cm,qg iso=X){I cnt zO rem zV;J h3 zk;ll O zO P zk ze(zh n-1;i>=0;--i){
zt aO za;O zd=zc o;P zd=zc p;cnt zd=zc aY.qr zp qd&s=zc suc;
if(s zs>1)sort(s zu s zy,[&](zo,I j){F O za*P zj<O zj*P za;});
for(I y:s)if(zM aY zs==1&&O zd*P zq>O zq*P zd){O zd+=O zq;P zd+=P zq;}
a6 zd=h3 zd=5.*P zd/(O zd+5.*P zd)+cm*(e9()-.5)zi(iso)h3 zd=dm::pr zd+cm*(e9()-.5);rem zd=dl zd;}
for zS{I au=t,q zg qm(au<n&&(q+=rem[au])<au-t+1)++au;J key=-1.e80;I x zg
for zU if(!cnt zj&&V zj.l<=t&&V zj.r<=au&&h3 zj>key){x=j;key=h3 zj;}
#line 118 "ImplicationClosure-short.cpp"
assert(x);cur.a[t]=x;cnt[x]=-1;--rem[V[x].r];for(int y:V[x].suc)--cnt[y];}cur.assess(); retain();}
I ix zO po zO pp zO bt zO a7 zk;I sl zO sr zk;bM cz zk;I f4 zk;qf I le(I x){
I v=bt zd zi(v)F v;v=zc l ze(zZ)v zw(v,ix zq+1);F bt zd=v;}qf I ri(I x){
I v=a7 zd zi(v)F v;v=z2 ze(I y:zc suc)v zr(v,ix zq-1);F a7 zd=v;}
qf qt bw(I l,I r,qg qG=X){I*a=zv ze(zh l;i<=r zN){
zt a za;eh&h=V zd;ix zd=i;po za=po[i-1]+h.o;pp za=pp[i-1]+h.p;sl za=i-h.l;sr za=h.r-i;cz[i-1]=E[a[i-1]]zd;
if(!qG){for(I u:h.aY)a7 zE zQ(I u:h.suc)bt zE zg}}cz[r]=E[a[r]][a[r+1]];}qt qG(){
qV(bt,0,qE bt);qV(a7,0,qE a7);bw(1,n,qp);}
qf qg shift(I b,I c,I d){if(!d)zC I*z=d>0?sr:sl;I h=abs(d);
for(zn b+1;j<=c zX)if(z zj<h)zm zC}qf qg iT(I a,I b,I d){
if(b==a+1)F ri(zv[b])>=d ze(zh b;i>a;--i){if(sr za<d-b)zm
for(I j:V zY.suc)if(ix zj>b&&ix zj<=d)zm}zC}qf qg dF(I a,I c,I d){
if(c+1==d)F le(zv[d])<=a+1 ze(zh c+1;i<=d zN){if(sl za<c-a)zm
for(I j:V zY.aY)if(ix zj>a&&ix zj<=c)zm}zC}qk cr{I a,b,c,d;ll dc;bM dx;
qf qg ok()Z{if(b==c){if(b-a<=d-c)F iT(a,b,d)&&shift(c,d,a-b);F dF(a,c,d)&&shift(a,b,d-c);}
F iT(a,b,d)&&dF(a,c,d)&&shift(b,c,d-c-(b-a));}qf qt gs(){I*p=zv zi(b==c){
dx=E[p[a]][p[b+1]]+E[p[b]][p[d+1]]+E[p[d]][p[a+1]]-cz[a]-cz[b]-cz[d];
dc=ll(po[d]-po[b])*(pp[b]-pp[a])-ll(po[b]-po[a])*(pp[d]-pp[b]);}qv{
dx=E[p[a]][p[c+1]]+E[p[d]][p[b+1]]+E[p[c]][p[a+1]]+E[p[b]][p[d+1]]-cz[a]-cz[b]-cz[c]-cz[d];
dc=ll(po[d]-po[b])*(pp[b]-pp[a])-ll(po[b]-po[a])*(pp[d]-pp[b])
+ll(po[d]-po[c])*(pp[c]-pp[b])-ll(po[c]-po[b])*(pp[d]-pp[c]);}}qf qt apply(){I*p=zv;zt b-a,y=c-b,z=d-c;
if(!y){if(x<=z){qN(f4,p+a+1,x*4);memmove(p+a+1,p+b+1,z*4);qN(p+a+z+1,f4,x*4);}
qv{qN(f4,p+b+1,z*4);memmove(p+a+z+1,p+a+1,x*4);qN(p+a+1,f4,z*4);}}qv if(x==z){
for(zh 1;i<=x zN)swap(p[a+i],p[c+i]);}qv{
qN(f4,p+a+1,x*4);qN(f4+x,p+c+1,z*4);memmove(p+a+z+1,p+b+1,y*4);
qN(p+a+1,f4+x,z*4);qN(p+c+z-x+1,f4,x*4);}qo.g+=dx.g;qo.e+=dx.e;qo.c+=dc zi(y&&x==z){
I u=po[b],v=pp[b];bw(a+1,b);u=po[b]-u;v=pp[b]-v ze(I k=b+1;k<=c zf k){po zx+=u;pp zx+=v;}bw(c+1,d);
}qv bw(a+1,d);}};J aa=1;I fK zO gT zk zk;qt hw(J ao){J s zI s2 zg I qe zg
for zJ{qd h=[&](I j){F E zT.g-ao*zF E zT.e;};I t zg
for zU if(i!=j&&!cc zT&&zW l+1<=V zj.r&&V zj.l<=zW r+1){
if(aI zT&&(aI za&cc zj).any())Y;gT za[t++]=j;s+=h(j);s2+=h(j)*h(j)zf qe;}
sort(gT za,gT za+t,[&](I x,I y){F h(x)>h(y);});fK za=t;}
if(qe)aa zw(50.,sqrt(max(0.,s2/qe-(s/qe)*(s/qe))));}qf I cK(I h){zB dG()&7;
if(t<2)F h zi(t<5)F min(h,12)zi(t==5)F min(h,4);F 1+aR(h);}
qf I length(){F 1+__builtin_ctz((dG()&0x3fff)|0x4000);}qf qg fH(cr&u,I ft){
zh 1+aR(n),x=zv za zi(ft<4){qg ie=dG()&1;I h=ie?ri(x)-i:i-le(x)zi(h<1)zm
zn 1+aR(cK(h))zi(ie){u.a=i-1;u.b=u.c=i;u.d=i+j;}qv{u.a=i-j-1;u.b=u.c=i-1;u.d=i;}if(ft>=2&&j>1){
if(ie)u.c=u.d-1;qv u.b=u.a+1;}}qv if(ft<8){if(i==n)zm zn i+1+aR(cK(n-i));u.a=i-1;u.d=j;
if(ft<6){if(dG()&1)u.c=u.b zr(i+length()-1,j-1);qv u.b=u.c zw(i,j-length());}qv{
I l=length(),r=(dG()&1)?l:length()zi(l+r>j-i+1)zm u.b=u.a+l;u.c=u.d-r;}}qv{
I k=fK zd zi(!k)zm I v=gT zd[aR(min(k,8+aR(48)))];zn ix[v]zi(i+1==j)zm
zB length()zi(i+1<j){if(dG()&1){u.a=i;u.b=u.c=j-1;u.d zr(n,j+t-1);}qv{u.a zw(0,i-t);u.b=u.c=i;u.d=j-1;}}qv{
u.a=j-1;u.d=i;u.b=u.c=(dG()&1)?min(i-1,j+t-1):max(j,i-t);}}zC}ll hV zI hu zI cs zg
J gx[65536];qt ej(J qs,J aT,qg ar){if(!(aT>qs))F;
J dy=ar?2.5e8:aa*.65;J e8=ar?4e4:aa*.038 ze(I hd zg zf hd){
J f=(zl-qs)/(aT-qs)zi(!(f<1.))qn;J T=dy*pow(e8/dy,f)ze(I k zg k<4096 zf k){
cr v zf hV zi(!fH(v,aR(ar?8:12))||!v.ok())Y zf hu;v.gs()zi(!ar&&qo.c+v.dc>B)Y;
J ez=ar?-J(v.dc):v.dx.g-max(qo.g,1000)*(zF v.dx.e+v.dc*b3);
if(ez<0&&ez<T*gx[dG()&65535])Y;v.apply()zf cs;qP()zi(ar&&ah)F;}}}
alignas(64)I W zk zO oldW zk;J ao;qb g7{I lo zO hi zO k0 zO delta zk zk;ll y0 zk zk;qt load(){
for(zt 1;x<=n;x++){I a zI b zg ll z zQ(zh 1;i<=n;i++)if(i!=x){I c=zW o*zc p,d=zc o*zW p;
if(cc zd za||zW r<=zc l){++a;}qv if(!aI zd za&&z2>zW l){delta zd[b++]=c-d;z+=max(0,d-c);}}
k0 zd=a;lo zd zw(a,zc l-1);hi zd zr(a+b,z2-1);sort(delta zd,delta zd+b);y0 zd[a]=z;
for(I t zg t<b;t++)y0 zd[a+t+1]=y0 zd[a+t]+delta zd zz;}}ll ia(I x,I y){
I a zw(lo zd,lo zq-1),b zr(hi zd,hi zq-1)zi(a>b)F 1LL<<55;qm(a<b){zB(a+b)/2;
if(delta zd[t-k0 zd]+delta zq[t+1-k0 zq]<0)a=t+1;qv b=t;}
I d=aI z1||z2<=zM l?0:max(0,zc o*zM p-zM o*zc p);F max<ll>(d,y0 zd[a]+y0 zq[a+1]-d);}}
I wk zk zk;qt hq(){ao zw(qo.g,1);I u zV,v zV;static qg good zk zk;
for zP for(I t zg t<fK zd zf t)good zd[gT zd zz]=qp;
for(I x zg x zb x)for(I y zg y zb y)W z1=E z1.g-lround(zF ao*E z1.e);g7::load zp
for(zt 1;x<=n;x++)for(zL<fK zd;j++){I y=gT zd zj;
wk z1=lround(min(aa*.47,g7::ia(x,y)*(ao*b3*.22)));W z1-=wk z1;}for(I it zg it<3 zf it){
for zP{I a zO t zQ(I y=1;y zb y)if(good z1)a[t++]=W z1-v zq;
if(t){I h zr(3,(t-1)/5);qB(a,a+h,a+t,greater<I>());u zd=a[h];}}for(I y=1;y zb y){I a zO t zg
for zP if(good z1)a[t++]=W z1-u zd;
if(t){I h zr(3,(t-1)/5);qB(a,a+h,a+t,greater<I>());v zq=a[h];}}}u[0]=-accumulate(v+1,v+n+1,0)/n;
v[0]=-accumulate(u+1,u+n+1,0)/n ze(I x zg x zb x)for(I y zg y zb y)W z1-=u zd+v zq-wk z1;}
alignas(64)float cm[8192];qf J jitter(){uint32_t u=dG(),j=u&4095 zi(j==4095)j=4096+((u>>12)&4095);
F cm zj;}long long ew,dL,imps,aA;I dJ[11]zO fv=760,e7=97,ik=1;
#define Ck(a) oldW[p[a]]
qt eL(){for(I h zg h<=10 zf h)for zP dJ[h]zd=h==10?n:min(n,2+I(fv*(.22+h*.17)/x));}
I dq=1,fi=645,aG zI el=5;J em=.16,gf=.395;ll ek zI en zI eo zg
qk Arm{I floor zO qi zO gS zO ok zk;}fj,gg;qb bO{I df=7,qF=99,capacity=3;
J bF=.85,cB=.10,dd=0.,a9=.95;ll eB,eV,ip,ib,fB;qk g3{
I qe zI x[3],y[3];I c0(zn 0)Z{F j>=qe?-1:ix[x zj];}
I c9(zn 0)Z{F j>=qe?0:max(0,-W[x zj][y zj]);}J gD()Z{
qd v=[&](zo){F qT(c9(i)-cB*aa,0.,a9*aa);};F bF*v(0);}
qg apply(Z cr&q,I&p){I*a=zv;I r[7],m zI qI=-1;qd key=[&](I j){F oldW[a zj];};
for(zK<qe zN){I z=ix[x za]zi(a[z+1]==y za){++ip;r[m++]=z zi(qI<0)qI=z;}qv++ib;}
qg ba=qI>=0&&key(qI)+dd*aa<min(0,key(p))zi(ba){++eV;p=qI;}
r[m++]=q.a;r[m++]=q.d;r[m++]=q.a+q.d-q.b zi(q.b!=q.c)r[m++]=q.a+q.d-q.c;qe zQ(zK<m zN){
I z=r za,v=key(z)zi(z==p||v>=-cB*aa)Y;zn qe zi(j==capacity&&oldW[x[j-1]]<=v)Y;
if(j==capacity)--j;qv++qe;qm(j&&oldW[x[j-1]]>v){x zj=x[j-1];y zj=y[j-1];--j;}x zj=a[z];y zj=a[z+1]zf eB;
}F ba;}};}qb ab{qu I S=1<<23;I bb,hG[2]={51,51},bp[2];
J gL[2]={.30,.08};qf I code(I x){F(S/2-x)>>23;}qf I iO(zo){F i!=bb;}
qf I hv(I&a,I&b,I&c,I&d,I m){I r=code(m),ay=iO(r)zi(!bp[ay])F-1;
if(m==a)a+=r*S;qv if(m==b)b+=r*S;qv if(m==c)c+=r*S;qv d+=r*S;F ay;}qk g1{I*where,qy;};
qk gY{g1 a[512];I qU zg qt cO(I&x,I d){a[qU++]={&x,x};x+=d;}qt hY(I b=0){
qm(qU>b){qd[p,v]=a[--qU];*p=v;}}qt dh(I&x){if(x<-S/2){I r=code(x),k=iO(r);
cO(x,r*S);cO(bp zx,-1);}}};}qk ei{I f[3],g[3],gA;J bs=0.,br=0.,cZ,az;qg aq;
qt bv(Z bO::g3&wait,qg iL,I k=0){
gA=wait.qe ze(zK<3 zN){f za=wait.c0(i);g za zr(250000,wait.c9(i));}
aq=(bO::df&2)&&(bO::qF<0?gA||k<-1-bO::qF:k<bO::qF);br=iL?bO::bF:0.;
cZ=bO::cB*aa;az=bO::a9*aa;
bs=beta*max(g[0]+br*qT(g[1]-cZ,0.,az),br*az)+.01;}
qf J c2(I a,I b,I c,I d,I x,I y,I z,zB 0){I qI[2]={},s zQ(zK<gA&&s<2 zN){
I h=f za zi(h!=a&&h!=b&&h!=c&&h!=d)qI[s++]=g za;}zn min(x,y),k zr(z,t),l zw(j,k),m zr(max(x,y),max(z,t));
I iV=qT(-min(j,k),0,250000),iL=qT(-min(l,m),0,250000);I p zw({iL,min(qI[0],iV),qI[1]});
F beta*(max(0,qI[0]-iV)+br*qT(p-cZ,0.,az));}I ac;J beta,eb,du;
J an,qL;cr qO,bi;I qi,aE;qf qt fY(J h,I a,I b,I c,I d,I nx){
if(h>an){qL=an;bi=qO;aE=qi;an=h;qO.a=a;qO.b=b;qO.c=c;qO.d=d;qi=nx;}qv{
qL=h;bi.a=a;bi.b=b;bi.c=c;bi.d=d;aE=nx;}}
template<qg reverse>qf qt a8(I a,I b,I d){++aA;I*p=zv;
zt W[p[a]][p[b+1]],y=W[p[b]][p[d+1]],z=W[p[d]][p[a+1]];I qJ zr(x,min(y,z)),aM=-1 zi(qJ<-zH S/2){
I iM zg aM=zH hv(x,y,z,iM,qJ);qJ zr(x,min(y,z))zi(aM<0||qJ<-zH S/2)F;}
ll dc=ll(po[d]-po[b])*(pp[b]-pp[a])-ll(po[b]-po[a])*(pp[d]-pp[b])zi(qo.c+dc>B)F;
J h=x+y+z-Ck(a)-Ck(b)-Ck(d)-beta*max(-250000,min(0,qJ))-du*dc+eb*jitter zp
if(aM>=0)h-=zH gL[aM]*aa zi(aq&&h>qL-bs)h+=c2(a,b,b,d,x,y,z);
if(h>qL)fY(h,a,b,b,d,qJ==x?a:qJ==y?d:a+d-b);}template<qg reverse>qf qt eA(zo,I j){
++aA;I*p=zv;zt W[p[i-1]][p zj],y=W[p zj][p[i+1]];I z=W[p[j-1]][p za],t=W[p za][p[j+1]];
I qJ zr(min(x,y),min(z,t)),aM=-1 zi(qJ<-zH S/2){aM=zH hv(x,y,z,t,qJ);
qJ zr(min(x,y),min(z,t))zi(aM<0||qJ<-zH S/2)F;}
ll dc=ll(po zj-po za)*(pp za-pp[i-1])-ll(po za-po[i-1])*(pp zj-pp za)
+ll(po zj-po[j-1])*(pp[j-1]-pp za)-ll(po[j-1]-po za)*(pp zj-pp[j-1])zi(qo.c+dc>B)F;
J h=x+y+z+t-Ck(i-1)-Ck(i)-Ck(j-1)-Ck(j)-beta*max(-250000,min(0,qJ))-du*dc+eb*jitter zp
if(aM>=0)h-=zH gL[aM]*aa zi(aq&&h>qL-bs)h+=c2(i-1,i,j-1,j,x,y,z,t);
if(h>qL)fY(h,i-1,i,j-1,j,qJ==x?i-1:qJ==y?i:qJ==z?j-1:j);}
template<I bE>qf I fU(Arm&f,Z I*au,I hS){
Z zt bE>0?ac:n-ac,qM=n-x;I*p=zv;I hI zO et zO cp zO in zk;I f5=n,gu=n,gS=n;
for(zB 1;t<=qM zf t){zh x+t,j=bE>0?i:n+1-i;I a=bE>0?i:n-i,b=ac;
I iG=bE>0?W[p[b]][p[a+1]]:W[p[a]][p[b+1]];I bl=bE>0?W[p[a]][p[b+1]]:W[p[b]][p[a+1]];
f.ok zz=iG-(oldW[p[a]]/2)>=hS;in zz=bl-(oldW[p[a]]/2)>=hS;I left=bE>0?sl zj:sr zj,right=bE>0?sr zj:sl zj;
hI zz=f5 zr(f5,right);f.floor zz=gu zr(gu,left);I z=left ze(I y:(bE>0?V[p zj].aY:V[p zj].suc)){
I s=(bE>0?ix zq:n+1-ix zq)-x zi(s>0)z zr(z,s-1);qv if(bE<0)gS zr(gS,-s);}et zz=z;
if(bE<0)f.gS zz zr(gS,gu);}I aO zI hR=qM+1,qi=qM+1,qe zg I b1 zk ze(zB qM;t>=1;--t){
f.qi zz=qi zi(f.ok zz)qi=t;b1 zz=hR zi(in zz)hR=t;}f.qi[0]=qi ze(zB qM-1;t>=1;--t){
if(et[t+1]<t)cp[aO++]=t+1;qm(aO&&et[cp[aO-1]]>=t)--aO;
I qj zr(t+min(hI zz,au zz),aO?cp[aO-1]-1:qM);qe+=qj-t zi(f.ok zz){
if(bE>0)for(I u=t+1;u<=qj zf u)a8<X>(ac,ac+t,ac+u);
qv for(I u=t+1;u<=qj zf u)a8<qp>(ac-u,ac-t,ac);}qv{
if(bE>0)for(I u=b1 zz;u<=qj;u=b1 zE)a8<X>(ac,ac+t,ac+u);
qv for(I u=b1 zz;u<=qj;u=b1 zE)a8<qp>(ac-u,ac-t,ac);}}F qe;}
qf qt eF(Z I*au){I hS=I(-aa*(em+e9()*(gf-em)));
++ek;ll qy=aA;I qe=fU<1>(fj,au,hS);qe+=fU<-1>(gg,au,hS);I az=n-ac;
for(zB 1;t<=ac zf t){az zr(az,gg.gS zz);qm(az&&fj.floor[az]<t)--az zi(!az)qn;
I qj zr(au zz,az);qe+=qj zi(gg.ok zz){for(I u=1;u<=qj zf u)a8<X>(ac-t,ac,ac+u);}
qv for(I u=fj.qi[0];u<=qj;u=fj.qi zE)a8<X>(ac-t,ac,ac+u);}
aG=(aG*15+qe)/16;en+=aA-qy;eo+=qe;}qt scan(){qL=an=-1e100;
Z I*au=dJ[aR(1000)<ik?10:aR(10)];Z zt ac;I*p=zv zi(aR(100)<e7){
for(zh max(1,x);i<=min(x+1,n)zN){I l=le(p za),r=ri(p za)ze(zn l;j<=r zX){
if(j<i-1){if(ri(p zj)<i)Y;eA<qp>(j,i);}if(j>i+1){if(le(p zj)>i)Y;eA<X>(i,j);}}}}
if(dq==2||(dq&&aG>=fi&&aR(100)>=el)){eF(au);F;}ll cf=aA;I az=n;
for(I b=x+1;b<n zf b){az zr(az,sr[b])zi(!az)qn;I qj zr(b+min(az,au[b-x]),n);
if(le(p[b+1])>x+1)Y;a8<X>(x,b,b+1)ze(I d=b+2;d<=qj zf d){if(sl[d]<b-x)qn;qg bad=X;
for(I j:V[p[d]].aY)if(ix zj>x&&ix zj<=b){bad=qp;qn;}if(bad)qn;a8<X>(x,b,d);}}az=n;
for(I b=x-1;b>0;--b){az zr(az,sl[b+1])zi(!az)qn;I beg zw(b-min(az,au[x-b]),0)zi(ri(p[b])<x)Y;
a8<qp>(b-1,b,x)ze(I a=b-2;a>=beg;--a){if(sr[a+1]<x-b)qn;qg bad=X;
for(I j:V[p[a+1]].suc)if(ix zj>b&&ix zj<=x){bad=qp;qn;}if(bad)qn;a8<qp>(a,b,x);}}az=n;
for(I a=x-1;a>=0;--a){az zr(az,sr[a+1])ze(I j:V[p[a+1]].suc)if(ix zj>x)az zr(az,ix zj-x-1)zi(!az)qn;
I qj zr(n,x+min(az,au[x-a]))ze(I d=x+1;d<=qj zf d){if(sl[d]<x-a)qn;a8<X>(a,x,d);}}
aG=(15*aG+I(aA-cf))/16;}};I cb=36,d6=9,cV=6;
ll dU zI dT zI c7 zg I bn=3,di=100;ll hJ,hH,gG,rok;
template<I D>qg bq(ei&f,Z cr*aC=nullptr){Z zt D>0?f.ac:n-f.ac;I*p=zv;
qd ay=[](zo){F D>0?i:n+1-i;};qd node=[&](zo){F p[ay(i)];};
qd ao=[&](zo,I j){F D>0?W[p za][p[j+1]]:W[p[n-j]][p[n-i+1]];};
qd rm=[](zo){F D>0?sr za:sl[n+1-i];};qd lm=[](zo){F D>0?sl za:sr[n+1-i];};
qk gZ{I a,c,v,w;J key;};gZ db[10];I qe zg qd aO=[&](I a,I c){if(!rm(a+1))F;
if(D>0?le(p[c+1])>a+1:ri(p[n-c])<n-a)F;I v=ao(a,c),w=ao(c,a)zi(aC){I qJ zr(v,w);
if(qJ>=-zH S/2||zH code(qJ)!=zH bb||!zH bp[0])F;
qJ==v?v+=zH bb*zH S:w+=zH bb*zH S zi(min(v,w)<-zH S/2)F;
db[qe++]={a,c,v,w,0.};F;}if(min(v,w)<-zH S/2)F;
J key=v+w-ao(a,a)-ao(c,c)-f.beta*min(0,min(v,w))*.83+f.eb*jitter zp
if(qe==cV&&key<=db[qe-1].key)F;I dw=qe<cV?qe++:qe-1;
qm(dw&&db[dw-1].key<key){db[dw]=db[dw-1];--dw;}db[dw]={a,c,v,w,key};}zi(aC){++hJ;
I h[]={aC->a,aC->a+aC->d-aC->b,aC->d}ze(zL<3 zX)for(I k=j+1;k<3 zf k){
I a=D>0?h zj:n-h zx,c=D>0?h zx:n-h zj zi((bn==3||x==a||x==c)&&c>=a+2&&c<n)aO(a,c);}}qv if(x<n){
for(I c=x+2;c<n zf c)aO(x,c)ze(I a zg a<x-1 zf a)aO(a,x);}I ml zO mr zk;qg gP=X ze(I u zg u<qe zf u){
++dT;qd[a,c,v,w,ignore]=db zE;I iv=c-a,gN=a,hi=c ze(I d=c+1;d<=min(n,c+cb)zf d){
if(lm(d)<iv)qn;qg bad=X zi(d>c+1)for(I y:(D>0?V[node(d)].aY:V[node(d)].suc)){
zB ay(ix zq)zi(t>a&&t<=c){bad=qp;qn;}}if(bad)qn;hi=d;}if(hi==c)Y;ml[c]=mr[c]=n;
for(zh c-1;i>a;--i){ml za zr(ml[i+1],lm(i+1));mr za zr(mr[i+1],rm(i+1));}I da=n;
I ox=D>0?po[c]-po[a]:po[n-a]-po[n-c];I px=D>0?pp[c]-pp[a]:pp[n-a]-pp[n-c];
for(I b=a+1;b<=min(c-1,a+cb)zf b){da zr(da,rm(b))zi(!da)qn;
for(I y:(D>0?V[node(b)].suc:V[node(b)].aY)){zB ay(ix zq)zi(t<=c)gN zw(gN,t);}if(gN>b)Y;
I qj zr({hi,b+da,b+iv+mr[b]})ze(I d zw(c+1,b+iv-ml[b]);d<=qj zf d){if(b==a+1&&d==c+1)Y;
++c7;gG+=aC!=nullptr;I oy=D>0?po[d]-po[b]:po[n-b]-po[n-d];I py=D>0?pp[d]-pp[b]:pp[n-b]-pp[n-d];
ll dc=D*(ll(px)*oy-ll(ox)*py)zi(qo.c+dc>B)Y;I m=ao(b,d),t=ao(d,b);
I qJ zr(min(v,w),min(m,t))zi(qJ<-zH S/2)Y;
J z=v+w+m+t-ao(a,a)-ao(b,b)-ao(c,c)-ao(d,d)-f.du*dc-f.beta*max(-250000,min(qJ,0))+f.eb*jitter zp
if(aC){++rok;z-=zH gL[0]*aa;}
if(f.aq&&z>f.an-f.bs)z+=D>0?f.c2(a,b,c,d,v,w,m,t):f.c2(n-d,n-c,n-b,n-a,v,w,m,t)zi(z>f.an){
f.bi=f.qO;f.aE=f.qi;f.qL=f.an;f.an=z;gP=qp;
if(D>0){f.qO.a=a;f.qO.b=b;f.qO.c=c;f.qO.d=d;}qv{f.qO.a=n-d;f.qO.b=n-c;f.qO.c=n-b;f.qO.d=n-a;}
I where=qJ==v?a:qJ==w?a+d-b:qJ==m?d:a+d-c;f.qi=D>0?where:n-where;}}}}if(aC&&gP)++hH;F gP;}
qb bS{J out zO in zO err zg ll fE zI d8 zg qk h6{I x,y,w;J qh;};
h6 eP[128];I qe zI hl=2100,qM zg I eU zk zO iP=1;J h4=.039,aK=.1,c9=.25,f1=.03;
qt init(){for(zK zb i)qN(eU za,W za,qE W za);}qt sample(I k,J qh){
zt zv zx,y=zv[k+1];eP[qe++]={x,y,eU z1,qh};}qt cw(qg ed){
J bj=eP[qe-1].qh ze(zh qe-1;i>=0;--i){qd[x,y,w,qh]=eP za zi(i+1<qe||!ed){
J gap=(bj-qh)*ao;J cM=(-w+out zd+in zq)zi(cM>aK*aa){
J e=qT(gap-cM,-aa,aa)zf fE;err+=abs(e);
out zd=qT((1.-h4*f1)*out zd+h4*e,-c9*aa,c9*aa);
in zq=qT((1.-h4*f1)*in zq+h4*e,-c9*aa,c9*aa);}}bj zw(bj,qh);}qe zg}
qt sync(){if(dL-qM<hl)F zf d8;qM=dL;
I x zO y zk ze(zK zb i)x za=I(out za),y za=I(in za);
for(zK zb i)for(zL zb j)W zT=eU zT-x za-y zj;
I*p=zv ze(zK zb i)oldW[p za]=W[p za][p[i+1]];}}qb c1{
qu I f9=4096,g4=f9*4,gb=8192;qQ U=uint64_t;qk bB{U a[8]{};
qt set(zo){a[i>>6]|=U(1)<<(i&63);}qt gr(zo){a[i>>6]&=~(U(1)<<(i&63));}
qg b2(zo)Z{F(a[i>>6]>>(i&63))&1;}qg aP(Z bB&b)Z{
U v zQ(zL<8 zX)v|=a zj&b.a zj;F v!=0;}};qk aU{bB al,aN;U aY[16],qK;I d,bl,ge;
qg c3;};qk eg{ll dc;J val;float qC;I qI,ho,k,qi;};aU GA[f9],GB[f9];
eg b5[g4],aJ[f9];I dB zk[f9],ay[gb],bf,a2;bB be zO qD zO ih zO bV zk;
I fG zk zO cnt zk;U bL zO op zO table[64][256];
J w zk zO hc zO cA,gl,gv=-1.25,eJ=-.22,gamma=-.11,hF=-.016;qg dF;
I bo=7,e4 zg J a3 zI fs=89;J qU=0.,ir=.862;
I ce=640,b6=120,au=12,eT=1;qf I rk(I x){F dF&&x?n+1-x:x;}
ll gM zI gw zI hL zI fI zI dV zI gO zg J cF,bk;am aQ;
I gQ zO f0 zO hE zO fF zk;qg cX=X;J b9=.285,shift=0.,gi zk;qt aE(){shift=0.;
for zS{zt aQ.a[rk(t)],k=rk(ix zd);gQ zz=k;f0 zx=t;hE zx=gQ[t-1];fF[gQ[t-1]]=k;}
fF[gQ[n]]zQ(zK zb i){J v zw(cA,w za[fF za]);gi za=v;shift+=b9*(v-hc za);}}
qf J c8(I k,Z bB&r){zt fF zx;J a=k==n||r.b2(k+1)?hc zx:cA;
J b=!x||r.b2(x)?gi zx:cA;F a+b9*(b-a);}qf I fR(Z aU&z,I t,I k){
F z.ge+z.al.b2(gQ zz)-(f0 zx<=t);}qt bv(){I*p=zv;
aU&bx=GA[0];bx={};bx.c3=qp;bx.bl zg aJ[0]={0,0.,0.f,0,0,0,-1};a2=1;
J q=zF max(qo.g,1);gl zw(qo.g,1)*b3;cA=0.;U x=1399123439 ze(zK zb i){
qD za={};ih za={};be za={};bV za={};cnt za zg I u=p[rk(i)];
op za=dF?(U(V zE.o)<<32)+V zE.p:(U(V zE.p)<<32)+V zE.o;x^=x<<13;x^=x>>7;x^=x<<17;bL za=x ze(zL zb j){
I v=p[rk(j)];I r=dF?E[v]zE.e:E zE[v].e;w zT=(dF?W[v]zE:W zE[v])+lround(zF ao*r)-q*r;
if(w zT>=aa*gv||j==i+1)bV za.set(j);}hc za=w za[i==n?0:i+1];cA+=hc za;}
cA=cA/(n+1)+eJ*aa;aE()ze zJ{I u=p[rk(i)];Z eh&h=V zE;
ih[dF?n+1-h.l:h.r]zA qD[max(dF?n+1-h.r:h.l,i-b6)]zA Z qd&eR=dF?h.suc:h.aY;
if(eR zD)bx.aN.set(i)ze(I v:eR){
zn rk(ix[v])zi(!be za.b2(j)){be za.set(j);fG zj[cnt zj++]=i;}}bx.al zA bx.qK^=bL za;}
aJ[0].val=shift-c8(0,bx.al)ze(zB 2;t zb t)for(I q zg q<8 zf q)qD zz.a[q]|=qD[t-1].a[q];
U bh zQ zU{if(!(j&31))bx.aY[j/32]=bh;bh+=op zj;}
for(zL<=n/8 zX)for(I k=1;k<256 zf k){zh j*8+__builtin_ctz(k);table zj zx=table zj[k&(k-1)]+(i<=n?op za:0);}
}qf U qy(Z aU&g,I k){zh k>>5,b=i*4;qx r=qx(g.al.a[k>>6]>>(i%2*32))&((1u<<(k&31))-1);
F g.aY za+table[b][r&255]+table[b+1][(r>>8)&255]+table[b+2][(r>>16)&255]+table[b+3][r>>24];}qb ga{
J b9=.41,az=1.25;float bj zk zk;qt init(){for zJ{
zt zv[rk(i)],r=dF?n+1-zc l:z2;ll aj zQ(zB n;t>=i;--t){if(t<r&&!be[t+1].b2(i)){
aj+=ll(I(op za))*I(op[t+1]>>32)-ll(I(op za>>32))*I(op[t+1]);aj zw(aj,0LL);}qv aj zg
bj zz za=float(b9*min(az*aa,gl*aj));}}}qf J e6(Z aU&g,I t,I first){
if(first>t)F 0.;J q=0. ze(zh first>>6;i<=(t>>6)zN){
U ax=g.al zR zi(i==t>>6)ax&=~U(0)>>(63-(t&63));
qm(ax){q+=bj zz[64*i+qq(ax)];ax&=ax-1;}}F q;}}qf float hW(){
if(bf<=ce)F-1e30f;
qB(b5,b5+ce,b5+bf,[](Z eg&a,Z eg&b){F a.qC>b.qC;});bf=ce;
F b5[ce].qC;}qg optimize(J qj){J aD=af;bv zp ga::init zp aU*aq=GA,*qi=GB;
for zS{if(zl>=qj)zm bf zg float cY=-1e30f ze(I g zg g<a2 zf g){
if(!(g&255)&&zl>=qj)zm aU&z=aq[g]zf hL;I f zI ak zQ(zK<8 zN){
U ax=z.al zR zi(!f&&ax)f=i*64+qq(ax);U d=ax&ih zz zR zi(d){
if(ak||(d&(d-1))){ak=-1;qn;}ak=i*64+qq(d);}}if(ak<0)Y;
if(t-f>b6){if(ak&&ak!=f)Y;ak=f;}J ii=ga::e6(z,t,f);
I d=z.d+z.al.b2(t);qd c2=[&](I k){++gM;I nd=d-(k<=t),bd=fR(z,t,k)zi(min(nd,bd)>au)F;
U a=qy(z,k);ll ez=ll(I(op zx))*I(a>>32)-ll(I(a))*I(op zx>>32);J val=-1e100;I iE=-1;
for(I h=z.bl;h>=0;h=aJ[h].qi){++gw;J r=aJ[h].val+w[aJ[h].k]zx zi(r>val)val=r,iE=h;}
val-=gl*ez zi(z.al.b2(k-1))val+=(1.-b9)*(cA-hc[k-1]);
I b=hE zx zi(z.al.b2(b))val+=b9*(cA-gi[b])zi(t==n)val+=w zx[0]-c8(k,z.al);
J iS=cX?nd+b9*(bd-nd):J(min(nd,bd));
float a6=val+ii-(k<=t?ga::bj zz zx:0.f)+aa*iS*(gamma+hF*iS);
if(eT&&((k==t&&z.c3)||(k==gQ zz&&!z.ge)))a6=1e30f zi(a6<cY)F;
b5[bf++]={aJ[iE].dc+ez,val,a6,iE,g,k,nd}zi(bf==g4)cY=hW zp}zi(ak){
if(z.aN.b2(ak)&&qD zz.b2(ak))c2(ak);}qv{for(zK<8 zN){
U ax=z.aN zR&qD zz zR zi(!ax)Y zi(gv>-9.){U gj zg
for(I h=z.bl;h>=0;h=aJ[h].qi)gj|=bV[aJ[h].k]zR zi(i==f/64)gj|=U(1)<<(f&63);ax&=gj;}
qm(ax){I k=i*64+qq(ax);ax&=ax-1;c2(k);}}}}if(!bf)zm hW zp fI+=bf;
if(t==n)qn;qV(ay,0,qE ay);a2 zQ(I h zg h<bf zf h){qd u=b5[h];I k=u.k;
dB zz[h]=(u.qI<<9)+k;Z aU&z=aq[u.ho];bB r=z.al;r.gr(k);
U qK=z.qK^bL zx;I dw=qK&(gb-1);qm(ay[dw]){qd&aD=qi[ay[dw]-1];
if(aD.qK==qK&&!memcmp(&aD.al,&r,qE r))qn;dw=(dw+1)&(gb-1);}if(!ay[dw]){
aU&y=qi[a2];ay[dw]=++a2;y=z;y.qK=qK;y.al=r;y.ge=fR(z,t,k);
y.d=u.qi;y.bl=-1;y.c3=!y.d;y.aN.gr(k)ze(zK<cnt zx zN){
I v=fG zx za zi(!r.aP(be[v]))y.aN.set(v);}for(zh(k>>5)+1;i<=n/32 zN)y.aY za-=op zx;}
aU&y=qi[ay[dw]-1];u.qi=y.bl;y.bl=h;u.val-=c8(k,r);aJ[h]=u;}swap(aq,qi);}
++dV;cF=-1e90;I at=-1;
for(zK<bf zN)if(b5 za.val>cF&&qo.c+b5 za.dc<=B)cF=b5 za.val,at=i zi(at<0)zm
am cq=qo;cq.a[rk(n)]=zv[rk(b5[at].k)];
for(zh n-1,h=b5[at].qI;i;--i){I z=dB za[h];cq.a[rk(i)]=zv[rk(z&511)];h=z>>9;}cq.qR zp
if(cq.qh()>af+1e-14){++gO;aj=cq;af=cq.qh zp
bk+=100.*(exp(af)-exp(aD))/(Q+100000*(n-1));}zC}qg b7=X;qt fk(J ai){
if(!b7&&ai>=.25){aQ=aj;b7=qp;}}qt final(J qj){J ql=zl;
if(ql+.004>=qj)F;qo=aj;qG zp a3=0. zi(!b7)aQ=qo ze zJ{zt zv za;
a3+=min(i-le(x),120)+min(ri(x)-i,120);}a3*=.5/n zi(a3>fs)F;
J aT=ql+(qj-ql)*(a3>53?.55:.92);J gt=sqrt(480./n)*qT(sqrt((aT-ql)/.49),.25,1.1);
I qS=qT(I(ce*gt),64,1800),de zg J d4=0. ze(zK<bo zN){J a=zl,left=aT-a;
if(left<.004||de>=3)qn;dF=(i+e4)&1;qo=aj;qG zp cX=i>=3;ce=qS zi(i>=2){
ce=qT(I(qS*(.72+e9()*.93)),64,2048);b6=43+aR(137);gv=-.95-.55*e9 zp
gamma=-.038-.14*e9 zp eJ=-.095-.215*e9 zp hF=-.004-.018*e9 zp}if(d4>0){if(left<d4*74)qn;
ce zr(ce,I(min(3000.,left*.82/d4)));}J cO=af zi(!optimize(aT))qn;J dK=(zl-a)/ce;
d4=d4?.4*d4+.6*dK:dK zi(af>cO+1e-14)de zg qv++de;}qU+=zl-ql;}}qb g9{
J qh zO gR;J he(I t){F qT(.83*qh zz,-.65*aa,.65*aa);}
qt iy(I t,J qi){J y zw(0.,qi)-max(0,-W[zv zz][zv[t+1]]);
J a=qT(y,-2.*aa,2.*aa);gR+=.0017*(a-gR);qh zz+=.116*(a-gR-qh zz);}}qb ap{
I df=1,fu=5;J dd=.09,hm=.35,fM=.14,gI=.69;ll cD,fD,gP,dY;
qk fg{cr a4,other;I bm,qS,qe;J aM,ge;qg dO;
qt reverse(zH gY&c5){c5.hY(qS);I a=a4.a,b=a4.b,c=a4.c,d=a4.d;
cr m{a,a+d-c,a+d-b,d,0,{}};m.gs zp m.apply()ze(zo:{a,b,c,d})oldW zY=W zY[zv[i+1]];
--bS::qe;}};}I dX=7;J hp=.275,io=.067,h1=.94;J im=.47,iI=.59,ea=.024,ib=.32;
J fn=1.,iB=.50,hZ=1.012,dS=2.3,dK=.8;I ig=9,hk=43,fo=40,fL=3;qb ee{
qu I K=4;I aW zO aK zO aL,gU zO target zk zO bD zk;I q,cj[K]zO qr[K];
qg ct(zo){for(I k zg k<bD za zf k){zn target za zx zi(aK zj==aL)Y;
if(!aW zj){aW zj=i;zC}}for(I k zg k<bD za zf k){zn target za zx zi(aK zj==aL)Y;
aK zj=aL zi(ct(aW zj)){aW zj=i;zC}}zm}qg fP(qg){for zJ{
aW za=gU za=bD za zQ(zn i+1;j zb j){
zt zv za,y=zv zj zi(aI z1||z2<=zM l)target za[bD za++]=j;}}
for(zh n;i;--i){++aL;ct(i);}q zQ zJ if(aW za)gU[aW za]=i;qv++q;
if(q>K||q<2)zm q zQ zJ if(!aW za){qr[q]zg
for(zn i;j;j=gU zj)cj[q][++qr[q]]=zv zj zf q;}zC}}
qb g6{qQ fe=qx char;qu J eO=-1e90;qu I az=80000000;
I d[4],x[4]zO ch zO r zO O[4]zO P[4]zO lo[4]zO hi[4]zk;
I fQ[4][4]zO qs[4]zO cw[4]zO beg zO L zO H zk;
I iQ zk zO aO zk zO aL zk zO eW zO left[4][4]zO right[4][4]zk;qk iN{I r zI m zI c zg
unique_ptr<J[]>ev;unique_ptr<I[]>dR;unique_ptr<fe[]>trace;qt reserve(I a,I b,I t){
if(r<a)ev.qG(),ev.qG(new J[r=a])zi(m<b)dR.qG(),dR.qG(new I[m=b]);
if(c<t)trace.qG(),trace.qG(new fe[c=t]);}}dr;J a zk zO b zk zO z zk zO w zk zO co;
I gW,as,hK,qU;qf J fT(zo,I k,I y){
F co*(ll(O za[d za]-O za zx)*zM p-ll(P za[d za]-P za zx)*zM o);}qt hM(I dE){I id[]={0,1,2,3};
for(zK<ee::q zN)for(zL<i zX)if(ee::qr[id za]>ee::qr[id zj])swap(id za,id zj);
for(zK<4 zN){d za=i<ee::q?ee::qr[id za]:0 ze(I u=1;u<=d za zf u){
I y=x za zE=ee::cj[id za]zE;ch zq=i;r zq=u;O za zE=O za[u-1]+zM o;P za zE=P za[u-1]+zM p;}}
for(zK<4 zN){for(I u=1;u<=d za zf u){I y=x za zE;lo za zE zw(zM l,lo za[u-1]+1);
for(zL<4 zX)fQ zT zE=fQ zT[u-1]ze(I p:zM aY)fQ za[ch[p]]zE zw(fQ za[ch[p]]zE,r[p]);}
hi za[d za]=n ze(I u=d za;u;--u)hi za[u-1]zr(V[x za zE].r,hi za zE)-1;}I m zQ zJ{
I y=zv za;eW zq=i zi(ch zq)beg[++m]=i;}beg[m+1]=n+1 ze(zn 1;j<4 zX){I k zQ(I u zg u<=d zj zf u){
if(u>dE)lo zj zE zw(lo zj zE,eW[x zj[u-dE]])zi(u+dE<d zj)hi zj zE zr(hi zj zE,eW[x zj[u+dE+1]]-1);
qm(k<d[0]&&fQ[0]zj[k+1]<=u)++k;qs zj zE=fQ zj[0]zE;cw zj zE=k;}}
for(zh 1;i<4 zN)for(zn 1;j<4 zX)if(i!=j){I a zI b zQ(I u zg u<=d za zf u){
qm(a<=d zj&&(hi zj[a]<lo za zE||a<fQ zT zE))++a;qm(b<d zj&&lo zj[b+1]<=hi za zE&&fQ zj za[b+1]<=u)++b;
left zT zE=a;right zT zE=b;}}I l zI h zQ(zK<=m zN){qm(h<d[0]&&lo[0][h+1]-h-1<=i)++h;
qm(l<d[0]&&hi[0][l]-l<i)++l;L za zw(l,beg[max(0,i-dE)]-i);H za zr(h,beg[min(m,i+dE)+1]-1-i);}
J g zw(1,qo.g);co=g*b3;qd ar=[&](I u,I v){F E zE[v].g-zF g*E zE[v].e;};
for(I v=1;v zb v){J qS=ar(x[ch[v]][r[v]-1],v)ze(I u zg u zb u)w zE[v]=ar(u,v)-qS;}
for(I u zg u zb u)for(I k zg k<=d[0]zf k){a zE zx=w[x[0]zx]zE;b zE zx=w zE[x[0]zx];z zE zx=fT(0,k,u);}}
qQ D2[[gnu::vector_size(16)]]=J;qQ I2[[gnu::vector_size(16)]]=long long;
qf D2 load(Z J*p){D2 v;qN(&v,p,16);F v;}
qf I2 fA(Z ll*p){I2 v;qN(&v,p,16);F v;}
qf qt store(qt*p,Z qd&v){qN(p,&v,16);}qf D2 mx(D2 x,D2 y){F x>y?x:y;}
J bg(I dE,am&out,J qj){as=hK=qU=gW zg if(!ee::fP(X)||ee::q>4){gW=2;F eO;}
hM(dE);I K=d[0]+1,A=d[1]+1,B=d[2]+1,C=d[3]+1,sz=B*C*K;dr.reserve(4*sz,A*B*C,min(az,A*sz));
J*ev=dr.ev.get zp I*dR=dr.dR.get zp fe*trace=dr.trace.get zp qV(aL,-1,qE aL);
I v[4]={},cU[]={0,0,C,1}ze(I&u=v[1];u<A zf u)
for(I v2=left[1][2]zE;v2<=right[1][2]zE zf v2){v[2]=v2;
for(I v3 zw(left[1][3]zE,left[2][3][v2]),e zr(right[1][3]zE,right[2][3][v2]);v3<=e zf v3){
if(!(hK++&1023)&&zl>=qj){gW=1;F eO;}v[3]=v3;I h=u+v2+v3;I l=L[h],p=H[h],id=v2*C+v3;
for(zh 1;i<4 zN){zn v za;l zw(l,max(qs zT,lo zT-h));p zr(p,min(cw zT,hi zT-h));}
if(l>p)Y zi(as+p-l+1>az){gW=3;F eO;}dR[u*B*C+id]=as-l;fe*hB=trace+as;
as+=p-l+1;ll gV zk;qV(gV+l,0,(p-l+1)*qE(ll));J*fS=ev+id*K;
I qM[]={0,x[1]zE,x[2][v2],x[3][v3]}ze(zh 1;i<4 zN){J*bP=fS+i*sz zi(!v za){
fill(bP+l,bP+p+1,eO)zi(!h)bP[0]zg Y;}zn v2-(i==2),k=v3-(i==3);
if(aL zj zx!=u-(i==1)){fill(bP+l,bP+p+1,eO);Y;}I ll zw(l,iQ zj zx),rr zr(p,aO zj zx);
if(ll>rr){fill(bP+l,bP+p+1,eO);Y;}fill(bP+l,bP+ll,eO);fill(bP+rr+1,bP+p+1,eO);I y=qM za;J f zg
for(I c=1;c<i zf c)f+=fT(c,v[c],y);J d1=i==1?0:w[qM[1]]zq,d2=i==2?0:w[qM[2]]zq,d3=i==3?0:w[qM[3]]zq;
J*f2=fS-cU za*K;I k0=ll ze(;k0<rr;k0+=2){I k=k0;
D2 e0=load(f2+k)+load(a zq+k),e1=load(f2+sz+k)+d1,e2=load(f2+2*sz+k)+d2,e3=load(f2+3*sz+k)+d3;
D2 p0=mx(e0,e1),p1=mx(e2,e3),e=mx(p0,p1);I2 s=p1>p0;I2 t=(s&2)|((s?(e3>e2):(e1>e0))&1);store(bP+k,e+load(z zq+k)+f);
store(gV+k,fA(gV+k)|(t<<(i*2)));}for(I k=k0;k<=rr zf k){
J e0=f2 zx+a zq zx,e1=f2[sz+k]+d1,e2=f2[2*sz+k]+d2,e3=f2[3*sz+k]+d3;J p0 zw(e0,e1),p1 zw(e2,e3);
zB((p1>p0)<<1)|((e3>e2)&(p1>p0))|((e1>e0)&(p1<=p0));bP zx zw(p0,p1)+z zq zx+f;gV zx|=t<<(i*2);}}
fS[l]=h?eO:0.;hB[0]=gV[l]ze(I k=l+1;k<=p zf k){
J e0=fS[k-1],e1=fS[sz+k-1]+b[qM[1]]zx,e2=fS[2*sz+k-1]+b[qM[2]]zx,e3=fS[3*sz+k-1]+b[qM[3]]zx;
J p0 zw(e0,e1),p1 zw(e2,e3);hB[k-l]=gV zx|((p1>p0)<<1)|((e3>e2)&(p1>p0))|((e1>e0)&(p1<=p0));
fS zx zw(p0,p1);}++qU;aL[v2][v3]=u;iQ[v2][v3]=l;aO[v2][v3]=p;}}J aj=eO;I h=-1;
for(zK<4 zN)if(ev[(i+1)*sz-1]>aj)aj=ev[(i+1)*sz-1],h=i zi(h<0){gW=4;F eO;}
for(zK<4 zN)v za=d za;out=qo ze(zB n;t;--t){I where=dR[(v[1]*B+v[2])*C+v[3]]+v[0];
#line 473 "ImplicationClosure-short.cpp"
int prev=(trace[where]>>(2*h))&3;assert(v[h]>0);out.a[t]=x[h][v[h]--];h=prev;}out.assess();
J g zw(1,qo.g),iA=out.g-qo.g-co*(out.c-qo.c)-g*zF(out.e-qo.e);F iA;}}qb g6{
I b6=8,dg,gO,all;J hP,dH;qg hO(){I cp[4],c zQ zJ{
zt aj zR,j zQ(;j<c zX){I z=cp zj zi(aI[z]zd||V[z].r<=zc l)qn;}if(j==c){if(c==4)zm
cp[c++]=x;}}zC}qt eY(J qj){J qs=zl zi(qs+.01>=qj||!hO())F;qo=aj;
if(!ee::fP(X))F;I as=1 ze(zK<ee::q zN)as*=ee::qr za+1;
I dE=as<(qj-qs)*25.e6?n:min(n,b6);I de zQ(zK<20&&de<2&&zl+.005<qj zN){am out;
J bk=bg(dE,out,qj-.003)zi(gW)qn zf dg;all+=dE==n;
if(bk>1.e-8&&out.c<=B&&out.qh()>af+1.e-13){J aD=af;qo=out;qP()zf gO;de zg
dH+=100.*(exp(af)-exp(aD))/(Q+100000.*(n-1));}qv{if(dE==n)qn;dE zr(n,dE*2)zf de;}}
hP=zl-qs;}}qb bH{
qQ Bits=bitset<N>;
J qh(ll c,I g,I r){F(g==0&&n>1?-60.:log((J)max(1,g)))-c*b3-zF r;}
qg fa(am&p){
Bits qU;
for zJ{zt p zR zi(x<1||x>n||qU zd||zc l>i||z2<i||(cc zd&~qU).any())zm qU.set(x);}
F p.c<=B;
}
}
qb bT{
qu I M=10,T=1<<M;
qk ff{I a,b,o,p,qs,l,r;};
qk bN{ll c;I g,r,cf;};
qk ha{I cf,v;};
qk g0{
I m zI L[M],R[M],be[M],cW[M];ff q[M];bM bk[M][M];
ll a1,dN[M][M];I cS,cT,ij[M+1];
ll O[T],P[T],bZ[T],hb;
I bQ[M],qw[M+1];
};
I gH,eG,fq,hT,cv,gP,hg;J aM,eQ;
qg hN(g0&d,Z am&a,Z zG&aS,I qF){
Z I m=d.m=aS zs zi(m<2||m>M)zm
I a5 zO qC zO eS zV,dD zV;fill(a5,a5+N,-1);
for(zK<m zN){
zB aS za zi(t<1||t+qF-1>n||(i&&aS[i-1]+qF>t))zm
zt a.a zz,y=a.a[t+qF-1];a5 zd=a5 zq=i;
d.q za={x,y,zc o+(qF>1?zM o:0),zc p+(qF>1?zM p:0),t,max(zc l,zM l-qF+1),min(z2,zM r-qF+1)};
d.cW za=i&&aS[i-1]+qF==t;
}
for zU{I z=a.a zj;qC[z]=j;qg fixed=a5[z]<0;
eS zj=eS[j-1]+(fixed?V[z].o:0);dD zj=dD[j-1]+(fixed?V[z].p:0);
}
d.a1=a.c;d.cS=a.g;d.cT=a.e;d.hb zg
for(I x zg x<m zf x){
qd&u=d.q zd;I l=u.l,r=u.r,iW zg
for(I z=1;z zb z)if(a5[z]<0){
if(cc[u.a][z]||cc[u.b][z])l zw(l,qC[z]+1);
if(aI[u.a][z]||aI[u.b][z])r zr(r,qC[z]-qF);
}qv if(a5[z]!=x&&(cc[u.a][z]||cc[u.b][z]))iW|=1<<a5[z];
d.be zd=iW;d.L zd=l;d.R zd=r;d.hb+=u.p;
for(I k zg k<m zf k){
Z zB aS zx;d.dN zx zd=ll(eS[t-1])*u.p+ll(dD[n]-dD[t+qF-1])*u.o;
d.bk zx zd={0,0};
if(!d.cW zx)d.bk zx zd=d.bk zx zd+E[a.a[t-1]][u.a];
if(k+1==m||!d.cW[k+1])d.bk zx zd=d.bk zx zd+E[u.b][a.a[t+qF]];
if(l<=t&&t<=r)d.bQ zx|=1<<x;
}
d.a1-=d.dN zd zd;d.cS-=d.bk zd zd.g;d.cT-=d.bk zd zd.e;
if(d.cW zd){qd e=E[d.q[x-1].b][u.a];d.cS-=e.g;d.cT-=e.e;}
for(I y zg y<x zf y)d.a1-=ll(d.q zq.o)*u.p;
}
d.O[0]=d.P[0]=d.bZ[0]zg Z I f7=(1<<m)-1;
for(I qw=1;qw<=f7 zf qw){
zt __builtin_ctz((qx)qw),k=qw^(1<<x);qd&u=d.q zd;
d.O[qw]=d.O zx+u.o;d.P[qw]=d.P zx+u.p;d.bZ[qw]=d.bZ zx;
for(I v=k;v;v&=v-1){Z qd&y=d.q[__builtin_ctz((qx)v)];d.bZ[qw]+=min(ll(u.o)*y.p,ll(y.o)*u.p);}
}
F d.a1>=0&&d.cS>=0&&d.cT>=0;
}
qg ck(Z bN&a,Z bN&b){F a.c<=b.c&&a.g>=b.g&&a.r<=b.r;}
qg c2(qa<bN>&v,bN a,I az){
for(Z qd&b:v)if(ck(b,a)){++cv;zm}
qH n zQ(Z qd&b:v)if(!ck(a,b))v[n++]=b;v.resize(n);
if(az>0&&n>=qH(az)){
qd key=[](Z bN&q)->J{F.000015*q.g-zF q.r-q.c*b3;};
qd it=min_element(v zu v zy,[&](qd x,qd y){F key(x)<key(y);});
if(key(*it)>=key(a)){++hg;zm}*it=v.back zp v.pop_back()zf hg;
}
zC
}
qg bg(am&out,Z am&a,Z zG&aS,J qj,I az,I qF=2){
Z J qs=zl zi(qj-qs<.003)zm
g0 d{}zi(!hN(d,a,aS,qF))F X zf gH;
Z I m=d.m,f7=(1<<m)-1;qa<qa<bN>>h((1<<m)*m);
qa<ha>aX{{0,-1}};aX.reserve(4096);
J qS=a.qh(),aj=qS;I bC zg bN aH{};
qd push=[&](I qw,I x,bN q){
if(qw==f7){J cn=bH::qh(q.c,q.g,q.r)zi(cn<=aj+1.e-13)F;
aj=cn;bC=aX.qr zp aX.qc({q.cf,x});aH=q;
}qv{
qd&hh=h[qw*m+x]zi(!c2(hh,q,az))F;
aX.qc({q.cf,x});q.cf=I(aX zs)-1;hh.qc(q);
}
};
ll cN[M][M+1]={};
for(zL<m zX){
cN zj[m]=1LL<<55 ze(I k=m-1;k>=0;--k)cN zj zx=(d.bQ zx&(1<<j))?min(d.dN zx zj,cN zj[k+1]):cN zj[k+1];
}
qd eE=[&](I qw,I k,I y,I x,I rem,bN v){
qd e=d.bk zx zd zi(k&&d.cW zx)e=e+E[d.q zq.b][d.q zd.a];
v.c+=d.dN zx zd+d.O[qw]*d.q zd.p;v.g+=e.g;v.r+=e.e;
ll lower=d.bZ[rem]+(d.O[qw]+d.q zd.o)*d.P[rem];
for(I d0=rem;d0;d0&=d0-1){lower+=cN[__builtin_ctz((qx)d0)][k+1]zi(v.c+lower>B)F;}
if(v.c+lower<=B){++hT;push(f7^rem,x,v);}
};
for(I x zg x<m zf x)if((d.bQ[0]&(1<<x))&&!d.be zd)eE(0,0,0,x,f7^(1<<x),{d.a1,d.cS,d.cT,0});
qg fb=qp;
for(I qw=1;qw<f7 zf qw){
if(zl>=qj||aX zs>195000){fb=X;qn;}
I left=d.bQ[__builtin_popcount((qx)qw)]&~qw,k=__builtin_popcount((qx)qw)zi(!left)Y;
++fq;
for(zh left;i;i&=i-1){
zt __builtin_ctz((qx)i)zi(d.be zd&~qw)Y;
Z I rem=f7^(qw|(1<<x));
for(I b=qw;b;b&=b-1){
I y=__builtin_ctz((qx)b);
for(qd v:h[qw*m+y])eE(qw,k,y,x,rem,v);
}
}
}
eG+=fb;aM+=zl-qs;
if(!bC)zm
out=a;
for(zh m-1;i>=0;--i){if(!bC)zm Z qd z=aX[bC];Z qd q=d.q[z.v];out.a[aS za]=q.a zi(qF>1)out.a[aS za+1]=q.b;bC=z.cf;}
out.qR()zi(bC||out.c!=aH.c||out.g!=aH.g||out.e!=aH.r||!bH::fa(out))zm
++gP;eQ zw(eQ,aj-qS);zC
}
}
qb dQ{
qu I gc=11;
qk gX{I to;float av;};
qk f8{I n;I a[9];J v;};
qk dn{zG at;J av;};
I hf,d7,eD,gq,fw,hU,fh;J aM,eQ;
J qh(J G,ll fT,Z bM&e){F e.g-G*(b3*fT+zF e.e);}
qa<dn>gk(Z am&a,I bY,J aT){
Z J G zw(1,a.g),il=bY==0?.88:bY==1?.23:1.41;
I P zV,O zV;
for(I k=1;k zb k){zt a.a zx;P zx=P[k-1]+zc p;O zx=O[k-1]+zc o;}
qa<pair<float,I>>qA;
array<qa<gX>,N>dp;
qd bq=[&](zo,I j){
Z zt a zR,y=a.a zj;ll o=O[j-1],p=P[n]-P zj;
if(i<j)o-=zc o;qv p-=zc p;
ll gd=ll(O[i-1])*zc p+ll(P[n]-P za)*zc o;
F o*zc p+p*zc o-gd;
};
for zJ{
if(!(i&7)&&zl>=aT)qn;
Z zt a zR;Z qd aD=E[a.a[i-1]]zd+E zd[a.a[i+1]];
qa<gX>v;
for(zn zc l;j<=z2 zX)if(abs(i-j)>1){
Z I l=a.a[j-1],r=a.a[j+1],y=a.a zj;
Z qg a0=l&&aI zd[l],b0=r&&cc zd[r];
if((a0&&V[l].l==V[l].r)||(b0&&V[r].l==V[r].r))Y;
Z qd e=E[l]zd+E zd[r]-aD;
J av=qh(G,bq(i,j),e)+(1-il)*G*b3*bq(i,j)-14500.*(a0+b0);
av+=bY==1?45.*min(70,abs(i-j)):20.*min(25,abs(i-j));
if(av>-45000.)v.qc({j,float(av)});
}
qd es=[](qd a,qd b){F a.av>b.av;};
if(v zs>gc){qB(v zu v.ql()+gc,v zy,es);v.resize(gc);}
if(!v zD){sort(v zu v zy,es);qA.emplace_back(-v[0].av,i);dp za=qO(v);}
}
I eI zr(27,I(qA zs))zi(I(qA zs)>eI)qB(qA zu qA.ql()+eI,qA zy);qA.resize(eI);sort(qA zu qA zy);
qa<dn>out,aD;
qd c2=[&](Z f8&b,J cn){
zG at(b.a,b.a+b.n);sort(at zu at zy);cn+=480.*b.n;
for(qd&u:aD)if(u.at==at){u.av zw(u.av,cn);F;}
aD.qc({qO(at),cn});
};
qd cmp=[](qd a,qd b){F a.v>b.v;};
for(qd[_,u]:qA)if(zl<aT){
qa<f8>bb{{1,{u},0.}},qi;float iC=-95000.f;
for(I d=1;d<=7&&!bb zD&&zl<aT zf d){
qi.clear zp
for(Z qd&b:bb)for(qd[j,av]:dp[b.a[d-1]]){
if(j==u&&d>=3){++gq;c2(b,b.v+av);Y;}
if(d>=7||find(b.a,b.a+d,j)!=b.a+d||b.v+av<iC)Y;
f8 v=b;v.a[d]=j;v.n=d+1;v.v+=av;qi.qc(v)zf eD;
}
if(qi zs>11){qB(qi zu qi.ql()+11,qi zy,cmp);qi.resize(11);}
bb.swap(qi);
}
}
qd qC=[](Z qd&a,Z qd&b){F a.av>b.av;};
sort(aD zu aD zy,qC);Z I aO zr<I>(17,aD zs);
fw+=aD.qr zp
for(zK<aO zN){
if(zl>=aT)qn;
if(i<8)out.qc(aD za);
for(zn i+1;j<aO zX){
zG v;set_union(aD za.at zu aD za.at zy,aD zj.at zu aD zj.at zy,back_inserter(v));
if(v zs<5||v zs>bT::M||v==aD za.at||v==aD zj.at)Y;
qg dup=X ze(Z qd&z:out)if(z.at==v){dup=qp;qn;}
if(!dup)out.qc({qO(v),.56*(aD za.av+aD zj.av)+2500.});
if(out zs>=27)qn;
}
if(out zs>=27)qn;
}
sort(out zu out zy,qC);F out;
}
qg eY(am&out,Z am&a,I bY,J qj){
Z J qs=zl zi(n<31||qj-qs<.025)zm
++hf;qd a2=gk(a,bY,min(qj-.010,qs+.047))zi(a2 zD)F X zf d7;
am aj=a;qg good=X;I k zg
for(qd&[v,r]:a2){
if(zl+.004>=qj||k>=10)qn zf k zf hU;
am p zi(bT::bg(p,a,v,min(qj,zl+.018),19,1)&&p.qh()>aj.qh()+1.e-13){
aj=p;good=qp zf fh;
}
}
aM+=zl-qs;
if(!good)zm
out=aj;eQ zw(eQ,aj.qh()-a.qh());zC
}
}
qb aF{
qu I M=251;qQ Bits=bitset<M>;
I cD,ey,ex,dW,cg,gB,cs,dC,hj,fC,eC;
J qU,bk;
qk cJ{I l zI r zI k zI m zg J key zg};
qk fN{
Z am&a;cJ b;
I d9 zO aD zO qi zk;
Bits bK[M],mutex[M],aB;
explicit fN(Z am&x,cJ g):a(x),b(g){}
qg bv(J qj){
fill(d9,d9+N,-1);
for zJ aD[a zR]=qi[a zR]=i;
for(zK<b.m zN){
bK za zA
I l=b.l+i*b.k,r=b.r+i*b.k;
for(zL<b.k zX){
zt a.a[l+j],y=a.a[r+j];
d9 zd=d9 zq=i;qi zd=r+j;qi zq=l+j;
if(zc l>r+j||z2<r+j||zM l>l+j||zM r<l+j)aB zA
}
}
for zP{
if(!(x&15)&&zl+.0005>=qj)zm
for(I y:zc suc){
zh d9 zd,j=d9 zq;
if(i==j){if(i>=0&&qi zd>=qi zq)aB zA Y;}
if(i<0){if(aD zd>=qi zq)aB.set(j);Y;}
if(j<0){if(qi zd>=aD zq)aB zA Y;}
if(qi zd>=aD zq)bK za.set(j);
if(aD zd>=qi zq)bK zj zA
if(qi zd>=qi zq)mutex za.set(j),mutex zj zA
}
}
for(I k zg k<b.m zf k){
if(!(k&15)&&zl+.0006>=qj)zm
for(zK<b.m zN)if(bK za.test(k))bK za|=bK zx;
}
zC
}
qg d5(Z Bits&f)Z{
if((f&aB).any())zm
for(qH s=f._Find_first zp s<(qH)b.m;s=f._Find_next(s))
if((mutex[s]&f).any())zm
zC
}
am eZ(Z Bits&f)Z{
am q=a;
for(qH s=f._Find_first zp s<(qH)b.m;s=f._Find_next(s))
for(I t zg t<b.k zf t)swap(q.a[b.l+s*b.k+t],q.a[b.r+s*b.k+t]);
q.qR zp F q;
}
qk ff{Bits f;ll c;I g,r;J key;};
qt dz(Z Bits&f,qg er,qa<ff>&aD,am&out,J&qA,qg&dZ){
if(!d5(f)){++fC;F;}
++eC;
am q=eZ(f);J z=q.qh zp
if(!er){++ex;aD.qc({f,q.c,q.g,q.e,z});}
qv++gB;
if(q.c>B||z<=qA+1.e-13)F;
bitset<N>v;
for(I p=1;p zb p){
zt q.a[p]zi(zc l>p||z2<p||(cc zd&~v).any())F;
v.set(x);
}
dZ=qp;qA=z;out=q;dC zw(dC,(I)f.qe());
if(er)++cg;qv++dW;
}
qg search(am&out,J qj){
if(!bv(qj))zm
qa<ff>aD;aD.reserve(b.m);
qa<Bits>aK;aK.reserve(512);
J qA=a.qh zp qg dZ=X;
for(zK<b.m zN){
if(!(i&7)&&zl+.0005>=qj)F dZ;
Z qd&f=bK za;
if(find(aK zu aK zy,f)!=aK zy)Y;
aK.qc(f);
if(f.qe()>1)for(qH j=f._Find_first zp j<(qH)b.m;j=f._Find_next(j))
if((qH)i!=j&&bK zj.test(i)){++hj;qn;}
dz(f,X,aD,out,qA,dZ);
}
++ey;
zG aO(aD zs),ad(aD zs);
iota(aO zu aO zy,0);ad=aO;
qd aj=[&](zo,I j){F aD za.key>aD zj.key;};
qd cZ=[&](zo,I j){F aD za.c<aD zj.c;};
sort(aO zu aO zy,aj);sort(ad zu ad zy,cZ);
if(aO zs>12)aO.resize(12)zi(ad zs>6)ad.resize(6);
for(I u:ad)if(find(aO zu aO zy,u)==aO zy)aO.qc(u);
for(qH i zg i<aO zs zN){
if(zl+.0009>=qj)F dZ;
for(qH j=i+1;j<aO zs zX){
Bits p=aD[aO za].f|aD[aO zj].f;
if(find(aK zu aK zy,p)!=aK zy)Y;
aK.qc(p);dz(p,qp,aD,out,qA,dZ);
}
}
F dZ;
}
};
qa<cJ>c6(Z am&a,J aT){
qa<cJ>g;
Z I hn zw(1,n/18);
for(I k:{1,2,3,4,7})for(I m:{n/(2*k),min(85,n/(2*k)),min(28,n/(2*k)),min(11,n/(2*k))}){
if(m<3||zl>=aT)Y;
I qF=k*m;cJ aH;
for(I l=1;l+2*qF-1<=n;l+=hn){
if(zl>=aT)qn;
for(I r=l+qF;r+qF-1<=n;r+=hn){
ll gj zI fW zg
for(zK<m zN){
qg hz=qp;zt l+i*k,y=r+i*k;
for(I q zg q<k zf q){
I u=a.a[x+q],v=a.a[y+q];
hz&=y+q>=V zE.l&&y+q<=V zE.r&&x+q>=V[v].l&&x+q<=V[v].r;
}
if(hz){
++gj;
fW+=!V[a.a zd].suc zD||!V[a.a zq].aY.empty zp
}
}
if(gj<3)Y;
J val=gj*1.+fW*.3+.002*(r-l);
if(val>aH.key)aH={l,r,k,m,val};
}
}
if(aH.l&&none_of(g zu g zy,[&](cJ x){F x.l==aH.l&&x.r==aH.r&&x.k==k&&x.m==m;}))
g.qc(aH);
}
sort(g zu g zy,[](cJ x,cJ y){F x.key>y.key;});
F g;
}
qg eY(am&out,Z am&a,J aT){
J t=zl zi(t+.016>=aT||n<40)zm
qd g=c6(a,min(t+.030,aT-.006));
qg dZ=X;J qA=a.qh zp
for(qd x:g){
if(zl+.0015>=aT)qn;
++cD;fN hy(a,x);am q;
if(hy.search(q,min(aT,zl+.018))&&q.qh()>qA+1.e-13){
out=q;qA=q.qh zp dZ=qp;
}
}
if(dZ)bk zw(bk,qA-a.qh());
qU+=zl-t;F dZ;
}
}

qt fl(J qj){if(zl>=qj)F;qo=aj;qG zp hq zp bS::init zp
for(zK<4096 zN){cm za=-log(-log((i+.5)/4096.));cm[i+4096]=-log(-log((4095.+(i+.5)/4096.)/4096.));}
J qs=zl,c4=hp*aa ze(zK zb i)oldW zY=W zY[zv[i+1]];
I bU zI bR zg ll eK zI iK zI hQ zI iD zI aL zg J bb=qs;qm(qp){
if((ew&15)==0||aA-aL>=250000){bb=zl;aL=aA;}if(bb>=qj)F;
J ai=(bb-qs)/(qj-qs);static qg f6=X;
if(!f6&&ai>.38&&n>=39&&qj-bb>.27){
f6=qp;am q;
if(dQ::eY(q,aj,0,min(qj-.084,bb+.164))&&q.qh()>af+1.e-13){
qo=q;qP zp qG()ze(zL zb j)oldW[zv zj]=W[zv zj][zv[j+1]];
}
bb=zl zi(bb>=qj)F;ai=(bb-qs)/(qj-qs);
}
static qg aV=X;
if(!aV&&ai>.53&&n>=40&&m>0&&qj-bb>.29){
aV=qp;am q;qg dZ=aF::eY(q,aj,min(qj-.18,bb+.072));
#ifndef IMPL_KEEP
if(dZ&&q.qh()>af+1.e-13){
qo=q;qP()zf aF::cs;qG zp
for(zL zb j)oldW[zv zj]=W[zv zj][zv[j+1]];
}
#endif
bb=zl zi(bb>=qj)F;ai=(bb-qs)/(qj-qs);
}
c1::fk(ai)zi(c1::bo&&ai>=c1::ir){
am current=qo;J aD=af;g6::eY(qj);c1::final(qj);qo=af>aD+1e-12?aj:current;qG zp
for(zK zb i)oldW zY=W zY[zv[i+1]];c1::bo zg bb=zl zi(bb>=qj)F;
ai=(bb-qs)/(qj-qs);}ei r{};r.ac=aR(n+1);I iJ=(dX&2)?aR(fL):3;
for(zL<iJ zX){I d=aR(n+1);qd w=[](I k){F W[zv zx][zv[k+1]];}zi(w(d)<w(r.ac))r.ac=d;
}++ew;I lo=n,hi zg I bX=(dX&2)?ig+aR(hk):4+aR(14);cr aX[64];
zH gY c5;copy_n(zH hG,2,zH bp);qd cx=[&](I e){
zt zv[e],y=zv[e+1];I*p=&W z1;c5.cO(*p,-zH S*(1+zH bb));};
J T=(dX&1)?c4:aa*(hp*(1.-ai)+.006*ai);am hr,gz=qo;
J gy=qo.qh(),gE=af;J dA=-1e100;I ba zg ap::fg ae{};
bO::g3 wait{},dH{};qg bA=X,ds=X,iU=X,dP=X,contains=X;
qg cI=X,bu=X ze(I k zg k<bX zf k){r.beta=(k+1==bX)?0.:h1+e9()*(hZ-h1);
r.eb=aa*io*(1.-iB*ai)*e9 zp r.du=qo.g*b3;zH bb=k;r.bv(wait,k+2<bX,k);r.scan zp
if(k&&bn&&aX[k-1].b==aX[k-1].c&&zH bp[0]&&aR(100)<di){qd p=&aX[k-1];
if(bn>1){bq<1>(r,p);bq<-1>(r,p);}qv if(dG()&1)bq<1>(r,p);qv bq<-1>(r,p);}
if(aR(100)<d6&&((dG()&1)?bq<1>(r):bq<-1>(r)))++dU zi(k)g9::iy(r.ac,r.an);
if(ae.dO){qQ qb ap zf cD;J cu=ae.aM+max(0.,r.an);
qg back=cu+dd*aa<ae.ge+g9::he(ae.bm)zi(df==2)back=back&&k<=2;
if(df==3)back=back&&ai>.42 zi(back){
++fD;ae.reverse(c5);wait=dH;bA=iU;ds=dP;--k;cI=qp;
r.qO=ae.other;r.qi=ae.bm;r.an=ae.ge;r.qL=-1.e100 zf ae.qe;}
ae.dO=X;}if(r.an<-1e10)qn;J qy=qo.qh zp I fx=c5.qU;zH bb=k;
dH=wait;iU=bA;dP=ds;bA|=ds;cr q=r.qO;aX zx=q;q.gs zp
cx(q.a);cx(q.b);cx(q.d)zi(q.b!=q.c)cx(q.c);lo zr(lo,q.a);hi zw(hi,q.d);q.apply()zf dL;
qd cG=[&](zo){I&w=W zY[zv[i+1]];c5.dh(w);oldW zY=w;};
cG(q.a);cG(q.d);cG(q.a+q.d-q.c)zi(q.b!=q.c)cG(q.a+q.d-q.b);qP zp r.ac=r.qi;
if((bO::df&1)&&k+1<bX)ds=wait.apply(q,r.ac);J val=qo.qh zp bS::sample(r.ac,val);
if(val>dA){hr=qo;dA=val;ba=k+1;bu=cI;contains=bA zi(cI)++ap::gP;}
if(ap::df&&ae.qe<ap::fu&&r.an-r.qL<ap::gI*aa&&k+1<bX){
J aM=(val-qy)*ao zi(aM<r.qL-ap::fM*aa){
ae.a4=q;ae.other=r.bi;ae.qS=fx;ae.aM=aM;ae.bm=r.aE;
ae.ge=r.qL-ap::hm*r.eb*3.;ae.dO=qp;}}
if((dL&63)==0||aA-aL>=250000){bb=zl;aL=aA zi(bb>=qj)qn;}if(dX&4){
J cR=(val-gy)*ao-min(0,W[zv[r.ac]][zv[r.ac+1]]);
if((bO::df&4)&&k+1<bX)cR+=wait.gD()zi(cR<-(ib*aa+dS*T)&&!ae.dO)qn;}}
c5.hY()zi(bS::qe)bS::cw(bS::qe>=bX)zf bR;
if(ba&&dA>gy+T/ao*gx[dG()&65535]){qo=hr zi(dA!=gy){++bU;iK+=ba;}qv++iD;
if(af>gE){++eK zi(contains)++bO::fB zi(bu)++ap::dY;}}qv{++hQ;
qo=gz;}if((dX&1)&&bR>=fo){J target=im*pow(1.-ai,fn)+ea;
c4=qT(c4*exp(dK*(target-J(bU)/bR)),.004*aa,iI*aa);bU=bR zg}
if((dX&8)&&qo.qh()<af-24.*T/ao){qo=aj;lo zg hi=n;}if(hi>lo){if((hi-lo)*12>n)qG zp
qv bw(lo+1,hi)ze(zh lo;i<=hi zN)oldW zY=W zY[zv[i+1]];}bS::sync zp}}qb h5{
qQ qb c1;I cj zO dt zO dI zO first zk zO ht[f9*8];ll cC zO dg,as,ep,hX;
bB by zk;qk g8{ll qh;U qK;I aQ,k;}ag[f9*2];I gn(I t,Z bB&al){I d=t-1;
for(;;){I b=first zz[d],ca zQ(zK<8 zN)ca+=__builtin_popcountll(al zR&by[b]zR);
I qe=t-1-(b-dI[b])+ca zi(qe==dI[b])F b zi(qe<0||qe>=d)F 0;d=qe;}}
qg bg(J qj,I az,qg aw,ll a9){++dg;aU*aq=GA,*qi=GB;
aU&bx=aq[0];bx={};I qC zO l zO o zO p zO freq zV ze zJ{cj za=i;
o za=aw?zW p:zW o;p za=aw?zW o:zW p;}sort(cj+1,cj+n+1,[&](I x,I y){
I z=o zd*p zq-o zq*p zd;F z?z<0:x<y;})ze(zK zb i){cnt za zg be za={};qD za={};by za={};}
U bh zI b8=479811351;ll cZ=dk;op[0]zQ zJ{zt cj za;qC zd=i;
dt za=aw?n+1-zc l:z2;l za=aw?n+1-z2:zc l;
++freq[dt za];qD[l za]zA by[dt za].set(i)zi(!(i&31))bx.aY[i/32]=bh;
op za=(U(p zd)<<32)+o zd;cZ+=ll(I(bh))*p zd;bh+=op za;b8^=b8<<13;b8^=b8>>7;b8^=b8<<17;
bL za=b8;bx.al zA bx.qK^=bL za;}for zJ{zt cj za;cC za zg
for(zn 1;j<i zX){I y=cj zj zi(dt za<=l zj||(aw?cc z1:aI z1))
cC za+=o zd*p zq-o zq*p zd;}cZ+=cC za;Z qd&qI=aw?zc suc:zc aY;
if(qI zD)bx.aN.set(i)ze(I y:qI){
zn qC zq zi(!be za.b2(j)){be za.set(j);fG zj[cnt zj++]=i;}}freq za+=freq[i-1];dI za=i-freq za;
for(zL<8 zX){qD za.a zj|=qD[i-1].a zj;by za.a zj|=by[i-1].a zj;}}if(cZ>a9)zm
for(zB n;t;--t)for(I d zg d zb d)first zz[d]=dI zz<=d?t:first[t+1][d];
for(zL<=n/8 zX)for(I k=1;k<256 zf k){zh j*8+__builtin_ctz(k);table zj zx=table zj[k&(k-1)]+(i<=n?op za:0);}
I qe=1,sz=8;qm(sz<8*az)sz*=2;aJ[0].dc=cZ ze zS{if(zl>=qj)zm
I ef zg ll cY=a9;qV(ht,0,sz*qE(I));qd fZ=[&](){++hX;
qB(ag,ag+az,ag+ef,[](Z g8&a,Z g8&b){
F a.qh==b.qh?a.qK<b.qK:a.qh<b.qh;});cY=ag[az].qh;ef=az;qV(ht,0,sz*qE(I));
for(zL<ef zX){I u=ag zj.qK&(sz-1);qm(ht zE)u=(u+1)&(sz-1);ht zE=j+1;}}ze(I g zg g<qe zf g){
if(!(g&63)&&zl>=qj)zm qd&z=aq[g];I b=gn(t,z.al)zf as ze(zK<8 zN){
U qw=z.aN zR&qD zz zR&by[b]zR;qm(qw){I k=i*64+qq(qw);qw&=qw-1 zf ep;
U a=qy(z,k);ll bs=ll(I(op zx))*I(a>>32)-ll(I(a))*I(op zx>>32)-cC zx;
ll v=aJ[g].dc+bs zi(v>cY)Y;U qK=z.qK^bL zx;I u=qK&(sz-1);qm(ht zE){
qd&aD=ag[ht zE-1]zi(aD.qK==qK){bB x=z.al,y=aq[aD.aQ].al;x.gr(k);y.gr(aD.k);
if(!memcmp(&x,&y,qE x))qn;}u=(u+1)&(sz-1);}if(!ht zE){ht zE=++ef;ag[ef-1]={v,qK,g,k};}
qv if(v<ag[ht zE-1].qh)ag[ht zE-1]={v,qK,g,k}zi(ef==az*2)fZ zp}}}if(!ef)zm
if(ef>az)fZ zp qe=ef ze(zL<ef zX){qd u=ag zj;I k=u.k;
dB zz zj=(u.aQ<<9)|k;aJ zj.dc=u.qh;
qd&y=qi zj;y=aq[u.aQ];y.qK=u.qK;y.al.gr(k);y.aN.gr(k)ze(I d zg d<cnt zx zf d){
I v=fG zx[d]zi(!y.al.aP(be[v]))y.aN.set(v);}for(I d=(k>>5)+1;d<=n/32 zf d)y.aY[d]-=op zx;}
swap(aq,qi);}am q=qo ze(zh n,h zg i;--i){I z=dB za[h];q.a[aw?n+1-i:i]=cj[z&511];h=z>>9;}
q.qR()zi(q.c!=aJ[0].dc||q.c>a9)zm qg aK zV ze zJ{
zt q zR zi(!x||x>n||aK zd||zc l>i||z2<i)F X ze(zZ)if(!aK zq)zm
aK zd=qp;}qo=q;qP zp zC}qt find(J qj){for(I az:{128,1024,4096})for(I r zg r<2 zf r){
if(ah||zl>=qj)F;bg(qj,az,r,az==128?ad.c:B);}}}qb h7{qQ qb c1;
qg hC(Z zG&p,I*qy,I*bJ,J qj,am&res){qu I Q=11;
I n0=p zs,q zI l[Q]={},a[Q]zO o[Q]zV,cd zV,ay zV,cP zk[Q]={};U bF[Q],gC=1;{
qQ qb ee ze(zh 1;i<=n0;i++){aW za=gU za=bD za zg
for(zn i+1;j<=n0;j++)if(aI[ad.a[p[i-1]]][ad.a[p[j-1]]])target za[bD za++]=j;}
for(zh n0;i;--i)++aL,ct(i)ze(zh 1;i<=n0;i++)if(aW za)gU[aW za]=i;
for(zh 1;i<=n0;i++)if(!aW za){if(q==Q)F X ze(zn i;j;j=gU zj){I y=ad.a[p[j-1]];
o[q][l[q]+1]=o[q][l[q]]+zM o;a[q][l[q]++]=y;}q++;}}I first zV,cZ zO qA zk ze(I k zg k<n0;k++){
if(k)cd zx=cd[k-1]+(p zx!=p[k-1]+1)zi(k&&cd zx!=cd[k-1])first[cd zx]=k;ay[cd zx]=k;
zt ad.a[p zx];cZ zd zg qA zd=n0-1;qm(cZ zd<n0&&!bV[cZ zd].b2(x))cZ zd++;
qm(qA zd>=0&&!bV[qA zd].b2(x))qA zd--;}if(q<2)zm I m=cd[n0-1],D zI h2[Q][Q];
for(zK<q;i++){bF za=gC zi(gC>(~U(0))/(l za+1))zm gC*=l za+1;
for(zL<i;j++)h2 zT=D,D+=(l za+1)*(l zj+1);
for(I k:p)for(I y zg y<l za;y++)if(cc[ad.a zx][a za zq])cP[ad.a zx]za=y+1;}Z ll fc=1LL<<60;
if(ll(D)*(m+1)>1300000||m>12||ll(n0+1)*D>4500000)zm I qS[Q],qF zg
for(zK<q;i++)qS za=qF,qF+=l za+1;qa<ll>d((m+1)*D),f((m+1)*D),ar(m*qF*q),mu(ar zs);
ll gK zV;qd c0=[&](I b,zo,I s,I j){F((b*qF+qS za+s)*q+j);};
qd cU=[&](I k,zo,I s,I j,I t){I y=a za[s];qd&x=V zq;
qg fail=cP zq zj>t||max({s+t,cZ zq,first[cd zx]})>min({s+t+n0-l za-l zj,qA zq,k});
F 4000000000LL*fail+ll(o za[s]+qy zx+(q-1)*o zj zz)*x.p+ll(bJ zx)*x.o;}ze(I b zg b<m;b++){
I v=ay[b];I gp=bJ[v]-bJ[v+1],go=qy[v+1]-qy[v]ze(zK<q;i++){ll x zQ(I z=1;z<=l za;z++){
qd&u=V[a za[z-1]];x+=ll(gp)*u.o-ll(go)*u.p ze(zL<q;j++)if(i!=j)ar[c0(b,i,z,j)]=-x;}}}I bo=m?20:0;
for(I it zg it<=bo;it++){fill(d zu d zy,fc);fill(f zu f zy,fc);fill(mu zu mu zy,fc);
for(zh 1;i<q;i++)for(zL<i;j++){I w=l zj+1,h=h2 zT;d[h+D*m+l za*w+l zj]=f[h]zg
for(I b=m;b>=0;b--)for(I s=l za;s>=0;s--)for(zB l zj;t>=0;t--){I r=h+D*b+s*w+t,k=ay[b];ll&v=d[r];
if(b<m)v=d[r+D]+ar[c0(b,i,s,j)]+ar[c0(b,j,t,i)]zi(s<l za)v zr(v,d[r+w]+cU(k,i,s,j,t));
if(t<l zj)v zr(v,d[r+1]+cU(k,j,t,i,s));}
if(it<bo)for(I b zg b<m;b++)for(I s zg s<=l za;s++)for(I t zg t<=l zj;t++){
I r=h+D*b+s*w+t,k=ay[b],u=c0(b,i,s,j),v=c0(b,j,t,i)zi(s<l za)f[r+w]zr(f[r+w],f[r]+cU(k,i,s,j,t));
if(t<l zj)f[r+1]zr(f[r+1],f[r]+cU(k,j,t,i,s));ll z=f[r]+ar zE+ar[v];f[r+D]zr(f[r+D],z);z+=d[r+D]-d[h];
mu zE zr(mu zE,z);mu[v]zr(mu[v],z);}if(zl>=qj)zm}for(I b=m-1;b>=0;b--){I da=ay[b]+1;
qa<ll>u(qF),ci((q+1)*(da+1),fc),gJ(ci)ze(zK<q;i++)for(I s zg s<=l za;s++){
for(zL<q;j++)if(j!=i)u[qS za+s]-=ar[c0(b,i,s,j)];}I W=da+1;ci[0]=gJ[q*W]zg
for(I k zg k<q;k++)for(I y zg y<=da;y++){I a=k*W+y,z=(q-k)*W+y zi(ci[a]!=fc)for(I s zg s<=min(l zx,da-y);s++)
ci[a+W+s]zr(ci[a+W+s],ci[a]+u[qS zx+s])zi(gJ[z]!=fc)for(I s zg s<=min(l[q-1-k],da-y);s++)
gJ[z-W+s]zr(gJ[z-W+s],gJ[z]+u[qS[q-1-k]+s]);}gK[b]=gK[b+1]+ci[q*W+da]zi(it==bo)Y;
for(zK<q;i++)for(I s zg s<=l za;s++){ll h=fc;
for(I v zg v+s<=da;v++)if(ci[i*W+v]!=fc&&gJ[(i+1)*W+da-s-v]!=fc)
h zr(h,ci[i*W+v]+gJ[(i+1)*W+da-s-v])zi(h==fc)Y;ll gR=h+u[qS za+s]-ci[q*W+da];
for(zL<q;j++)if(i!=j)gR+=mu[c0(b,i,s,j)]ze(zL<q;j++)if(i!=j){
I k=c0(b,i,s,j);ll z=(gR/q-mu zx)/(m+1);ar zx+=z zi(abs(ar zx)>(1LL<<45))zm}}}}
qa<ll>().swap(f);qa<ll>().swap(d);qa<ll>h9((n0+1)*D)ze(zh 1;i<q;i++)for(zL<i;j++){
I w=l zj+1,h=h2 zT ze(I k=n0-1;k>=0;k--){I b=cd zx,iq=ay[b]==k&&b<m;
for(I s=l za;s>=0;s--)for(zB l zj;t>=0;t--){I r=h+D*k+s*w+t;qd get=[&](I x,I y){
F h9[D*(k+1)+h+x*w+y]+(iq?ar[c0(b,i,x,j)]+ar[c0(b,j,y,i)]:0LL);};ll z=get(s,t);
if(k==s+t+n0-l za-l zj)z+=4000000000000LL;
if(s<l za&&bV zx.b2(a za[s])&&cP[a za[s]]zj<=t)z zr(z,get(s+1,t)+cU(k,i,s,j,t));
if(t<l zj&&bV zx.b2(a zj zz)&&cP[a zj zz]za<=s)z zr(z,get(s,t+1)+cU(k,j,t,i,s));h9[r]=z;}}
if(zl>=qj)zm}qk bN{ll aM;U key;I qM,aQ;};qa<bN>bP={{0,0,0,-1}};
I ht zr(n0+2,19);zG index(1<<ht);qa<pair<ll,I>>cy={{0,0}};I ef zg qm(!cy zD){
pop_heap(cy zu cy zy);qd[f,g]=cy.back zp cy.pop_back()zi(bP[g].qM<0)Y;
bP[g].qM=~bP[g].qM zi(!(++ef&255)&&zl>=qj)zm bN qo=bP[g];I x[Q],k zI hx zg
for(zK<q;i++)x za=qo.key/bF za%(l za+1),k+=x za,hx+=o za[x za]zi(k==n0){res=ad;
qm(k)res.a[p[--k]]=~bP[g].qM,g=bP[g].aQ;zC}for(zK<q;i++)if(x za<l za){
I y=a za[x za]zi(!bV zx.b2(y))Y;qg ok=qp ze(zL<q;j++)if(x zj<cP zq zj)ok=X;
if(!ok)Y;U key=qo.key+bF za;I h=(key*0xd15503cb18acdeb7ULL)>>(64-ht);
qm(index[h]&&bP[index[h]].key!=key)h=(h+1)&((1<<ht)-1);
ll fT=qo.aM+ll(hx+qy zx)*zM p+ll(bJ zx)*zM o zi(!index[h]){if(bP zs>=200000){zm}
index[h]=bP.qr zp bP.qc({1LL<<60,key,0,0});}I id=index[h];qd&u=bP[id]zi(u.qM<0||u.aM<=fT)Y;
u={fT,key,y,g};I z0=k+1==n0?m:cd[k+1],h0=D*(k+1);ll hs=fT*(q-1)+gK[z0]zf x za;
for(I z=1;z<q;z++)for(zL<z;j++)hs+=h9[h0+h2[z]zj+x[z]*(l zj+1)+x zj];--x za;
if(cy zs>=450000)zm cy.emplace_back(-hs,id);push_heap(cy zu cy zy);}}zm}
ll as,ep;I hA,fp;qg iu(Z zG&p,J qj){I m=p zs zi(m<=1)zC
I qC zO qy zO bJ zO lo zO hi zk;bB all ze zJ qC[ad zR]=i;
for(zo:p)all.set(ad zR);U qK zI random=37499816439ULL ze(zL<m zX){
zt ad.a[p zj],l=zc l,r=z2;be zd={};
for(zZ)if(all.b2(y))be zd.set(y);qv l zw(l,qC zq+1);
for(I y:zc suc)if(!all.b2(y))r zr(r,qC zq-1);
lo zd=l;hi zd=r ze(I t zg t<m zf t)if(l<=p zz&&p zz<=r)bV zz.set(x);
random^=random<<13;random^=random>>7;random^=random<<17;bL zd=random;qK^=random;}I o zI w zg
for zJ if(!all.b2(ad zR))w+=V[ad zR].p ze(zh 1,t zg i zb i){zt ad zR;
if(all.b2(x)){qy zz=o;bJ[t++]=w;}qv o+=zc o,w-=zc p;}am q zi(hC(p,qy,bJ,qj,q))goto fz;{
bB iR zV ze(I z:p){I y=ad.a[z]ze(I h:p){zt ad.a[h];
if(y==x||hi zd>hi zq||cc z1||cc zq zd)Y;qg ok=qp;
for(I a:zM suc)if(all.b2(a)&&!aI zd[a]&&lo[a]<=hi zd){ok=X;qn;}if(!ok)Y;
I a=zM o-zc o,b=zc p-zM p;ll d=ll(zM o)*zc p-ll(zc o)*zM p zi(a<0||b<0){if(d<=0||m>96)Y;
for(zB 1;t<=n&&d>=0 zf t)if(t!=x&&t!=y){I gh=all.b2(t)?lo zz:qC zz,aO=all.b2(t)?hi zz:qC zz;
if(aO>max(lo zd,lo zq)&&gh<hi zd)
d+=min(0LL,ll(a)*V zz.p+ll(b)*V zz.o);}}if(d>0||(d==0&&x<y))iR zq.set(x);}if(zl>=qj)zm}
qk fO{bB al;U h;I bl;ll val;};qa<fO>a,b;qa<qx>trace;
static I dM[1<<17];I qs zk;a.assign(1,fO{all,qK,0,0});trace.clear()ze(I t zg t<m zf t){
qs zz=trace zs zi(qs zz>12000000)zm qV(dM,0,qE dM);b.clear zp
for(zL<(I)a zs zX){if(!(++as&63)&&zl>=qj)zm qd&u=a zj;bB aN;
for(I z zg z<8 zf z){U f=u.al.a[z]&bV zz.a[z];qm(f){I y=z*64+qq(f);f&=f-1;
if(!u.al.aP(be zq))aN.set(y);}}for(I z zg z<8 zf z){U f=aN.a[z];qm(f){
I y=z*64+qq(f);f&=f-1 zi(aN.aP(iR zq))Y zf ep;
ll qh=u.val+ll(u.bl+qy zz)*zM p+ll(bJ zz)*zM o;bB al=u.al;al.gr(y);U h=u.h^bL zq;
I id=h&131071;qm(dM[id]){qd&v=b[dM[id]-1]zi(h==v.h&&!memcmp(&v.al,&al,qE al))qn;
id=(id+1)&131071;}if(!dM[id]){if(b zs==65536)zm b.qc({al,h,u.bl+zM o,1LL<<61});
dM[id]=b.qr zp trace.qc(0);}I k=dM[id]-1 zi(qh<b zx.val)b zx.val=qh,trace[qs zz+k]=(j<<9)|y;}}}
if(b zD)zm a.swap(b);}q=ad;
for(zh m-1,k zg i>=0;--i){qx h=trace[qs za+k];q.a[p za]=h&511;k=h>>9;}}fz:
q.qR zp I aK zV ze zJ{zt q zR zi(x<1||x>n||aK zd||zc l>i||z2<i)zm
for(zZ)if(!aK zq)zm aK zd=1;}if(q.c<ad.c){qo=q;qP zp}zC}
qt eY(J qj){qa<qa<I>>bc(1)ze zJ bc[0].qc(i);
qm(!bc zD&&zl<qj){qd p=qO(bc.back());bc.pop_back zp I m=p zs,a zI b zI aj zg
for(zK<m zN){I lo=n,hi zQ(zn i;j<m zX){qd&v=V[ad.a[p zj]];lo zr(lo,v.l);hi zw(hi,v.r);
if(i&&lo<=p[i-1])qn zi(j+1<m&&hi>=p[j+1])Y;I d zr(j+1-i,m-j-1+i)zi(d>aj)aj=d,a=i,b=j+1;}}if(aj){
bc.emplace_back(p.ql()+a,p.ql()+b);p.erase(p.ql()+a,p.ql()+b);bc.qc(qO(p));}qv{
++hA ze(zL<m zX)bV zj={};fp+=iu(p,qj);}}}}qb h8{I cv zg qg bs(I x,I y){
F z2<zM l||(aI zd&cc zq).any zp}qt eY(){for zP{
cv+=erase_if(zc suc,[&](I y){F bs(x,y);});erase_if(zc aY,[&](I y){F bs(y,x);});}}}
qb SP{
qk bG{I O,P;zG v;};
I iz,iF,eX;
qg qy(Z bG&a,Z bG&b){F ll(a.P)*b.O>ll(b.P)*a.O;}
qa<qa<I>>bW(bitset<N>al,qg gm){
qa<qa<I>>z;
qm(al.any()){
qH x=al._Find_first zp al.qG(x);z.emplace_back(1,x);qd&v=z.back zp
for(qH i zg i<v zs zN){
I u=v za;qd qw=cc zE|aI zE;qw=(gm?qw:~qw)&al;al^=qw;
for(qH y=qw._Find_first zp y<N;y=qw._Find_next(y))v.qc(y);
}
}
F z;
}
qg bg(Z zG&eM,qa<bG>&out,J qj){
if(zl>=qj)zm
++eX zi(eM zs==1){zt eM[0];out.qc({zc o,zc p,{x}});zC}
bitset<N>qw ze(I x:eM)qw.set(x);
qd z=bW(qw,qp);qg b4=z zs>1;
if(!b4){
z=bW(qw,X)zi(z zs==1)zm
sort(z zu z zy,[](Z zG&a,Z zG&b){F aI[a.front()][b.front()];})zf iF;
}qv++iz;
for(Z qd&v:z){
qa<bG>p zi(!bg(v,p,qj))zm
for(qd&j:p){
out.qc(qO(j));
qm(!b4&&out zs>=2&&qy(out.back(),out[out zs-2])){
bG b=qO(out.back());out.pop_back zp qd&a=out.back zp
a.O+=b.O;a.P+=b.P;a.v.insert(a.v zy,b.v zu b.v zy);
}
}
}
if(b4)stable_sort(out zu out zy,qy);
zC
}
qg iw(am&q,J qj){
for zP if(zc l>1+(I)cc zd.qe()||z2<n-(I)aI zd.qe())zm
zG z(n);iota(z zu z zy,1);qa<bG>eu;
if(!bg(z,eu,qj))zm
I p zI at zV ze(Z qd&b:eu)for(I x:b.v){at zd=++p;q.a[p]=x;}
if(p!=n)zm
for zP{if(at zd<zc l||at zd>z2)F X ze(I y:zc suc)if(at zd>=at zq)zm}
q.qR zp zC
}
qt dj(){if(n<20)F;am z zi(iw(z,zl+.014)&&z.c<=B){qo=z;qP zp}}
}

I main(){read zp ad.c=1LL<<62;construct(0.)zi(n>1){for(zK<65536 zN)gx za=log((i+.5)/65536.);
for(zK<8&&(!ah||i<2)zN)construct(e9()*.25)zi(!ah)SP::dj()zi(!ah){dm::fm zp construct(0.,qp);
if(!ah){qo=ad;f3(bI*.8);}if(!ah)g2::aC(bI*.81)zi(!ah)h7::eY(bI*.26);
if(!ah)h5::find(bI*.68);}qo=ad;qG()zi(!ah)ej(zl,bI,qp);
if(ah&&zl+.002<bI){h8::eY zp qo=aj;qG zp hw(Q+n*85000.);J fr=.09;
eL zp J bb=zl;ej(bb,bb+(bI-bb)*fr,X);fl(bI);}}qd&res=ah?aj:ad;

for zJ printf("%d%c",res zR," \n"[i==n]);}
