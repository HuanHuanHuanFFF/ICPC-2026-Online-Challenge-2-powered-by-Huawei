// Same-side physical partials only. Certify a side replacement for EVERY legal reordering
// of the opposite fixed membership, not just the current partner menu. Does NOT permit
// pruning an option before changing its OWN side again.
static int latticeRule=1,latticeActions=0,endpointSavings=0,emptyDomains=0;
struct Universal{
 struct End{int id;long long lo,hi,clo,chi,ref,mod;};vector<End> ends;ll feeLow,feeHigh,feeNow;int side,oa,l0,r0,within;const Plan*root;
 void pre(const Plan&r,int k,int s){
 root=&r;side=s;l0=r.a[k];r0=r.a[k+1];oa=s?l0:r0;int l=s?1:k+1,h=s?k:n;feeNow=feeLow=feeHigh=0;ll pref=0;within=Q;for(int i=s?k+2:2;i<=(s?n:k);i++)within+=E[r.a[i-1]][r.a[i]].g;
 for(int i=l;i<=h;i++){int x=r.a[i];feeNow+=pref*V[x].p;pref+=V[x].o;for(int j=i+1;j<=h;j++){int y=r.a[j];ll xy=ll(V[x].o)*V[y].p,yx=ll(V[y].o)*V[x].p;if(anc[y][x]||V[x].r<=V[y].l){feeLow+=xy;feeHigh+=xy;}else{feeLow+=min(xy,yx);feeHigh+=max(xy,yx);}}}
 ll loFix[N]{},hiFix[N]{},diffFee[N]{},gmod[N]{},prefD[N+1]{},sufD[N+1]{};
 // If pos h is forced to be first/last, its relative ordering against every other member is fixed.
 // Calculate conditional orientation intervals and fee residues, leaving other pairs untouched.
 for(int i=l;i<=h;i++){ll row[N]{};int x=r.a[i];for(int j=i+1;j<=h;j++){int y=r.a[j];ll xy=ll(V[x].o)*V[y].p,yx=ll(V[y].o)*V[x].p;bool fixed=anc[y][x]||V[x].r<=V[y].l;ll u=fixed?xy:min(xy,yx),v=fixed?xy:max(xy,yx);
 ll xx=s?yx:xy,yy=s?xy:yx;
 loFix[i]+=xx-u;hiFix[i]+=xx-v;diffFee[i]+=xx-xy;loFix[j]+=yy-u;hiFix[j]+=yy-v;diffFee[j]+=yy-xy;if(!fixed)row[j]=llabs(xy-yx);}
 prefD[l]=sufD[h+1]=0;for(int j=l;j<=h;j++)prefD[j+1]=gcd(prefD[j],row[j]);for(int j=h;j>=l;j--)sufD[j]=gcd(sufD[j+1],row[j]);
 for(int f=l;f<=h;f++)if(f!=i&&gmod[f]!=1)gmod[f]=gcd(gmod[f],gcd(prefD[f],sufD[f+1]));}
 int low[N],high[N],miss=0;ll lows=0,highs=0;for(int i=l;i<=h;i++){int v=r.a[i],lo=100001,hi=-1;for(int j=l;j<=h;j++)if(i!=j){int u=r.a[j],a=s?v:u,b=s?u:v;if(anc[a][b])continue;int ab=max({l,V[a].l,V[b].l-1}),cd=min({h-1,V[a].r,V[b].r-1});if(ab>cd)continue;lo=min(lo,E[a][b].g);hi=max(hi,E[a][b].g);}if(hi<0){miss++;lo=hi=0;}low[v]=lo;high[v]=hi;lows+=lo;highs+=hi;}
 for(int i=l;i<=h;i++){int v=r.a[i],pos=s?h:l;if(pos<V[v].l||pos>V[v].r)continue;bool ok=true;for(int j=l;j<=h;j++)if(i!=j&&(s?anc[r.a[j]][v]:anc[v][r.a[j]]))ok=false;if(ok)ends.push_back({v,lows-low[v],highs-high[v],r.c+feeLow-feeNow+loFix[i],r.c+feeHigh-feeNow+hiFix[i],r.c+diffFee[i],gmod[i]});}
 }
 Edge edge(int e,int f)const{return side?E[f][e]:E[e][f];}
 bool wins(const Way&a,const Way&b)const{
 auto&x=a.x,&y=b.x;ll C=root->c+feeHigh-feeNow;if(!latticeRule&&x.c>y.c&&C+x.c>B)return false;bool any=false,lg=false,ep=false,sk=false;
 const Edge xo=edge(x.lbl,oa),yo=edge(y.lbl,oa),bo=E[l0][r0];for(const auto&t:ends){
 if(latticeRule){ll cap=min(t.chi,B-y.c),top=cap;if(latticeRule>=2){if(!t.mod)top=t.ref;else{ll rem=(cap-t.ref)%t.mod;if(rem<0)rem+=t.mod;top=cap-rem;}}
 if(t.clo>cap||top>cap||top<t.clo){sk=true;continue;}if(x.c>y.c){if(top+x.c>B)return false;if(cap+x.c>B)lg=true;if(C+x.c>B)ep=true;}}
 any=true;Edge xe=edge(x.lbl,t.id),ye=edge(y.lbl,t.id);int gx=within+x.g-xo.g+bo.g+xe.g,gy=within+y.g-yo.g+bo.g+ye.g;ll dg=gx-gy;if(gx+t.lo<=0||gy+t.lo<=0)return false;ll den=gx+(dg>=0?t.hi:t.lo);
 I diff=a.wt-b.wt+I(B)*(xe.e-ye.e-xo.e+yo.e);if(I(500000)*B*dg<diff*den)return false;
 }if(any){latticeActions+=lg;endpointSavings+=ep;emptyDomains+=sk;}return any;
 }
};
static int retained=0,robustPairs=0,robustPorts=0;static bool witnesses=false;
void universal(vector<Way>&v,const Plan&r,int k,int side,double stop){
 Universal u;u.pre(r,k,side);if(u.ends.empty())return;
 sort(v.begin(),v.end(),[](const Way&a,const Way&b){return a.score!=b.score?a.score>b.score:a.at!=b.at?a.at<b.at:a.x.t<b.x.t;});vector<Way>left;
 auto proved=[&](const Way&a,const Way&b){++robustPairs;if(!u.wins(a,b))return false;retained++;robustPorts+=a.x.lbl!=b.x.lbl;if(witnesses)fprintf(stderr,"%s %d %d %d %d %d\n",(latticeRule==2?"LP":latticeRule==1?"EP":"UP"),side,a.at,a.x.t,b.at,b.x.t);return true;};
 for(int i=0;i<int(v.size());i++){if(cpu()+.0001>=stop){left.insert(left.end(),v.begin()+i,v.end());break;}auto x=v[i];bool lost=false;for(auto&q:left)if(proved(q,x)){lost=true;break;}if(lost)continue;left.erase(remove_if(left.begin(),left.end(),[&](const Way&q){return proved(x,q);}),left.end());left.push_back(x);}
 v.swap(left);
}
