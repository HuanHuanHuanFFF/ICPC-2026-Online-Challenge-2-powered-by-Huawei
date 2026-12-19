"""Produce the bounded two-move native barrier scanner from identical verified 4-cut geometric/fee loops."""
from pathlib import Path
h=Path(__file__).resolve().parent;s=(h/'ExactBlockExchange.cpp').read_text()
base=s[:s.index('struct Tot')]
read=s[s.index(' for(int i=1;i<=n;i++){int q;'):s.index('if(!cin)return 3;')]
load=s[s.index(' for(int k=1;k<=n;k++){int id=0;'):s.index(' Wide fG=')];load=load.replace('int id=0;rt>>id;if(!rt||','int id=word[k-1];if(').replace('if(rootC>B)return 4;','')
loops=s[s.index(' for(int a=0;a<n;a++)'):s.index(' cout<<"ROOT "')]
loops=loops.replace('tally[0].geom+=max(0,last-b);','').replace('tally[1].geom+=hi-lo+1;','').replace('if(allscans>=cap)continue;','').replace('&&allscans<cap','').replace('++headers;','')
hdr='''
struct Move {int a=-1,b=-1,c=-1,d=-1;ll dc=0;int dg=0,dr=0;auto key() const {return array<int,4>{a,b,c,d};}};
static int cat(int b,int c,ll t){return 2*(t>B)+(c>b);}
using U=uint64_t;
static U mix(U x){x+=0x9e3779b97f4a7c15ULL;x=(x^(x>>30))*0xbf58476d1ce4e5b9ULL;x=(x^(x>>27))*0x94d049bb133111ebULL;return x^(x>>31);}
static long double value(ll c,int g,int r,ll oc,int og,int orr){if(og<=0)return g>0?1.L:0.L;if(g<=0)return -1.e70L;return log1pl((long double)(g-og)/og)-(long double)(c-oc)/B-(long double)(r-orr)/500000;}
static vector<int> mutate(const vector<int>& w,Move q){vector<int> a;a.reserve(n);auto seg=[&](int l,int r){a.insert(a.end(),w.begin()+l,w.begin()+r);};seg(0,q.a);seg(q.c,q.d);seg(q.b,q.c);seg(q.a,q.b);seg(q.d,n);return a;}
'''
main='''int main(int argc,char**argv){if(argc<2||argc>4)return 2;ios::sync_with_stdio(false);cin.tie(nullptr);if(!(cin>>n>>L0>>B)||n<1||n>500)return 2;int K=argc>2?atoi(argv[2]):6;ll modulus=argc>3?atoll(argv[3]):333;if(K<1||K>512||modulus<1)return 2;string v;
'''
body='''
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
 });cout<<"ROOT "<<oc<<' '<<og<<' '<<orr<<' '<<B<<' '<<number<<' '<<hard<<' '<<allowed<<' '<<ft<<' '<<first.a<<' '<<first.b<<' '<<first.c<<' '<<first.d<<' '<<first.dc<<' '<<first.dg<<' '<<first.dr<<'\\n';
 map<array<int,4>,pair<Move,int>> choices;for(int m=0;m<3;m++)for(int l=0;l<4;l++){auto& h=heaps[m][l];while(!h.empty()){auto r=h.top();h.pop();auto& v=choices[r.q.key()];v.first=r.q;v.second|=1<<m;}}
 for(auto [_,rec]:choices){auto [p,mask]=rec;auto nw=mutate(w,p);if(prepare(nw))return 4;if(rootC!=oc+p.dc||rootG!=og+p.dg||rootR!=orr+p.dr)return 5;ll geom=0,valid=0,pos=0,strict=0;long double best=0;Move chosen{};
  walk([&](int a,int b,int c,int d,ll dc,int dg,int dr){++geom;if(rootC+dc>B)return;++valid;dc+=p.dc;dg+=p.dg;dr+=p.dr;if(og+dg<=0||Wide(dg)*fG-Wide(dc)*fC-Wide(dr)*fR<=0)return;++pos;long double ff=value(oc+dc,og+dg,orr+dr,oc,og,orr);strict+=ff>0;if(ff>best){best=ff;chosen={a,b,c,d,dc,dg,dr};}});
  cout<<"P "<<mask<<' '<<p.a<<' '<<p.b<<' '<<p.c<<' '<<p.d<<' '<<p.dc<<' '<<p.dg<<' '<<p.dr<<' '<<geom<<' '<<valid<<' '<<pos<<' '<<strict<<' '<<chosen.a<<' '<<chosen.b<<' '<<chosen.c<<' '<<chosen.d<<' '<<chosen.dc<<' '<<chosen.dg<<' '<<chosen.dr<<'\\n';
 }return 0;
}
'''
# Keep main after its implementation, so "read problem" and "walk shelf" each exist once.
final=base+hdr+'int prepare(const vector<int>&word){memset(at,0,sizeof at);rootC=fixedC;rootG=Q;rootR=0;\n'+load+'return 0;}\ntemplate<class F>void walk(F&& check){\n'+loops+'}\n'+body+main+read+'return main_finish(argc,argv,K,modulus);}\n'
(h/'BarrierPairScanner.cpp').write_text(final)
