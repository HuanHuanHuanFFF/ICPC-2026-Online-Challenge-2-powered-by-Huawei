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
#define qb namespace
#define qc push_back
#define qd auto
#define qe count
#define qf bool
#define qg inline
#define qh value
#define qi break
#define qj struct
#define qk while
#define ql true
#define qm cur
#define qn end
#define qo next
#define qp __builtin_ctzll
#define qq size
#define qr unsigned
#define qs begin
#define qt start
#define qu void
#define qv else
#define qw constexpr
#define qx mask
#define qy before
#define qz include
#define qA last
#define qB nth_element
#define qC rank
#define qD release
#define qE sizeof
#define qF span
#define qG reset
#define qH prev
#define qI weak
#define qJ hash
#define qK second
#define qL memcpy
#define qM move
#define qN retain
#define qO using
#define qP high
#define qQ other
#define qR assess
#define qS base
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
#define zi ;if
#define zj [j]
#define zk [N]
#define zl cpu()
#define zm F Y;
#define zn I j=
#define zo I i
#define zp [y]
#define zq =min
#define zr .qq()
#define zs ();
#define zt I x=
#define zu qm.a
#define zv =max
#define zw [k]
#define zx [t]
#define zy .qs(),
#define zz I t=
#define zA F ql;
#define zB .qn(),
#define zC [u]
#define zD .000002*
#define zE .empty()
#define zF [0]
#define zG ab::
#define zH qa<
#define zI [i-1]
#define zJ (zh 1;i zb i)
#define zK zo zg i
#define zL I j zg j
#define zM (zz 1;t zb t)
#define zN V zp.
#define zO zf i
#define zP zk,
#define zQ (zt 1;x zb x)
#define zR =0 ze
#define zS .a za
#define zT za zj
#define zU (zn 1;j zb j)
#define zV zk={}
#define zW V za.
#define zX zf j
#define zY zl>=qn
#define zZ [zu za]
#define z1 zd zp
#define z2 I y:zc aV
#define z3 zc r
#define z4 zH I>
#define z5 =0,
#line 16 "CollinearSwitch-short.cpp"
qO qb std;qO ll=long long;qw I N=508;J bJ=4.52;
qg J zl{F clock()*(1./CLOCKS_PER_SEC);}qb g0{char ev[1<<16];zt 0,y zg
qg I qo(){if(x>=y){x zg y=(I)fread(ev,1,qE ev,stdin)zi(!y)F 0;}F ev[x++];}
ll read(qf f=Y){I c=qo zs qk(c<=32&&c)c=qo zs ll a zg qk(c>='0'&&c<='9'){a=a*10+c-'0';c=qo zs}
if(f){I k=1000;a*=k zi(c=='.'){c=qo zs qk(c>='0'&&c<='9'){k/=10;a+=k*(c-'0');c=qo zs}}}F a;}}
uint64_t dn=14536031621304249141ULL;qg uint32_t dM(){dn^=dn<<7;dn^=dn>>9;F(uint32_t)dn;}
qg I aK(I n){F I((uint64_t(dM())*n)>>32);}qg J e8(){F(dM()+.5)*0x1p-32;}
qj a9{I g,e;};qg a9 operator+(a9 a,a9 b){F{a.g+b.g,a.e+b.e};}
qg a9 operator-(a9 a,a9 b){F{a.g-b.g,a.e-b.e};}qj ej{I l,r,o,p;z4 aV,suc;};
I n,m;ll B,dp;J bQ;ej V zk;I Q;a9 E zk zk;I bA zP nt;bitset<N>ce zP aG zk;I dl zk;
qj aq{I a zV;ll c zg I g z5 e zg qu qR(){c=dp;g=Q;e zg ll o zR zJ{
zt a za;c+=o*zc p;o+=zc o;a9 s=E[a zI]zd;g+=s.g;e+=s.e;}}
J qh()Z{F(g==0&&n>1?-60.:log((J)max(g,1)))-c*bQ-zD e;}}qm,ac,ak;
J af=-1e60;qf ah=Y;qu read(){qO g0::read;n=read zs ll L=read zs B=read zs bQ=1./B;
for zJ{Q+=read(1);ej&h=V za;h.o=read zs h.p=read zs dp+=L*h.p+read()*h.o;}
for zJ for zU E zT.g=read(1);
for zJ for zU E zT.e=read(1);m=read zs
for(zh 1;i<=m zO){I u=read(),v=read zs V zC.suc.qc(v);V[v].aV.qc(u);}I cnt zk;
for zJ{zW l=read zs zW r=read()zi(!(cnt za=(I)zW aV zr))bA[nt++]=i;}for(zK<n zO){
zt bA za;zc l zv(zc l,1+(I)ce zd.qe());
for(I y:zc suc){zN l zv(zN l,zc l+1);ce zp|=ce zd;ce zp zd=ql zi(!--cnt zp)bA[nt++]=y;}}
for(zh n-1;i>=0;--i){zt bA za;z3 zq(z3,n-(I)aG zd.qe());
for(z2){zN r zq(zN r,z3-1);aG zp|=aG zd;aG zp zd=ql;}++dl[z3];}}qu qN(){
if(qm.c<ak.c)ak=qm zi(qm.c<=B){J v=qm.qh()zi(v>af){ah=ql;ac=qm;af=v;}}}
qb dq{qj gR{I u,dL;ll eF;};qj Cut{zH gR>ds[N+2];I eL[N+2],cf[N+2],q[N+2];
static qw I S z5 T=N;qu c5(I x,I y,ll az){
ds zd.qc({y,I(ds zp zr),az});ds zp.qc({x,I(ds zd zr)-1,0});}qf bfs(){
qU(eL,0,qE eL);eL zF=1;q zF zg I h z5 t=1;qk(h<t){zt q[h++];
for(qd&a:ds zd)if(a.eF>0&&!eL[a.u])eL[a.u]=eL zd+1,q[t++]=a.u;}F eL[T];}ll push(I x,ll az){
if(x==T)F az ze(I&k=cf zd;k<(I)ds zd zr zf k){gR&a=ds zd zw zi(a.eF>0&&eL[a.u]==eL zd+1){
ll z=push(a.u,min(az,a.eF))zi(z>0){a.eF-=z;ds[a.u][a.dL].eF+=z;F z;}}}eL zd zg F 0;}qu eX(){
qk(bfs()){qU(cf,0,qE cf);qk(push(S,1LL<<60)>0){}}}};Cut fU;I cS zP cM;J pr zk;
qu eZ(Z z4&s){ll O z5 P=0 zf cM;
for(I x:s)O+=zc o,P+=zc p,cS zd=cM,fU.ds zd.clear()zi(s zr>1){
fU.ds zF.clear zs fU.ds zk.clear()ze(I x:s){ll z=zc p*O-zc o*P;
if(z>0)fU.c5(0,x,z);qv if(z<0)fU.c5(x,N,-z)ze(z2)if(cS zp==cM)fU.c5(x,y,1LL<<58);}
fU.eX zs z4 a,b ze(I x:s)(fU.eL zd?a:b).qc(x);
if(!a zE&&!b zE){eZ(a);eZ(b);F;}}J f=5.*P/(O+5.*P)ze(I x:s)pr zd=f;}
qu fl(){z4 all(n);iota(all zy all zB 1);eZ(all);}}qf iE(I l,I r,J qn){
I k=r-l+1 zi(k<2||k>20)zm I id zV,pr[21]={},ok[21]={};I a[21];
for(zK<k zO){zt zu[l+i];a za=x;id zd=1<<i;}for(zK<k zO){
zt a za ze(z2)pr za|=id zp ze(zL<k zX)if(l+j>=zc l&&l+j<=z3)ok zj|=1<<i;}
Z I L=1<<k;qw ll fS=1LL<<61;static ll f[1<<20];static I fx[1<<20];static qr char cj[1<<20];
fill(f+1,f+L,fS);f zF zg fx zF zR(I s zg s<L-1 zf s)if(f[s]!=fS){if((s&8191)==0&&zl>qn)zm
I v=ok[__builtin_popcount(s)]&~s;qk(v){zn __builtin_ctz(v);v&=v-1 zi(pr zj&~s)X;
zz s|(1<<j);ej&h=V[a zj];ll g=f[s]+ll(fx[s])*h.p zi(g<f zx){f zx=g;fx zx=fx[s]+h.o;cj zx=j;}}}
if(f[L-1]==fS)zm I z=L-1 ze(zh r;i>=l;--i){zn cj[z];z^=1<<j;zu za=a zj;}zA}
qu f0(J qn){I gA z5 l=1 ze(zh 1;i<=n&&zl<qn zO){gA zv(gA,V zZ.r);
if(gA==i){iE(l,i,qn);l=i+1;}}qm.qR zs qN zs}qb bH{qO Bits=bitset<N>;qO U=uint64_t;
qj Lot{U free[8]{},aH zg I qo zP qH zP qP z5 aW z5 qC zg qu open(){qo zF=1 ze zM{
qo zx=t+1;qH zx=t-1;I q=t>>6;free[q]|=U(1)<<(t&63);aH|=U(1)<<q;}qH[n+1]=n;}qu put(I x){
I q=x>>6;U ax=free[q]&(~U(0)<<(x&63))zi(!ax){U qx=aH&(~U(0)<<(q+1))zi(!qx){qP=n+1;F;}
q=qp(qx);ax=free[q];}zn q*64+qp(ax);free[q]^=ax&-ax zi(!free[q])aH^=U(1)<<q;
qP zv(qP,j)zi(j<=aW){--qC zi(j==aW)aW=qH zj;}qo[qH zj]=qo zj;qH[qo zj]=qH zj;}
I qt(I d){if(d<=0)F 1;qk(qC<d)++qC,aW=qo[aW];qk(qC>d)--qC,aW=qH[aW];
F aW+1;}};Bits bw(Z I*eK,I k){if(k<1||k>n)F{};I l=1,r=n+1-k;Bits hw,aV,dk;
for(zK<k zO){zt eK za zi(hw zd||aV zd)F{};l zv(l,zc l-i);r zq(r,z3-i)zi(l>r)F{};
hw.set(x);aV|=ce zd;dk|=aG zd;}aV&=~hw;dk&=~hw zi((aV&dk).any())F{};I bi zk{},link zk{};
for zJ if(!hw za){if(aV za)l zv(l,zW l+1)zi(dk za)r zq(r,zW r-k);I d=aV za?1:zW r;
link za=bi[d];bi[d]=i;}if(l>r)F{};Lot p;p.open zs I m z5 delta zk{}ze(I b=1;b zb b){
for(zn bi[b];j;j=link zj){p.put(dk zj?n+1:V zj.l)zf m;}I h=b-k+1 zi(!m||p.qP<h)X;
#line 77 "CollinearSwitch-short.cpp"
int lo=p.start(h-m),hi=min(b+1,p.high);assert(lo>=1&&lo<=hi);++delta[lo];--delta[hi+1];}Bits ans;
for(zz 1,v zg t<=r zf t){v+=delta zx zi(!v&&t>=l)ans.set(t);}F ans;}}qb gW{qw I K=20;
qO U=qr;I left zP right zP cJ zk zP cU zk[K],eQ zk[K],ay zP cP zk;
ll ap,es,h9;I width;qf fH(J qn){for zJ{if(!(i&31)&&zl>qn)zm
qd bw=bH::bw(&i,1)zi(bw.none())zm I a=1,b=n;qk(!bw[a])++a;
qk(!bw[b])--b;left za=a;right za=b;}fill(dl,dl+n+1,0)ze zJ{
zW l=left za;zW r=right za zf dl[right za];}zA}ll dS[K][2][1024];
qg ll at(I s,I c,I j){F cJ[cU[s][c]][cU[s]zj];}qf aT(J qn){width zg
I id zV,qS zV,used zg fill(ay,ay+n+1,0);fill(cP,cP+n+1,0)ze zM{
for zQ if(zc l==t){I h=__builtin_ctz(~U(used))zi(h==K){width=K+1;zm}
width zv(width,h+1);id zd=h;used|=1<<h ze(zn t;j<=z3 zX)cU zj[h]=x;cP[z3]|=1<<h;}
ay zx=used;used^=cP zx;}if(zl>qn||!width)zm ll lower=dp ze zJ for(zn 1;j<i zX){
I u=zW o*V zj.p,v=V zj.o*zW p;I ac=(aG zT||zW r<=V zj.l)?u:(aG zj za||V zj.r<=zW l)?v:min(u,v);
lower+=ac;cJ zT zv(0,u-ac);cJ zj za zv(0,v-ac);}if(lower>B)zm
Z I qq=1<<width,ax=width/2,lo=1<<ax,hi=qq>>ax;I cq[K+1]={},be z5 fo zg
z4 key(qq)ze(zL<qq zX)key zj=cq[__builtin_popcount(j)]++ze zM{
fo+=__builtin_popcount(cP zx);qS zx=be;be+=cq[t-fo];}if(zl>qn)zm
qw ll fS=1LL<<61;zH qr char>dB(be);
zH ll>am[]={zH ll>(qq,fS),zH ll>(qq,fS)};z4 aH[2];
am zF zF=lower;aH zF.qc(0)ze zM{if(zl>qn)zm
I a=(t-1)&1,b=1-a;aH[b].clear zs ll constant[K]ze(I h zg h<width zf h)if(ay zx>>h&1){zt cU zx[h],q zg
for(z2)if(zN r>=t)q|=1<<id zp;eQ zx[h]=q;ll z zR zU if(V zj.r>=t)z+=cJ zd zj;
constant[h]=z ze(zn 1;j<lo zX)dS[h]zF zj=dS[h]zF[j&(j-1)]+at(t,h,__builtin_ctz(j));
for(zn 1;j<hi zX)dS[h][1]zj=dS[h][1][j&(j-1)]+at(t,h,ax+__builtin_ctz(j));}for(I s:aH[a]){
if(!(++ap&8191)&&zl>qn)zm ll qh=am[a][s];am[a][s]=fS;
I ag=ay zx&~s,cH=ag&cP zx zi(cH){if(cH&(cH-1))X;ag=cH;}qk(ag){
I h=__builtin_ctz(ag);ag&=ag-1 zi(eQ zx[h]&~s)X;I qo=(s|(1<<h))&~cP zx zf es;
ll v=qh+constant[h]-dS[h]zF[s&(lo-1)]-dS[h][1][s>>ax]zi(v>B){++h9;X;}if(v>=am[b][qo])X;
if(am[b][qo]==fS)aH[b].qc(qo);am[b][qo]=v;dB[qS zx+key[qo]]=h;}}
if(aH[b]zE)zm}aq q=qm;I s zR(zh n;i;--i){I h=dB[qS za+key[s]];
q zS=cU za[h];s=(s|cP za)^(1<<h);}q.qR()zi(s||q.c!=am[n&1]zF||q.c>B)zm I qC zV;
for zJ{zt q zS zi(!x||x>n||qC zd||zc l>i||z3<i)zm
for(z2)if(!qC zp)zm qC zd=i;}qm=q;qN zs zA}qu aB(J qn){
if(!fH(qn))F;qm=ak;f0(qn)zi(!ah)aT(qn);}}J a3 zk;
qu construct(J cr,qf iso=Y){I cnt zP rem zV;J hW zk;ll O zP P zk ze(zh n-1;i>=0;--i){
zt bA za;O zd=zc o;P zd=zc p;cnt zd=zc aV zr;qd&s=zc suc;
if(s zr>1)sort(s zy s zB[&](zo,I j){F O za*P zj<O zj*P za;});
for(I y:s)if(zN aV zr==1&&O zd*P zp>O zp*P zd){O zd+=O zp;P zd+=P zp;}
a3 zd=hW zd=5.*P zd/(O zd+5.*P zd)+cr*(e8()-.5)zi(iso)hW zd=dq::pr zd+cr*(e8()-.5);rem zd=dl zd;}
for zM{I au=t,q zg qk(au<n&&(q+=rem[au])<au-t+1)++au;J key=-1.e80;I x zg
for zU if(!cnt zj&&V zj.l<=t&&V zj.r<=au&&hW zj>key){x=j;key=hW zj;}
#line 118 "CollinearSwitch-short.cpp"
assert(x);cur.a[t]=x;cnt[x]=-1;--rem[V[x].r];for(int y:V[x].suc)--cnt[y];}cur.assess(); retain();}
I ix zP po zP pp zP bq zP a4 zk;I sl zP sr zk;a9 cD zk;I f1 zk;qg I le(I x){
I v=bq zd zi(v)F v;v=zc l ze(z2)v zv(v,ix zp+1);F bq zd=v;}qg I ri(I x){
I v=a4 zd zi(v)F v;v=z3 ze(I y:zc suc)v zq(v,ix zp-1);F a4 zd=v;}
qg qu bu(I l,I r,qf qG=Y){I*a=zu ze(zh l;i<=r zO){
zt a za;ej&h=V zd;ix zd=i;po za=po zI+h.o;pp za=pp zI+h.p;sl za=i-h.l;sr za=h.r-i;cD zI=E[a zI]zd;
if(!qG){for(I u:h.aV)a4 zC zR(I u:h.suc)bq zC zg}}cD[r]=E[a[r]][a[r+1]];}qu qG(){
qU(bq,0,qE bq);qU(a4,0,qE a4);bu(1,n,ql);}
qg qf shift(I b,I c,I d){if(!d)zA I*z=d>0?sr:sl;I h=abs(d);
for(zn b+1;j<=c zX)if(z zj<h)zm zA}qg qf iS(I a,I b,I d){
if(b==a+1)F ri(zu[b])>=d ze(zh b;i>a;--i){if(sr za<d-b)zm
for(I j:V zZ.suc)if(ix zj>b&&ix zj<=d)zm}zA}qg qf dL(I a,I c,I d){
if(c+1==d)F le(zu[d])<=a+1 ze(zh c+1;i<=d zO){if(sl za<c-a)zm
for(I j:V zZ.aV)if(ix zj>a&&ix zj<=c)zm}zA}qj cv{I a,b,c,d;ll dc;a9 dx;
qg qf ok()Z{if(b==c){if(b-a<=d-c)F iS(a,b,d)&&shift(c,d,a-b);F dL(a,c,d)&&shift(a,b,d-c);}
F iS(a,b,d)&&dL(a,c,d)&&shift(b,c,d-c-(b-a));}qg qu gm(){I*p=zu zi(b==c){
dx=E[p[a]][p[b+1]]+E[p[b]][p[d+1]]+E[p[d]][p[a+1]]-cD[a]-cD[b]-cD[d];
dc=ll(po[d]-po[b])*(pp[b]-pp[a])-ll(po[b]-po[a])*(pp[d]-pp[b]);}qv{
dx=E[p[a]][p[c+1]]+E[p[d]][p[b+1]]+E[p[c]][p[a+1]]+E[p[b]][p[d+1]]-cD[a]-cD[b]-cD[c]-cD[d];
dc=ll(po[d]-po[b])*(pp[b]-pp[a])-ll(po[b]-po[a])*(pp[d]-pp[b])
+ll(po[d]-po[c])*(pp[c]-pp[b])-ll(po[c]-po[b])*(pp[d]-pp[c]);}}qg qu apply(){I*p=zu;zt b-a,y=c-b,z=d-c;
if(!y){if(x<=z){qL(f1,p+a+1,x*4);memmove(p+a+1,p+b+1,z*4);qL(p+a+z+1,f1,x*4);}
qv{qL(f1,p+b+1,z*4);memmove(p+a+z+1,p+a+1,x*4);qL(p+a+1,f1,z*4);}}qv if(x==z){
for(zh 1;i<=x zO)swap(p[a+i],p[c+i]);}qv{
qL(f1,p+a+1,x*4);qL(f1+x,p+c+1,z*4);memmove(p+a+z+1,p+b+1,y*4);
qL(p+a+1,f1+x,z*4);qL(p+c+z-x+1,f1,x*4);}qm.g+=dx.g;qm.e+=dx.e;qm.c+=dc zi(y&&x==z){
I u=po[b],v=pp[b];bu(a+1,b);u=po[b]-u;v=pp[b]-v ze(I k=b+1;k<=c zf k){po zw+=u;pp zw+=v;}bu(c+1,d);
}qv bu(a+1,d);}};J aa=1;I fI zP gO zk zk;qu hq(J ao){J s z5 s2 zg I qe zg
for zJ{qd h=[&](I j){F E zT.g-ao*zD E zT.e;};I t zg
for zU if(i!=j&&!ce zT&&zW l+1<=V zj.r&&V zj.l<=zW r+1){
if(aG zT&&(aG za&ce zj).any())X;gO za[t++]=j;s+=h(j);s2+=h(j)*h(j)zf qe;}
sort(gO za,gO za+t,[&](I x,I y){F h(x)>h(y);});fI za=t;}
if(qe)aa zv(50.,sqrt(max(0.,s2/qe-(s/qe)*(s/qe))));}qg I cO(I h){zz dM()&7;
if(t<2)F h zi(t<5)F min(h,12)zi(t==5)F min(h,4);F 1+aK(h);}
qg I length(){F 1+__builtin_ctz((dM()&0x3fff)|0x4000);}qg qf fF(cv&u,I fs){
zh 1+aK(n),x=zu za zi(fs<4){qf ia=dM()&1;I h=ia?ri(x)-i:i-le(x)zi(h<1)zm
zn 1+aK(cO(h))zi(ia){u.a=i-1;u.b=u.c=i;u.d=i+j;}qv{u.a=i-j-1;u.b=u.c=i-1;u.d=i;}if(fs>=2&&j>1){
if(ia)u.c=u.d-1;qv u.b=u.a+1;}}qv if(fs<8){if(i==n)zm zn i+1+aK(cO(n-i));u.a=i-1;u.d=j;
if(fs<6){if(dM()&1)u.c=u.b zq(i+length()-1,j-1);qv u.b=u.c zv(i,j-length());}qv{
I l=length(),r=(dM()&1)?l:length()zi(l+r>j-i+1)zm u.b=u.a+l;u.c=u.d-r;}}qv{
I k=fI zd zi(!k)zm I v=gO zd[aK(min(k,8+aK(48)))];zn ix[v]zi(i+1==j)zm
zz length()zi(i+1<j){if(dM()&1){u.a=i;u.b=u.c=j-1;u.d zq(n,j+t-1);}qv{u.a zv(0,i-t);u.b=u.c=i;u.d=j-1;}}qv{
u.a=j-1;u.d=i;u.b=u.c=(dM()&1)?min(i-1,j+t-1):max(j,i-t);}}zA}ll hP z5 dF z5 fg zg
J gt[65536];qu el(J qt,J aJ,qf am){if(!(aJ>qt))F;
J dD=am?2.5e8:aa*.65;J e7=am?4e4:aa*.038 ze(I g8 zg zf g8){
J f=(zl-qt)/(aJ-qt)zi(!(f<1.))qi;J T=dD*pow(e7/dD,f)ze(I k zg k<4096 zf k){
cv v zf hP zi(!fF(v,aK(am?8:12))||!v.ok())X zf dF;v.gm()zi(!am&&qm.c+v.dc>B)X;
J ey=am?-J(v.dc):v.dx.g-max(qm.g,1000)*(zD v.dx.e+v.dc*bQ);
if(ey<0&&ey<T*gt[dM()&65535])X;v.apply()zf fg;qN()zi(am&&ah)F;}}}
alignas(64)I W zk zP oldW zk;J ao;qb g2{I lo zP hi zP k0 zP delta zk zk;ll y0 zk zk;qu load(){
for(zt 1;x<=n;x++){I a z5 b zg ll z zR(zh 1;i<=n;i++)if(i!=x){I c=zW o*zc p,d=zc o*zW p;
if(ce zd za||zW r<=zc l){++a;}qv if(!aG zd za&&z3>zW l){delta zd[b++]=c-d;z+=max(0,d-c);}}
k0 zd=a;lo zd zv(a,zc l-1);hi zd zq(a+b,z3-1);sort(delta zd,delta zd+b);y0 zd[a]=z;
for(I t zg t<b;t++)y0 zd[a+t+1]=y0 zd[a+t]+delta zd zx;}}ll h7(I x,I y){
I a zv(lo zd,lo zp-1),b zq(hi zd,hi zp-1)zi(a>b)F 1LL<<55;qk(a<b){zz(a+b)/2;
if(delta zd[t-k0 zd]+delta zp[t+1-k0 zp]<0)a=t+1;qv b=t;}
I d=aG z1||z3<=zN l?0:max(0,zc o*zN p-zN o*zc p);F max<ll>(d,y0 zd[a]+y0 zp[a+1]-d);}}
I wk zk zk;qu hm(){ao zv(qm.g,1);I u zV,v zV;static qf good zk zk;
for zQ for(I t zg t<fI zd zf t)good zd[gO zd zx]=ql;
for(I x zg x zb x)for(I y zg y zb y)W z1=E z1.g-lround(zD ao*E z1.e);g2::load zs
for(zt 1;x<=n;x++)for(zL<fI zd;j++){I y=gO zd zj;
wk z1=lround(min(aa*.47,g2::h7(x,y)*(ao*bQ*.22)));W z1-=wk z1;}for(I it zg it<3 zf it){
for zQ{I a zP t zR(I y=1;y zb y)if(good z1)a[t++]=W z1-v zp;
if(t){I h zq(3,(t-1)/5);qB(a,a+h,a+t,greater<I>());u zd=a[h];}}for(I y=1;y zb y){I a zP t zg
for zQ if(good z1)a[t++]=W z1-u zd;
if(t){I h zq(3,(t-1)/5);qB(a,a+h,a+t,greater<I>());v zp=a[h];}}}u zF=-accumulate(v+1,v+n+1,0)/n;
v zF=-accumulate(u+1,u+n+1,0)/n ze(I x zg x zb x)for(I y zg y zb y)W z1-=u zd+v zp-wk z1;}
alignas(64)float cr[8192];qg J jitter(){uint32_t u=dM(),j=u&4095 zi(j==4095)j=4096+((u>>12)&4095);
F cr zj;}long long ew,dR,imps,aA;I dP[11]zP fu=760,e6=97,ih=1;
#define Ck(a) oldW[p[a]]
qu eJ(){for(I h zg h<=10 zf h)for zQ dP[h]zd=h==10?n:min(n,2+I(fu*(.22+h*.17)/x));}
I dt=1,fh=645,aF z5 en=5;J eo=.16,gc=.395;ll em z5 ep z5 er zg
qj Arm{I floor zP qo zP gN zP ok zk;}fi,gd;qb bP{I cG=7,qF=99,capacity=3;
J bG=.85,cF=.10,dg=0.,a6=.95;ll eA,eU,il,h8,fA;qj gY{
I qe z5 x[3],y[3];I cf(zn 0)Z{F j>=qe?-1:ix[x zj];}
I dd(zn 0)Z{F j>=qe?0:max(0,-W[x zj][y zj]);}J gy()Z{
qd v=[&](zo){F qT(dd(i)-cF*aa,0.,a6*aa);};F bG*v(0);}
qf apply(Z cv&q,I&p){I*a=zu;I r[7],m z5 qH=-1;qd key=[&](I j){F oldW[a zj];};
for(zK<qe zO){I z=ix[x za]zi(a[z+1]==y za){++il;r[m++]=z zi(qH<0)qH=z;}qv++h8;}
qf aC=qH>=0&&key(qH)+dg*aa<min(0,key(p))zi(aC){++eU;p=qH;}
r[m++]=q.a;r[m++]=q.d;r[m++]=q.a+q.d-q.b zi(q.b!=q.c)r[m++]=q.a+q.d-q.c;qe zR(zK<m zO){
I z=r za,v=key(z)zi(z==p||v>=-cF*aa)X;zn qe zi(j==capacity&&oldW[x[j-1]]<=v)X;
if(j==capacity)--j;qv++qe;qk(j&&oldW[x[j-1]]>v){x zj=x[j-1];y zj=y[j-1];--j;}x zj=a[z];y zj=a[z+1]zf eA;
}F aC;}};}qb ab{qw I S=1<<23;I a7,hA[2]={51,51},bm[2];
J gG[2]={.30,.08};qg I code(I x){F(S/2-x)>>23;}qg I iL(zo){F i!=a7;}
qg I hp(I&a,I&b,I&c,I&d,I m){I r=code(m),ay=iL(r)zi(!bm[ay])F-1;
if(m==a)a+=r*S;qv if(m==b)b+=r*S;qv if(m==c)c+=r*S;qv d+=r*S;F ay;}qj gV{I*where,qy;};
qj gS{gV a[512];I used zg qu cS(I&x,I d){a[used++]={&x,x};x+=d;}qu hS(I b=0){
qk(used>b){qd[p,v]=a[--used];*p=v;}}qu dk(I&x){if(x<-S/2){I r=code(x),k=iL(r);
cS(x,r*S);cS(bm zw,-1);}}};}qj ek{I f[3],g[3],gw;J bp=0.,bo=0.,dH,az;qf as;
qu bt(Z bP::gY&wait,qf iI,I k=0){
gw=wait.qe ze(zK<3 zO){f za=wait.cf(i);g za zq(250000,wait.dd(i));}
as=(bP::cG&2)&&(bP::qF<0?gw||k<-1-bP::qF:k<bP::qF);bo=iI?bP::bG:0.;
dH=bP::cF*aa;az=bP::a6*aa;
bp=beta*max(g zF+bo*qT(g[1]-dH,0.,az),bo*az)+.01;}
qg J c5(I a,I b,I c,I d,I x,I y,I z,zz 0){I qH[2]={},s zR(zK<gw&&s<2 zO){
I h=f za zi(h!=a&&h!=b&&h!=c&&h!=d)qH[s++]=g za;}zn min(x,y),k zq(z,t),l zv(j,k),m zq(max(x,y),max(z,t));
I ei=qT(-min(j,k),0,250000),iI=qT(-min(l,m),0,250000);I p zv({iI,min(qH zF,ei),qH[1]});
F beta*(max(0,qH zF-ei)+bo*qT(p-dH,0.,az));}I ad;J beta,ee,dA;
J an,qK;cv qM,bf;I qo,aE;qg qu fV(J h,I a,I b,I c,I d,I nx){
if(h>an){qK=an;bf=qM;aE=qo;an=h;qM.a=a;qM.b=b;qM.c=c;qM.d=d;qo=nx;}qv{
qK=h;bf.a=a;bf.b=b;bf.c=c;bf.d=d;aE=nx;}}
template<qf reverse>qg qu a5(I a,I b,I d){++aA;I*p=zu;
zt W[p[a]][p[b+1]],y=W[p[b]][p[d+1]],z=W[p[d]][p[a+1]];I qI zq(x,min(y,z)),aD=-1 zi(qI<-zG S/2){
I iJ zg aD=zG hp(x,y,z,iJ,qI);qI zq(x,min(y,z))zi(aD<0||qI<-zG S/2)F;}
ll dc=ll(po[d]-po[b])*(pp[b]-pp[a])-ll(po[b]-po[a])*(pp[d]-pp[b])zi(qm.c+dc>B)F;
J h=x+y+z-Ck(a)-Ck(b)-Ck(d)-beta*max(-250000,min(0,qI))-dA*dc+ee*jitter zs
if(aD>=0)h-=zG gG[aD]*aa zi(as&&h>qK-bp)h+=c5(a,b,b,d,x,y,z);
if(h>qK)fV(h,a,b,b,d,qI==x?a:qI==y?d:a+d-b);}template<qf reverse>qg qu ez(zo,I j){
++aA;I*p=zu;zt W[p zI][p zj],y=W[p zj][p[i+1]];I z=W[p[j-1]][p za],t=W[p za][p[j+1]];
I qI zq(min(x,y),min(z,t)),aD=-1 zi(qI<-zG S/2){aD=zG hp(x,y,z,t,qI);
qI zq(min(x,y),min(z,t))zi(aD<0||qI<-zG S/2)F;}
ll dc=ll(po zj-po za)*(pp za-pp zI)-ll(po za-po zI)*(pp zj-pp za)
+ll(po zj-po[j-1])*(pp[j-1]-pp za)-ll(po[j-1]-po za)*(pp zj-pp[j-1])zi(qm.c+dc>B)F;
J h=x+y+z+t-Ck(i-1)-Ck(i)-Ck(j-1)-Ck(j)-beta*max(-250000,min(0,qI))-dA*dc+ee*jitter zs
if(aD>=0)h-=zG gG[aD]*aa zi(as&&h>qK-bp)h+=c5(i-1,i,j-1,j,x,y,z,t);
if(h>qK)fV(h,i-1,i,j-1,j,qI==x?i-1:qI==y?i:qI==z?j-1:j);}
template<I bF>qg I fR(Arm&f,Z I*au,I hM){
Z zt bF>0?ad:n-ad,qA=n-x;I*p=zu;I hC zP et zP ct zP in zk;I f2=n,gq=n,gN=n;
for(zz 1;t<=qA zf t){zh x+t,j=bF>0?i:n+1-i;I a=bF>0?i:n-i,b=ad;
I iD=bF>0?W[p[b]][p[a+1]]:W[p[a]][p[b+1]];I bi=bF>0?W[p[a]][p[b+1]]:W[p[b]][p[a+1]];
f.ok zx=iD-(oldW[p[a]]/2)>=hM;in zx=bi-(oldW[p[a]]/2)>=hM;I left=bF>0?sl zj:sr zj,right=bF>0?sr zj:sl zj;
hC zx=f2 zq(f2,right);f.floor zx=gq zq(gq,left);I z=left ze(I y:(bF>0?V[p zj].aV:V[p zj].suc)){
I s=(bF>0?ix zp:n+1-ix zp)-x zi(s>0)z zq(z,s-1);qv if(bF<0)gN zq(gN,-s);}et zx=z;
if(bF<0)f.gN zx zq(gN,gq);}I bA z5 hL=qA+1,qo=qA+1,qe zg I b4 zk ze(zz qA;t>=1;--t){
f.qo zx=qo zi(f.ok zx)qo=t;b4 zx=hL zi(in zx)hL=t;}f.qo zF=qo ze(zz qA-1;t>=1;--t){
if(et[t+1]<t)ct[bA++]=t+1;qk(bA&&et[ct[bA-1]]>=t)--bA;
I qn zq(t+min(hC zx,au zx),bA?ct[bA-1]-1:qA);qe+=qn-t zi(f.ok zx){
if(bF>0)for(I u=t+1;u<=qn zf u)a5<Y>(ad,ad+t,ad+u);
qv for(I u=t+1;u<=qn zf u)a5<ql>(ad-u,ad-t,ad);}qv{
if(bF>0)for(I u=b4 zx;u<=qn;u=b4 zC)a5<Y>(ad,ad+t,ad+u);
qv for(I u=b4 zx;u<=qn;u=b4 zC)a5<ql>(ad-u,ad-t,ad);}}F qe;}
qg qu eD(Z I*au){I hM=I(-aa*(eo+e8()*(gc-eo)));
++em;ll qy=aA;I qe=fR<1>(fi,au,hM);qe+=fR<-1>(gd,au,hM);I az=n-ad;
for(zz 1;t<=ad zf t){az zq(az,gd.gN zx);qk(az&&fi.floor[az]<t)--az zi(!az)qi;
I qn zq(au zx,az);qe+=qn zi(gd.ok zx){for(I u=1;u<=qn zf u)a5<Y>(ad-t,ad,ad+u);}
qv for(I u=fi.qo zF;u<=qn;u=fi.qo zC)a5<Y>(ad-t,ad,ad+u);}
aF=(aF*15+qe)/16;ep+=aA-qy;er+=qe;}qu scan(){qK=an=-1e100;
Z I*au=dP[aK(1000)<ih?10:aK(10)];Z zt ad;I*p=zu zi(aK(100)<e6){
for(zh max(1,x);i<=min(x+1,n)zO){I l=le(p za),r=ri(p za)ze(zn l;j<=r zX){
if(j<i-1){if(ri(p zj)<i)X;ez<ql>(j,i);}if(j>i+1){if(le(p zj)>i)X;ez<Y>(i,j);}}}}
if(dt==2||(dt&&aF>=fh&&aK(100)>=en)){eD(au);F;}ll cj=aA;I az=n;
for(I b=x+1;b<n zf b){az zq(az,sr[b])zi(!az)qi;I qn zq(b+min(az,au[b-x]),n);
if(le(p[b+1])>x+1)X;a5<Y>(x,b,b+1)ze(I d=b+2;d<=qn zf d){if(sl[d]<b-x)qi;qf bad=Y;
for(I j:V[p[d]].aV)if(ix zj>x&&ix zj<=b){bad=ql;qi;}if(bad)qi;a5<Y>(x,b,d);}}az=n;
for(I b=x-1;b>0;--b){az zq(az,sl[b+1])zi(!az)qi;I beg zv(b-min(az,au[x-b]),0)zi(ri(p[b])<x)X;
a5<ql>(b-1,b,x)ze(I a=b-2;a>=beg;--a){if(sr[a+1]<x-b)qi;qf bad=Y;
for(I j:V[p[a+1]].suc)if(ix zj>b&&ix zj<=x){bad=ql;qi;}if(bad)qi;a5<ql>(a,b,x);}}az=n;
for(I a=x-1;a>=0;--a){az zq(az,sr[a+1])ze(I j:V[p[a+1]].suc)if(ix zj>x)az zq(az,ix zj-x-1)zi(!az)qi;
I qn zq(n,x+min(az,au[x-a]))ze(I d=x+1;d<=qn zf d){if(sl[d]<x-a)qi;a5<Y>(a,x,d);}}
aF=(15*aF+I(aA-cj))/16;}};I cd=36,d9=9,c0=6;
ll dZ z5 dY z5 da zg I bk=3,dm=100;ll hD,hB,gB,rok;
template<I D>qf bn(ek&f,Z cv*aB=nullptr){Z zt D>0?f.ad:n-f.ad;I*p=zu;
qd ay=[](zo){F D>0?i:n+1-i;};qd node=[&](zo){F p[ay(i)];};
qd ao=[&](zo,I j){F D>0?W[p za][p[j+1]]:W[p[n-j]][p[n-i+1]];};
qd rm=[](zo){F D>0?sr za:sl[n+1-i];};qd lm=[](zo){F D>0?sl za:sr[n+1-i];};
qj gT{I a,c,v,w;J key;};gT br[10];I qe zg qd bA=[&](I a,I c){if(!rm(a+1))F;
if(D>0?le(p[c+1])>a+1:ri(p[n-c])<n-a)F;I v=ao(a,c),w=ao(c,a)zi(aB){I qI zq(v,w);
if(qI>=-zG S/2||zG code(qI)!=zG a7||!zG bm zF)F;
qI==v?v+=zG a7*zG S:w+=zG a7*zG S zi(min(v,w)<-zG S/2)F;
br[qe++]={a,c,v,w,0.};F;}if(min(v,w)<-zG S/2)F;
J key=v+w-ao(a,a)-ao(c,c)-f.beta*min(0,min(v,w))*.83+f.ee*jitter zs
if(qe==c0&&key<=br[qe-1].key)F;I dC=qe<c0?qe++:qe-1;
qk(dC&&br[dC-1].key<key){br[dC]=br[dC-1];--dC;}br[dC]={a,c,v,w,key};}zi(aB){++hD;
I h[]={aB->a,aB->a+aB->d-aB->b,aB->d}ze(zL<3 zX)for(I k=j+1;k<3 zf k){
I a=D>0?h zj:n-h zw,c=D>0?h zw:n-h zj zi((bk==3||x==a||x==c)&&c>=a+2&&c<n)bA(a,c);}}qv if(x<n){
for(I c=x+2;c<n zf c)bA(x,c)ze(I a zg a<x-1 zf a)bA(a,x);}I ml zP mr zk;qf gK=Y ze(I u zg u<qe zf u){
++dY;qd[a,c,v,w,ignore]=br zC;I iq=c-a,gI=a,hi=c ze(I d=c+1;d<=min(n,c+cd)zf d){
if(lm(d)<iq)qi;qf bad=Y zi(d>c+1)for(I y:(D>0?V[node(d)].aV:V[node(d)].suc)){
zz ay(ix zp)zi(t>a&&t<=c){bad=ql;qi;}}if(bad)qi;hi=d;}if(hi==c)X;ml[c]=mr[c]=n;
for(zh c-1;i>a;--i){ml za zq(ml[i+1],lm(i+1));mr za zq(mr[i+1],rm(i+1));}I df=n;
I ox=D>0?po[c]-po[a]:po[n-a]-po[n-c];I px=D>0?pp[c]-pp[a]:pp[n-a]-pp[n-c];
for(I b=a+1;b<=min(c-1,a+cd)zf b){df zq(df,rm(b))zi(!df)qi;
for(I y:(D>0?V[node(b)].suc:V[node(b)].aV)){zz ay(ix zp)zi(t<=c)gI zv(gI,t);}if(gI>b)X;
I qn zq({hi,b+df,b+iq+mr[b]})ze(I d zv(c+1,b+iq-ml[b]);d<=qn zf d){if(b==a+1&&d==c+1)X;
++da;gB+=aB!=nullptr;I oy=D>0?po[d]-po[b]:po[n-b]-po[n-d];I py=D>0?pp[d]-pp[b]:pp[n-b]-pp[n-d];
ll dc=D*(ll(px)*oy-ll(ox)*py)zi(qm.c+dc>B)X;I m=ao(b,d),t=ao(d,b);
I qI zq(min(v,w),min(m,t))zi(qI<-zG S/2)X;
J z=v+w+m+t-ao(a,a)-ao(b,b)-ao(c,c)-ao(d,d)-f.dA*dc-f.beta*max(-250000,min(qI,0))+f.ee*jitter zs
if(aB){++rok;z-=zG gG zF*aa;}
if(f.as&&z>f.an-f.bp)z+=D>0?f.c5(a,b,c,d,v,w,m,t):f.c5(n-d,n-c,n-b,n-a,v,w,m,t)zi(z>f.an){
f.bf=f.qM;f.aE=f.qo;f.qK=f.an;f.an=z;gK=ql;
if(D>0){f.qM.a=a;f.qM.b=b;f.qM.c=c;f.qM.d=d;}qv{f.qM.a=n-d;f.qM.b=n-c;f.qM.c=n-b;f.qM.d=n-a;}
I where=qI==v?a:qI==w?a+d-b:qI==m?d:a+d-c;f.qo=D>0?where:n-where;}}}}if(aB&&gK)++hB;F gK;}
qb bU{J out zP in zP err zg ll fC z5 eb zg qj h1{I x,y,w;J qh;};
h1 eO[128];I qe z5 he=2100,qA zg I eT zk zP iM=1;J hX=.039,bE=.1,dd=.25,fY=.03;
qu init(){for(zK zb i)qL(eT za,W za,qE W za);}qu sample(I k,J qh){
zt zu zw,y=zu[k+1];eO[qe++]={x,y,eT z1,qh};}qu cA(qf ef){
J bg=eO[qe-1].qh ze(zh qe-1;i>=0;--i){qd[x,y,w,qh]=eO za zi(i+1<qe||!ef){
J gap=(bg-qh)*ao;J cQ=(-w+out zd+in zp)zi(cQ>bE*aa){
J e=qT(gap-cQ,-aa,aa)zf fC;err+=abs(e);
out zd=qT((1.-hX*fY)*out zd+hX*e,-dd*aa,dd*aa);
in zp=qT((1.-hX*fY)*in zp+hX*e,-dd*aa,dd*aa);}}bg zv(bg,qh);}qe zg}
qu sync(){if(dR-qA<he)F zf eb;qA=dR;
I x zP y zk ze(zK zb i)x za=I(out za),y za=I(in za);
for(zK zb i)for(zL zb j)W zT=eT zT-x za-y zj;
I*p=zu ze(zK zb i)oldW[p za]=W[p za][p[i+1]];}}qb c4{
qw I f6=4096,gZ=f6*4,f8=8192;qO U=uint64_t;qj bB{U a[8]{};
qu set(zo){a[i>>6]|=U(1)<<(i&63);}qu gl(zo){a[i>>6]&=~(U(1)<<(i&63));}
qf b5(zo)Z{F(a[i>>6]>>(i&63))&1;}qf aN(Z bB&b)Z{
U v zR(zL<8 zX)v|=a zj&b.a zj;F v!=0;}};qj aR{bB al,aL;U aV[16],qJ;I d,bi,gb;
qf c6;};qj bK{ll dc;J val;float qC;I qH,hk,k,qo;};aR GA[f6],GB[f6];
bK b7[gZ],aH[f6];I dG zk[f6],ay[f8],bb,aY;bB ba zP qD zP ic zP bY zk;
I fE zk zP cnt zk;U bN zP op zP table[64][256];
J w zk zP g7 zP cE,gh,gr=-1.25,eH=-.22,gamma=-.11,hz=-.016;qf dL;
I bl=7,eY zg J aZ z5 fq=89;J used=0.,io=.862;
I ci=640,b8=120,au=12,eS=1;qg I rk(I x){F dL&&x?n+1-x:x;}
ll gH z5 gs z5 hF z5 fG z5 d4 z5 gJ zg J cK,bh;aq aO;
I gL zP fX zP hy zP fD zk;qf c2=Y;J cb=.285,shift=0.,gf zk;qu aE(){shift=0.;
for zM{zt aO.a[rk(t)],k=rk(ix zd);gL zx=k;fX zw=t;hy zw=gL[t-1];fD[gL[t-1]]=k;}
fD[gL[n]]zR(zK zb i){J v zv(cE,w za[fD za]);gf za=v;shift+=cb*(v-g7 za);}}
qg J db(I k,Z bB&r){zt fD zw;J a=k==n||r.b5(k+1)?g7 zw:cE;
J b=!x||r.b5(x)?gf zw:cE;F a+cb*(b-a);}qg I fO(Z aR&z,I t,I k){
F z.gb+z.al.b5(gL zx)-(fX zw<=t);}qu bt(){I*p=zu;
aR&bv=GA zF;bv={};bv.c6=ql;bv.bi zg aH zF={0,0.,0.f,0,0,0,-1};aY=1;
J q=zD max(qm.g,1);gh zv(qm.g,1)*bQ;cE=0.;U x=1399123439 ze(zK zb i){
qD za={};ic za={};ba za={};bY za={};cnt za zg I u=p[rk(i)];
op za=dL?(U(V zC.o)<<32)+V zC.p:(U(V zC.p)<<32)+V zC.o;x^=x<<13;x^=x>>7;x^=x<<17;bN za=x ze(zL zb j){
I v=p[rk(j)];I r=dL?E[v]zC.e:E zC[v].e;w zT=(dL?W[v]zC:W zC[v])+lround(zD ao*r)-q*r;
if(w zT>=aa*gr||j==i+1)bY za.set(j);}g7 za=w za[i==n?0:i+1];cE+=g7 za;}
cE=cE/(n+1)+eH*aa;aE()ze zJ{I u=p[rk(i)];Z ej&h=V zC;
ic[dL?n+1-h.l:h.r].set(i);qD[max(dL?n+1-h.r:h.l,i-b8)].set(i);Z qd&eQ=dL?h.suc:h.aV;
if(eQ zE)bv.aL.set(i)ze(I v:eQ){
zn rk(ix[v])zi(!ba za.b5(j)){ba za.set(j);fE zj[cnt zj++]=i;}}bv.al.set(i);bv.qJ^=bN za;}
aH zF.val=shift-db(0,bv.al)ze(zz 2;t zb t)for(I q zg q<8 zf q)qD zx.a[q]|=qD[t-1].a[q];
U be zR zU{if(!(j&31))bv.aV[j/32]=be;be+=op zj;}
for(zL<=n/8 zX)for(I k=1;k<256 zf k){zh j*8+__builtin_ctz(k);table zj zw=table zj[k&(k-1)]+(i<=n?op za:0);}
}qg U qy(Z aR&g,I k){zh k>>5,b=i*4;qr r=qr(g.al.a[k>>6]>>(i%2*32))&((1u<<(k&31))-1);
F g.aV za+table[b][r&255]+table[b+1][(r>>8)&255]+table[b+2][(r>>16)&255]+table[b+3][r>>24];}qb f7{
J cb=.41,az=1.25;float bg zk zk;qu init(){for zJ{
zt zu[rk(i)],r=dL?n+1-zc l:z3;ll ac zR(zz n;t>=i;--t){if(t<r&&!ba[t+1].b5(i)){
ac+=ll(I(op za))*I(op[t+1]>>32)-ll(I(op za>>32))*I(op[t+1]);ac zv(ac,0LL);}qv ac zg
bg zx za=float(cb*min(az*aa,gh*ac));}}}qg J e4(Z aR&g,I t,I first){
if(first>t)F 0.;J q=0. ze(zh first>>6;i<=(t>>6)zO){
U ax=g.al zS zi(i==t>>6)ax&=~U(0)>>(63-(t&63));
qk(ax){q+=bg zx[64*i+qp(ax)];ax&=ax-1;}}F q;}}qg float hQ(){
if(bb<=ci)F-1e30f;
qB(b7,b7+ci,b7+bb,[](Z bK&a,Z bK&b){F a.qC>b.qC;});bb=ci;
F b7[ci].qC;}qf optimize(J qn){J bc=af;bt zs f7::init zs aR*as=GA,*qo=GB;
for zM{if(zY)zm bb zg float c3=-1e30f ze(I g zg g<aY zf g){
if(!(g&255)&&zY)zm aR&z=as[g]zf hF;I f z5 aj zR(zK<8 zO){
U ax=z.al zS zi(!f&&ax)f=i*64+qp(ax);U d=ax&ic zx zS zi(d){
if(aj||(d&(d-1))){aj=-1;qi;}aj=i*64+qp(d);}}if(aj<0)X;
if(t-f>b8){if(aj&&aj!=f)X;aj=f;}J ie=f7::e4(z,t,f);
I d=z.d+z.al.b5(t);qd c5=[&](I k){++gH;I nd=d-(k<=t),bd=fO(z,t,k)zi(min(nd,bd)>au)F;
U a=qy(z,k);ll ey=ll(I(op zw))*I(a>>32)-ll(I(a))*I(op zw>>32);J val=-1e100;I iB=-1;
for(I h=z.bi;h>=0;h=aH[h].qo){++gs;J r=aH[h].val+w[aH[h].k]zw zi(r>val)val=r,iB=h;}
val-=gh*ey zi(z.al.b5(k-1))val+=(1.-cb)*(cE-g7[k-1]);
I b=hy zw zi(z.al.b5(b))val+=cb*(cE-gf[b])zi(t==n)val+=w zw zF-db(k,z.al);
J iR=c2?nd+cb*(bd-nd):J(min(nd,bd));
float a3=val+ie-(k<=t?f7::bg zx zw:0.f)+aa*iR*(gamma+hz*iR);
if(eS&&((k==t&&z.c6)||(k==gL zx&&!z.gb)))a3=1e30f zi(a3<c3)F;
b7[bb++]={aH[iB].dc+ey,val,a3,iB,g,k,nd}zi(bb==gZ)c3=hQ zs}zi(aj){
if(z.aL.b5(aj)&&qD zx.b5(aj))c5(aj);}qv{for(zK<8 zO){
U ax=z.aL zS&qD zx zS zi(!ax)X zi(gr>-9.){U h6 zg
for(I h=z.bi;h>=0;h=aH[h].qo)h6|=bY[aH[h].k]zS zi(i==f/64)h6|=U(1)<<(f&63);ax&=h6;}
qk(ax){I k=i*64+qp(ax);ax&=ax-1;c5(k);}}}}if(!bb)zm hQ zs fG+=bb;
if(t==n)qi;qU(ay,0,qE ay);aY zR(I h zg h<bb zf h){qd u=b7[h];I k=u.k;
dG zx[h]=(u.qH<<9)+k;Z aR&z=as[u.hk];bB r=z.al;r.gl(k);
U qJ=z.qJ^bN zw;I dC=qJ&(f8-1);qk(ay[dC]){qd&bc=qo[ay[dC]-1];
if(bc.qJ==qJ&&!memcmp(&bc.al,&r,qE r))qi;dC=(dC+1)&(f8-1);}if(!ay[dC]){
aR&y=qo[aY];ay[dC]=++aY;y=z;y.qJ=qJ;y.al=r;y.gb=fO(z,t,k);
y.d=u.qo;y.bi=-1;y.c6=!y.d;y.aL.gl(k)ze(zK<cnt zw zO){
I v=fE zw za zi(!r.aN(ba[v]))y.aL.set(v);}for(zh(k>>5)+1;i<=n/32 zO)y.aV za-=op zw;}
aR&y=qo[ay[dC]-1];u.qo=y.bi;y.bi=h;u.val-=db(k,r);aH[h]=u;}swap(as,qo);}
++d4;cK=-1e90;I at=-1;
for(zK<bb zO)if(b7 za.val>cK&&qm.c+b7 za.dc<=B)cK=b7 za.val,at=i zi(at<0)zm
aq cu=qm;cu.a[rk(n)]=zu[rk(b7[at].k)];
for(zh n-1,h=b7[at].qH;i;--i){I z=dG za[h];cu.a[rk(i)]=zu[rk(z&511)];h=z>>9;}cu.qR zs
if(cu.qh()>af+1e-14){++gJ;ac=cu;af=cu.qh zs
bh+=100.*(exp(af)-exp(bc))/(Q+100000*(n-1));}zA}qf b9=Y;qu fj(J ai){
if(!b9&&ai>=.25){aO=ac;b9=ql;}}qu final(J qn){J qs=zl;
if(qs+.004>=qn)F;qm=ac;qG zs aZ=0. zi(!b9)aO=qm ze zJ{zt zu za;
aZ+=min(i-le(x),120)+min(ri(x)-i,120);}aZ*=.5/n zi(aZ>fq)F;
J aJ=qs+(qn-qs)*(aZ>53?.55:.92);J gn=sqrt(480./n)*qT(sqrt((aJ-qs)/.49),.25,1.1);
I qS=qT(I(ci*gn),64,1800),dh zg J d8=0. ze(zK<bl zO){J a=zl,left=aJ-a;
if(left<.004||dh>=3)qi;dL=(i+eY)&1;qm=ac;qG zs c2=i>=3;ci=qS zi(i>=2){
ci=qT(I(qS*(.72+e8()*.93)),64,2048);b8=43+aK(137);gr=-.95-.55*e8 zs
gamma=-.038-.14*e8 zs eH=-.095-.215*e8 zs hz=-.004-.018*e8 zs}if(d8>0){if(left<d8*74)qi;
ci zq(ci,I(min(3000.,left*.82/d8)));}J cS=af zi(!optimize(aJ))qi;J dQ=(zl-a)/ci;
d8=d8?.4*d8+.6*dQ:dQ zi(af>cS+1e-14)dh zg qv++dh;}used+=zl-qs;}}qb g4{
J qh zP gM;J g9(I t){F qT(.83*qh zx,-.65*aa,.65*aa);}
qu iu(I t,J qo){J y zv(0.,qo)-max(0,-W[zu zx][zu[t+1]]);
J a=qT(y,-2.*aa,2.*aa);gM+=.0017*(a-gM);qh zx+=.116*(a-gM-qh zx);}}qb ar{
I cG=1,ft=5;J dg=.09,hf=.35,fK=.14,gD=.69;ll cI,fB,gK,d7;
qj fe{cv a1,qQ;I bj,qS,qe;J aD,gb;qf dT;
qu reverse(zG gS&c8){c8.hS(qS);I a=a1.a,b=a1.b,c=a1.c,d=a1.d;
cv m{a,a+d-c,a+d-b,d,0,{}};m.gm zs m.apply()ze(zo:{a,b,c,d})oldW zZ=W zZ[zu[i+1]];
--bU::qe;}};}I d5=7;J hl=.275,ik=.067,hU=.94;J ij=.47,iF=.59,ed=.024,h8=.32;
J fm=1.,iy=.50,hT=1.012,dX=2.3,dQ=.8;I ib=9,hd=43,fn=40,fJ=3;qb eg{
qw I K=4;I aS zP bE zP aI,di zP target zk zP bD zk;I q,cn[K]zP qq[K];
qf cw(zo){for(I k zg k<bD za zf k){zn target za zw zi(bE zj==aI)X;
if(!aS zj){aS zj=i;zA}}for(I k zg k<bD za zf k){zn target za zw zi(bE zj==aI)X;
bE zj=aI zi(cw(aS zj)){aS zj=i;zA}}zm}qf fM(qf){for zJ{
aS za=di za=bD za zR(zn i+1;j zb j){
zt zu za,y=zu zj zi(aG z1||z3<=zN l)target za[bD za++]=j;}}
for(zh n;i;--i){++aI;cw(i);}q zR zJ if(aS za)di[aS za]=i;qv++q;
if(q>K||q<2)zm q zR zJ if(!aS za){qq[q]zg
for(zn i;j;j=di zj)cn[q][++qq[q]]=zu zj zf q;}zA}}
qb g1{qO fc=qr char;qw J eN=-1e90;qw I az=80000000;
I d[4],x[4]zP ch zP r zP O[4]zP P[4]zP lo[4]zP hi[4]zk;
I fN[4][4]zP qt[4]zP cA[4]zP beg zP L zP H zk;
I iN zk zP bA zk zP aI zk zP eV zP left[4][4]zP right[4][4]zk;qj iK{I r z5 m z5 c zg
unique_ptr<J[]>ev;unique_ptr<I[]>dW;unique_ptr<fc[]>trace;qu reserve(I a,I b,I t){
if(r<a)ev.qG(),ev.qG(new J[r=a])zi(m<b)dW.qG(),dW.qG(new I[m=b]);
if(c<t)trace.qG(),trace.qG(new fc[c=t]);}}du;J a zk zP b zk zP z zk zP w zk zP co;
I gQ,ap,hE,used;qg J fQ(zo,I k,I y){
F co*(ll(O za[d za]-O za zw)*zN p-ll(P za[d za]-P za zw)*zN o);}qu hG(I dK){I id[]={0,1,2,3};
for(zK<eg::q zO)for(zL<i zX)if(eg::qq[id za]>eg::qq[id zj])swap(id za,id zj);
for(zK<4 zO){d za=i<eg::q?eg::qq[id za]:0 ze(I u=1;u<=d za zf u){
I y=x za zC=eg::cn[id za]zC;ch zp=i;r zp=u;O za zC=O za[u-1]+zN o;P za zC=P za[u-1]+zN p;}}
for(zK<4 zO){for(I u=1;u<=d za zf u){I y=x za zC;lo za zC zv(zN l,lo za[u-1]+1);
for(zL<4 zX)fN zT zC=fN zT[u-1]ze(I p:zN aV)fN za[ch[p]]zC zv(fN za[ch[p]]zC,r[p]);}
hi za[d za]=n ze(I u=d za;u;--u)hi za[u-1]zq(V[x za zC].r,hi za zC)-1;}I m zR zJ{
I y=zu za;eV zp=i zi(ch zp)beg[++m]=i;}beg[m+1]=n+1 ze(zn 1;j<4 zX){I k zR(I u zg u<=d zj zf u){
if(u>dK)lo zj zC zv(lo zj zC,eV[x zj[u-dK]])zi(u+dK<d zj)hi zj zC zq(hi zj zC,eV[x zj[u+dK+1]]-1);
qk(k<d zF&&fN zF zj[k+1]<=u)++k;qt zj zC=fN zj zF zC;cA zj zC=k;}}
for(zh 1;i<4 zO)for(zn 1;j<4 zX)if(i!=j){I a z5 b zR(I u zg u<=d za zf u){
qk(a<=d zj&&(hi zj[a]<lo za zC||a<fN zT zC))++a;qk(b<d zj&&lo zj[b+1]<=hi za zC&&fN zj za[b+1]<=u)++b;
left zT zC=a;right zT zC=b;}}I l z5 h zR(zK<=m zO){qk(h<d zF&&lo zF[h+1]-h-1<=i)++h;
qk(l<d zF&&hi zF[l]-l<i)++l;L za zv(l,beg[max(0,i-dK)]-i);H za zq(h,beg[min(m,i+dK)+1]-1-i);}
J g zv(1,qm.g);co=g*bQ;qd am=[&](I u,I v){F E zC[v].g-zD g*E zC[v].e;};
for(I v=1;v zb v){J qS=am(x[ch[v]][r[v]-1],v)ze(I u zg u zb u)w zC[v]=am(u,v)-qS;}
for(I u zg u zb u)for(I k zg k<=d zF zf k){a zC zw=w[x zF zw]zC;b zC zw=w zC[x zF zw];z zC zw=fQ(0,k,u);}}
qO D2[[gnu::vector_size(16)]]=J;qO I2[[gnu::vector_size(16)]]=long long;
qg D2 load(Z J*p){D2 v;qL(&v,p,16);F v;}
qg I2 fz(Z ll*p){I2 v;qL(&v,p,16);F v;}
qg qu store(qu*p,Z qd&v){qL(p,&v,16);}qg D2 mx(D2 x,D2 y){F x>y?x:y;}
J aT(I dK,aq&out,J qn){ap=hE=used=gQ zg if(!eg::fM(Y)||eg::q>4){gQ=2;F eN;}
hG(dK);I K=d zF+1,A=d[1]+1,B=d[2]+1,C=d[3]+1,sz=B*C*K;du.reserve(4*sz,A*B*C,min(az,A*sz));
J*ev=du.ev.get zs I*dW=du.dW.get zs fc*trace=du.trace.get zs qU(aI,-1,qE aI);
I v[4]={},cZ[]={0,0,C,1}ze(I&u=v[1];u<A zf u)
for(I v2=left[1][2]zC;v2<=right[1][2]zC zf v2){v[2]=v2;
for(I v3 zv(left[1][3]zC,left[2][3][v2]),e zq(right[1][3]zC,right[2][3][v2]);v3<=e zf v3){
if(!(hE++&1023)&&zY){gQ=1;F eN;}v[3]=v3;I h=u+v2+v3;I l=L[h],p=H[h],id=v2*C+v3;
for(zh 1;i<4 zO){zn v za;l zv(l,max(qt zT,lo zT-h));p zq(p,min(cA zT,hi zT-h));}
if(l>p)X zi(ap+p-l+1>az){gQ=3;F eN;}dW[u*B*C+id]=ap-l;fc*cl=trace+ap;
ap+=p-l+1;ll gP zk;qU(gP+l,0,(p-l+1)*qE(ll));J*fP=ev+id*K;
I qA[]={0,x[1]zC,x[2][v2],x[3][v3]}ze(zh 1;i<4 zO){J*bR=fP+i*sz zi(!v za){
fill(bR+l,bR+p+1,eN)zi(!h)bR zF zg X;}zn v2-(i==2),k=v3-(i==3);
if(aI zj zw!=u-(i==1)){fill(bR+l,bR+p+1,eN);X;}I ll zv(l,iN zj zw),rr zq(p,bA zj zw);
if(ll>rr){fill(bR+l,bR+p+1,eN);X;}fill(bR+l,bR+ll,eN);fill(bR+rr+1,bR+p+1,eN);I y=qA za;J f zg
for(I c=1;c<i zf c)f+=fQ(c,v[c],y);J d1=i==1?0:w[qA[1]]zp,d2=i==2?0:w[qA[2]]zp,d3=i==3?0:w[qA[3]]zp;
J*fZ=fP-cZ za*K;I k0=ll ze(;k0<rr;k0+=2){I k=k0;
D2 e0=load(fZ+k)+load(a zp+k),e1=load(fZ+sz+k)+d1,e2=load(fZ+2*sz+k)+d2,e3=load(fZ+3*sz+k)+d3;
D2 p0=mx(e0,e1),p1=mx(e2,e3),e=mx(p0,p1);I2 s=p1>p0;I2 t=(s&2)|((s?(e3>e2):(e1>e0))&1);store(bR+k,e+load(z zp+k)+f);
store(gP+k,fz(gP+k)|(t<<(i*2)));}for(I k=k0;k<=rr zf k){
J e0=fZ zw+a zp zw,e1=fZ[sz+k]+d1,e2=fZ[2*sz+k]+d2,e3=fZ[3*sz+k]+d3;J p0 zv(e0,e1),p1 zv(e2,e3);
zz((p1>p0)<<1)|((e3>e2)&(p1>p0))|((e1>e0)&(p1<=p0));bR zw zv(p0,p1)+z zp zw+f;gP zw|=t<<(i*2);}}
fP[l]=h?eN:0.;cl zF=gP[l]ze(I k=l+1;k<=p zf k){
J e0=fP[k-1],e1=fP[sz+k-1]+b[qA[1]]zw,e2=fP[2*sz+k-1]+b[qA[2]]zw,e3=fP[3*sz+k-1]+b[qA[3]]zw;
J p0 zv(e0,e1),p1 zv(e2,e3);cl[k-l]=gP zw|((p1>p0)<<1)|((e3>e2)&(p1>p0))|((e1>e0)&(p1<=p0));
fP zw zv(p0,p1);}++used;aI[v2][v3]=u;iN[v2][v3]=l;bA[v2][v3]=p;}}J ac=eN;I h=-1;
for(zK<4 zO)if(ev[(i+1)*sz-1]>ac)ac=ev[(i+1)*sz-1],h=i zi(h<0){gQ=4;F eN;}
for(zK<4 zO)v za=d za;out=qm ze(zz n;t;--t){I where=dW[(v[1]*B+v[2])*C+v[3]]+v zF;
#line 473 "CollinearSwitch-short.cpp"
int prev=(trace[where]>>(2*h))&3;assert(v[h]>0);out.a[t]=x[h][v[h]--];h=prev;}out.assess();
J g zv(1,qm.g),iw=out.g-qm.g-co*(out.c-qm.c)-g*zD(out.e-qm.e);F iw;}}qb g1{
I b8=8,dj,gJ,all;J hJ,dN;qf hI(){I ct[4],c zR zJ{
zt ac zS,j zR(;j<c zX){I z=ct zj zi(aG[z]zd||V[z].r<=zc l)qi;}if(j==c){if(c==4)zm
ct[c++]=x;}}zA}qu eX(J qn){J qt=zl zi(qt+.01>=qn||!hI())F;qm=ac;
if(!eg::fM(Y))F;I ap=1 ze(zK<eg::q zO)ap*=eg::qq za+1;
I dK=ap<(qn-qt)*25.e6?n:min(n,b8);I dh zR(zK<20&&dh<2&&zl+.005<qn zO){aq out;
J bh=aT(dK,out,qn-.003)zi(gQ)qi zf dj;all+=dK==n;
if(bh>1.e-8&&out.c<=B&&out.qh()>af+1.e-13){J bc=af;qm=out;qN()zf gJ;dh zg
dN+=100.*(exp(af)-exp(bc))/(Q+100000.*(n-1));}qv{if(dK==n)qi;dK zq(n,dK*2)zf dh;}}
hJ=zl-qt;}}qb bI{
qO Bits=bitset<N>;
J qh(ll c,I g,I r){F(g==0&&n>1?-60.:log((J)max(1,g)))-c*bQ-zD r;}
qf e9(aq&p){
Bits used;
for zJ{zt p zS zi(x<1||x>n||used zd||zc l>i||z3<i||(ce zd&~used).any())zm used.set(x);}
F p.c<=B;
}
}
qb bV{
qw I M=10,T=1<<M;
qj h2{I a,b,o,p,qt,l,r;};
qj bO{ll c;I g,r,cj;};
qj g5{I cj,v;};
qj gU{
I m z5 L[M],R[M],ba[M],c1[M];h2 q[M];a9 bh[M][M];
ll aX,aM[M][M];I cW,cX,ig[M+1];
ll O[T],P[T],b3[T],g6;
I bS[M],qx[M+1];
};
I gC,eE,fp,hN,cz,gK,hb;J aD,eP;
qf hH(gU&d,Z aq&a,Z z4&aP,I qF){
Z I m=d.m=aP zr zi(m<2||m>M)zm
I a2 zP qC zP eR zV,dJ zV;fill(a2,a2+N,-1);
for(zK<m zO){
zz aP za zi(t<1||t+qF-1>n||(i&&aP zI+qF>t))zm
zt a.a zx,y=a.a[t+qF-1];a2 zd=a2 zp=i;
d.q za={x,y,zc o+(qF>1?zN o:0),zc p+(qF>1?zN p:0),t,max(zc l,zN l-qF+1),min(z3,zN r-qF+1)};
d.c1 za=i&&aP zI+qF==t;
}
for zU{I z=a.a zj;qC[z]=j;qf fixed=a2[z]<0;
eR zj=eR[j-1]+(fixed?V[z].o:0);dJ zj=dJ[j-1]+(fixed?V[z].p:0);
}
d.aX=a.c;d.cW=a.g;d.cX=a.e;d.g6 zg
for(I x zg x<m zf x){
qd&u=d.q zd;I l=u.l,r=u.r,iU zg
for(I z=1;z zb z)if(a2[z]<0){
if(ce[u.a][z]||ce[u.b][z])l zv(l,qC[z]+1);
if(aG[u.a][z]||aG[u.b][z])r zq(r,qC[z]-qF);
}qv if(a2[z]!=x&&(ce[u.a][z]||ce[u.b][z]))iU|=1<<a2[z];
d.ba zd=iU;d.L zd=l;d.R zd=r;d.g6+=u.p;
for(I k zg k<m zf k){
Z zz aP zw;d.aM zw zd=ll(eR[t-1])*u.p+ll(dJ[n]-dJ[t+qF-1])*u.o;
d.bh zw zd={0,0};
if(!d.c1 zw)d.bh zw zd=d.bh zw zd+E[a.a[t-1]][u.a];
if(k+1==m||!d.c1[k+1])d.bh zw zd=d.bh zw zd+E[u.b][a.a[t+qF]];
if(l<=t&&t<=r)d.bS zw|=1<<x;
}
d.aX-=d.aM zd zd;d.cW-=d.bh zd zd.g;d.cX-=d.bh zd zd.e;
if(d.c1 zd){qd e=E[d.q[x-1].b][u.a];d.cW-=e.g;d.cX-=e.e;}
for(I y zg y<x zf y)d.aX-=ll(d.q zp.o)*u.p;
}
d.O zF=d.P zF=d.b3 zF zg Z I f4=(1<<m)-1;
for(I qx=1;qx<=f4 zf qx){
zt __builtin_ctz((qr)qx),k=qx^(1<<x);qd&u=d.q zd;
d.O[qx]=d.O zw+u.o;d.P[qx]=d.P zw+u.p;d.b3[qx]=d.b3 zw;
for(I v=k;v;v&=v-1){Z qd&y=d.q[__builtin_ctz((qr)v)];d.b3[qx]+=min(ll(u.o)*y.p,ll(y.o)*u.p);}
}
F d.aX>=0&&d.cW>=0&&d.cX>=0;
}
qf cp(Z bO&a,Z bO&b){F a.c<=b.c&&a.g>=b.g&&a.r<=b.r;}
qf c5(zH bO>&v,bO a,I az){
for(Z qd&b:v)if(cp(b,a)){++cz;zm}
size_t n zR(Z qd&b:v)if(!cp(a,b))v[n++]=b;v.resize(n);
if(az>0&&n>=size_t(az)){
qd key=[](Z bO&q)->J{F.000015*q.g-zD q.r-q.c*bQ;};
qd it=min_element(v zy v zB[&](qd x,qd y){F key(x)<key(y);});
if(key(*it)>=key(a)){++hb;zm}*it=v.back zs v.pop_back()zf hb;
}
zA
}
qf aT(aq&out,Z aq&a,Z z4&aP,J qn,I az,I qF=2){
Z J qt=zl zi(qn-qt<.003)zm
gU d{}zi(!hH(d,a,aP,qF))F Y zf gC;
Z I m=d.m,f4=(1<<m)-1;zH zH bO>>h((1<<m)*m);
zH g5>aU{{0,-1}};aU.reserve(4096);
J qS=a.qh(),ac=qS;I bC zg bO cx{};
qd push=[&](I qx,I x,bO q){
if(qx==f4){J cs=bI::qh(q.c,q.g,q.r)zi(cs<=ac+1.e-13)F;
ac=cs;bC=aU zr;aU.qc({q.cj,x});cx=q;
}qv{
qd&hc=h[qx*m+x]zi(!c5(hc,q,az))F;
aU.qc({q.cj,x});q.cj=I(aU zr)-1;hc.qc(q);
}
};
ll cR[M][M+1]={};
for(zL<m zX){
cR zj[m]=1LL<<55 ze(I k=m-1;k>=0;--k)cR zj zw=(d.bS zw&(1<<j))?min(d.aM zw zj,cR zj[k+1]):cR zj[k+1];
}
qd eC=[&](I qx,I k,I y,I x,I rem,bO v){
qd e=d.bh zw zd zi(k&&d.c1 zw)e=e+E[d.q zp.b][d.q zd.a];
v.c+=d.aM zw zd+d.O[qx]*d.q zd.p;v.g+=e.g;v.r+=e.e;
ll lower=d.b3[rem]+(d.O[qx]+d.q zd.o)*d.P[rem];
for(I d0=rem;d0;d0&=d0-1){lower+=cR[__builtin_ctz((qr)d0)][k+1]zi(v.c+lower>B)F;}
if(v.c+lower<=B){++hN;push(f4^rem,x,v);}
};
for(I x zg x<m zf x)if((d.bS zF&(1<<x))&&!d.ba zd)eC(0,0,0,x,f4^(1<<x),{d.aX,d.cW,d.cX,0});
qf fa=ql;
for(I qx=1;qx<f4 zf qx){
if(zY||aU zr>195000){fa=Y;qi;}
I left=d.bS[__builtin_popcount((qr)qx)]&~qx,k=__builtin_popcount((qr)qx)zi(!left)X;
++fp;
for(zh left;i;i&=i-1){
zt __builtin_ctz((qr)i)zi(d.ba zd&~qx)X;
Z I rem=f4^(qx|(1<<x));
for(I b=qx;b;b&=b-1){
I y=__builtin_ctz((qr)b);
for(qd v:h[qx*m+y])eC(qx,k,y,x,rem,v);
}
}
}
eE+=fa;aD+=zl-qt;
if(!bC)zm
out=a;
for(zh m-1;i>=0;--i){if(!bC)zm Z qd z=aU[bC];Z qd q=d.q[z.v];out.a[aP za]=q.a zi(qF>1)out.a[aP za+1]=q.b;bC=z.cj;}
out.qR()zi(bC||out.c!=cx.c||out.g!=cx.g||out.e!=cx.r||!bI::e9(out))zm
++gK;eP zv(eP,ac-qS);zA
}
}
qb dV{
qw I f9=11;
qj gR{I to;float av;};
qj f5{I n;I a[9];J v;};
qj dr{z4 at;J av;};
I ha,ea,eB,gk,fv,hO,ff;J aD,eP;
J qh(J G,ll fQ,Z a9&e){F e.g-G*(bQ*fQ+zD e.e);}
zH dr>c9(Z aq&a,I b2,J aJ){
Z J G zv(1,a.g),ii=b2==0?.88:b2==1?.23:1.41;
I P zV,O zV;
for(I k=1;k zb k){zt a.a zw;P zw=P[k-1]+zc p;O zw=O[k-1]+zc o;}
zH pair<float,I>>qP;
array<zH gR>,N>ds;
qd bn=[&](zo,I j){
Z zt a zS,y=a.a zj;ll o=O[j-1],p=P[n]-P zj;
if(i<j)o-=zc o;qv p-=zc p;
ll ga=ll(O zI)*zc p+ll(P[n]-P za)*zc o;
F o*zc p+p*zc o-ga;
};
for zJ{
if(!(i&7)&&zl>=aJ)qi;
Z zt a zS;Z qd bc=E[a.a zI]zd+E zd[a.a[i+1]];
zH gR>v;
for(zn zc l;j<=z3 zX)if(abs(i-j)>1){
Z I l=a.a[j-1],r=a.a[j+1],y=a.a zj;
Z qf a0=l&&aG zd[l],b0=r&&ce zd[r];
if((a0&&V[l].l==V[l].r)||(b0&&V[r].l==V[r].r))X;
Z qd e=E[l]zd+E zd[r]-bc;
J av=qh(G,bn(i,j),e)+(1-ii)*G*bQ*bn(i,j)-14500.*(a0+b0);
av+=b2==1?45.*min(70,abs(i-j)):20.*min(25,abs(i-j));
if(av>-45000.)v.qc({j,float(av)});
}
qd bX=[](qd a,qd b){F a.av>b.av;};
if(v zr>f9){qB(v zy v.qs()+f9,v zB bX);v.resize(f9);}
if(!v zE){sort(v zy v zB bX);qP.emplace_back(-v zF.av,i);ds za=qM(v);}
}
I eG zq(27,I(qP zr))zi(I(qP zr)>eG)qB(qP zy qP.qs()+eG,qP.qn());qP.resize(eG);sort(qP zy qP.qn());
zH dr>out,bc;
qd c5=[&](Z f5&b,J cs){
z4 at(b.a,b.a+b.n);sort(at zy at.qn());cs+=480.*b.n;
for(qd&u:bc)if(u.at==at){u.av zv(u.av,cs);F;}
bc.qc({qM(at),cs});
};
qd cmp=[](qd a,qd b){F a.v>b.v;};
for(qd[_,u]:qP)if(zl<aJ){
zH f5>a7{{1,{u},0.}},qo;float iz=-95000.f;
for(I d=1;d<=7&&!a7 zE&&zl<aJ zf d){
qo.clear zs
for(Z qd&b:a7)for(qd[j,av]:ds[b.a[d-1]]){
if(j==u&&d>=3){++gk;c5(b,b.v+av);X;}
if(d>=7||find(b.a,b.a+d,j)!=b.a+d||b.v+av<iz)X;
f5 v=b;v.a[d]=j;v.n=d+1;v.v+=av;qo.qc(v)zf eB;
}
if(qo zr>11){qB(qo zy qo.qs()+11,qo zB cmp);qo.resize(11);}
a7.swap(qo);
}
}
qd qC=[](Z qd&a,Z qd&b){F a.av>b.av;};
sort(bc zy bc zB qC);Z I bA zq<I>(17,bc zr);
fv+=bc zr;
for(zK<bA zO){
if(zl>=aJ)qi;
if(i<8)out.qc(bc za);
for(zn i+1;j<bA zX){
z4 v;set_union(bc za.at zy bc za.at zB bc zj.at zy bc zj.at zB back_inserter(v));
if(v zr<5||v zr>bV::M||v==bc za.at||v==bc zj.at)X;
qf dup=Y ze(Z qd&z:out)if(z.at==v){dup=ql;qi;}
if(!dup)out.qc({qM(v),.56*(bc za.av+bc zj.av)+2500.});
if(out zr>=27)qi;
}
if(out zr>=27)qi;
}
sort(out zy out zB qC);F out;
}
qf eX(aq&out,Z aq&a,I b2,J qn){
Z J qt=zl zi(n<31||qn-qt<.025)zm
++ha;qd aY=c9(a,b2,min(qn-.010,qt+.047))zi(aY zE)F Y zf ea;
aq ac=a;qf good=Y;I k zg
for(qd&[v,r]:aY){
if(zl+.004>=qn||k>=10)qi zf k zf hO;
aq p zi(bV::aT(p,a,v,min(qn,zl+.018),19,1)&&p.qh()>ac.qh()+1.e-13){
ac=p;good=ql zf ff;
}
}
aD+=zl-qt;
if(!good)zm
out=ac;eP zv(eP,ac.qh()-a.qh());zA
}
}
qb aQ{
qw I K=253;qO Bits=bitset<N>;
qj cN{I l z5 r z5 k z5 m zg J key=-1e90;};
I cI,ex,aC,iO,hg,gg,de,bz;
long long ap;
J bh,aD;
qj gX{
Z aq&a;cN b;
I cY zP cf zP qQ zP aM[K]{},d6[K][4]{};
ll O zk{},P zk{},am[K]{},dz[K]{},floor;
a9 ei[K][2]{},link[K][4]{},qn[4]{};
gX(Z aq&q,cN c):a(q),b(c),floor(q.c){}
qf bt(J aJ){
fill(cY,cY+N,-1);
for zM{zt a.a zx;cf zd=qQ zd=t;
O zx=O[t-1]+zc o;P zx=P[t-1]+zc p;}
ll u z5 v zg
for(zK<b.m zO){
if(!(i&15)&&zl>=aJ)zm
I l=b.l+i*b.k,r=b.r+i*b.k;
for(zL<b.k zX){zt a.a[l+j],y=a.a[r+j];qQ zd=r+j;qQ zp=l+j;cY zd=cY zp=i;
aM za|=zc l>r+j||z3<r+j||zN l>l+j||zN r<l+j;}
ll a=O[l+b.k-1]-O[l-1],f=O[r+b.k-1]-O[r-1],c=P[l+b.k-1]-P[l-1],d=P[r+b.k-1]-P[r-1];
ll dx=f-a,dy=d-c;
if(u||v){if(u*dy-v*dx)zm}qv{u=dx;v=dy;}
am za=dx*(P[r-1]-P[l+b.k-1])-dy*(O[r-1]-O[l+b.k-1])+f*c-a*d;
dz za zq(0LL,am za);floor+=dz za;
}
if(floor>B)zm
qd get=[&](zo,I j)->pair<I*,qf>{
if(i+1==j)F{d6 za,Y};
if(j+1==i)F{d6 zj,ql};
if(i==b.m-1&&j==0)F{d6[b.m-1],Y};
if(j==b.m-1&&i==0)F{d6[b.m-1],ql};
F{nullptr,Y};
};
for zQ{
if(!(x&15)&&zl>=aJ)zm
for(I y:zc suc){
zh cY zd,j=cY zp;
if(i<0&&j<0)X;
if(i==j){aM za|=qQ zd>=qQ zp;X;}
if(i<0){aM zj|=cf zd>=qQ zp;X;}
if(j<0){aM za|=qQ zd>=cf zp;X;}
qd[p,e5]=get(i,j);
for(I f zg f<2 zf f)for(I g zg g<2 zf g){
if((f?qQ zd:cf zd)<(g?qQ zp:cf zp))X;
if(p)p[e5?g+2*f:f+2*g]=1;
qv if((f==1&&aM za)||(g==1&&aM zj))X;
qv{++de;zm}
}
}
}
for(zz 1;t<n zf t){
zt a.a zx,y=a.a[t+1],i=cY zd,j=cY zp;
if(i<0&&j<0)X;
I x1=a.a[qQ zd],y1=a.a[qQ zp];
a9 z=E z1;
if(i==j){ei za[1]=ei za[1]+E[x1][y1]-z;X;}
if(i<0){ei zj[1]=ei zj[1]+E zd[y1]-z;X;}
if(j<0){ei za[1]=ei za[1]+E[x1]zp-z;X;}
a9*w=i+1==j?link za:(i==b.m-1&&j==0?qn:nullptr);
if(!w)zm
w[1]=w[1]+E[x1]zp-z;w[2]=w[2]+E zd[y1]-z;w[3]=w[3]+E[x1][y1]-z;
}
zA
}
qj bK{ll c;I g,r,h;};
qj hY{I bc;qr char cG;};
static qf bX(Z bK&a,Z bK&b){F a.c<=b.c&&a.g>=b.g&&a.r<=b.r;}
qf aT(aq&out,J aJ){
if(!bt(aJ))zm
array<I,K>aK{};
J bA=a.qh()+1.e-13;
qf iP=Y,dI=ql;
for(I f zg f<2 zf f){
if(aM zF&&f)X;
zH hY>cl;cl.reserve(b.m*4);cl.qc({-1,(qr char)f});
zH bK>qm[2],di[2];ll fT=B-floor;
ll c=(f?am zF:0)-dz zF;
if(c>fT)X;
qm[f].qc({c,a.g+ei zF[f].g,a.e+ei zF[f].e,0});
qr hr zg qf ck=ql;
for(zh 1;i<b.m&&ck zO){
if(zl+.0008>=aJ){ck=Y;qi;}
di zF.clear zs di[1].clear zs
for(I t zg t<2&&ck zf t){
if(t&&aM za)X;
ll dc=(t?am za:0)-dz za;
for(I qA zg qA<2&&ck zf qA){
if(d6 zI[qA+2*t])X;
a9 e=ei za zx+link zI[qA+2*t];
for(qd u:qm[qA]){
if(u.c+dc>fT)X;
bK v{u.c+dc,u.g+e.g,u.r+e.e,u.h};
++ap;
qf eM=ql;
for(qd q:di zx){
if(!(++hr&2047)&&zl+.0006>=aJ){ck=Y;qi;}
if(bX(q,v)){eM=Y;qi;}
}
if(!ck)qi;
if(!eM)X;
qd&q=di zx;
for(size_t j zg j<q zr;)if(bX(v,q zj)){q zj=q.back zs q.pop_back zs}qv++j;
q.qc(v);
if(q zr>7500){ck=Y;qi;}
}
}
}
if(!ck)qi;
if(cl zr+di zF zr+di[1]zr>285000){ck=Y;qi;}
for(I t zg t<2 zf t){
for(qd&q:di zx){
cl.qc({q.h,(qr char)t});q.h=cl zr-1;
}
swap(qm zx,di zx);
}
}
if(!ck){dI=Y;X;}
for(I qA zg qA<2 zf qA){
I k=qA+2*f zi(d6[b.m-1]zw)X;
qd d=qn zw;
for(qd v:qm[qA]){
if(v.g+d.g<=0)X;
Z J z=log(J(v.g+d.g))-(floor+v.c)*bQ-zD(v.r+d.e);
if(z<=bA)X;
bA=z;iP=ql;I h=v.h;
for(zh b.m-1;i>=0;--i){aK za=cl[h].cG;h=cl[h].bc;}
}
}
}
ex+=dI;
if(!iP)zm
I qe zg aq q=a;
for(zK<b.m zO)if(aK za){
++qe ze(zL<b.k zX)swap(q.a[b.l+i*b.k+j],q.a[b.r+i*b.k+j]);
}
q.qR zs
if(q.c>B||abs(q.qh()-bA)>1.e-12)zm
Bits iV ze zM{
zt q.a zx zi(t<zc l||t>z3||(ce zd&~iV).any())zm iV.set(x);
}
aC zv(aC,qe);gg+=qe==b.m zf hg;out=q;zA
}
};
zH cN>c9(Z aq&a,J qn){
ll O zk{},P zk{};
for zM{zt a.a zx;O zx=O[t-1]+zc o;P zx=P[t-1]+zc p;}
zH cN>br;
for(I k:{1,2,3,5,8})for(I m:{n/(2*k),min(112,n/(2*k)),min(36,n/(2*k))}){
if(m<19||zY)X;
I qF=k*m;cN ac;
Z I hj zv(1,n/15);
for(I l=1;l+2*qF-1<=n;l+=hj){
if(zY)qi;
for(I r=l+qF;r+qF-1<=n;r+=hj){
ll u z5 v zg qf ok=ql;
for(zK<m zO){zt l+i*k,y=r+i*k;
ll a=O[y+k-1]-O[y-1]-O[x+k-1]+O[x-1],b=P[y+k-1]-P[y-1]-P[x+k-1]+P[x-1];
if(u||v){if(u*b-v*a){ok=Y;qi;}}qv u=a,v=b;
}
if(!ok)X;
I good zg
for(zK<m zO){qf dF=ql;
for(zL<k zX){
zt l+i*k+j,y=r+i*k+j,u=a.a zd,v=a.a zp;
dF&=y>=V zC.l&&y<=V zC.r&&x>=V[v].l&&x<=V[v].r;
}
good+=dF;
}
if(good<3)X;
J z=good*1.4+(r-l)*.005;
if(z>ac.key)ac={l,r,k,m,z};
}
}
if(ac.l&&none_of(br zy br zB[&](cN v){F v.l==ac.l&&v.r==ac.r&&v.k==ac.k&&v.m==ac.m;}))br.qc(ac);
}
sort(br zy br zB[](cN a,cN b){F a.key>b.key;});
F br;
}
qf eX(aq&out,Z aq&a,J aJ){
if(n<48||zl+.015>=aJ)zm
Z J t=zl;qd hx=c9(a,min(aJ-.009,t+.031));
qf hh=Y;J ac=a.qh zs
for(qd&b:hx){
if(zl+.002>=aJ)qi;
++cI;gX g(a,b);aq q;
if(g.aT(q,min(aJ,zl+.033))&&q.qh()>ac+1.e-13){
ac=q.qh zs out=q;hh=ql;
}
}
if(hh)bh zv(bh,ac-a.qh());
aD+=zl-t;F hh;
}
}

