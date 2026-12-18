namespace OrbitSplinter {
// Restrict the donor matching along one directed arc of its relative slot permutation;
// its end takes the forgotten first occupant (one slot not in either whole parent).
struct Fw {
 int o[N]={},p[N]={};
 void add(int i,int x,int y){for(;i<=n;i+=i&-i)o[i]+=x,p[i]+=y;}
 pair<int,int> sum(int i)const{pair<int,int> s;for(;i;i&=i-1)s.first+=o[i],s.second+=p[i];return s;}
};
int paidPairs,orbits,opens,accepted,checked,won,over,spans,cap;
double spent,peak;
bool legal(const Plan&a,int*rank,const vector<int>& moved,int base,int j){
 for(int k=0;k<=j;++k){
    const int p=moved[(base+k)%moved.size()],x=a.a[p];
    if(p<V[x].l||p>V[x].r)return false;
    for(int y:V[x].pre)if(rank[y]>=p)return false;
    for(int y:V[x].suc)if(rank[y]<=p)return false;
 }
 return true;
}
void turn(Plan& a,Fw& f,int*rank,int i,int j){
 if(i>j)swap(i,j);
 const int x=a.a[i],y=a.a[j],od=V[y].o-V[x].o,pd=V[x].p-V[y].p;
 const auto t=f.sum(j-1),s=f.sum(i);
 a.c+=ll(od)*(t.second-s.second)+ll(pd)*(t.first-s.first)+ll(V[y].o)*V[x].p-ll(V[x].o)*V[y].p;
 const int all[4]={i-1,i,j-1,j};Edge z{0,0};
 for(int k=0;k<4;++k)if(k!=2||i!=j-1){const int u=all[k];z=z-E[a.a[u]][a.a[u+1]];}
 f.add(i,od,-pd);f.add(j,-od,pd);
 swap(a.a[i],a.a[j]);rank[x]=j;rank[y]=i;
 for(int k=0;k<4;++k)if(k!=2||i!=j-1){const int u=all[k];z=z+E[a.a[u]][a.a[u+1]];}
 a.g+=z.g;a.e+=z.e;
}
bool run(Plan&out,const Plan&a,const Plan&b,double end,bool entire=true){
 const double start=cpu();if(start+.002>=end||n<4||a.c>B)return false;
 ++paidPairs;int pivot[N]={};for(int i=1;i<=n;++i)pivot[a.a[i]]=i;
 Fw init;for(int i=1;i<=n;++i)init.add(i,V[a.a[i]].o,V[a.a[i]].p);
 bitset<N> seen;vector<vector<int>> cycles;
 for(int i=1;i<=n;++i)if(!seen[i]){
    vector<int> arc;int j=i;
    while(!seen[j]){seen.set(j);arc.push_back(j);j=pivot[b.a[j]];}
    if(j!=i)return false;
    if(arc.size()>2)cycles.push_back(move(arc));
 }
 sort(cycles.begin(),cycles.end(),[](const auto&a,const auto&b){return a.size()>b.size();});orbits+=cycles.size();
 const double floor=max(a.value(),b.c<=B?b.value():-1e50);double top=floor;
 bool best=false;int probes=0;
 const int skip=entire?1:n>=100?2:1;
 for(const auto& s:cycles){
     const int m=s.size();
     for(int u=0;u<m;u+=skip){
        if(cpu()>=end){++cap;goto finished;}
        Plan w=a;Fw f=init;int rank[N];copy(pivot,pivot+N,rank);
        const int x=a.a[s[u]];
        const int maxArc=entire?m-2:min(m-2,64+int(n/10));
        for(int len=1;len<=maxArc;++len){
           if(!(++probes&127)&&cpu()>=end){++cap;goto finished;}
           const int i=s[(u+len-1)%m],j=s[(u+len)%m];
           turn(w,f,rank,i,j);++opens;
           // Interim infeasibility is not a dead end: the displaced first occupant keeps moving.
           if(j<V[x].l||j>V[x].r)continue;
           if(w.c>B){++over;continue;}
           const double g=w.value();if(g<=top+1.e-13)continue;
           ++checked;if(!legal(w,rank,s,u,len))continue;
           out=w;top=g;best=true;spans=max(spans,len+1);++accepted;
        }
     }
 }
 finished:
 spent+=cpu()-start;
 if(!best)return false;
 Plan t=out;t.assess();if(t.c!=out.c||t.g!=out.g||t.e!=out.e||t.c>B)return false;
 ++won;peak=max(peak,top-floor);return true;
}
}
