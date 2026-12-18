// T49. Parametric cuts for a weighted, nonmonotone prefix function.
namespace Nested{
struct Bond{int y;ll h;};
vector<Bond> conn[N];
int mass[N],tag[N],stamp,group[N],height,steps0;
ll fee[N],unit[N],size0[N];
double guide[N];
void add(int x,int y,ll h){
    if(h>0)conn[x].push_back({y,h}),conn[y].push_back({x,h});
}
void split(const vector<int>& s,int offset){
    ll A=0,B=0;
    int groupId=++stamp;
    auto &g=Density::net;
    for(int x:s){
        tag[x]=groupId;A+=fee[x];B+=mass[x];g.adj[x].clear();
    }
    if(s.size()>1){
        ++steps0;
        g.adj[0].clear();g.adj[N].clear();
        for(int x:s){
            ll z=A*mass[x]-B*fee[x];
            if(z>0)g.add(0,x,z);else if(z<0)g.add(x,N,-z);
            for(int y:V[x].pre)if(tag[y]==groupId)g.add(x,y,1LL<<59);
            for(auto [y,h]:conn[x])if(tag[y]==groupId)g.add(x,y,h*B);
        }
        g.run();
        vector<int> l,r;
        for(int x:s)(g.lev[x]?l:r).push_back(x);
        if(!l.empty()&&!r.empty()){
            // Contract one side before the next mincut. Cross bonds leave
            // opposite unary derivatives in the two child functions.
            for(int x:l)for(auto [y,h]:conn[x])if(tag[y]==groupId&&!g.lev[y])fee[x]+=h,fee[y]-=h;
            split(l,offset);split(r,offset+int(l.size()));return;
        }
    }
    unit[height]=A;size0[height]=B;
    for(int x:s){
        group[x]=height;
        guide[x]=offset+.5*(1+s.size());
    }
    ++height;
}
void compute(){
    vector<int> s(n);iota(s.begin(),s.end(),1);height=steps0=0;split(s,0);
}
}
