// Original CF2291A only: exact two-deletion local neighbourhood, never an unrestricted solver.
// CLI: feasible-root-word [all]. In "all" emit every labelled geometric placement (for tiny independent checks).
#include <bits/stdc++.h>
using namespace std;using ll=long long;using Z=__int128_t;const int N=504,BS=16;
int n,L0,ord[N],at[N],o[N],p[N],l[N],r[N],S[N][N],R[N][N],D[N][N],pre1[N],pre2[N],suc1[N],suc2[N];ll B,fixedC,rc;int Q,rg,rr0;bool listAll;
int slot[N],ou[N],pw[N],lastbad[N],m,first0,last2;ll c0;int g0,r0;Z wc,wsg,wr;
struct Val{ll c;int g,r;Z tan;};Val av[N];
int origI,origJ,xid,yid;struct Counters{ll domains=0,geom=0,aff=0,tan=0,blocks=0;};Counters cnt[2];
ll minC[(N+BS-1)/BS],maxC[(N+BS-1)/BS],sortedC[(N+BS-1)/BS][BS];Z maxT[(N+BS-1)/BS];
int cv(string s){auto z=s.find('.');if(z==string::npos)return stoi(s)*1000;auto d=s.substr(z+1);while(d.size()<3)d+='0';return (z?stoi(s.substr(0,z))*1000:0)+(d.empty()?0:stoi(d));}
int remap(int k){return k-(k>origI)-(k>origJ);}
int loG(int x,int other){return remap(pre1[x]==other?pre2[x]:pre1[x]);}
int hiG(int x,int other){return remap(suc1[x]==other?suc2[x]:suc1[x])-1;}
Val entry(int x,int g){ll c=ll(ou[g])*p[x]+ll(pw[m]-pw[g])*o[x];int a=slot[g],b=slot[g+1];int dg=S[a][x]+S[x][b]-S[a][b],dr=R[a][x]+R[x][b]-R[a][b];return {c,dg,dr,Z(dg)*wsg-Z(c)*wc-Z(dr)*wr};}
long double best=0;int chosen[5]{-1,-1,-1,-1,-1};ll bc;int bg,br;

struct Credit {array<int,5> id;ll dc;int dg,dr;long double price=-1e99L;};
static Credit localBest[2][3];static int K=12;static long long overTan[2],overReal[2],movedBoth[2];
struct LessCredit{bool operator()(const Credit&a,const Credit&b)const{return a.price!=b.price?a.price>b.price:a.id<b.id;}};
static priority_queue<Credit,vector<Credit>,LessCredit> reservoir[2][3];
static void settle(){for(int l=0;l<2;l++)for(int k=0;k<3;k++){auto& v=localBest[l][k];if(v.price>-1e98L){auto& q=reservoir[l][k];if(q.size()<K)q.push(v);else if(LessCredit{}(v,q.top())){q.pop();q.push(v);}v=Credit{};}}}
static void over(int x,int y,int g,int h,ll dc,int dg,int dr,Z tang,int collision){if(tang<=0||rg+dg<=0)return;++overTan[collision];long double f=log1pl((long double)dg/rg)-(long double)dc/B-(long double)dr/500000;if(f<=0)return;++overReal[collision];int px=at[x]-1-(at[y]<at[x]),py=at[y]-1-(at[x]<at[y]);if(g==px||h==py)return;++movedBoth[collision];long double credit=(long double)(rc+dc-B)/B;for(int k=0;k<3;k++){long double price=f-credit*(k==0?0.:k==1?2.:8.);auto& z=localBest[collision][k];if(price>z.price)z={{origI,origJ,x,g,h},dc,dg,dr,price};}}

