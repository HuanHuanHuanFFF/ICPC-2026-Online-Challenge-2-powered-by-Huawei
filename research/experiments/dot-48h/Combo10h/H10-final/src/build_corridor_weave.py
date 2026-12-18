"""Select globally many disjoint travel corridors with a provable overlap cap."""
from pathlib import Path
import re
p=Path('src')
def change(a):
 start=a.index(' vector<PairGuide> pick;');end=a.index(' vector<Proposal> ans;',start)
 a=a[:start]+r''' vector<PairGuide> deck;
 sort(pool.begin(),pool.end(),[](const PairGuide& a,const PairGuide& b){
     return a.v==b.v?(a.j-a.i)<(b.j-b.i):a.v>b.v;
 });
 bitset<N> used;
 for(auto& a:pool)if(!used[a.x]&&!used[a.y]){
    deck.push_back(a);used.set(a.x);used.set(a.y);
 }
 // At most three open pair intervals per layer; each widens at most two tasks.
 struct Arc{int at,rev,cap,cost;};
 vector<Arc> G[N];
 auto edge=[&](int x,int y,int cap,int cost){
    int i=G[x].size(),j=G[y].size();
    G[x].push_back({y,j,cap,cost});G[y].push_back({x,i,0,-cost});return i;
 };
 for(int i=0;i<n;++i)edge(i,i+1,3,0);
 vector<pair<int,int>> label;
 for(auto& a:deck){
    int l=max(1,a.i-half),r=min(n,a.j+half);
    int weight=int(clamp(a.v+.020,-.12,.15)*1000000);
    if(weight<=0){label.emplace_back(-1,-1);continue;}
    label.emplace_back(l-1,edge(l-1,r,1,-weight));
 }
 for(int amount=0;amount<3&&cpu()<until;++amount){
    bool in[N]={};int d[N],go[N],arm[N];
    fill(d,d+n+1,100000000);d[0]=0;
    vector<int> q{0};in[0]=true;
    int i=0;bool clock=false;
    while(i<int(q.size())){
       if(!(i&63)&&cpu()>=until){clock=true;break;}
       int x=q[i++];in[x]=false;
       for(int k=0;k<int(G[x].size());++k){
          auto a=G[x][k];if(a.cap&&d[x]+a.cost<d[a.at]){
             d[a.at]=d[x]+a.cost;go[a.at]=x;arm[a.at]=k;
             if(!in[a.at])in[a.at]=true,q.push_back(a.at);
          }
       }
    }
    if(clock||d[n]>=100000000)break;
    for(int x=n;x;x=go[x]){
       auto& a=G[go[x]][arm[x]];--a.cap;++G[a.at][a.rev].cap;
    }
 }
 vector<PairGuide> pick;
 for(size_t i=0;i<deck.size();++i){
    auto [x,j]=label[i];
    if(x>=0&&!G[x][j].cap)pick.push_back(deck[i]);
 }
'''+a[end:]
 a=a.replace('auto trace=suggest(a,scout,start+.027,3);','auto trace=suggest(a,scout,start+.031,2);')
 a=a.replace('Window hold(a,trace,3,locked);','Window hold(a,trace,2,locked);')
 a=a.replace('eligible+=!trace.empty();bool ok;','eligible+=!trace.empty();lockTry=max(lockTry,int(trace.size()));bool ok;')
 return a
for kind in ('live','replay'):
 a=change((p/('ShadowBudget-'+kind+'.cpp')).read_text())
 if kind=='live':
    a=a.replace('#ifdef TRACE_CWEIR',r'''#ifdef TRACE_CWEIR
fprintf(stderr,"CORRIDOR maxTravelers %d width %d\n",ShadowFrontier::lockTry,SlidingFees::width);''')
 else:
    j=a.rindex('\n}')
    a=a[:j]+r'''fprintf(stderr,"CORRIDORCASE %d\n",ShadowFrontier::lockTry);
'''+a[j:]
 (p/('CorridorWeave-'+kind+'.cpp')).write_text(a)
 if kind=='live':
    b,c=re.subn(r'^#ifdef TRACE_CWEIR\n.*?^#endif\n','',a,flags=re.M|re.S);assert c==1
    (p/'CorridorWeave-clean.cpp').write_text(b)
