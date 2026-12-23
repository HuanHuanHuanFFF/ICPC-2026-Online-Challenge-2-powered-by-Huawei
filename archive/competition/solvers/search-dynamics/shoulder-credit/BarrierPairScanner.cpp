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

struct Ranked {double rank;Move q;bool operator < (const Ranked& e)const{return rank!=e.rank?rank>e.rank:q.key()<e.q.key();}}; // smaller ranking first on top of bounded heap
static priority_queue<Ranked> heaps[3][4];
static int edgePrice[MX][MX],topOut[MX],topIn[MX];
int main_finish(int argc,char**argv, int K,ll modulus){
 if(!cin)return 3;ifstream fi(argv[1]);vector<int>w(n);for(int& x:w)if(!(fi>>x))return 3;
 if(prepare(w)||rootC>B||rootG<=0)return 4;ll oc=rootC;int og=rootG,orr=rootR;
 for(int i=1;i<=n;i++)for(int j=1;j<=n;j++)if(i!=j){edgePrice[i][j]=S[i][j]-int(ll(og)*R[i][j]/500000);topOut[i]=max(topOut[i],edgePrice[i][j]);topIn[j]=max(topIn[j],edgePrice[i][j]);}
 auto repayEdge=[&](int x,int y){if(!x||!y)return 0;return max(0,min(topOut[x],topIn[y])-edgePrice[x][y]);};auto put=[&](int metric,int layer,double r,Move q){auto& h=heaps[metric][layer];Ranked cur{r,q};if((int)h.size()>=K){if(!(cur<h.top()))return;h.pop();}h.push(cur);};
 ll number=0,hard=0,allowed=0,ft=0;long double fs=0;Move first{};
 Wide fG=Wide(B)*500000,fC=Wide(og)*500000,fR=Wide(B)*og;
 walk([&](int a,int b,int c,int d,ll dc,int dg,int dr){
   ++number;ll curr=oc+dc,owe=max(0LL,curr-B);if(owe>max(1LL,B/modulus))return;++allowed;hard+=!owe;Wide tangent=Wide(dg)*fG-Wide(dc)*fC-Wide(dr)*fR;Move q{a,b,c,d,dc,dg,dr};
   if(!owe&&tangent>0&&og+dg>0){++ft;long double f=value(curr,og+dg,orr+dr,oc,og,orr);if(f>fs){fs=f;first=q;}}
   if(og+dg<=0)return;int layer=cat(b,c,curr);double tan=double(dg)/og-double(dc)/B-double(dr)/500000.-.85*double(owe)/B;
   int x=ord[a],y=ord[a+1],u=ord[b],v=ord[b+1],e=ord[c],f=ord[c+1],h=ord[d],t=ord[d+1];
   int weak=b==c?max({repayEdge(x,v),repayEdge(h,y),repayEdge(u,t)}):max({repayEdge(x,f),repayEdge(h,v),repayEdge(e,y),repayEdge(u,t)});
   auto threshold=[&](int m,double b){return (int)heaps[m][layer].size()<K||b>=heaps[m][layer].top().rank;};double lift=.85*weak/og;
   if(threshold(0,tan)||threshold(1,tan+lift)){double actual=double(value(curr,og+dg,orr+dr,oc,og,orr))-.85*double(owe)/B;put(0,layer,actual,q);put(1,layer,actual+lift,q);}
   U seed=(U(a)<<27)|(U(b)<<18)|(U(c)<<9)|d;double rr=double(mix(seed^0x6397c25ccaa19b03ULL)>>11)*0x1.0p-53;put(2,layer,rr,q);
 });cout<<"ROOT "<<oc<<' '<<og<<' '<<orr<<' '<<B<<' '<<number<<' '<<hard<<' '<<allowed<<' '<<ft<<' '<<first.a<<' '<<first.b<<' '<<first.c<<' '<<first.d<<' '<<first.dc<<' '<<first.dg<<' '<<first.dr<<'\n';
 map<array<int,4>,pair<Move,int>> choices;for(int m=0;m<3;m++)for(int l=0;l<4;l++){auto& h=heaps[m][l];while(!h.empty()){auto r=h.top();h.pop();auto& v=choices[r.q.key()];v.first=r.q;v.second|=1<<m;}}
 for(auto [_,rec]:choices){auto [p,mask]=rec;auto nw=mutate(w,p);if(prepare(nw))return 4;if(rootC!=oc+p.dc||rootG!=og+p.dg||rootR!=orr+p.dr)return 5;ll geom=0,valid=0,pos=0,strict=0;long double best=0;Move chosen{};
  walk([&](int a,int b,int c,int d,ll dc,int dg,int dr){++geom;if(rootC+dc>B)return;++valid;dc+=p.dc;dg+=p.dg;dr+=p.dr;if(og+dg<=0||Wide(dg)*fG-Wide(dc)*fC-Wide(dr)*fR<=0)return;++pos;long double ff=value(oc+dc,og+dg,orr+dr,oc,og,orr);strict+=ff>0;if(ff>best){best=ff;chosen={a,b,c,d,dc,dg,dr};}});
  cout<<"P "<<mask<<' '<<p.a<<' '<<p.b<<' '<<p.c<<' '<<p.d<<' '<<p.dc<<' '<<p.dg<<' '<<p.dr<<' '<<geom<<' '<<valid<<' '<<pos<<' '<<strict<<' '<<chosen.a<<' '<<chosen.b<<' '<<chosen.c<<' '<<chosen.d<<' '<<chosen.dc<<' '<<chosen.dg<<' '<<chosen.dr<<'\n';
 }return 0;
}
int main(int argc,char**argv){if(argc<2||argc>4)return 2;ios::sync_with_stdio(false);cin.tie(nullptr);if(!(cin>>n>>L0>>B)||n<1||n>500)return 2;int K=argc>2?atoi(argv[2]):6;ll modulus=argc>3?atoll(argv[3]):333;if(K<1||K>512||modulus<1)return 2;string v;
 for(int i=1;i<=n;i++){int q;cin>>v>>o[i]>>p[i]>>q;Q+=mm(v);fixedC+=ll(L0)*p[i]+ll(o[i])*q;}for(int i=1;i<=n;i++)for(int j=1;j<=n;j++){cin>>v;S[i][j]=mm(v);}for(int i=1;i<=n;i++)for(int j=1;j<=n;j++){cin>>v;R[i][j]=mm(v);}int m;cin>>m;for(int i=0;i<m;i++){int x,y;cin>>x>>y;succ[x].push_back(y);pred[y].push_back(x);}for(int i=1;i<=n;i++)cin>>lwin[i]>>rwin[i];return main_finish(argc,argv,K,modulus);}