qu fk(J qn){if(zY)F;qm=ac;qG zs hm zs bU::init zs
for(zK<4096 zO){cr za=-log(-log((i+.5)/4096.));cr[i+4096]=-log(-log((4095.+(i+.5)/4096.)/4096.));}
J qt=zl,c7=hl*aa ze(zK zb i)oldW zZ=W zZ[zu[i+1]];
I bW z5 bT zg ll eI z5 iH z5 hK z5 iA z5 aI zg J a7=qt;qk(ql){
if((ew&15)==0||aA-aI>=250000){a7=zl;aI=aA;}if(a7>=qn)F;
J ai=(a7-qt)/(qn-qt);static qf f3=Y;
if(!f3&&ai>.38&&n>=39&&qn-a7>.27){
f3=ql;aq q;
if(dV::eX(q,ac,0,min(qn-.084,a7+.164))&&q.qh()>af+1.e-13){
qm=q;qN zs qG()ze(zL zb j)oldW[zu zj]=W[zu zj][zu[j+1]];
}
a7=zl zi(a7>=qn)F;ai=(a7-qt)/(qn-qt);
}
static qf bM=Y;
if(!bM&&ai>.55&&n>=50&&qn-a7>.31){
bM=ql;aq q;qf hh=aQ::eX(q,ac,min(qn-.20,a7+.120));
#ifndef COLLINEAR_KEEP
if(hh&&q.qh()>af+1.e-13){
qm=q;qN()zf aQ::bz;qG zs
for(zL zb j)oldW[zu zj]=W[zu zj][zu[j+1]];
}
#endif
a7=zl zi(a7>=qn)F;ai=(a7-qt)/(qn-qt);
}
c4::fj(ai)zi(c4::bl&&ai>=c4::io){
aq current=qm;J bc=af;g1::eX(qn);c4::final(qn);qm=af>bc+1e-12?ac:current;qG zs
for(zK zb i)oldW zZ=W zZ[zu[i+1]];c4::bl zg a7=zl zi(a7>=qn)F;
ai=(a7-qt)/(qn-qt);}ek r{};r.ad=aK(n+1);I iG=(d5&2)?aK(fJ):3;
for(zL<iG zX){I d=aK(n+1);qd w=[](I k){F W[zu zw][zu[k+1]];}zi(w(d)<w(r.ad))r.ad=d;
}++ew;I lo=n,hi zg I b1=(d5&2)?ib+aK(hd):4+aK(14);cv aU[64];
zG gS c8;copy_n(zG hA,2,zG bm);qd cB=[&](I e){
zt zu[e],y=zu[e+1];I*p=&W z1;c8.cS(*p,-zG S*(1+zG a7));};
J T=(d5&1)?c7:aa*(hl*(1.-ai)+.006*ai);aq hn,gv=qm;
J gu=qm.qh(),gz=af;J dE=-1e100;I aC zg ar::fe ae{};
bP::gY wait{},dN{};qf bx=Y,dv=Y,iT=Y,dU=Y,contains=Y;
qf bz=Y,bs=Y ze(I k zg k<b1 zf k){r.beta=(k+1==b1)?0.:hU+e8()*(hT-hU);
r.ee=aa*ik*(1.-iy*ai)*e8 zs r.dA=qm.g*bQ;zG a7=k;r.bt(wait,k+2<b1,k);r.scan zs
if(k&&bk&&aU[k-1].b==aU[k-1].c&&zG bm zF&&aK(100)<dm){qd p=&aU[k-1];
if(bk>1){bn<1>(r,p);bn<-1>(r,p);}qv if(dM()&1)bn<1>(r,p);qv bn<-1>(r,p);}
if(aK(100)<d9&&((dM()&1)?bn<1>(r):bn<-1>(r)))++dZ zi(k)g4::iu(r.ad,r.an);
if(ae.dT){qO qb ar zf cI;J cy=ae.aD+max(0.,r.an);
qf back=cy+dg*aa<ae.gb+g4::g9(ae.bj)zi(cG==2)back=back&&k<=2;
if(cG==3)back=back&&ai>.42 zi(back){
++fB;ae.reverse(c8);wait=dN;bx=iT;dv=dU;--k;bz=ql;
r.qM=ae.qQ;r.qo=ae.bj;r.an=ae.gb;r.qK=-1.e100 zf ae.qe;}
ae.dT=Y;}if(r.an<-1e10)qi;J qy=qm.qh zs I fw=c8.used;zG a7=k;
dN=wait;iT=bx;dU=dv;bx|=dv;cv q=r.qM;aU zw=q;q.gm zs
cB(q.a);cB(q.b);cB(q.d)zi(q.b!=q.c)cB(q.c);lo zq(lo,q.a);hi zv(hi,q.d);q.apply()zf dR;
qd cL=[&](zo){I&w=W zZ[zu[i+1]];c8.dk(w);oldW zZ=w;};
cL(q.a);cL(q.d);cL(q.a+q.d-q.c)zi(q.b!=q.c)cL(q.a+q.d-q.b);qN zs r.ad=r.qo;
if((bP::cG&1)&&k+1<b1)dv=wait.apply(q,r.ad);J val=qm.qh zs bU::sample(r.ad,val);
if(val>dE){hn=qm;dE=val;aC=k+1;bs=bz;contains=bx zi(bz)++ar::gK;}
if(ar::cG&&ae.qe<ar::ft&&r.an-r.qK<ar::gD*aa&&k+1<b1){
J aD=(val-qy)*ao zi(aD<r.qK-ar::fK*aa){
ae.a1=q;ae.qQ=r.bf;ae.qS=fw;ae.aD=aD;ae.bj=r.aE;
ae.gb=r.qK-ar::hf*r.ee*3.;ae.dT=ql;}}
if((dR&63)==0||aA-aI>=250000){a7=zl;aI=aA zi(a7>=qn)qi;}if(d5&4){
J cV=(val-gu)*ao-min(0,W[zu[r.ad]][zu[r.ad+1]]);
if((bP::cG&4)&&k+1<b1)cV+=wait.gy()zi(cV<-(h8*aa+dX*T)&&!ae.dT)qi;}}
c8.hS()zi(bU::qe)bU::cA(bU::qe>=b1)zf bT;
if(aC&&dE>gu+T/ao*gt[dM()&65535]){qm=hn zi(dE!=gu){++bW;iH+=aC;}qv++iA;
if(af>gz){++eI zi(contains)++bP::fA zi(bs)++ar::d7;}}qv{++hK;
qm=gv;}if((d5&1)&&bT>=fn){J target=ij*pow(1.-ai,fm)+ed;
c7=qT(c7*exp(dQ*(target-J(bW)/bT)),.004*aa,iF*aa);bW=bT zg}
if((d5&8)&&qm.qh()<af-24.*T/ao){qm=ac;lo zg hi=n;}if(hi>lo){if((hi-lo)*12>n)qG zs
qv bu(lo+1,hi)ze(zh lo;i<=hi zO)oldW zZ=W zZ[zu[i+1]];}bU::sync zs}}qb hZ{
qO qb c4;I cn zP dw zP dO zP first zk zP ht[f6*8];ll cH zP dj,ap,es,hR;
bB by zk;qj g3{ll qh;U qJ;I aO,k;}ag[f6*2];I gj(I t,Z bB&al){I d=t-1;
for(;;){I b=first zx[d],cc zR(zK<8 zO)cc+=__builtin_popcountll(al zS&by[b]zS);
I qe=t-1-(b-dO[b])+cc zi(qe==dO[b])F b zi(qe<0||qe>=d)F 0;d=qe;}}
qf aT(J qn,I az,qf aw,ll a6){++dj;aR*as=GA,*qo=GB;
aR&bv=as zF;bv={};I qC zP l zP o zP p zP freq zV ze zJ{cn za=i;
o za=aw?zW p:zW o;p za=aw?zW o:zW p;}sort(cn+1,cn+n+1,[&](I x,I y){
I z=o zd*p zp-o zp*p zd;F z?z<0:x<y;})ze(zK zb i){cnt za zg ba za={};qD za={};by za={};}
U be z5 ca=479811351;ll dH=dp;op zF zR zJ{zt cn za;qC zd=i;
dw za=aw?n+1-zc l:z3;l za=aw?n+1-z3:zc l;
++freq[dw za];qD[l za].set(i);by[dw za].set(i)zi(!(i&31))bv.aV[i/32]=be;
op za=(U(p zd)<<32)+o zd;dH+=ll(I(be))*p zd;be+=op za;ca^=ca<<13;ca^=ca>>7;ca^=ca<<17;
bN za=ca;bv.al.set(i);bv.qJ^=bN za;}for zJ{zt cn za;cH za zg
for(zn 1;j<i zX){I y=cn zj zi(dw za<=l zj||(aw?ce z1:aG z1))
cH za+=o zd*p zp-o zp*p zd;}dH+=cH za;Z qd&qH=aw?zc suc:zc aV;
if(qH zE)bv.aL.set(i)ze(I y:qH){
zn qC zp zi(!ba za.b5(j)){ba za.set(j);fE zj[cnt zj++]=i;}}freq za+=freq zI;dO za=i-freq za;
for(zL<8 zX){qD za.a zj|=qD zI.a zj;by za.a zj|=by zI.a zj;}}if(dH>a6)zm
for(zz n;t;--t)for(I d zg d zb d)first zx[d]=dO zx<=d?t:first[t+1][d];
for(zL<=n/8 zX)for(I k=1;k<256 zf k){zh j*8+__builtin_ctz(k);table zj zw=table zj[k&(k-1)]+(i<=n?op za:0);}
I qe=1,sz=8;qk(sz<8*az)sz*=2;aH zF.dc=dH ze zM{if(zY)zm
I eh zg ll c3=a6;qU(ht,0,sz*qE(I));qd fW=[&](){++hR;
qB(ag,ag+az,ag+eh,[](Z g3&a,Z g3&b){
F a.qh==b.qh?a.qJ<b.qJ:a.qh<b.qh;});c3=ag[az].qh;eh=az;qU(ht,0,sz*qE(I));
for(zL<eh zX){I u=ag zj.qJ&(sz-1);qk(ht zC)u=(u+1)&(sz-1);ht zC=j+1;}}ze(I g zg g<qe zf g){
if(!(g&63)&&zY)zm qd&z=as[g];I b=gj(t,z.al)zf ap ze(zK<8 zO){
U qx=z.aL zS&qD zx zS&by[b]zS;qk(qx){I k=i*64+qp(qx);qx&=qx-1 zf es;
U a=qy(z,k);ll bp=ll(I(op zw))*I(a>>32)-ll(I(a))*I(op zw>>32)-cH zw;
ll v=aH[g].dc+bp zi(v>c3)X;U qJ=z.qJ^bN zw;I u=qJ&(sz-1);qk(ht zC){
qd&bc=ag[ht zC-1]zi(bc.qJ==qJ){bB x=z.al,y=as[bc.aO].al;x.gl(k);y.gl(bc.k);
if(!memcmp(&x,&y,qE x))qi;}u=(u+1)&(sz-1);}if(!ht zC){ht zC=++eh;ag[eh-1]={v,qJ,g,k};}
qv if(v<ag[ht zC-1].qh)ag[ht zC-1]={v,qJ,g,k}zi(eh==az*2)fW zs}}}if(!eh)zm
if(eh>az)fW zs qe=eh ze(zL<eh zX){qd u=ag zj;I k=u.k;
dG zx zj=(u.aO<<9)|k;aH zj.dc=u.qh;
qd&y=qo zj;y=as[u.aO];y.qJ=u.qJ;y.al.gl(k);y.aL.gl(k)ze(I d zg d<cnt zw zf d){
I v=fE zw[d]zi(!y.al.aN(ba[v]))y.aL.set(v);}for(I d=(k>>5)+1;d<=n/32 zf d)y.aV[d]-=op zw;}
swap(as,qo);}aq q=qm ze(zh n,h zg i;--i){I z=dG za[h];q.a[aw?n+1-i:i]=cn[z&511];h=z>>9;}
q.qR()zi(q.c!=aH zF.dc||q.c>a6)zm qf bE zV ze zJ{
zt q zS zi(!x||x>n||bE zd||zc l>i||z3<i)F Y ze(z2)if(!bE zp)zm
bE zd=ql;}qm=q;qN zs zA}qu find(J qn){for(I az:{128,1024,4096})for(I r zg r<2 zf r){
if(ah||zY)F;aT(qn,az,r,az==128?ak.c:B);}}}qb h3{qO qb c4;
qf hv(Z z4&p,I*qy,I*bL,J qn,aq&res){qw I Q=11;
I n0=p zr,q z5 l[Q]={},a[Q]zP o[Q]zV,cg zV,ay zV,cT zk[Q]={};U bG[Q],gx=1;{
qO qb eg ze(zh 1;i<=n0;i++){aS za=di za=bD za zg
for(zn i+1;j<=n0;j++)if(aG[ak.a[p zI]][ak.a[p[j-1]]])target za[bD za++]=j;}
for(zh n0;i;--i)++aI,cw(i)ze(zh 1;i<=n0;i++)if(aS za)di[aS za]=i;
for(zh 1;i<=n0;i++)if(!aS za){if(q==Q)F Y ze(zn i;j;j=di zj){I y=ak.a[p[j-1]];
o[q][l[q]+1]=o[q][l[q]]+zN o;a[q][l[q]++]=y;}q++;}}I first zV,dH zP qP zk ze(I k zg k<n0;k++){
if(k)cg zw=cg[k-1]+(p zw!=p[k-1]+1)zi(k&&cg zw!=cg[k-1])first[cg zw]=k;ay[cg zw]=k;
zt ak.a[p zw];dH zd zg qP zd=n0-1;qk(dH zd<n0&&!bY[dH zd].b5(x))dH zd++;
qk(qP zd>=0&&!bY[qP zd].b5(x))qP zd--;}if(q<2)zm I m=cg[n0-1],D z5 hV[Q][Q];
for(zK<q;i++){bG za=gx zi(gx>(~U(0))/(l za+1))zm gx*=l za+1;
for(zL<i;j++)hV zT=D,D+=(l za+1)*(l zj+1);
for(I k:p)for(I y zg y<l za;y++)if(ce[ak.a zw][a za zp])cT[ak.a zw]za=y+1;}Z ll fb=1LL<<60;
if(ll(D)*(m+1)>1300000||m>12||ll(n0+1)*D>4500000)zm I qS[Q],qF zg
for(zK<q;i++)qS za=qF,qF+=l za+1;zH ll>d((m+1)*D),f((m+1)*D),am(m*qF*q),mu(am zr);
ll gF zV;qd cf=[&](I b,zo,I s,I j){F((b*qF+qS za+s)*q+j);};
qd cZ=[&](I k,zo,I s,I j,I t){I y=a za[s];qd&x=V zp;
qf fail=cT zp zj>t||max({s+t,dH zp,first[cg zw]})>min({s+t+n0-l za-l zj,qP zp,k});
F 4000000000LL*fail+ll(o za[s]+qy zw+(q-1)*o zj zx)*x.p+ll(bL zw)*x.o;}ze(I b zg b<m;b++){
I v=ay[b];I gp=bL[v]-bL[v+1],go=qy[v+1]-qy[v]ze(zK<q;i++){ll x zR(I z=1;z<=l za;z++){
qd&u=V[a za[z-1]];x+=ll(gp)*u.o-ll(go)*u.p ze(zL<q;j++)if(i!=j)am[cf(b,i,z,j)]=-x;}}}I bl=m?20:0;
for(I it zg it<=bl;it++){fill(d zy d zB fb);fill(f zy f zB fb);fill(mu zy mu zB fb);
for(zh 1;i<q;i++)for(zL<i;j++){I w=l zj+1,h=hV zT;d[h+D*m+l za*w+l zj]=f[h]zg
for(I b=m;b>=0;b--)for(I s=l za;s>=0;s--)for(zz l zj;t>=0;t--){I r=h+D*b+s*w+t,k=ay[b];ll&v=d[r];
if(b<m)v=d[r+D]+am[cf(b,i,s,j)]+am[cf(b,j,t,i)]zi(s<l za)v zq(v,d[r+w]+cZ(k,i,s,j,t));
if(t<l zj)v zq(v,d[r+1]+cZ(k,j,t,i,s));}
if(it<bl)for(I b zg b<m;b++)for(I s zg s<=l za;s++)for(I t zg t<=l zj;t++){
I r=h+D*b+s*w+t,k=ay[b],u=cf(b,i,s,j),v=cf(b,j,t,i)zi(s<l za)f[r+w]zq(f[r+w],f[r]+cZ(k,i,s,j,t));
if(t<l zj)f[r+1]zq(f[r+1],f[r]+cZ(k,j,t,i,s));ll z=f[r]+am zC+am[v];f[r+D]zq(f[r+D],z);z+=d[r+D]-d[h];
mu zC zq(mu zC,z);mu[v]zq(mu[v],z);}if(zY)zm}for(I b=m-1;b>=0;b--){I df=ay[b]+1;
zH ll>u(qF),cm((q+1)*(df+1),fb),gE(cm)ze(zK<q;i++)for(I s zg s<=l za;s++){
for(zL<q;j++)if(j!=i)u[qS za+s]-=am[cf(b,i,s,j)];}I W=df+1;cm zF=gE[q*W]zg
for(I k zg k<q;k++)for(I y zg y<=df;y++){I a=k*W+y,z=(q-k)*W+y zi(cm[a]!=fb)for(I s zg s<=min(l zw,df-y);s++)
cm[a+W+s]zq(cm[a+W+s],cm[a]+u[qS zw+s])zi(gE[z]!=fb)for(I s zg s<=min(l[q-1-k],df-y);s++)
gE[z-W+s]zq(gE[z-W+s],gE[z]+u[qS[q-1-k]+s]);}gF[b]=gF[b+1]+cm[q*W+df]zi(it==bl)X;
for(zK<q;i++)for(I s zg s<=l za;s++){ll h=fb;
for(I v zg v+s<=df;v++)if(cm[i*W+v]!=fb&&gE[(i+1)*W+df-s-v]!=fb)
h zq(h,cm[i*W+v]+gE[(i+1)*W+df-s-v])zi(h==fb)X;ll gM=h+u[qS za+s]-cm[q*W+df];
for(zL<q;j++)if(i!=j)gM+=mu[cf(b,i,s,j)]ze(zL<q;j++)if(i!=j){
I k=cf(b,i,s,j);ll z=(gM/q-mu zw)/(m+1);am zw+=z zi(abs(am zw)>(1LL<<45))zm}}}}
zH ll>().swap(f);zH ll>().swap(d);zH ll>h5((n0+1)*D)ze(zh 1;i<q;i++)for(zL<i;j++){
I w=l zj+1,h=hV zT ze(I k=n0-1;k>=0;k--){I b=cg zw,im=ay[b]==k&&b<m;
for(I s=l za;s>=0;s--)for(zz l zj;t>=0;t--){I r=h+D*k+s*w+t;qd get=[&](I x,I y){
F h5[D*(k+1)+h+x*w+y]+(im?am[cf(b,i,x,j)]+am[cf(b,j,y,i)]:0LL);};ll z=get(s,t);
if(k==s+t+n0-l za-l zj)z+=4000000000000LL;
if(s<l za&&bY zw.b5(a za[s])&&cT[a za[s]]zj<=t)z zq(z,get(s+1,t)+cZ(k,i,s,j,t));
if(t<l zj&&bY zw.b5(a zj zx)&&cT[a zj zx]za<=s)z zq(z,get(s,t+1)+cZ(k,j,t,i,s));h5[r]=z;}}
if(zY)zm}qj bO{ll aD;U key;I qA,aO;};zH bO>bR={{0,0,0,-1}};
I ht zq(n0+2,19);z4 index(1<<ht);zH pair<ll,I>>cC={{0,0}};I eh zg qk(!cC zE){
pop_heap(cC zy cC.qn());qd[f,g]=cC.back zs cC.pop_back()zi(bR[g].qA<0)X;
bR[g].qA=~bR[g].qA zi(!(++eh&255)&&zY)zm bO qm=bR[g];I x[Q],k z5 hs zg
for(zK<q;i++)x za=qm.key/bG za%(l za+1),k+=x za,hs+=o za[x za]zi(k==n0){res=ak;
qk(k)res.a[p[--k]]=~bR[g].qA,g=bR[g].aO;zA}for(zK<q;i++)if(x za<l za){
I y=a za[x za]zi(!bY zw.b5(y))X;qf ok=ql ze(zL<q;j++)if(x zj<cT zp zj)ok=Y;
if(!ok)X;U key=qm.key+bG za;I h=(key*0xd15503cb18acdeb7ULL)>>(64-ht);
qk(index[h]&&bR[index[h]].key!=key)h=(h+1)&((1<<ht)-1);
ll fQ=qm.aD+ll(hs+qy zw)*zN p+ll(bL zw)*zN o zi(!index[h]){if(bR zr>=200000){zm}
index[h]=bR zr;bR.qc({1LL<<60,key,0,0});}I id=index[h];qd&u=bR[id]zi(u.qA<0||u.aD<=fQ)X;
u={fQ,key,y,g};I z0=k+1==n0?m:cg[k+1],h0=D*(k+1);ll ho=fQ*(q-1)+gF[z0]zf x za;
for(I z=1;z<q;z++)for(zL<z;j++)ho+=h5[h0+hV[z]zj+x[z]*(l zj+1)+x zj];--x za;
if(cC zr>=450000)zm cC.emplace_back(-ho,id);push_heap(cC zy cC.qn());}}zm}
ll ap,es;I hu,fo;qf ip(Z z4&p,J qn){I m=p zr zi(m<=1)zA
I qC zP qy zP bL zP lo zP hi zk;bB all ze zJ qC[ak zS]=i;
for(zo:p)all.set(ak zS);U qJ z5 random=37499816439ULL ze(zL<m zX){
zt ak.a[p zj],l=zc l,r=z3;ba zd={};
for(z2)if(all.b5(y))ba zd.set(y);qv l zv(l,qC zp+1);
for(I y:zc suc)if(!all.b5(y))r zq(r,qC zp-1);
lo zd=l;hi zd=r ze(I t zg t<m zf t)if(l<=p zx&&p zx<=r)bY zx.set(x);
random^=random<<13;random^=random>>7;random^=random<<17;bN zd=random;qJ^=random;}I o z5 w zg
for zJ if(!all.b5(ak zS))w+=V[ak zS].p ze(zh 1,t zg i zb i){zt ak zS;
if(all.b5(x)){qy zx=o;bL[t++]=w;}qv o+=zc o,w-=zc p;}aq q zi(hv(p,qy,bL,qn,q))goto fy;{
bB iQ zV ze(I z:p){I y=ak.a[z]ze(I h:p){zt ak.a[h];
if(y==x||hi zd>hi zp||ce z1||ce zp zd)X;qf ok=ql;
for(I a:zN suc)if(all.b5(a)&&!aG zd[a]&&lo[a]<=hi zd){ok=Y;qi;}if(!ok)X;
I a=zN o-zc o,b=zc p-zN p;ll d=ll(zN o)*zc p-ll(zc o)*zN p zi(a<0||b<0){if(d<=0||m>96)X;
for(zz 1;t<=n&&d>=0 zf t)if(t!=x&&t!=y){I ge=all.b5(t)?lo zx:qC zx,bA=all.b5(t)?hi zx:qC zx;
if(bA>max(lo zd,lo zp)&&ge<hi zd)
d+=min(0LL,ll(a)*V zx.p+ll(b)*V zx.o);}}if(d>0||(d==0&&x<y))iQ zp.set(x);}if(zY)zm}
qj fL{bB al;U h;I bi;ll val;};zH fL>a,b;zH qr>trace;
static I dS[1<<17];I qt zk;a.assign(1,fL{all,qJ,0,0});trace.clear()ze(I t zg t<m zf t){
qt zx=trace zr zi(qt zx>12000000)zm qU(dS,0,qE dS);b.clear zs
for(zL<(I)a zr zX){if(!(++ap&63)&&zY)zm qd&u=a zj;bB aL;
for(I z zg z<8 zf z){U f=u.al.a[z]&bY zx.a[z];qk(f){I y=z*64+qp(f);f&=f-1;
if(!u.al.aN(ba zp))aL.set(y);}}for(I z zg z<8 zf z){U f=aL.a[z];qk(f){
I y=z*64+qp(f);f&=f-1 zi(aL.aN(iQ zp))X zf es;
ll qh=u.val+ll(u.bi+qy zx)*zN p+ll(bL zx)*zN o;bB al=u.al;al.gl(y);U h=u.h^bN zp;
I id=h&131071;qk(dS[id]){qd&v=b[dS[id]-1]zi(h==v.h&&!memcmp(&v.al,&al,qE al))qi;
id=(id+1)&131071;}if(!dS[id]){if(b zr==65536)zm b.qc({al,h,u.bi+zN o,1LL<<61});
dS[id]=b zr;trace.qc(0);}I k=dS[id]-1 zi(qh<b zw.val)b zw.val=qh,trace[qt zx+k]=(j<<9)|y;}}}
if(b zE)zm a.swap(b);}q=ak;
for(zh m-1,k zg i>=0;--i){qr h=trace[qt za+k];q.a[p za]=h&511;k=h>>9;}}fy:
q.qR zs I bE zV ze zJ{zt q zS zi(x<1||x>n||bE zd||zc l>i||z3<i)zm
for(z2)if(!bE zp)zm bE zd=1;}if(q.c<ak.c){qm=q;qN zs}zA}
qu eX(J qn){zH zH I>>a8(1)ze zJ a8 zF.qc(i);
qk(!a8 zE&&zl<qn){qd p=qM(a8.back());a8.pop_back zs I m=p zr,a z5 b z5 ac zg
for(zK<m zO){I lo=n,hi zR(zn i;j<m zX){qd&v=V[ak.a[p zj]];lo zq(lo,v.l);hi zv(hi,v.r);
if(i&&lo<=p zI)qi zi(j+1<m&&hi>=p[j+1])X;I d zq(j+1-i,m-j-1+i)zi(d>ac)ac=d,a=i,b=j+1;}}if(ac){
a8.emplace_back(p.qs()+a,p.qs()+b);p.erase(p.qs()+a,p.qs()+b);a8.qc(qM(p));}qv{
++hu ze(zL<m zX)bY zj={};fo+=ip(p,qn);}}}}qb h4{I cz zg qf bp(I x,I y){
F z3<zN l||(aG zd&ce zp).any zs}qu eX(){for zQ{
cz+=erase_if(zc suc,[&](I y){F bp(x,y);});erase_if(zc aV,[&](I y){F bp(y,x);});}}}
qb SP{
qj bH{I O,P;z4 v;};
I iv,iC,eW;
qf qy(Z bH&a,Z bH&b){F ll(a.P)*b.O>ll(b.P)*a.O;}
zH zH I>>bZ(bitset<N>al,qf gi){
zH zH I>>z;
qk(al.any()){
size_t x=al._Find_first zs al.qG(x);z.emplace_back(1,x);qd&v=z.back zs
for(size_t i zg i<v zr zO){
I u=v za;qd qx=ce zC|aG zC;qx=(gi?qx:~qx)&al;al^=qx;
for(size_t y=qx._Find_first zs y<N;y=qx._Find_next(y))v.qc(y);
}
}
F z;
}
qf aT(Z z4&eK,zH bH>&out,J qn){
if(zY)zm
++eW zi(eK zr==1){zt eK zF;out.qc({zc o,zc p,{x}});zA}
bitset<N>qx ze(I x:eK)qx.set(x);
qd z=bZ(qx,ql);qf b6=z zr>1;
if(!b6){
z=bZ(qx,Y)zi(z zr==1)zm
sort(z zy z zB[](Z z4&a,Z z4&b){F aG[a.front()][b.front()];})zf iC;
}qv++iv;
for(Z qd&v:z){
zH bH>p zi(!aT(v,p,qn))zm
for(qd&j:p){
out.qc(qM(j));
qk(!b6&&out zr>=2&&qy(out.back(),out[out zr-2])){
bH b=qM(out.back());out.pop_back zs qd&a=out.back zs
a.O+=b.O;a.P+=b.P;a.v.insert(a.v zB b.v zy b.v.qn());
}
}
}
if(b6)stable_sort(out zy out zB qy);
zA
}
qf ir(aq&q,J qn){
for zQ if(zc l>1+(I)ce zd.qe()||z3<n-(I)aG zd.qe())zm
z4 z(n);iota(z zy z zB 1);zH bH>eu;
if(!aT(z,eu,qn))zm
I p z5 at zV ze(Z qd&b:eu)for(I x:b.v){at zd=++p;q.a[p]=x;}
if(p!=n)zm
for zQ{if(at zd<zc l||at zd>z3)F Y ze(I y:zc suc)if(at zd>=at zp)zm}
q.qR zs zA
}
qu dn(){if(n<20)F;aq z zi(ir(z,zl+.014)&&z.c<=B){qm=z;qN zs}}
}

I main(){read zs ak.c=1LL<<62;construct(0.)zi(n>1){for(zK<65536 zO)gt za=log((i+.5)/65536.);
for(zK<8&&(!ah||i<2)zO)construct(e8()*.25)zi(!ah)SP::dn()zi(!ah){dq::fl zs construct(0.,ql);
if(!ah){qm=ak;f0(bJ*.8);}if(!ah)gW::aB(bJ*.81)zi(!ah)h3::eX(bJ*.26);
if(!ah)hZ::find(bJ*.68);}qm=ak;qG()zi(!ah)el(zl,bJ,ql);
if(ah&&zl+.002<bJ){h4::eX zs qm=ac;qG zs hq(Q+n*85000.);J fr=.09;
eJ zs J a7=zl;el(a7,a7+(bJ-a7)*fr,Y);fk(bJ);}}qd&res=ah?ac:ak;

for zJ printf("%d%c",res zS," \n"[i==n]);}
