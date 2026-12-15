// Reverse a list of arbitrary nonempty intervals, preserving every internal
// arc inside each interval. For fixed boundaries l,r, every internal cut
// must be traversed by zero DAG edges induced by (l,r]. The displacement
// of a block (i,j] is l+r-i-j. Thus shift and cost belong to a single
// block; the new directed seam depends on two consecutive blocks.
namespace inverted {
struct Cell{
    double value;
    int prev;
};
Cell dp[N][N];
int available[N];
long long trials,seams,hits,longest,changes,real;
using defect::tab;
inline bool sweep(int l,int r,double temp,bool verify=false){
    ++trials;
    const auto &a=cur.a;
    int size=0,reach=l;
    available[size++]=l;
    for(int i=l+1;i<r;++i){
        for(int x:succ[a[i]])if(pos[x]<=r)reach=max(reach,pos[x]);
        if(reach<=i)available[size++]=i;
    }
    if(size<2)return false;
    available[size++]=r;
    auto w=[&](int i,int j){return tab[a[i]][a[j]].value;};
    for(int b=0;b+1<size;++b){
        int i=available[b];
        int end=i,low=-n,high=n;
        for(int c=b+1;c<size;++c){
            int j=available[c];
            while(end<j){
                int x=a[++end];
                low=max(low,lo[x]-end);
                high=min(high,hi[x]-end);
            }
            int shift=l+r-i-j;
            auto &curCell=dp[b][c];
            curCell={-INF,-1};
            if(shift<low||shift>high)continue;
            if(!b){
                curCell.value=w(j,r+1)-w(r,r+1);
            }else{
                for(int f=0;f<b;++f){
                    if(dp[f][b].value<=-INF/2)continue;
                    ++seams;
                    double z=dp[f][b].value+(w(j,available[f]+1)-w(i,i+1));
                    if(temp>0)z+=temp*.45*globalSearch::gumbel[rnd(16384)];
                    if(z>curCell.value)curCell={z,f};
                }
            }
            // Original external output before this intact block was O_i.
            ll dc=(sumLen[l]+sumLen[r]-sumLen[i]-sumLen[j])*(sumPrice[j]-sumPrice[i]);
            curCell.value-=dc*defect::unitCost;
        }
    }
    double high=-INF;
    int b=-1;
    for(int k=1;k<size-1;++k){
        double z=dp[k][size-1].value+w(l,available[k]+1)-w(l,l+1);
        if(z>high)high=z,b=k;
    }
    if(b<0||high<=-INF/2)return false;
    if(!verify && high<=-temp*noise[rnd(16384)])return false;
    Route s=cur;
    int at=l+1,blocks=0;
    for(int c=size-1;c;){
        int i=available[b],j=available[c];
        copy_n(a.begin()+i+1,j-i,s.a.begin()+at);
        at+=j-i;++blocks;
        int f=dp[b][c].prev;
        c=b;b=f;
    }
    s.measure();
    if(verify){
        assert(at==r+1&&rescue13::valid(s));
        double z=(cur.cost-s.cost)*defect::unitCost;
        for(int i=l;i<=r;++i)z+=tab[s.a[i]][s.a[i+1]].value-w(i,i+1);
        assert(abs(z-high)<.001);
    }
    if(s.cost>budget || (verify && high<=0))return false;
    ++hits;
    changes+=blocks>3;real+=s.value()>bestValue;
    longest=max(longest,(long long)blocks);
    cur=s;
    refresh(l+1,r);
    record(cur);
    return true;
}
void run(double until,int limit,double hot){
    trials=seams=hits=longest=changes=real=0;
    cur=best;refresh(1,n);
    defect::priceEdges(cur.quality);
    double begin=elapsed();
    for(double t=begin;t<until;t=elapsed()){
        double temp=hot*exp(-3*(t-begin)/(until-begin));
        for(int rep=0;rep<12;++rep){
            int w=min(n,3+rnd(limit));
            int l=rnd(n-w+1);
            sweep(l,l+w,temp);
        }
    }
}
}
