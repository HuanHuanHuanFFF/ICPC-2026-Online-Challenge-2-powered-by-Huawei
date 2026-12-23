// Only a bounded contest neighborhood. Left and right lists may contain unaffordable partials.
// A carrier records at most two DISTINCT transplanted labels per side.
namespace Cargo{
struct Move4{int a,b,c,d;};
struct Entry{Portage::Part p;Move4 z;int tag1,tag2;double key;};
struct Info{int wid=0,legs[2]{},front[2]{},checks=0,bad=0,wlegs=0,spon=0;};
static double key(const Portage::Part&p,const Plan&r){return double(p.g)/r.g-p.c*invB-.000002*p.e;}
void gen(vector<Entry>&v,const Plan&r,const Plan&a,int k,int side,const int*ipos,int cap,bool twice,double end){
 int ix[N],cnt=0;for(int i=side?k+1:1;i<=(side?n:k);i++)if((ipos[r.a[i]]>k)!=side)ix[cnt++]=i;
 sort(ix,ix+cnt,[&](int i,int j){int x=abs(ipos[r.a[i]]-i),y=abs(ipos[r.a[j]]-j);return x!=y?x>y:i<j;});cnt=min(cnt,cap);int ep=side?k+1:k;
 v.push_back({{0,r.a[ep],0,0,0},{0,0,0,0},0,0,0});
 for(int h=0;h<cnt;h++){Portage::Menu z;Portage::walk(z,r,ix[h],k,side==0);for(int j=1;j<z.len;j++){auto p=z.a[j];v.push_back({p,{ix[h],p.t,0,0},r.a[ix[h]],0,key(p,r)});}}
 if(!twice||cnt<2||v.size()<2)return;int size=v.size();vector<int>choices(size-1);iota(choices.begin(),choices.end(),1);sort(choices.begin(),choices.end(),[&](int x,int y){return v[x].key!=v[y].key?v[x].key>v[y].key:x<y;});
 int top[5],nt=0;for(int pass=0;pass<2&&nt<5;pass++)for(int id:choices){bool ok=true;for(int j=0;j<nt;j++)if(id==top[j]||(!pass&&v[top[j]].tag1==v[id].tag1))ok=false;if(ok)top[nt++]=id;if(nt==5)break;}
 for(int j=0;j<nt&&cpu()+.00016<end;j++){Entry m=v[top[j]];Plan p=r;Portage::relocate(p,m.z.a,m.z.b);int where[N];for(int i=1;i<=n;i++)where[p.a[i]]=i;
 for(int h=0;h<cnt;h++){int y=r.a[ix[h]];if(y==m.tag1)continue;Portage::Menu z;Portage::walk(z,p,where[y],k,!side);for(int b=1;b<z.len;b++){auto p2=z.a[b];p2.g+=m.p.g;p2.e+=m.p.e;p2.c+=m.p.c;v.push_back({p2,{m.z.a,m.z.b,where[y],p2.t},m.tag1,y,key(p2,r)});}}}
}
bool choose(Plan&r,const Plan&a,int k,int cap,bool multi,bool prune,double end,Info&v){
 if(k<1||k>=n||r.c>B||r.g<=0)return false;int pos[N];for(int i=1;i<=n;i++)pos[a.a[i]]=i;for(int i=1;i<=k;i++)v.wid+=pos[r.a[i]]>k;if(!v.wid)return false;
 vector<Entry>deck[2];vector<ManifestPort::Way>fr[2];for(int s=0;s<2;s++){gen(deck[s],r,a,k,s,pos,cap,multi,end);
 v.legs[s]=deck[s].size();for(int j=0;j<int(deck[s].size());j++){auto&t=deck[s][j];fr[s].push_back({t.p,j,ManifestPort::I(500000)*t.p.c+ManifestPort::I(B)*t.p.e,t.key});}
 if(prune)ManifestPort::front(fr[s]);v.front[s]=fr[s].size();sort(fr[s].begin(),fr[s].end(),[](const ManifestPort::Way&x,const ManifestPort::Way&y){return x.score!=y.score?x.score>y.score:x.at<y.at;});}
 double best=r.value();const Entry*x=nullptr,*y=nullptr;ll bc=0;int bg=0,be=0,l=r.a[k],rr=r.a[k+1];
 for(auto&i:fr[0]){if(cpu()+.00009>=end)break;for(auto&j:fr[1]){if((++v.checks&255)==0&&cpu()+.00007>=end)break;auto&p=i.x,&q=j.x;ll c=r.c+p.c+q.c;if(c>B)continue;auto d=E[p.lbl][q.lbl]+E[l][rr]-E[p.lbl][rr]-E[l][q.lbl];int g=r.g+p.g+q.g+d.g,e=r.e+p.e+q.e+d.e;if(g<=0)continue;double nv=log(double(g))-c*invB-.000002*e;if(nv<=best+1e-13)continue;best=nv;x=&deck[0][i.at];y=&deck[1][j.at];bc=c;bg=g;be=e;}}
 if(!x)return false;Plan z=r;v.spon=int(r.c+x->p.c>B||r.c+y->p.c>B);for(auto*t:{x,y}){auto&m=t->z;if(m.a){Portage::relocate(z,m.a,m.b);v.wlegs++;}if(m.c){Portage::relocate(z,m.c,m.d);v.wlegs++;}}
 if(!reach_cut_1218::check(z)||z.c!=bc||z.g!=bg||z.e!=be){++v.bad;return false;}r=z;return true;
}}
