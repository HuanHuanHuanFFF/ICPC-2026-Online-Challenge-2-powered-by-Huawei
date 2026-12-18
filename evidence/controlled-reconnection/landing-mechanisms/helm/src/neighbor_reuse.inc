// Store a one-sided hull before the currently offered partners are replaced by real two-migrant words.
// The uncertain side is not changed: this tests a consequence the new universal proof actually claims.
namespace Reuse{
using namespace ManifestPort;
struct Stats{int prev,after,other,checks,geobad,paid,cross,proof;};
bool go(Plan&r,const Plan&a,int cut,int side,bool newOnly,int policy,Stats&T){
 int where[N];for(int i=1;i<=n;i++)where[a.a[i]]=i;vector<Cargo::Entry> deck[2],old;vector<Way> shelf[2],before;
 for(int s=0;s<2;s++){Cargo::gen(deck[s],r,a,cut,s,where,12,s!=side,1e97);
 for(int i=0;i<int(deck[s].size());i++){auto&e=deck[s][i];Way w{e.p,i,I(500000)*e.p.c+I(B)*e.p.e,e.key};if(s!=side&&!e.z.c)before.push_back(w);if(s==side||!newOnly||e.z.c)shelf[s].push_back(w);}
 front(shelf[s]);}front(before);
 auto&v=shelf[side];T.prev=v.size();auto&opp=shelf[!side];
 if(policy==1||policy==4)harbor(v,policy==1?before:opp,r,cut,side,2,1.e97);
 if(policy==2||policy==3){latticeRule=policy==2?0:2;universal(v,r,cut,side,1.e97);}T.after=v.size();T.other=opp.size();
 double best=r.value();int ip=-1,jp=-1;int g0=0,e0=0;ll c0=0;const int l=r.a[cut],rr=r.a[cut+1];for(const Way&x:shelf[0])for(const Way&y:shelf[1]){++T.checks;auto&p=x.x,&q=y.x;auto e=E[p.lbl][q.lbl]+E[l][rr]-E[p.lbl][rr]-E[l][q.lbl];ll c=r.c+p.c+q.c;int g=r.g+p.g+q.g+e.g,v=r.e+p.e+q.e+e.e;if(c>B||g<=0)continue;double score=log((double)g)-double(c)*invB-.000002*v;if(score<=best+1e-13)continue;best=score;ip=x.at;jp=y.at;g0=g;e0=v;c0=c;}
 if(ip<0)return false;Plan y=r;T.paid=r.c+deck[0][ip].p.c>B||r.c+deck[1][jp].p.c>B;for(auto*p:{&deck[0][ip],&deck[1][jp]}){if(p->z.a)Portage::relocate(y,p->z.a,p->z.b);if(p->z.c)Portage::relocate(y,p->z.c,p->z.d);}if(!reach_cut_1218::check(y)||y.c!=c0||y.g!=g0||y.e!=e0)abort();r=y;return true;
}}
