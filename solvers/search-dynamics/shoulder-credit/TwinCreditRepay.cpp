// Offline CF2291A diagnostic on an explicitly supplied feasible word. No general exact solver or future data.
#include <bits/stdc++.h>
using namespace std;using ll=long long;using Wide=__int128_t;constexpr int MX=503;
int n,L0,ord[MX],at[MX],o[MX],p[MX],lwin[MX],rwin[MX],S[MX][MX],R[MX][MX],O[MX],P[MX];ll B,fixedC,rootC;int Q,rootG,rootR;vector<int> pred[MX],succ[MX];int hiA[MX][MX],lowB[MX][MX],hiB[MX][MX],slackLeft[MX][MX],slackRight[MX][MX];
int mm(string a){auto t=a.find('.');if(t==string::npos)return stoi(a)*1000;int mul=1;auto v=a.substr(t+1);while(v.size()<3)v+='0';return (t?stoi(a.substr(0,t)):0)*1000+(v.empty()?0:stoi(v));}

struct Move {int a=-1,b=-1,c=-1,d=-1;ll dc=0;int dg=0,dr=0;auto key() const {return array<int,4>{a,b,c,d};}};
static int cat(int b,int c,ll t){return 2*(t>B)+(c>b);}
using U=uint64_t;
static U mix(U x){x+=0x9e3779b97f4a7c15ULL;x=(x^(x>>30))*0xbf58476d1ce4e5b9ULL;x=(x^(x>>27))*0x94d049bb133111ebULL;return x^(x>>31);}
static long double value(ll c,int g,int r,ll oc,int og,int orr){if(og<=0)return g>0?1.L:0.L;if(g<=0)return -1.e70L;return log1pl((long double)(g-og)/og)-(long double)(c-oc)/B-(long double)(r-orr)/500000;}
static vector<int> mutate(const vector<int>& w,Move q){vector<int> a;a.reserve(n);auto seg=[&](int l,int r){a.insert(a.end(),w.begin()+l,w.begin()+r);};seg(0,q.a);seg(q.c,q.d);seg(q.b,q.c);seg(q.a,q.b);seg(q.d,n);return a;}
int prepare(const vector<int>&word){memset(at,0,sizeof at);rootC=fixedC;rootG=Q;rootR=0;
 for(int k=1;k<=n;k++){int id=word[k-1];if(id<1||id>n||at[id]||!(lwin[id]<=k&&k<=rwin[id]))return 4;ord[k]=id;at[id]=k;rootC+=ll(O[k-1])*p[id];O[k]=O[k-1]+o[id];P[k]=P[k-1]+p[id];if(k>1){rootG+=S[ord[k-1]][id];rootR+=R[ord[k-1]][id];}}
 for(int x=1;x<=n;x++)for(int y:succ[x])if(at[x]>=at[y])return 4;
 for(int r=1;r<=n;r++){int early=n+1,sl=n,sr=n;for(int l=r;l;l--){int x=ord[l];sl=min(sl,l-lwin[x]);sr=min(sr,rwin[x]-l);for(int y:succ[x])if(at[y]>r)early=min(early,at[y]);slackLeft[l][r]=sl;slackRight[l][r]=sr;hiA[l][r]=min(early-1,r+sr);}}
 for(int l=1;l<=n;l++){int late=0;for(int r=l;r<=n;r++){for(int y:pred[ord[r]])if(at[y]<l)late=max(late,at[y]);lowB[l][r]=max(late,l-1-slackLeft[l][r]);}}
 for(int c=1;c<n;c++){int d=c;for(int a=0;a<c;a++){while(d<n&&lowB[c+1][d+1]<=a)++d;hiB[c][a]=d;}}
return 0;}
template<class F>void walk(F&& check){
 for(int a=0;a<n;a++)for(int b=a+1;b<n;b++){int upper=hiA[a+1][b];if(upper<=b)continue;int firstO=O[b]-O[a],firstP=P[b]-P[a],x=ord[a],y=ord[a+1],u=ord[b],v0=ord[b+1];
  int last=min(upper,hiB[b][a]);for(int d=b+1;d<=last;d++){int h=ord[d],k=ord[d+1];ll dc=ll(O[d]-O[b])*firstP-ll(firstO)*(P[d]-P[b]);int dg=S[x][v0]+S[h][y]+S[u][k]-S[x][y]-S[u][v0]-S[h][k];int dr=R[x][v0]+R[h][y]+R[u][k]-R[x][y]-R[u][v0]-R[h][k];check(a,b,b,d,dc,dg,dr);}
  for(int c=b+1;c<upper;c++){int lo=c+max(1,b-a-slackLeft[b+1][c]);int hi=min({upper,hiB[c][a],c+b-a+slackRight[b+1][c]});if(lo>hi)continue;int h=ord[c],k=ord[c+1],mO=O[c]-O[b],mP=P[c]-P[b];ll base=ll(mO)*firstP-ll(firstO)*mP;int fixedG0=S[x][k]+S[h][y]-S[x][y]-S[u][v0]-S[h][k];int fixedR0=R[x][k]+R[h][y]-R[x][y]-R[u][v0]-R[h][k];
   for(int d=lo;d<=hi;d++){int f=ord[d],t=ord[d+1];ll dc=base+ll(O[d]-O[c])*(firstP+mP)-ll(firstO+mO)*(P[d]-P[c]);check(a,b,c,d,dc,fixedG0+S[f][v0]+S[u][t]-S[f][t],fixedR0+R[f][v0]+R[u][t]-R[f][t]);}
  }}
}

