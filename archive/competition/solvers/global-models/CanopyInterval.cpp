#include <functional>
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
#pragma GCC optimize("O1,no-unroll-loops")
using namespace std;using ll=long long;constexpr int zJ=508;double bU=4.52;inline double cpu(){return clock()*(1./CLOCKS_PER_SEC );} namespace hM{char cw[1<< 16];int x= 0,y =0; inline int next(){if( x>=y){x =0; y=(int)fread(cw,1,sizeof cw,stdin );if(!y)return 0;}return cw[x++];}ll read(bool f=false ){int c=next (); while(c<=32&&c)c=next (); ll a =0; while(c>='0'&&c<='9'){a=a*10+c-'0';c=next();} if( f ){int k=1000;a*=k ;if( c=='.'){c=next (); while(c>='0'&&c<='9'){k/=10;a+=k*(c-'0');c=next();}}}return a ;}} uint64_t dP=14536031621304249141ULL;inline uint32_t ek(){dP^=dP<<7;dP^=dP>>9;return(uint32_t)dP;}inline int aV(int n){return int((uint64_t(ek())*n)>>32 );} inline double fJ(){return(ek()+.5)*0x1p-32;}struct aQ{int g,e;};inline aQ operator+(aQ a,aQ b){return{a.g+b.g,a.e+b.e};}inline aQ operator-(aQ a,aQ b){return{a.g-b.g,a.e-b.e};}struct eT{int l,r,o,p;vector<int> aX,suc;};int n,m ;ll zR,dR;double bv;eT qf [zJ]; int Zg;aQ za [zJ] [zJ]; int b5 [zJ], nt;bitset<zJ> ca [zJ], aL [zJ]; int dl [zJ] ;struct ab{int a [zJ] ={}; ll c =0; int g =0, e =0; void assess(){c=dR;g=Zg;e =0; ll o =0; for(int i=1;i <=n;++ i){ int x= a [i];c+=o*qf[x]. p;o+=qf[x]. o;aQ s=za[a [i-1]][x];g+=s.g;e+=s.e ;}} double value()const{return(g==0&&n>1?-60.:log((double)max( g,1)))-c*bv-.000002* e ;}} cur,ah,am;double ag=-1e60;bool ak=false;void read(){using hM::read;n =read (); ll Zj =read (); zR =read (); bv=1./zR;for(int i=1;i <=n;++ i){ Zg+=read(1);eT&h=qf [i];h.o =read (); h.p =read (); dR+=Zj*h.p+read()*h.o;}for(int i=1;i <=n;++ i)for(int j =1; j <=n;++ j)za [i] [j].g=read(1);for(int i=1;i <=n;++ i)for(int j =1; j <=n;++ j)za [i] [j].e=read(1);m =read (); for(int i=1;i<= m ;++ i ){int u=read(),v =read (); qf [u]. suc.push_back(v);qf [v].aX.push_back(u );} int N5 [zJ]; for(int i=1;i <=n;++ i){ qf [i]. l =read (); qf [i]. r =read (); if(!(N5 [i]=(int)qf [i]. aX .size()))b5[nt++]=i;}for(int i =0; i< n ;++ i){ int x= b5 [i];qf[x]. l =max( qf[x]. l,1+(int)ca [x].count()); for(int y:qf[x]. suc){qf [y]. l =max( qf [y]. l,qf[x]. l+1);ca [y]|=ca [x];ca [y] [x]=true ;if(!--N5 [y])b5[nt ++]= y ;}} for(int i=n -1; i >=0;--i){ int x= b5 [i];qf[x]. r =min( qf[x]. r,n-(int)aL [x].count()); for(int y:qf[x]. aX){qf [y]. r =min( qf [y]. r,qf[x]. r-1);aL [y]|=aL [x];aL [y] [x] =true;}++dl[qf[x]. r];}} void retain(){if( cur. c<am.c)am=cur ;if( cur. c<=zR){double v=cur .value (); if( v>ag){ak =true; ah=cur;ag=v ;}}}namespace dS{struct hE{int u,ej ;ll fh;};struct Cut{vector< hE>dU[zJ+2];int fm[zJ+2],bA[zJ+2],q[zJ+2];static constexpr int zF =0, Xf=zJ;void du(int x,int y,ll au){dU [x].push_back({y,int(dU [y] .size()),au});dU [y].push_back({x,int(dU [x] .size())-1,0});} bool bfs(){memset(fm,0,sizeof fm);fm [0] =1; q [0] =0; int h =0, t =1; while(h<t){int x= q[h++];for(auto& a:dU [x])if( a.fh>0&&!fm[a.u])fm[a.u]=fm [x] +1, q[t ++]= a.u;}return fm[Xf];}ll push(int x,ll au ){if( x==Xf)return au ;for(int&k=bA [x];k<(int)dU [x] .size() ;++ k){hE&a=dU [x] [k] ;if( a.fh>0&&fm[a.u]==fm [x]+1){ll z=push(a.u,min( au,a.fh )); if( z>0){a.fh-=z;dU[a.
u][a.ej].fh+=z;return z ;}}}fm [x] =0; return 0;}void fB(){while(bfs()){memset(bA,0,sizeof bA);while(push(zF,1LL<< 60)>0){}}}};Cut gA;int c8 [zJ], c1;double pr [zJ]; void fD(const vector<int>& s){ll zs =0, P=0 ;++ c1;for(int x:s)zs+=qf[x]. o,P+=qf[x]. p,c8 [x]=c1,gA.dU [x].clear (); if( s .size()>1){gA.dU [0] .clear (); gA.dU [zJ] .clear (); for(int x:s){ll z=qf[x]. p*zs-qf[x]. o*P ;if( z>0)gA.du(0,x,z);else if( z<0)gA.du(x,zJ,-z);for(int y: qf[x]. aX)if( c8 [y]==c1)gA.du(x,y,1LL<< 58 );} gA.fB (); vector<int> a,b ;for(int x:s)(gA.fm [x]?a:b).push_back(x);if(! a .empty()&&!b .empty()){fD(a);fD(b);return ;}} double f=5.*P/(zs+5.*P);for(int x:s)pr [x]=f;}void f1(){vector<int> all(n);iota (all .begin(), all .end(),1);fD(all );}}bool jz(int l,int r,double end){ int k=r-l+1 ;if( k<2||k>20 )return false; int id [zJ]={}, pr[21]={},ok[21]={}; int a[21];for(int i =0; i< k ;++ i){ int x= cur.a[l+i];a [i]=x;id [x]=1<< i;}for(int i =0; i< k ;++ i){ int x= a [i] ;for(int y: qf[x]. aX)pr [i]|=id [y] ;for(int j =0; j< k ;++ j) if( l+j>=qf[x]. l&&l+j<=qf[x]. r)ok [j]|=1<< i;}const int Zj=1<< k;constexpr ll gz=1LL<< 61;static ll f[1<< 20];static int gd[1<< 20];static unsigned char cA[1<< 20];fill(f +1, f+Zj,gz);f [0] =0; gd [0] =0; for(int s =0; s<Zj-1 ;++ s)if( f[s]!=gz ){if((s&8191)==0 &&cpu()>end )return false; int v=ok[__builtin_popcount( s)]&~s ;while(v ){int j= __builtin_ctz( v);v&=v-1 ;if( pr [j]&~s )continue; int t=s|(1<< j);eT&h=qf[a [j]];ll g=f[s]+ll( gd[s])*h.p ;if( g<f [t]){f [t]=g;gd [t]=gd[s]+h.o;cA [t]=j ;}}}if( f[Zj-1]==gz )return false; int z=Zj -1; for(int i=r;i>=l;--i ){int j= cA [z];z^=1<< j;cur.a [i]= a [j];}return true;}void gG(double end ){int hj =0, l =1; for(int i=1;i<= n &&cpu()<end ;++ i){ hj =max( hj,qf [cur.a [i]].r);if( hj==i){ jz(l ,i, end);l=i+1 ;}} cur. assess (); retain();} namespace bl{using Bits=bitset<zJ>;using qm=uint64_t ;struct Lot{qm free[8]{},aI =0; int next [zJ], prev [zJ], high =0, a5 =0, rank =0; void open(){next [0] =1; for(int t =1; t <=n;++ t){next [t]=t +1; prev [t]=t -1; int q=t>>6;free[q]|=qm(1)<<(t&63);aI|=qm(1)<<q;}prev[n+1]=n;}void put(int x ){int q=x>>6;qm aA=free[q]&(~qm(0)<<(x&63 )); if(! aA){qm mask=aI&(~qm(0)<<(q+1 )); if(! mask){high=n +1; return;}q=__builtin_ctzll(mask);aA=free[q];}int j=q *64+__builtin_ctzll(aA);free[q]^=aA&-aA ;if(!free[q])aI^=qm(1)<<q;high =max( high,j );if( j<=a5){--rank ;if( j==a5)a5=prev [j];}next[prev [j]]=next [j];prev[next [j]]=prev [j];}int start(int d ){if( d<=0)return 1 ;while(rank<d)++rank,a5=next[a5];while(rank>d)--rank,a5=prev[a5];return a5+1 ;}};Bits bI(const int*eC,int k ){if( k<1||k>n)return{};int l=1,r=n+1- k;Bits im,aX,dK;for(int i =0; i< k ;++ i){ int x= eC [i] ;if( im [x]||aX [x])return{};l =max( l,qf[x]. l-i);r =min( r,qf[x]. r-i );if( l>r)return{};im .set( x);aX|=ca [x];dK|=aL [x];}aX&=~im;dK&=~im ;if((aX&dK).any())return{};int bu [zJ]{},link [zJ]{};for(int i=1;i <=n;++ i)if(! im
[i] ){if( aX [i])l =max( l,qf [i]. l+1 );if( dK [i])r =min( r,qf [i]. r-k);int d=aX [i]?1:qf [i]. r;link [i]= bu [d];bu [d] =i;}if( l>r)return{};Lot p;p.open (); int m =0, delta [zJ]{};for(int b =1; b <=n;++ b){for(int j=bu [b];j;j=link [j]){p.put(dK [j]?n+1:qf [j]. l);++ m;}int h=b-k+1 ;if(!m||p.high<h )continue; int lo=p.start(h-m),hi =min( b +1, p.high);assert(lo>=1&&lo<=hi);++ delta[lo];--delta[hi+1];}Bits ans;for(int t=1,v =0; t<=r ;++ t){v+=delta [t] ;if(!v&&t>=l)ans .set( t );} return ans ;}} namespace hJ{constexpr int Zf=20;using qm=unsigned;int N3 [zJ], N2 [zJ], cZ [zJ] [zJ], dd [zJ][Zf],di [zJ][Zf],aB [zJ], c4 [zJ] ;ll as,e5,i7;int N0;bool gn(double end){ for(int i=1;i <=n;++ i){ if(!(i&31)&&cpu()>end )return false; auto bI=bl::bI(&i,1 );if( bI.none())return false; int a=1,b=n ;while(!bI [a])++a ;while(!bI [b])--b;N3 [i]= a;N2 [i]= b;}fill(dl,dl+n +1, 0);for(int i=1;i <=n;++ i){ qf [i]. l=N3 [i];qf [i]. r=N2 [i] ;++ dl[N2 [i]];}return true;}ll er[Zf][2][1024];inline ll at(int s,int c,int j){return cZ[dd[s][c]][dd[s][j]];}bool bo(double end){ N0 =0; int id [zJ]={}, base [zJ]={}, N6 =0; fill(aB,aB+n +1, 0);fill(c4,c4+n +1, 0);for(int t =1; t <=n;++ t){for(int x =1; x <=n;++ x)if( qf[x]. l==t ){int h=__builtin_ctz(~qm(N6 )); if( h==Zf){N0=Zf +1; return false;}N0 =max( N0,h+1);id [x]=h;N6|=1<< h;for(int j=t;j<=qf[x]. r ;++ j) dd [j] [h]=x;c4[qf[x]. r]|=1<< h;}aB [t]=N6;N6^=c4 [t];}if( cpu()>end||!N0 )return false; ll N1=dR;for(int i=1;i <=n;++ i)for(int j =1; j<i ;++ j){int u=qf [i]. o*qf [j]. p,v=qf [j]. o*qf [i]. p;int ah=(aL [i] [j]||qf [i]. r<=qf [j]. l)?u:(aL [j] [i]||qf [j]. r<=qf [i]. l)?v:min( u,v);N1+=ah;cZ [i] [j] =max( 0,u-ah);cZ [j] [i] =max( 0,v-ah );} if( N1>zR )return false; const int size=1<< N0,aA=N0/2,lo=1<< aA,hi=size>>aA;int cE[Zf+1]={},bp =0, f4 =0; vector<int> key(size);for(int j =0; j< size ;++ j) key [j]=cE[__builtin_popcount( j)]++;for(int t =1; t <=n;++ t){f4+=__builtin_popcount( c4 [t]);base [t]=bp;bp+=cE[t-f4];}if( cpu()>end )return false; constexpr ll gz=1LL<< 61;vector< unsigned char>d7(bp);vector< ll> ai[]={vector< ll>(size,gz),vector< ll>(size,gz)};vector<int> aI[2];ai [0] [0]=N1;aI [0].push_back(0);for(int t =1; t <=n;++ t ){if( cpu()>end )return false; int a=(t-1)&1,b=1-a;aI [b] .clear (); ll constant[Zf];for(int h =0; h<N0 ;++ h)if( aB [t]>>h&1){int x= dd [t] [h],q =0; for(int y:qf[x]. aX)if( qf [y]. r>=t)q|=1<< id [y];di [t] [h]=q ;ll z =0; for(int j =1; j <=n;++ j)if( qf [j]. r>=t)z+=cZ [x] [j];constant [h]=z;for(int j =1; j<lo ;++ j) er [h] [0] [j]=er [h] [0][j&(j-1)]+at(t,h,__builtin_ctz( j )); for(int j =1; j<hi ;++ j) er [h][1][j]=er [h][1][j&(j-1)]+at(t,h,aA+__builtin_ctz( j));} for(int s:aI [a]){if(!(++as&8191)&&cpu()>end )return false; ll value=ai [a][s];ai [a][s]=gz;int aj=aB [t]&~s,cX=aj&c4 [t] ;if( cX ){if( cX&(cX-1))continue; aj=cX;}while(aj ){int h=__builtin_ctz( aj);aj&=aj-1 ;if( di [t] [h]&~s )continue; int next=(s|(1<< h))&~c4 [t] ;++ e5 ;ll v=value+constant [h]-er [h] [0][s&(lo-1)]-er [h][1][s>>aA];if( v>zR ){++ i7;continue;}if( v>=ai [b][next])continue; if( ai [b][next]==gz)aI [b].push_back(next);ai
[b][next]=v;d7[base [t]+key[next]]=h ;}} if( aI [b] .empty() )return false;}ab q=cur;int s =0; for(int i=n;i;--i ){int h=d7[base [i]+key[s]];q.a [i]= dd [i] [h];s=(s|c4 [i])^(1<< h );} q.assess (); if( s||q.c!=ai[n&1][0]||q.c>zR )return false; int rank [zJ] ={}; for(int i=1;i <=n;++ i){ int x= q.a [i] ;if(!x||x>n ||rank [x]||qf[x]. l>i||qf[x]. r<i )return false; for(int y:qf[x]. aX)if(! rank [y] )return false; rank[x] =i;}cur=q;retain (); return true;}void aE(double end){ if(! gn(end))return;cur=am;gG(end );if(!ak)bo(end );}}double bc [zJ]; void construct(double cG,bool iso=false ){int N5 [zJ], N9 [zJ] ={}; double iV [zJ] ;ll zs [zJ], P [zJ] ;for(int i= n -1; i >=0;--i){ int x= b5 [i];zs [x]=qf[x]. o;P [x]=qf[x]. p;N5 [x]=qf[x]. aX.size (); auto& s=qf[x]. suc ;if( s .size()>1)sort (s .begin(), s .end(),[&](int i,int j){return zs [i]*P [j]<zs [j]*P [i];});for(int y:s)if( qf [y]. aX .size()==1&&zs [x]*P [y]>zs [y]*P [x]){zs [x]+=zs [y];P [x]+=P [y];}bc [x]=iV [x]=5.*P [x]/(zs [x]+5.*P [x])+cG*(fJ()-.5 );if( iso)iV [x]=dS::pr [x]+cG*(fJ()-.5);N9 [x]=dl [x];}for(int t =1; t <=n;++ t ){int ay=t,q =0; while(ay<n&&(q+=N9[ay])<ay-t+1)++ay;double key=-1.e80;int x =0; for(int j =1; j <=n;++ j)if(! N5 [j]&&qf [j]. l<=t&&qf [j]. r<=ay&&iV [j]>key){x=j;key=iV [j];}assert(x);cur.a [t]=x;N5 [x]=-1;--N9[qf[x]. r];for(int y:qf[x]. suc)--N5 [y];}cur. assess (); retain ();}int ix [zJ], po [zJ], pp [zJ], bE [zJ], be [zJ]; int sl [zJ], sr [zJ]; aQ cU [zJ]; int gH [zJ]; inline int le(int x ){int v=bE [x] ;if( v)return v;v=qf[x]. l ;for(int y: qf[x]. aX)v =max( v,ix [y]+1);return bE [x]=v;}inline int ri(int x ){int v=be [x] ;if( v)return v;v=qf[x]. r ;for(int y: qf[x]. suc)v =min( v,ix [y]-1);return be [x]=v;}inline void bG(int l,int r,bool reset=false ){int*a=cur.a ;for(int i= l;i<=r ;++ i){ int x= a [i];eT&h=qf [x];ix [x] =i; po [i]= po [i-1]+h.o;pp [i]= pp [i-1]+h.p;sl [i]= i-h.l;sr [i]= h.r-i;cU [i-1]=za[a [i-1]][x];if(! reset){for(int u:h.aX)be [u] =0; for(int u:h.suc)bE [u] =0;}}cU[r]=za[a[r]][a[r +1]];}void reset(){memset(bE,0,sizeof bE);memset(be,0,sizeof be);bG(1,n,true );} inline bool shift(int b,int c,int d){if(! d)return true; int*z=d>0?sr:sl;int h=abs(d);for(int j=b +1; j<=c ;++ j) if( z [j]<h )return false; return true;}inline bool jO(int a,int b,int d ){if( b==a+1)return ri(cur.a [b])>=d ;for(int i= b;i>a;--i){ if( sr [i]<d-b )return false; for(int j:qf [cur.a [i]].suc)if( ix [j]>b&&ix [j]<=d )return false;}return true;}inline bool ej(int a,int c,int d ){if( c+1==d)return le(cur.a [d])<=a +1; for(int i=c +1; i<=d ;++ i){ if( sl [i]<c-a )return false; for(int j:qf [cur.a [i]].aX)if( ix [j]>a&&ix [j]<=c )return false;}return true;}struct cK{int a,b,c,d ;ll dc;aQ dx;inline bool ok()const{if( b==c ){if( b-a<=d-c)return jO(a,b,d)&&shift(c,d,a-b);return ej(a,c,d)&&shift(a,b,d-c );} return jO(a,b,d)&&ej(a,c,d)&&shift(b,c,d-c-(b-a));} inline void g3(){int *p=cur.a ;if( b==c){dx=za [p [a]][p[b +1]]+za[p [b]][p[d +1]]+za[p [d]][p[a+1]]-cU [a]-cU [b]-cU [d];dc=ll( po [d]-po [b])*(pp[b]-pp[a])-ll( po[b]-po[a])*(pp [d]-pp [b] );} else{dx=za [p [a]][p[c +1]]+za[p [d]][p[b +1]]+za[p[c]][p[a+1]]+za[p [b]][p[d +1]]-cU [a]-cU [b]-cU[c]-cU [d];dc=ll( po [d]-po [b])
*(pp[b]-pp[a])-ll( po[b]-po[a])*(pp [d]-pp [b])+ll( po [d]-po[c])*(pp[c]-pp [b])-ll( po[c]-po [b])*(pp [d]-pp[c]);}}inline void apply(){int *p=cur.a;int x= b-a,y=c-b,z=d-c;if(! y ){if( x<=z){memcpy(gH,p+a +1, x*4);memmove(p+a+1, p+b +1, z*4);memcpy(p+a+z +1, gH,x*4 );} else{memcpy(gH,p+b +1, z*4);memmove(p+a+z +1, p+a +1, x*4);memcpy(p+a +1, gH,z*4 );}}else if( x==z){for(int i=1;i<= x ;++ i)swap(p[a+i],p[c+i]);} else{memcpy(gH,p+a +1, x*4);memcpy(gH+x,p+c +1, z*4);memmove(p+a+z +1, p+b +1, y*4);memcpy(p+a +1, gH+x,z*4);memcpy(p+c+z-x +1, gH,x*4 );} cur. g+=dx.g;cur. e+=dx.e;cur. c+=dc ;if( y&&x==z ){int u=po [b],v=pp [b];bG(a +1, b);u=po [b]-u;v=pp [b]-v ;for(int k=b +1; k<=c ;++ k){po [k]+=u;pp [k]+=v;}bG(c +1, d );} else bG(a +1, d );}};double aa =1; int gq [zJ], hy [zJ] [zJ]; void ie(double ar){double s =0, s2 =0; int count =0; for(int i=1;i <=n;++ i){ auto h =[&](int j){return za [i] [j].g-ar*.000002* za [i] [j].e;};int t =0; for(int j =1; j <=n;++ j)if( i!=j&&!ca [i] [j]&&qf [i]. l+1<=qf [j]. r&&qf [j]. l<=qf [i]. r+1 ){if( aL [i] [j]&&(aL [i]&ca [j]).any())continue; hy [i][t ++]= j;s+=h(j);s2+=h(j)*h(j);++ count;}sort(hy [i],hy [i]+t,[&](int x,int y){return h(x)>h(y );});gq [i]= t;}if( count)aa =max( 50.,sqrt(max( 0.,s2/count-(s/count)*(s/count))));} inline int c3(int h ){int t=ek()& 7 ;if( t<2)return h ;if( t<5)return min( h,12 );if( t==5)return min( h,4);return 1+aV(h );} inline int length(){return 1+__builtin_ctz((ek()& 0x3fff)|0x4000 );} inline bool gl(cK&u,int f7 ){int i=1+aV(n),x=cur.a [i] ;if( f7<4){bool i9=ek()& 1;int h=i9?ri(x)-i:i-le(x );if( h<1 )return false; int j=1+aV(c3(h )); if( i9){u.a=i-1;u.b=u. c =i; u.d=i+j;}else{u.a=i-j -1; u.b=u. c=i-1;u.d =i;}if( f7>=2&&j>1 ){if( i9)u.c=u.d -1; else u.b=u. a+1 ;}} else if( f7<8 ){if( i==n )return false; int j=i+1 +aV(c3(n-i )); u.a=i-1;u.d=j ;if( f7<6 ){if( ek()& 1)u.c=u.b =min( i+length()-1,j-1);else u.b=u. c =max( i,j-length());} else{int l=length(),r=(ek()& 1)?l:length (); if( l+r>j-i+1 )return false; u.b=u. a+l;u.c=u.d-r ;}} else{int k=gq [x] ;if(!k )return false; int v=hy [x][aV(min( k,8+aV(48)))];int j=ix [v] ;if( i+1==j )return false; int t=length (); if( i+1<j ){if( ek()& 1){u.a =i; u.b=u. c=j -1; u.d =min( n,j+t-1 );} else{u.a =max( 0,i-t);u.b=u. c =i; u.d=j-1 ;}} else{u.a=j -1; u.d =i; u.b=u. c=(ek()& 1)?min( i-1,j+t-1):max( j,i-t );}}return true;}ll iN =0, ia =0, fT =0; double g9[65536];void eV(double start,double ax,bool ai){if(!(ax>start))return;double d9=ai?2.5e8:aa*.65;double fG=ai?4e4:aa*.038 ;for(int hV =0; ;++ hV){double f=(cpu()-start)/(ax-start );if(!(f<1.))break; double Xf=d9*pow(fG/d9,f);for(int k =0; k<4096 ;++ k){cK v ;++ iN ;if(!gl(v,aV(ai?8:12))||!v.ok())continue ;++ ia
;v.g3 (); if(! ai&&cur. c+v.dc>zR )continue; double fa=ai?-double(v.dc):v.dx.g-max( cur. g,1000)*(.000002* v.dx.e+v.dc*bv);if( fa<0&&fa<Xf*g9[ek()& 65535])continue; v.apply();++ fT;retain (); if( ai&&ak)return ;}}}alignas(64)int zP [zJ] [zJ], aO [zJ]; double ar;namespace hO{int lo [zJ], hi [zJ], k0 [zJ], delta [zJ] [zJ] ;ll y0 [zJ] [zJ]; void load(){for(int x =1; x<=n; x++){int a =0, b =0; ll z =0; for(int i=1;i<=n ;i ++) if( i!=x ){int c=qf [i]. o*qf[x]. p,d=qf[x]. o*qf [i]. p ;if( ca [x] [i]||qf [i]. r<=qf[x]. l ){++ a;}else if(! aL [x] [i]&&qf[x]. r>qf [i]. l){delta [x][b ++]= c-d;z+=max( 0,d-c );}}k0 [x]=a;lo [x] =max( a,qf[x]. l-1);hi [x] =min( a+b,qf[x]. r-1);sort(delta [x],delta [x]+b);y0 [x] [a]=z;for(int t =0; t<b;t ++) y0 [x][a+t+1]=y0 [x][a+t]+delta [x] [t] ;}} ll i5(int x,int y ){int a =max( lo [x],lo [y]-1),b =min( hi [x],hi [y]-1 );if( a>b)return 1LL<< 55 ;while(a<b ){int t=(a+b)/2 ;if( delta [x][t-k0 [x]]+delta [y][t+1-k0 [y]]<0)a=t +1; else b=t;}int d=aL [x] [y]||qf[x]. r<=qf [y]. l?0:max( 0,qf[x]. o*qf [y]. p-qf [y]. o*qf[x]. p);return max<ll>(d,y0 [x] [a]+y0 [y][a+1]-d );}}int wk [zJ] [zJ]; void h8(){ar =max( cur. g,1);int u [zJ]={}, v [zJ] ={}; static bool ND [zJ] [zJ]; for(int x =1; x <=n;++ x)for(int t =0; t<gq [x] ;++ t)ND [x][hy [x] [t]]=true;for(int x =0; x <=n;++ x)for(int y =0; y <=n;++ y)zP [x] [y]=za [x] [y].g-lround(.000002* ar*za [x] [y].e);hO::load (); for(int x =1; x<=n; x ++) for(int j =0; j<gq [x];j++){int y= hy [x] [j];wk [x] [y]=lround(min( aa*.47,hO::i5(x,y)*(ar*bv*.22))); zP [x] [y]-=wk [x] [y];}for(int it =0; it<3 ;++ it){for(int x =1; x <=n;++ x ){int a [zJ], t =0; for(int y =1; y <=n;++ y)if( ND [x] [y])a[t ++]= zP [x] [y]-v [y] ;if( t ){int h =min( 3,(t-1)/5);nth_element(a,a+h,a+t,greater<int>()); u [x]=a [h] ;}} for(int y =1; y <=n;++ y ){int a [zJ], t =0; for(int x =1; x <=n;++ x)if( ND [x] [y])a[t ++]= zP [x] [y]-u [x] ;if( t ){int h =min( 3,(t-1)/5);nth_element(a,a+h,a+t,greater<int>()); v [y]=a [h] ;}}}u [0]=-accumulate(v +1, v+n +1, 0)/n;v [0]=-accumulate(u +1, u+n +1, 0)/n;for(int x =0; x <=n;++ x)for(int y =0; y <=n;++ y)zP [x] [y]-=u [x]+v [y]-wk [x] [y];}alignas(64)float cG[8192];inline double jitter(){uint32_t u=ek(),j=u&4095 ;if( j==4095)j=4096+((u>>12)&4095);return cG [j];}
namespace Ribbon {
struct Prev {short j,end;};
static Prev back[zJ][zJ];
static double dp[zJ][zJ], weight[zJ][zJ];
static int pos[zJ],po0[zJ],pp0[zJ];
static long long choices;
static int pieces,maxspan;
static constexpr double lose=-1e90;
void prep(double scale,double eta=0) {
 for(int i=0;i<=n;i++)for(int j=0;j<=n;j++)
 weight[i][j]=za[i][j].g-scale*.000002*za[i][j].e+(eta&&i&&j?eta*jitter():0.);
}
double solve(const ab &base,int h,ab &t,double lambda,int area=500000){
 const int *p=base.a;
 h=min(h,n);
 for(int i=1;i<=n;++i){
  int x=p[i];pos[x]=i;
  pp0[i]=pp0[i-1]+qf[x].p;po0[i]=po0[i-1]+qf[x].o;
  fill(dp[i]+max(1,i-h+1),dp[i]+i+1,lose);
 }
 dp[0][0]=0;
 for(int i=0;i<n;i++){
  int limit=min(n,i+h),room=h;
  const double* val=dp[i];
  for(int b=i;b<limit;++b){
   if(b!=i){
    room=min(room,qf[p[b]].r-b);
    if(!room)break;
    if(qf[p[b+1]].l>i+1)continue;
   }
   int best=i;double w=val[i]+weight[p[i]][p[b+1]];
   for(int u=max(1,i-h+1);u<i;u++){
    double v=val[u]+weight[p[u]][p[b+1]];
    if(v>w)w=v,best=u;
   }
   w-=weight[p[i]][p[i+1]];
   if(b==i){
    dp[i+1][i+1]=w;
    back[i+1][i+1]={short(i),short(best)};
    continue;
   }
   w-=weight[p[b]][p[b+1]];
   int sz=b-i,top=min(limit,b+min(room,area/sz));
   int op=po0[b]-po0[i],pr=pp0[b]-pp0[i];
   for(int d=b+1;d<=top;d++){
    int x=p[d];if(qf[x].l>d-sz)break;
    bool bad=false;
    for(int y:qf[x].aX) if(pos[y]>i&&pos[y]<=b){bad=true;break;}
    if(bad)break;
    ++choices;
    ll dc=ll(po0[d]-po0[b])*pr-ll(pp0[d]-pp0[b])*op;
    double s=w+weight[x][p[i+1]]-lambda*dc;
    if(s>dp[d][b])dp[d][b]=s,back[d][b]={short(i),short(best)};
   }
  }
 }
 int k=n;double ans=dp[n][n];
 for(int b=max(1,n-h+1);b<n;b++){
   double v=dp[n][b]+weight[p[b]][0]-weight[p[n]][0];
   if(v>ans)k=b,ans=v;
 }
 t=base;pieces=maxspan=0;
 for(int d=n;d;){
  auto [i,u]=back[d][k];
  if(k!=d){
   ++pieces;maxspan=max(maxspan,d-i);
   rotate(t.a+i+1,t.a+k+1,t.a+d+1);
  }
  d=i;k=u;
 }
 t.assess();return ans;
}
}


