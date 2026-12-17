// T64. Assignment relaxation with conflict-directed disjoint branching.
// No new targets are sent to the decoder. Columns are heads, rows are tails.
namespace Rejoin{
using namespace Junction;
constexpr L FORB=1LL<<56;
using Bits=std::bitset<N>;
int k,bnd[N],len[N],L0[N],R0[N],loc[N];
Bits pre[N],post[N],ban[N];
L cost[N][N];
L begin0,firstNs,bestNs;
int pushes,pops,feasibles,cycles,conflicts,forced,miss,budget,firstSeen,elite,attempts,rootOk;
struct State{
    vector<L> u,v;
    vector<int> row,col;
    vector<pair<int,int>> removed;
    Bits fixed;
    L objective;
    int id;
    State():u(k),v(k),row(k,-1),col(k,-1),objective(0),id(0){}
    bool operator<(const State& t)const{
        return objective!=t.objective?objective>t.objective:id>t.id;
    }
    bool reprice(int src){
        int prev[N];L low[N];Bits seen;
        fill(low,low+k,FORB);
        int here=-1;
        while(true){
            int x=here<0?src:col[here];int take=-1;L best=FORB;
            if(here>=0)seen[here]=true;
            for(int y=0;y<k;y++)if(!seen[y]&&(col[y]<0||!fixed[col[y]])){
                if(cost[x][y]!=FORB&&!ban[x][y]){
                    L z=cost[x][y]-u[x]-v[y];
                    if(z<low[y])low[y]=z,prev[y]=here;
                }
                if(low[y]<best)best=low[y],take=y;
            }
            if(take<0)return false;
            u[src]+=best;
            for(int y=0;y<k;y++){
                if(seen[y])u[col[y]]+=best,v[y]-=best;
                else if(low[y]!=FORB)low[y]-=best;
            }
            here=take;
            if(col[take]<0)break;
        }
        while(here>=0){
            int last=prev[here];int x=last<0?src:col[last];
            col[here]=x;row[x]=here;here=last;
        }
        return true;
    }
    void evaluate(bool verify){
        objective=0;
        for(int x=0;x<k;x++){
            int y=row[x];assert(y>=0&&col[y]==x&&!ban[x][y]&&cost[x][y]!=FORB);
            objective+=cost[x][y];
            if(verify&&!fixed[x]){
                assert(cost[x][y]==u[x]+v[y]);
                for(int z=0;z<k;z++)if(!fixed[col[z]]&&!ban[x][z])assert(cost[x][z]>=u[x]+v[z]);
            }
        }
    }
};
void init(const int *c,int num,int mode){
    k=num;assert(3<=k&&k<=n+1);
    fill(len,len+k+1,0);
    for(int t=0;t<k;t++)bnd[t]=c[t],ban[t].reset();
    for(int i=0;i<=k;i++)pre[i].reset(),post[i].reset(),L0[i]=bnd[0],R0[i]=bnd[k-1];
    L0[k]=R0[k];R0[0]=L0[0];pre[k].set(0);
    for(int t=1;t<k;t++){
        int l=bnd[t-1],r=bnd[t];len[t]=r-l;assert(l<r);
        pre[t].set(0);pre[k].set(t);
        for(int i=l+1;i<=r;i++){
            loc[i]=t;
            L0[t]=max(L0[t],l+leftwin[i]);R0[t]=min(R0[t],l+rightwin[i]);
            for(int x:pre0[i])if(x>bnd[0]&&x<=l)pre[t].set(loc[x]);
        }
    }
    for(int t=1;t<=k;t++){
        for(int x=t-1;x>=0;x--)if(pre[t][x])pre[t]|=pre[x];
        int earliest=bnd[0];
        for(int x=0;x<t;x++)if(pre[t][x]){
            post[x].set(t);earliest+=len[x];L0[t]=max(L0[t],L0[x]+len[x]);
        }
        L0[t]=max(L0[t],earliest);
    }
    for(int t=k-1;t>=0;t--){
        int latest=bnd[k-1]-len[t];
        for(int x=t+1;x<=k;x++)if(post[t][x]){
            latest-=len[x];R0[t]=min(R0[t],R0[x]-len[t]);
        }
        R0[t]=min(R0[t],latest);assert(L0[t]<=R0[t]);
    }
    for(int i=0;i<k;i++)for(int j=0;j<k;j++){
        int a=j+1;cost[i][j]=FORB;
        if(i==j||i==a||pre[i][a]||(post[i]&pre[a]).any())continue;
        if(L0[i]+len[i]>R0[a]||R0[i]+len[i]<L0[a])continue;
        int x=root[c[i]],y=root[c[j]+1];int h=abs(c[i]-c[j]);
        cost[i][j]=L(d)*R[x][y]-500000LL*S[x][y]+(mode==1?300000LL*min(10000,h*h):mode==2?20000000LL*h:0);
    }
}
vector<int> separate(const State &s){
    vector<int> out;
    int best=k+1,type=-1;
    for(int i=0;i<k;i++){
        int l=L0[i],h=R0[i],size=len[i],u=i;
        Bits before=pre[i],after=post[i],seen;seen.set(i);
        for(int j=1;j<best&&u<k;j++){
            int y=s.row[u]+1;int why=-1;
            if(y==i)why=0;
            else if(before[y])why=1;
            else{
                l=max(l,L0[y]-size);h=min(h,R0[y]-size);
                if(l>h)why=1;
                else{
                    seen.set(y);before|=pre[y];after|=post[y];
                    before&=~seen;after&=~seen;
                    if((before&after).any())why=1;
                }
            }
            if(why!=-1){
                out.clear();int x=i;
                for(int r=0;r<j;r++)out.push_back(x),x=s.row[x]+1;
                best=j;type=why;break;
            }
            size+=len[y];u=y;
        }
        if(best==2)break;
    }
    if(type==0)++cycles;
    if(type==1)++conflicts;
    return out;
}
void unpack(const State &s,Solution &q){
    int used=0;q.plan[0]=0;
    auto add=[&](int a,int b){for(int i=a+1;i<=b;i++)q.plan[++used]=root[i];};
    add(0,bnd[0]);int x=0;
    for(int r=1;r<k;r++){x=s.row[x]+1;assert(x<k);add(bnd[x-1],bnd[x]);}
    assert(s.row[x]+1==k);add(bnd[k-1],n);assert(used==n);
    int ranks[N];for(int i=1;i<=n;i++)ranks[q.plan[i]]=i;
    for(int i=1;i<=n;i++){
        assert(lo[i]<=ranks[i]&&ranks[i]<=hi[i]);
        for(int y:pred[i])assert(ranks[y]<ranks[i]);
    }
    q.price();
}
bool run(int limit,bool verify,Solution &out){
    firstNs=bestNs=0;
    pushes=pops=feasibles=cycles=conflicts=forced=miss=budget=firstSeen=elite=attempts=rootOk=0;
    vector<State> queue;
    auto push=[&](State &x){
        x.evaluate(verify);x.id=++pushes;queue.push_back(move(x));push_heap(queue.begin(),queue.end());
    };
    State z;
    copy(root,root+n+1,out.plan);out.price();
    for(int i=0;i<k;i++)if(!z.reprice(i))return true;
    push(z);rootOk=1;
    while(!queue.empty()){
        pop_heap(queue.begin(),queue.end());State s=move(queue.back());queue.pop_back();pops++;
        for(auto [x,y]:s.removed)ban[x].set(y);
        auto conflict=separate(s);
        if(conflict.empty()){
            feasibles++;Solution q;unpack(s,q);
            if(q.cost<=cap){
                budget++;
                if(q.val>out.val+1.e-12){
                    if(!firstSeen)firstSeen=pops,firstNs=tick()-begin0;
                    elite=pops;out=q;bestNs=tick()-begin0;
                }
            }
            conflict=s.row;
            // All k rows, once each. s.row is a permutation of these indices.
        }
        bool possible=false;
        for(int x:conflict)if(!s.fixed[x]){
            possible=true;if(++attempts>limit)return false;
            int y=s.row[x];State b=s;b.removed.push_back({x,y});
            ban[x].set(y);
            b.row[x]=-1;b.col[y]=-1;
            if(b.reprice(x)){
                push(b);assert(queue.front().objective>=s.objective);
            }else ++miss;
            ban[x].reset(y);
            s.fixed.set(x);
        }
        if(!possible)++forced;
        for(auto [x,y]:s.removed)ban[x].reset(y);
    }
    return true;
}
}