int main(int argc,char**argv){if(argc!=3)return 2;ios::sync_with_stdio(false);cin.tie(nullptr);if(!(cin>>n>>L0>>B)||n<1||n>500)return 2;string v; for(int i=1;i<=n;i++){int q;cin>>v>>o[i]>>p[i]>>q;Q+=mm(v);fixedC+=ll(L0)*p[i]+ll(o[i])*q;}for(int i=1;i<=n;i++)for(int j=1;j<=n;j++){cin>>v;S[i][j]=mm(v);}for(int i=1;i<=n;i++)for(int j=1;j<=n;j++){cin>>v;R[i][j]=mm(v);}int m;cin>>m;for(int i=0;i<m;i++){int x,y;cin>>x>>y;succ[x].push_back(y);pred[y].push_back(x);}for(int i=1;i<=n;i++)cin>>lwin[i]>>rwin[i];
 if(!cin)return 3;ifstream fi(argv[1]);vector<int>saved(n),cur(n);for(int& z:saved)if(!(fi>>z))return 3;if(prepare(saved)||rootC>B||rootG<=0)return 4;ll oc=rootC;int og=rootG,orr=rootR;Wide fG=Wide(B)*500000,fC=Wide(og)*500000,fR=Wide(B)*og;ifstream sc(argv[2]);int id;long long nlines=0;
 while(sc>>id){for(int&z:cur)if(!(sc>>z))return 3;if(prepare(cur)||cur==saved)return 4;ll dc0=rootC-oc;int dg0=rootG-og,dr0=rootR-orr;long long geom=0,legal=0,tangent=0;long double best[3]{};Move p[3];walk([&](int a,int b,int c,int d,ll dc,int dg,int dr){++geom;if(rootC+dc>B)return;++legal;dc+=dc0;dg+=dg0;dr+=dr0;if(og+dg<=0||Wide(dg)*fG-Wide(dc)*fC-Wide(dr)*fR<=0)return;++tangent;long double v=value(oc+dc,og+dg,orr+dr,oc,og,orr);bool single=b==c&&(b-a==1||d-c==1);for(int k=0;k<3;k++){if((k==0&&!single)||(k==1&&b!=c)||v<=best[k])continue;best[k]=v;p[k]={a,b,c,d,dc,dg,dr};}});
 cout<<"R "<<id<<' '<<geom<<' '<<legal<<' '<<tangent;for(int k=0;k<3;k++)cout<<' '<<p[k].a<<' '<<p[k].b<<' '<<p[k].c<<' '<<p[k].d<<' '<<p[k].dc<<' '<<p[k].dg<<' '<<p[k].dr;cout<<'\n';++nlines;}
 cout<<"P "<<nlines<<'\n';}
