namespace Sparse {
using namespace Junction;
using Mask=bitset<N>;
struct State{Mask used;int end,outputs,top;};
struct Cell{H obj;int prev,last,link;};
vector<State> layer[2];vector<Cell> book;
unordered_map<Mask,int> slot;
int startLow[N],startHigh[N],owner[N],in[N],out[N],len[N],fee[N],loads[N];
Mask need[N],allow[N],due[N];
int count0;
bool fit(const int* b,int m,int limit,Solution& ans){
    count0=1;
    int l=b[0],r=b[m],u=root[l],v=root[r+1];
    H origin=weight(u,root[l+1]);
    for(int j=0;j<m;j++){
        in[j]=root[b[j]+1];out[j]=root[b[j+1]];
        len[j]=b[j+1]-b[j];fee[j]=sumP[b[j+1]]-sumP[b[j]];loads[j]=sumO[b[j+1]]-sumO[b[j]];
        startLow[j]=l;startHigh[j]=r-len[j];need[j].reset();
        for(int x=b[j]+1;x<=b[j+1];x++){
            owner[x]=j;
            startLow[j]=max(startLow[j],b[j]+leftwin[x]);
            startHigh[j]=min(startHigh[j],b[j]+rightwin[x]);
            for(int p:pre0[x])if(p>l&&p<=b[j])need[j].set(owner[p]);
        }
        origin+=weight(out[j],root[b[j+1]+1])-H(500000)*d*(sumO[b[j]]-sumO[l])*fee[j];
    }
    for(int t=l;t<=r;t++)allow[t].reset(),due[t].reset();
    for(int j=0;j<m;j++){
        allow[startLow[j]].set(j);
        if(startHigh[j]<r)due[startHigh[j]+1].set(j);
    }
    for(int t=l+1;t<=r;t++)allow[t]|=allow[t-1],due[t]|=due[t-1];
    layer[0].clear();layer[0].push_back({{},l,0,1});
    book.clear();book.push_back({});book.push_back({0,0,-1,0});
    for(int t=0;t<m;t++){
        auto &row=layer[t&1];auto &targets=layer[(t+1)&1];targets.clear();slot.clear();
        for(auto &s:row){
            Mask opts=allow[s.end]&~s.used;
            for(int j=opts._Find_first();j<m;j=opts._Find_next(j)){
                if((need[j]&~s.used).any())continue;
                int when=s.end+len[j];
                Mask key=s.used;key.set(j);
                if((due[when]&~key).any())continue;
                H best=-INF;int k=0;
                for(int h=s.top;h;h=book[h].link){
                    auto &e=book[h];if(e.last+1==j)continue;
                    H y=e.obj+weight(e.last<0?u:out[e.last],in[j]);
                    if(y>best)k=h,best=y;
                }
                if(!k)continue;
                auto it=slot.emplace(key,int(targets.size()));
                if(it.second){
                    if(++count0>limit)return false;
                    targets.push_back({key,when,s.outputs+loads[j],0});
                }
                auto &z=targets[it.first->second];
                if(book.size()>size_t(8*limit))return false;
                book.push_back({best-H(500000)*d*s.outputs*fee[j],k,j,z.top});
                z.top=int(book.size())-1;
            }
        }
        if(targets.empty())return false;
    }
    auto &end=layer[m&1];assert(end.size()==1);
    int h=0;H mx=-INF;
    for(int k=end[0].top;k;k=book[k].link){
        auto &e=book[k];if(e.last==m-1)continue;
        H w=e.obj+weight(out[e.last],v);
        if(w>mx)h=k,mx=w;
    }
    if(!h)return false;
    memcpy(ans.plan,root,(n+1)*sizeof(int));
    int t=r;
    while(h!=1){
        int j=book[h].last;
        for(int i=b[j+1];i>b[j];i--)ans.plan[t--]=root[i];
        h=book[h].prev;
    }
    assert(t==l);ans.price();assert(ans.delta==mx-origin);
    return true;
}
}
