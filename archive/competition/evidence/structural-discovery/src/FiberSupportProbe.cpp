#include "ProbeInstance.hpp"
using namespace ownedprobe;using namespace std;
// Post-prefix only: graph, incumbent and ONE LOW donor, no future file handles.
// Enumerate paid/budget report separately; this tool is a capacity diagnostic.
int main(int ac,char**av){if(ac<4)return 2;Input d;d.load(cin);int n=d.n;int cap=stoi(av[3]);if(cap>20)return 3;
 ifstream ff(av[1]),fg(av[2]);vector<int>a(n),b(n),p(n+1),q(n+1),inv(n+1),pos(n+1);for(int&x:a)ff>>x;for(int&x:b)fg>>x;if(!ff||!fg)return 4;
 p[0]=a[0];q[0]=b[0];for(int j=0;j<n;++j){int x=a[j],y=b[j];pos[x]=j+1;p[x]=j+1<n?a[j+1]:0;q[y]=j+1<n?b[j+1]:0;}for(int x=0;x<=n;++x)inv[p[x]]=x;
 auto init=full(d,a);if(init.reason)return 5;auto val=[&](int x,int y){return d.at(d.S,x,y)-.000002*init.g*d.at(d.R,x,y);};
 struct G{vector<int>seq;double key;};vector<G> gs;vector<bool> seen(n+1);
 for(int i=0;i<=n;++i)if(!seen[i]&&p[i]!=q[i]){int x=i;G g;g.key=0;do{g.seq.push_back(x);seen[x]=true;g.key+=val(x,q[x])-val(x,p[x]);x=inv[q[x]];}while(x!=i);
 if((int)g.seq.size()-1<=cap){g.key/=sqrt(double(g.seq.size()));gs.push_back(g);}}
 sort(gs.begin(),gs.end(),[](const G&a,const G&b){return a.key!=b.key?a.key>b.key:a.seq[0]<b.seq[0];});vector<vector<int>> cc;int used=0;vector<int>cut;
 for(auto u:gs){int fee=int(u.seq.size())-1;if(used+fee>cap)continue;cc.push_back(u.seq);used+=fee;cut.insert(cut.end(),u.seq.begin(),u.seq.end());}
 Packed pk(d,a,cut);double root=init.val(d);
 auto report=[&](const char* tag,ll tried,ll legal,ll better,ll novelwins,ll diff,double best){cout<<tag<<","<<used<<","<<cc.size()<<","<<tried<<","<<legal<<","<<better<<","<<novelwins<<","<<diff<<","<<setprecision(13)<<root<<","<<best<<"\n";};
 vector<int> z=p;ll good=0,win=0;double hi=root;
 for(int m=0;m<(1<<cc.size());++m){z=p;for(int j=0;j<(int)cc.size();++j)if(m>>j&1)for(int x:cc[j])z[x]=q[x];auto v=pk.check([&](int x){return z[x];});if(v.reason)continue;++good;double s=v.val(d);hi=max(hi,s);win+=s>root+1e-12;}report("parents",1LL<<cc.size(),good,win,0,0,hi);
 for(int mode=0;mode<=1;++mode){vector<pair<int,int>> A,B;for(auto&u:cc){int h=u.size(),o=0;if(mode){double best=-1e100;for(int f=0;f<h;++f){double key=0;for(int j=0;j<h;++j){int x=u[j],y=u[(f+1-j+h)%h];key+=val(x,p[y])-80*sqrt(abs(pos[x]-pos[y]));}if(key>best)best=key,o=f;}}
 for(int j=0;j<h;++j){int x=u[j],y=u[(o+1-j+h)%h],b=u[(o-j+h)%h];if(x<y)B.emplace_back(x,y);if(x<b)A.emplace_back(x,b);}}
 int bits=int(A.size()+B.size());if(bits!=used)return 6;ll total=1LL<<bits;good=win=0;ll nw=0,raw=0;hi=root;
 for(ll m=0;m<total;++m){for(int x:cut)z[x]=p[x];int it=0;for(auto [x,y]:B){if(m>>it&1)swap(z[x],z[y]);++it;}for(auto [x,y]:A){if(m>>it&1)swap(z[x],z[y]);++it;}
  auto v=pk.check([&](int x){return z[x];});if(v.reason)continue;++good;double s=v.val(d);hi=max(hi,s);bool extra=false;for(int x:cut)if(z[x]!=p[x]&&z[x]!=q[x]){extra=true;break;}raw+=extra;if(s>root+1e-12){++win;nw+=extra;}}
 report(mode?"price2":"mirror2",total,good,win,nw,raw,hi);}
}