void consider(int x,int y,int g,int h,Val a,Val b,ll ce,int ge,int re,Z tang,bool merged){auto& z=cnt[merged];ll cost=a.c+b.c+ce;int dg=a.g+b.g+ge,dr=a.r+b.r+re;bool ok=cost<=B;if(listAll)cout<<"A "<<origI<<' '<<origJ<<' '<<x<<' '<<g<<' '<<h<<' '<<cost-rc<<' '<<dg<<' '<<dr<<' '<<ok<<'\n';if(!ok){over(x,y,g,h,cost-rc,dg,dr,tang,merged);return;}++z.aff;if(tang<=0||rg+dg<=0)return;++z.tan;cout<<"T "<<origI<<' '<<origJ<<' '<<x<<' '<<g<<' '<<h<<' '<<cost-rc<<' '<<dg<<' '<<dr<<'\n';long double d=log1pl((long double)dg/rg)-(long double)(cost-rc)/B-(long double)dr/500000;if(d>best){best=d;chosen[0]=origI;chosen[1]=origJ;chosen[2]=x;chosen[3]=g;chosen[4]=h;bc=cost-rc;bg=dg;br=dr;}}
void runOrder(int x,int y,int ix,int iy){if(D[y][x])return;int ax=max({0,loG(x,iy),l[x]-1}),az=min({m,hiG(x,iy),r[x]-1,first0-1});int bx=max({0,loG(y,ix),l[y]-2,last2}),bz=min({m,hiG(y,ix),r[y]-2});if(ax>az||bx>bz||ax>bz)return;int startFull=(ax+BS-1)/BS,stopFull=(az+1)/BS;
 for(int g=ax;g<=az;g++)av[g]=entry(x,g);
 if(!listAll)for(int k=startFull;k<stopFull;k++){int b=k*BS;maxT[k]=av[b].tan;minC[k]=maxC[k]=av[b].c;for(int j=0;j<BS;j++){auto a=av[b+j];sortedC[k][j]=a.c;minC[k]=min(minC[k],a.c);maxC[k]=max(maxC[k],a.c);maxT[k]=max(maxT[k],a.tan);}sort(sortedC[k],sortedC[k]+BS);}
 ll ce=c0+ll(o[x])*p[y];int ge=g0-rg,re=r0-rr0;Z base=Z(ge)*wsg-Z(ce-rc)*wc-Z(re)*wr;bool had[2]{};
 for(int h=bx;h<=bz;h++){int lo=max(ax,lastbad[h]),hi=min(az,h);if(lo>hi)continue;Val b=entry(y,h);Z bt=base+b.tan;
  if(hi==h){int left=slot[h],right=slot[h+1];int cg=S[x][y]+S[left][right]-S[x][right]-S[left][y],cr=R[x][y]+R[left][right]-R[x][right]-R[left][y];++cnt[1].geom;had[1]=1;consider(x,y,h,h,av[h],b,ce,ge+cg,re+cr,bt+av[h].tan+Z(cg)*wsg-Z(cr)*wr,true);--hi;}
  if(lo>hi)continue;cnt[0].geom+=hi-lo+1;had[0]=1;int g=lo;ll limit=B-ce-b.c;
  auto each=[&](int k){consider(x,y,k,h,av[k],b,ce,ge,re,bt+av[k].tan,false);};
  if(!listAll){while(g<=hi&&(g%BS))each(g++);while(g+BS-1<=hi){int k=g/BS;assert(k>=startFull&&k<stopFull);if(maxT[k]+bt<=0){cnt[0].aff+=maxC[k]<=limit?BS:int(upper_bound(sortedC[k],sortedC[k]+BS,limit)-sortedC[k]);++cnt[0].blocks;g+=BS;continue;}for(int u=0;u<BS;u++)each(g++);}}while(g<=hi)each(g++);
 }for(int j=0;j<2;j++)cnt[j].domains+=had[j];
}
int main(int argc,char**argv){if(argc<2||argc>3)return 2;listAll=argc==3&&string(argv[2])=="all";ios::sync_with_stdio(false);cin.tie(nullptr);if(!(cin>>n>>L0>>B)||n<1||n>500)return 2;string s;
 for(int x=1;x<=n;x++){int q;cin>>s>>o[x]>>p[x]>>q;Q+=cv(s);fixedC+=ll(p[x])*L0+ll(q)*o[x];}for(int i=1;i<=n;i++)for(int j=1;j<=n;j++){cin>>s;S[i][j]=cv(s);}for(int i=1;i<=n;i++)for(int j=1;j<=n;j++){cin>>s;R[i][j]=cv(s);}int M;cin>>M;vector<pair<int,int>> edges;for(int i=0;i<M;i++){int a,b;cin>>a>>b;if(!D[a][b]){edges.emplace_back(a,b);D[a][b]=1;}}for(int i=1;i<=n;i++)cin>>l[i]>>r[i];if(!cin)return 3;
 ifstream rt(argv[1]);rc=fixedC;rg=Q;int sumO=0;for(int i=1;i<=n;i++){int x;rt>>x;if(!rt||x<1||x>n||at[x]||i<l[x]||i>r[x])return 4;ord[i]=x;at[x]=i;rc+=ll(sumO)*p[x];sumO+=o[x];rg+=S[ord[i-1]][x];rr0+=R[ord[i-1]][x];}if(rc>B||rg<=0)return 4;wsg=Z(B)*500000;wc=Z(rg)*500000;wr=Z(rg)*B;fill(suc1,suc1+N,n+1);fill(suc2,suc2+N,n+1);
 for(auto [x,y]:edges){int a=at[x],b=at[y];if(a>=b)return 4;if(a>pre1[y])pre2[y]=pre1[y],pre1[y]=a;else pre2[y]=max(pre2[y],a);if(b<suc1[x])suc2[x]=suc1[x],suc1[x]=b;else suc2[x]=min(suc2[x],b);}
 for(origI=1;origI<=n;origI++)for(origJ=origI+1;origJ<=n;origJ++){m=n-2;first0=m+1;last2=0;c0=fixedC;g0=Q;r0=0;slot[0]=slot[m+1]=0;int h=0;for(int t=1;t<=n;t++)if(t!=origI&&t!=origJ){int x=ord[t],b=slot[h];++h;slot[h]=x;c0+=ll(ou[h-1])*p[x];ou[h]=ou[h-1]+o[x];pw[h]=pw[h-1]+p[x];g0+=S[b][x];r0+=R[b][x];if(h<l[x]||h>r[x])first0=min(first0,h);if(h+2<l[x]||h+2>r[x])last2=h;lastbad[h]=(h+1<l[x]||h+1>r[x])?h:lastbad[h-1];}int x=ord[origI],y=ord[origJ];runOrder(x,y,origI,origJ);runOrder(y,x,origJ,origI);settle();}

 for(int l=0;l<2;l++){cout<<"CREDIT "<<l<<' '<<overTan[l]<<' '<<overReal[l]<<' '<<movedBoth[l]<<'\n';map<array<int,5>,pair<int,Credit>> out;for(int k=0;k<3;k++){auto& q=reservoir[l][k];while(!q.empty()){auto v=q.top();q.pop();auto& a=out[v.id];a.first|=1<<k;a.second=v;}}for(auto& [key,c]:out){cout<<"E "<<l<<' '<<c.first;for(int t:key)cout<<' '<<t;cout<<' '<<c.second.dc<<' '<<c.second.dg<<' '<<c.second.dr<<'\n';}}
 cout<<"ROOT "<<rc<<' '<<rg<<' '<<rr0<<' '<<B<<'\n';for(int i=0;i<2;i++)cout<<"COUNTS "<<i<<' '<<cnt[i].domains<<' '<<cnt[i].geom<<' '<<cnt[i].aff<<' '<<cnt[i].tan<<' '<<cnt[i].blocks<<'\n';cout<<"BEST";for(int x:chosen)cout<<' '<<x;cout<<' '<<bc<<' '<<bg<<' '<<br<<'\n';
}
