// All seams, not a fixed subset. One closing arc may be arbitrary; the
// other arcs must be shortlisted by their respective tails. The path
// follows successor assignments, not physical adjacency, until closure.
#define main original_main
#include "../../solvers/CF2291A-Relay-Search-Astra-V14.cpp"
#undef main
namespace ring {
int mat[N][N],lSlack[N][N],rSlack[N][N];
int links[N][N],degree;
double reward[N][N];
double initial,bound;
int bestK,diam;
long long attempts,paths,offers,checked,success;
void prep(int width,int mode) {
    degree=min(width,n);
    double unit=1./(cur.quality*edgeScale);
    for(int i=1;i<=n;++i){
        for(int y:succ[cur.a[i]])++mat[i][pos[y]];
    }
    for(int i=1;i<=n;++i)for(int j=1;j<=n;++j)
        mat[i][j]+=mat[i][j-1]+mat[i-1][j]-mat[i-1][j-1];
    for(int i=0;i<=n;++i){
        lSlack[i][i]=rSlack[i][i]=n;
        for(int j=i+1;j<=n;++j){
            lSlack[i][j]=min(lSlack[i][j-1],j-lo[cur.a[j]]);
            rSlack[i][j]=min(rSlack[i][j-1],hi[cur.a[j]]-j);
        }
        pair<double,int> order[N];
        int x=cur.a[i];
        for(int j=0;j<=n;++j){
            int y=cur.a[j+1];
            Edge w=edge[x][y],o=edge[x][cur.a[i+1]];
            double g=(w.gain-o.gain)*unit-2.e-6*(w.risk-o.risk)/edgeScale;
            reward[i][j]=g;
            double f=-globalSearch::loss[x][y]/edgeScale;
            int d=abs(i-j);
            if(mode==0)f=.6*f+.4*g-.004*d;
            if(mode==1)f=.5*f+.5*g;
            if(mode==2)f=.4*f+.6*g-.019*d;
            if(mode==3){
                ll L=sumLen[j]-sumLen[i],P=sumPrice[j]-sumPrice[i];
                double dc=min(L*price[x]-P*len[x],P*len[y]-L*price[y])/double(budget)/edgeScale;
                f=.5*f+.5*g-.002*d-.48*clamp(dc,-.12,1.5);
            }
            order[j]={j==i?INF:-f,j};
        }
        partial_sort(order,order+degree,order+n+1);
        for(int j=0;j<degree;++j)links[i][j]=order[j].second;
    }
}
template<int K> struct Look {
    int after[K],from;
    bool ok;
};
// Given ranks of the cuts along an alternating cycle, compute the chain
// of original intervals visited. Encode ranks by incremental insertion.
template<int K> void lookup(vector<Look<K>>&table){
    array<int,K> rank;
    iota(rank.begin(),rank.end(),0);
    do{
        int code=0,at[K];
        for(int i=0;i<K;++i){
            int r=0;
            for(int j=0;j<i;++j)r+=rank[j]<rank[i];
            code=code*(i+1)+r;
            at[rank[i]]=i;
        }
        auto &v=table[code];
        int y=at[0];
        v.from=y;v.ok=true;
        for(int t=0;t<K-1;++t){
            int r=rank[(y+1)%K]+1;
            if(r==K){v.ok=false;break;}
            v.after[t]=y=at[r];
        }
    }while(next_permutation(rank.begin(),rank.end()));
}
template<int K>struct Search{
    int cut[K];bool taken[N]{};
    vector<Look<K>> table;
    Search(){
        int fact=1;for(int i=1;i<=K;++i)fact*=i;
        table.resize(fact);lookup(table);
    }
    inline void inspect(int code,double benefit){
        ++attempts;
        auto &v=table[code];
        if(!v.ok)return;
        ++paths;
        int l[K],r[K],first=cut[v.from];
        ll start=sumLen[first],diff=0;
        int y=v.from;
        for(int t=0;t<K-1;++t){
            int a=l[t]=cut[(y+1)%K];
            y=v.after[t];
            int b=r[t]=cut[y];
            diff+=(start-sumLen[a])*(sumPrice[b]-sumPrice[a]);
            start+=sumLen[b]-sumLen[a];
        }
        double gain=benefit+reward[cut[K-1]][cut[0]]-diff/double(budget)/edgeScale;
        if(gain<=1.e-6||cur.cost+diff>budget)return;
        ++offers;
        int dest=first;
        for(int t=0;t<K-1;++t){
            int a=l[t],b=r[t],d=dest-a;
            if(d< -lSlack[a][b]||d>rSlack[a][b])return;
            dest+=b-a;
            for(int s=0;s<t;++s){
                int x=l[s],z=r[s];
                if(b<=x&&mat[b][z]-mat[b][x]-mat[a][z]+mat[a][x]>0)return;
            }
        }
        ++checked;
        Route fresh=cur;
        int j=first;
        for(int t=0;t<K-1;++t)for(int p=l[t]+1;p<=r[t];++p)fresh.a[++j]=cur.a[p];
        fresh.measure();
        assert(fresh.cost==cur.cost+diff&&rescue13::valid(fresh));
        if(fresh.value()>initial+1.e-12){
            ++success;
            if(fresh.value()>bestValue)bestK=K,diam=dest-first;
            record(fresh);
        }
    }
    template<int i=1> inline void walk(int code,double benefit){
        const int u=cut[i-1];
        for(int t=0;t<degree;++t){
            int z=links[u][t];
            if(taken[z])continue;
            int r=0;
            for(int j=0;j<i;++j)r+=cut[j]<z;
            int key=code*(i+1)+r;
            cut[i]=z;
            if constexpr(i+1==K)inspect(key,benefit+reward[u][z]);
            else{
                taken[z]=true;
                walk<i+1>(key,benefit+reward[u][z]);
                taken[z]=false;
            }
        }
    }
    void run(){
        for(int i=0;i<=n;++i){
            cut[0]=i;taken[i]=true;walk(0,0.);taken[i]=false;
        }
    }
};
}
int main(int,char**argv){
    readInput();prepare();ifstream f(argv[1]);
    for(int i=1;i<=n;++i)f>>cur.a[i];
    if(!f)return 2;
    cur.measure();record(cur);refresh(1,n);
    globalSearch::priceArcs();
    using namespace ring;
    initial=cur.value();
    prep(atoi(argv[2]),atoi(argv[3]));
    int k=atoi(argv[4]);
    if(k==3)Search<3>{}.run();
    if(k==5)Search<5>{}.run();
    if(k==7)Search<7>{}.run();
    cerr<<attempts<<" "<<paths<<" "<<offers<<" "<<checked<<" "<<success<<" "<<diam<<" "<<elapsed()<<"\n";
    for(int i=1;i<=n;++i)cout<<best.a[i]<<(i==n?'\n':' ');
}