#pragma GCC push_options
#pragma GCC optimize("O3,no-unroll-loops")
namespace Canopy {
constexpr int H=64,K=9,B=22;
struct Label{
 double value,order;
 ll fee;
 short head,tail,lo,hi,mid;
 unsigned short a,b;
};
struct List{
 Label z[K];int used;
 inline void add(int cap,double v,ll fee,int x,int y,int a,int b,int sep,int i,int j){
  if(a>b)return;
  double q=v-(a>0||b<0?.25*aa:0.);
  if(used==cap&&q<=z[used-1].order)return;
  int at=used;
  for(int h=1;h<used;h++)if(z[h].head==x&&z[h].tail==y){
   if(z[h].order>=q)return;
   at=h;break;
  }
  if(at==cap)--at;
  else if(at==used)++used;
  while(at>1&&q>z[at-1].order){z[at]=z[at-1];--at;}
  z[at]={v,q,fee,short(x),short(y),short(a),short(b),short(sep),(unsigned short)i,(unsigned short)j};
 }
};
struct Last {double value;ll cost;int tail,l,from,id;};
struct Chain{
 Last z[B];int used;
 inline void add(double v,ll fee,int y,int l,int parent,int idx){
  if(used==B&&v<=z[used-1].value)return;
  int at=used;
  for(int i=1;i<used;++i)if(z[i].tail==y){
   if(z[i].value>=v)return;at=i;break;
  }
  if(at==B)--at;else if(at==used)++used;
  while(at>1&&v>z[at-1].value){z[at]=z[at-1];--at;}
  z[at]={v,fee,y,l,parent,idx};
 }
};
List bank[zJ][H+1];
Chain prefix[zJ];int stop[zJ][H+1];
int *p;double price;int w[zJ][zJ];ll offered=0,landed=0,passes=0;
void unpack(int l,int r,int which,int* dest){
 const auto &q=bank[l][r-l+1].z[which];
 if(!q.mid){memcpy(dest,p+l,4*(r-l+1));return;}
 int m=abs(q.mid);
 if(q.mid>0){unpack(l,m,q.a,dest);unpack(m+1,r,q.b,dest+m-l+1);}
 else{unpack(m+1,r,q.b,dest);unpack(l,m,q.a,dest+r-m);}
}
bool cycle(ab &source,ab &result,int span,int keep,double end,double noise=0.){
 cur=source;reset();p=source.a;
 for(int m=1;m<=n;m++){
  int mx=n+1;
  for(int j=m;j>=max(1,m-span+1);j--){
   for(int x:qf[p[j]].suc)if(ix[x]>m)mx=min(mx,ix[x]);
   stop[m][m-j+1]=mx;
  }
 }
 for(int i=0;i<=n;i++)for(int j=0;j<=n;j++)w[i][j]=zP[i][j]+int(noise?noise*jitter():0.);
 price=max(1,source.g)*bv;
 prefix[0].used=1;
 for(int r=1;r<=n;r++){
  if(cpu()>end)return false;
  auto &top=prefix[r];top.used=1;top.z[0]={0,0,p[r],r,0,0};
  int left=1-r,right=n-r;
  for(int h=1;h<=min(r,span);h++){
   int l=r-h+1;
   left=max(left,qf[p[l]].l-l);right=min(right,qf[p[l]].r-l);
   List &dst=bank[l][h];
   dst.used=1;dst.z[0]={0,0,0,short(p[l]),short(p[r]),short(left),short(right),0,0,0};
   for(int m=l;m<r;m++){
    int a=m-l+1,b=r-m;const auto &L=bank[l][a],&R=bank[m+1][b];
    int gone=w[p[m]][p[m+1]];
    bool inv=stop[m][a]>r;
    ll dc=ll(po[r]-po[m])*(pp[m]-pp[l-1])-ll(po[m]-po[l-1])*(pp[r]-pp[m]);
    double carry=price*dc;
    for(int i=0;i<L.used;i++){
     const auto&x=L.z[i];
     int llx=x.lo,rrx=x.hi;
     for(int j=0;j<R.used;j++){
      const auto&y=R.z[j];
      double v=x.value+y.value-gone;ll fee=x.fee+y.fee;
      if(i||j)dst.add(keep,v+w[x.tail][y.head],fee,x.head,y.tail,max(llx,int(y.lo)),min(rrx,int(y.hi)),m,i,j);
      if(inv)dst.add(keep,v+w[y.tail][x.head]-carry,fee+dc,y.head,x.tail,max(llx-b,int(y.lo)+a),min(rrx-b,int(y.hi)+a),-m,i,j);
     }
    }
   }
   const auto &pre=prefix[l-1];
   for(int j=0;j<dst.used;j++){
    auto &x=dst.z[j];if(x.lo>0||x.hi<0)continue;
    double gain=x.value-w[p[l-1]][p[l]];
    int z=-1;double value=-1.e100;
    for(int k=0;k<pre.used;k++){
     auto &u=pre.z[k];double v=gain+u.value+w[u.tail][x.head];
     if(v>value){value=v;z=k;}
    }
    if(z>=0)top.add(value,pre.z[z].cost+x.fee,x.tail,l,z,j);
   }
  }
 }
 ++passes;double value=-1.e90;int pick=-1;
 for(int k=0;k<prefix[n].used;k++){
  auto &q=prefix[n].z[k];double v=q.value+w[q.tail][0]-w[p[n]][0];
  if(source.c+q.cost<=zR&&v>value)pick=k,value=v;
 }
 if(pick<0)return false;result=source;
 const auto &last=prefix[n].z[pick];
 for(int r=n,which=pick;r;){
  const auto &q=prefix[r].z[which];
  unpack(q.l,r,q.id,result.a+q.l);
  which=q.from;r=q.l-1;
 }
 result.assess();
 if(source.c+last.cost!=result.c||result.c>zR)return false;
 return true;
}
void build(double end){
 if(!ak||cpu()+.006>end)return;
 cur=ah;reset();ie(Zg+88000.*n);
 int g=cur.g;cur.g=max(g,Zg+87500*n);
 h8();cur.g=g;
 for(int i=0;i<4096;i++){
  cG[i]=-log(-log((i+.5)/4096.));cG[i+4096]=-log(-log((4095.+(i+.5)/4096.)/4096.));
 }
 int dry=0;
 for(int it=0;it<150&&cpu()+.002<end&&dry<3;it++){
  int h=it==0?14:it==1?18:it%3==0?32:16+aV(10);
  int cap=it==0?6:(h>24?4:6);
  ab source=ah,t;
  if(!cycle(source,t,h,cap,end))break;
  ++offered;
  if(t.value()>ag+1e-13){cur=t;retain();++landed;dry=0;}
  else ++dry;
 }
}
}
#pragma GCC pop_options


int main(){
 read();am.c=1LL<<62;construct(0.);
 for(int i=0;i<8&&(!ak||i<2);i++)construct(fJ()*.25);
 Canopy::build(.42);
 fprintf(stderr,"%lld %lld %lld %.6f %.8f\n",Canopy::passes,Canopy::offered,Canopy::landed,cpu(),100*exp(ag)/(Zg+100000.*(n-1)));
 auto &s=ak?ah:am;for(int i=1;i<=n;i++)printf("%d%c",s.a[i]," \n"[i==n]);
}